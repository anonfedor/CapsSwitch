#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>
#include <commctrl.h>
#include <wtsapi32.h>
#include <stdint.h>
#include <stdio.h>
#include <wchar.h>
#include <errno.h>
#include <stdlib.h>

#define APP L"CapsSwitch"
#define TRAY (WM_APP+1)
#define LOGMSG (WM_APP+2)
#define TIMER 1
#define TRAY_RETRY 2
#define TAG ((ULONG_PTR)0x43535031)
#define RUNKEY L"Software\\Microsoft\\Windows\\CurrentVersion\\Run"
#define ID_ENABLE 100
#define ID_START 101
#define ID_EXIT 102
#define ID_RELOAD 103
#define ID_SETTINGS 104
#define DLG_SETTINGS 200
#define IDC_HOLD 201
#define IDC_HOLD_EDIT 202
#define IDC_ENABLED 203
#define IDC_VERBOSE 204
#define IDC_DEFAULTS 205

enum { IDLE, PASS, PENDING, LONG_DONE, CANCELLED };
enum { LOG_SHORT=1, LOG_LONG, LOG_INPUT_FAIL, LOG_CANCEL, LOG_TIMER_FAIL, LOG_REARM_FAIL, LOG_DESKTOP };
static HWND window;
static HHOOK hook;
static HINSTANCE instance;
static NOTIFYICONDATAW tray;
static UINT taskbar;
static BOOL tray_added, session_registered;
static HWINEVENTHOOK desktop_hook;
static BOOL verbose, verbose_on_launch, verbose_saved, verbose_temporary, enabled=TRUE, wanted=TRUE, stopping, suspended;
static int state=IDLE;
static uint16_t hold=350, gesture_hold;
static DWORD started;
static HWND target;
static wchar_t exe[32768], ini[32768], logfile[32768];
static HICON icons[3];
static HWND settings_dialog;
static BOOL settings_logging_touched;

static void logline(const wchar_t *s, unsigned long value) {
    if (!verbose) return;
    FILE *f=NULL;
    if (_wfopen_s(&f,logfile,L"a, ccs=UTF-8") || !f) {
        static BOOL warned;
        if(!warned) { warned=TRUE; MessageBoxW(window,L"Verbose logging requested, but CapsSwitch.log cannot be opened beside the executable.",APP,MB_ICONWARNING); }
        return;
    }
    SYSTEMTIME t; GetLocalTime(&t);
    fwprintf(f,L"%04u-%02u-%02u %02u:%02u:%02u.%03u %ls (%lu)\n",(unsigned)t.wYear,(unsigned)t.wMonth,(unsigned)t.wDay,(unsigned)t.wHour,(unsigned)t.wMinute,(unsigned)t.wSecond,(unsigned)t.wMilliseconds,s,value);
    fclose(f);
}
static void eventlog(unsigned code,DWORD value) { if(verbose) PostMessageW(window,LOGMSG,code,(LPARAM)value); }
static BOOL down(int vk) { return (GetAsyncKeyState(vk)&0x8000)!=0; }
static BOOL modified(void) { return down(VK_SHIFT)||down(VK_CONTROL)||down(VK_MENU)||down(VK_LWIN)||down(VK_RWIN); }
static void reset(void) { KillTimer(window,TIMER); state=IDLE; target=NULL; }
static void reset_transition(void) {
    reset(); if(down(VK_CAPITAL)) state=CANCELLED;
}
static void CALLBACK desktop_changed(HWINEVENTHOOK event_hook,DWORD event,HWND hwnd,LONG object,LONG child,DWORD thread,DWORD time) {
    (void)event_hook;(void)event;(void)hwnd;(void)object;(void)child;(void)thread;(void)time;
    reset_transition(); eventlog(LOG_DESKTOP,0);
}
static BOOL paths(void) {
    DWORD n=GetModuleFileNameW(NULL,exe,32768); if(!n||n>=32768) return FALSE;
    wchar_t *p=wcsrchr(exe,L'\\'); if(!p) return FALSE;
    size_t dir=(size_t)(p-exe+1); if(dir+32>=32768) return FALSE;
    wmemcpy(ini,exe,dir); wcscpy_s(ini+dir,32768-dir,L"CapsSwitch.ini");
    wmemcpy(logfile,exe,dir); wcscpy_s(logfile+dir,32768-dir,L"CapsSwitch.log"); return TRUE;
}
static void config(void) {
    HANDLE f=CreateFileW(ini,GENERIC_WRITE,FILE_SHARE_READ,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
    if(f!=INVALID_HANDLE_VALUE) {
        const char data[]="[General]\r\n; Long press in milliseconds (1-1000).\r\nHoldDuration=350\r\n; Enable on launch (0 or 1).\r\nEnabled=1\r\n; Diagnostic logging (0 or 1).\r\nVerbose=0\r\n";
        DWORD n; BOOL ok=WriteFile(f,data,(DWORD)(sizeof(data)-1),&n,NULL); CloseHandle(f);
        if(!ok||n!=(DWORD)(sizeof(data)-1)) logline(L"INI creation incomplete",0);
    }
    wchar_t buf[64],*end; unsigned long x;
    GetPrivateProfileStringW(L"General",L"HoldDuration",L"350",buf,64,ini);
    errno=0; x=wcstoul(buf,&end,10);
    hold=(uint16_t)((!errno && end!=buf && !*end && buf[0]!=L'-' && x>=1 && x<=1000)?x:350);
    GetPrivateProfileStringW(L"General",L"Enabled",L"1",buf,64,ini);
    wanted=wcscmp(buf,L"0")!=0;
    GetPrivateProfileStringW(L"General",L"Verbose",L"0",buf,64,ini);
    verbose_saved=wcscmp(buf,L"1")==0;
    verbose_temporary=verbose_on_launch;
    verbose_on_launch=FALSE;
    verbose=verbose_saved||verbose_temporary;
    logline(L"HoldDuration ms",hold);
}
static void inject(BOOL caps) {
    INPUT in[4]={0}; UINT count=caps?2:4;
    WORD keys[4]={VK_LWIN,VK_SPACE,VK_SPACE,VK_LWIN};
    if(caps) keys[0]=keys[1]=VK_CAPITAL;
    for(UINT i=0;i<count;i++) {
        in[i].type=INPUT_KEYBOARD; in[i].ki.wVk=keys[i]; in[i].ki.dwExtraInfo=TAG;
        if((caps&&i==1)||(!caps&&i>=2)) in[i].ki.dwFlags=KEYEVENTF_KEYUP;
        if(keys[i]==VK_LWIN) in[i].ki.dwFlags|=KEYEVENTF_EXTENDEDKEY;
    }
    UINT sent=SendInput(count,in,sizeof(INPUT));
    if(sent!=count) {
        DWORD err=GetLastError();
        /* Release only synthetic keys whose down event was inserted. */
        if(sent && sent<count) {
            INPUT release[2]={0}; UINT r=0;
            if(!caps&&sent==2) release[r++]=in[2];
            release[r++]=in[count-1]; SendInput(r,release,sizeof(INPUT));
        }
        eventlog(LOG_INPUT_FAIL,err);
    } else eventlog(caps?LOG_LONG:LOG_SHORT,GetTickCount()-started);
}
static void finish(BOOL longpress) {
    if(GetForegroundWindow()!=target||modified()) { state=CANCELLED; eventlog(LOG_CANCEL,0); return; }
    state=LONG_DONE; inject(longpress);
}
static LRESULT CALLBACK keyboard(int code,WPARAM wp,LPARAM lp) {
    if(code!=HC_ACTION) return CallNextHookEx(NULL,code,wp,lp);
    const KBDLLHOOKSTRUCT *k=(const KBDLLHOOKSTRUCT*)lp;
    if(k->vkCode!=VK_CAPITAL || (k->flags&LLKHF_INJECTED)) return CallNextHookEx(NULL,code,wp,lp);
    BOOL up=(k->flags&LLKHF_UP)!=0;
    if(up) {
        if(state==PASS||state==IDLE) { reset(); return CallNextHookEx(NULL,code,wp,lp); }
        if(state==PENDING) { KillTimer(window,TIMER); finish((DWORD)(k->time-started)>=gesture_hold); }
        reset(); return 1;
    }
    if(state==PASS) return CallNextHookEx(NULL,code,wp,lp);
    if(state!=IDLE) return 1;
    if(stopping||suspended||modified()||(k->flags&LLKHF_ALTDOWN)) { state=PASS; return CallNextHookEx(NULL,code,wp,lp); }
    started=k->time; gesture_hold=hold; target=GetForegroundWindow(); state=PENDING;
    if(!SetTimer(window,TIMER,gesture_hold,NULL)) { state=PASS; eventlog(LOG_TIMER_FAIL,0); return CallNextHookEx(NULL,code,wp,lp); }
    return 1;
}
static void update_tray(void) {
    int i=hook?0:(wanted?2:1); tray.hIcon=icons[i];
    swprintf_s(tray.szTip,128,L"CapsSwitch 0.3-dev.3 - %ls (%u ms)",i==0?L"Active":i==1?L"Disabled":L"Hook error",(unsigned)hold);
    if(tray_added) Shell_NotifyIconW(NIM_MODIFY,&tray);
}
static void add_tray(void) {
    tray_added=Shell_NotifyIconW(NIM_ADD,&tray) || Shell_NotifyIconW(NIM_MODIFY,&tray);
    if(tray_added) { KillTimer(window,TRAY_RETRY); update_tray(); }
    else if(!SetTimer(window,TRAY_RETRY,1000,NULL)) {
        logline(L"Tray retry timer failed",GetLastError());
        MessageBoxW(window,L"Cannot create tray icon or schedule retry. CapsSwitch will exit.",APP,MB_ICONERROR);
        PostMessageW(window,WM_CLOSE,0,0);
    }
}
static void set_enabled(BOOL on) {
    wanted=on;
    if(on&&!hook) {
        reset(); if(down(VK_CAPITAL)) state=PASS;
        hook=SetWindowsHookExW(WH_KEYBOARD_LL,keyboard,instance,0);
        logline(hook?L"Hook installed":L"Hook installation failed",hook?0:GetLastError());
    } else if(!on&&hook) {
        if(!UnhookWindowsHookEx(hook)) { logline(L"Unhook failed",GetLastError()); wanted=TRUE; }
        else { hook=NULL; reset(); logline(L"Hook removed",0); }
    }
    enabled=hook!=NULL; update_tray();
}
static void save_enabled(void) {
    if(!WritePrivateProfileStringW(L"General",L"Enabled",wanted?L"1":L"0",ini)) {
        logline(L"INI write failed",GetLastError());
        MessageBoxW(window,L"Setting changed for this session, but could not save INI.",APP,MB_ICONWARNING);
    }
}
static BOOL startup(void) {
    if(wcslen(exe)>258) return FALSE;
    HKEY key; wchar_t value[262], expected[262]; DWORD size=sizeof(value),type=0;
    if(RegOpenKeyExW(HKEY_CURRENT_USER,RUNKEY,0,KEY_QUERY_VALUE,&key)!=ERROR_SUCCESS) return FALSE;
    LONG r=RegQueryValueExW(key,APP,NULL,&type,(BYTE*)value,&size); RegCloseKey(key);
    if(r!=ERROR_SUCCESS||type!=REG_SZ||size<sizeof(wchar_t)||size>sizeof(value)||size%sizeof(wchar_t)) return FALSE;
    value[261]=0; value[size/sizeof(wchar_t)-1]=0;
    if(swprintf_s(expected,262,L"\"%ls\"",exe)<0) return FALSE;
    return _wcsicmp(value,expected)==0;
}
static void toggle_startup(void) {
    if(wcslen(exe)>258) {
        logline(L"Startup path too long for Run key",ERROR_INVALID_PARAMETER);
        MessageBoxW(window,L"Executable path is too long for Windows startup registration (260 characters including quotes).",APP,MB_ICONWARNING);
        return;
    }
    HKEY key; LONG r=RegCreateKeyExW(HKEY_CURRENT_USER,RUNKEY,0,NULL,0,KEY_SET_VALUE,NULL,&key,NULL);
    if(r==ERROR_SUCCESS) {
        if(startup()) r=RegDeleteValueW(key,APP);
        else { wchar_t value[262]; int n=swprintf_s(value,262,L"\"%ls\"",exe); r=n<0||n>260?ERROR_INVALID_PARAMETER:RegSetValueExW(key,APP,0,REG_SZ,(BYTE*)value,(DWORD)((n+1)*sizeof(wchar_t))); }
        RegCloseKey(key);
    }
    logline(L"Startup registry result",(DWORD)r);
    if(r!=ERROR_SUCCESS) MessageBoxW(window,L"Could not update startup registration.",APP,MB_ICONERROR);
}
static BOOL settings_read_hold(HWND dlg,unsigned *value) {
    wchar_t buf[16];
    UINT n=GetDlgItemTextW(dlg,IDC_HOLD_EDIT,buf,16);
    if(!n||n>4) return FALSE;
    unsigned x=0;
    for(UINT i=0;i<n;i++) {
        if(buf[i]<L'0'||buf[i]>L'9') return FALSE;
        x=x*10+(unsigned)(buf[i]-L'0');
    }
    if(x<1||x>1000) return FALSE;
    *value=x; return TRUE;
}
static void settings_label(HWND dlg) {
    SetDlgItemInt(dlg,IDC_HOLD_EDIT,(UINT)SendDlgItemMessageW(dlg,IDC_HOLD,TBM_GETPOS,0,0),FALSE);
}
static void settings_values(HWND dlg,unsigned value,BOOL on,BOOL logging) {
    SendDlgItemMessageW(dlg,IDC_HOLD,TBM_SETPOS,TRUE,(LPARAM)value);
    CheckDlgButton(dlg,IDC_ENABLED,on?BST_CHECKED:BST_UNCHECKED);
    CheckDlgButton(dlg,IDC_VERBOSE,logging?BST_CHECKED:BST_UNCHECKED);
    settings_label(dlg);
}
static INT_PTR CALLBACK settings_proc(HWND dlg,UINT msg,WPARAM wp,LPARAM lp) {
    switch(msg) {
    case WM_INITDIALOG:
        settings_dialog=dlg;
        SendDlgItemMessageW(dlg,IDC_HOLD_EDIT,EM_SETLIMITTEXT,4,0);
        SendDlgItemMessageW(dlg,IDC_HOLD,TBM_SETRANGE,TRUE,MAKELPARAM(1,1000));
        SendDlgItemMessageW(dlg,IDC_HOLD,TBM_SETTICFREQ,100,0);
        SendDlgItemMessageW(dlg,IDC_HOLD,TBM_SETPAGESIZE,0,50);
        settings_logging_touched=FALSE;
        settings_values(dlg,hold,wanted,verbose_saved);
        SetDlgItemTextW(dlg,IDC_VERBOSE,verbose_temporary?L"Enable diagnostic logging (saved; temporary active)":L"Enable diagnostic logging (saved)");
        return TRUE;
    case WM_HSCROLL:
        if((HWND)lp==GetDlgItem(dlg,IDC_HOLD)) { settings_label(dlg); return TRUE; }
        break;
    case WM_COMMAND:
        switch(LOWORD(wp)) {
        case IDC_HOLD_EDIT:
            if(HIWORD(wp)==EN_CHANGE) {
                unsigned value;
                if(settings_read_hold(dlg,&value))
                    SendDlgItemMessageW(dlg,IDC_HOLD,TBM_SETPOS,TRUE,(LPARAM)value);
            }
            return TRUE;
        case IDC_VERBOSE:
            if(HIWORD(wp)==BN_CLICKED) settings_logging_touched=TRUE;
            return TRUE;
        case IDC_DEFAULTS: settings_logging_touched=TRUE; settings_values(dlg,350,TRUE,FALSE); return TRUE;
        case IDCANCEL: EndDialog(dlg,IDCANCEL); return TRUE;
        case IDOK: {
            unsigned value;
            if(!settings_read_hold(dlg,&value)) {
                MessageBoxW(dlg,L"Enter a whole number from 1 to 1000 ms.",APP,MB_ICONWARNING);
                SetFocus(GetDlgItem(dlg,IDC_HOLD_EDIT));
                SendDlgItemMessageW(dlg,IDC_HOLD_EDIT,EM_SETSEL,0,-1);
                return TRUE;
            }
            BOOL on=IsDlgButtonChecked(dlg,IDC_ENABLED)==BST_CHECKED;
            BOOL logging=IsDlgButtonChecked(dlg,IDC_VERBOSE)==BST_CHECKED;
            /* Known General keys only; one section write, not a guarantee of
               crash-atomic persistence. Do not apply on reported failure. */
            wchar_t section[96];
            int n=swprintf_s(section,96,L"HoldDuration=%u",value);
            if(n<0) return TRUE;
            int m=swprintf_s(section+n+1,96-(size_t)n-1,L"Enabled=%u",on?1u:0u);
            if(m<0) return TRUE;
            int z=swprintf_s(section+n+m+2,96-(size_t)n-(size_t)m-2,L"Verbose=%u",logging?1u:0u);
            if(z<0) return TRUE;
            section[n+m+z+3]=0;
            if(!WritePrivateProfileSectionW(L"General",section,ini)) {
                MessageBoxW(dlg,L"Could not save settings. Check the directory permissions.",APP,MB_ICONERROR);
                return TRUE;
            }
            if(settings_logging_touched) verbose_temporary=FALSE;
            verbose_saved=logging;
            BOOL next_verbose=verbose_saved||verbose_temporary;
            if(verbose&&!next_verbose) logline(L"Diagnostic logging disabled",0);
            hold=(uint16_t)value; verbose=next_verbose;
            logline(L"Settings applied; HoldDuration ms",hold);
            set_enabled(on);
            if(wanted!=on || enabled!=on)
                MessageBoxW(dlg,L"Settings were saved, but the hook could not change state.",APP,MB_ICONWARNING);
            EndDialog(dlg,IDOK); return TRUE;
        }
        } break;
    case WM_CLOSE: EndDialog(dlg,IDCANCEL); return TRUE;
    }
    return FALSE;
}
static void show_settings(void) {
    if(settings_dialog) { SetForegroundWindow(settings_dialog); return; }
    INITCOMMONCONTROLSEX cc={sizeof(cc),ICC_BAR_CLASSES};
    if(!InitCommonControlsEx(&cc)) {
        MessageBoxW(window,L"Could not initialize settings controls.",APP,MB_ICONERROR); return;
    }
    INT_PTR result=DialogBoxParamW(instance,MAKEINTRESOURCEW(DLG_SETTINGS),window,settings_proc,0);
    settings_dialog=NULL;
    if(result==-1) MessageBoxW(window,L"Could not open settings.",APP,MB_ICONERROR);
}
static void menu(void) {
    HMENU m=CreatePopupMenu(); if(!m) return;
    AppendMenuW(m,MF_STRING|(enabled?MF_CHECKED:0),ID_ENABLE,L"Enabled");
    AppendMenuW(m,MF_STRING|(startup()?MF_CHECKED:0),ID_START,L"Start with Windows (registered)");
    AppendMenuW(m,MF_SEPARATOR,0,NULL);
    AppendMenuW(m,MF_STRING,ID_SETTINGS,L"Settings...");
    AppendMenuW(m,MF_STRING,ID_RELOAD,L"Reload settings");
    AppendMenuW(m,MF_SEPARATOR,0,NULL); AppendMenuW(m,MF_STRING,ID_EXIT,L"Exit");
    POINT p; GetCursorPos(&p); SetForegroundWindow(window);
    UINT cmd=TrackPopupMenu(m,TPM_RETURNCMD|TPM_RIGHTBUTTON|TPM_NONOTIFY,p.x,p.y,0,window,NULL);
    DestroyMenu(m); PostMessageW(window,WM_NULL,0,0);
    if(cmd) PostMessageW(window,WM_COMMAND,cmd,0);
}
static LRESULT CALLBACK wndproc(HWND w,UINT msg,WPARAM wp,LPARAM lp) {
    if(taskbar&&msg==taskbar) { tray_added=FALSE; add_tray(); if(tray_added&&!hook&&wanted) set_enabled(TRUE); return 0; }
    switch(msg) {
    case WM_TIMER:
        if(wp==TRAY_RETRY) { if(!tray_added) { add_tray(); if(tray_added&&!hook&&wanted) set_enabled(TRUE); } else KillTimer(w,TRAY_RETRY); return 0; }
        if(wp==TIMER&&state==PENDING) {
            DWORD elapsed=GetTickCount()-started;
            if(elapsed>=gesture_hold) { KillTimer(w,TIMER); finish(TRUE); }
            else if(!SetTimer(w,TIMER,gesture_hold-elapsed,NULL)) {
                DWORD err=GetLastError(); KillTimer(w,TIMER); state=CANCELLED; eventlog(LOG_REARM_FAIL,err);
            }
        } return 0;
    case LOGMSG:
        switch(wp) { case LOG_SHORT:logline(L"Language shortcut inserted, elapsed ms",(DWORD)lp);break;
        case LOG_LONG:logline(L"Caps toggle inserted, elapsed ms",(DWORD)lp);break;
        case LOG_INPUT_FAIL:logline(L"SendInput incomplete, error",(DWORD)lp);break;
        case LOG_CANCEL:logline(L"Gesture cancelled: focus or modifiers changed",0);break;
        case LOG_TIMER_FAIL:logline(L"Timer failed; native Caps passed",0);break;
        case LOG_REARM_FAIL:logline(L"Timer rearm failed; gesture cancelled",(DWORD)lp);break;
        case LOG_DESKTOP:logline(L"Desktop switched: gesture state reset",0);break; } return 0;
    case TRAY:
        if(lp==WM_RBUTTONUP||lp==WM_CONTEXTMENU) menu();
        else if(lp==WM_LBUTTONDBLCLK) { set_enabled(!enabled); save_enabled(); }
        return 0;
    case WM_COMMAND:
        switch(LOWORD(wp)) {
        case ID_ENABLE:set_enabled(!enabled); save_enabled();break;
        case ID_START:toggle_startup();break;
        case ID_SETTINGS:show_settings();break;
        case ID_RELOAD:config();set_enabled(wanted);break;
        case ID_EXIT:DestroyWindow(w);break;
        } return 0;
    case WM_WTSSESSION_CHANGE:
        if(wp==WTS_SESSION_LOCK||wp==WTS_SESSION_UNLOCK||wp==WTS_CONSOLE_CONNECT||wp==WTS_CONSOLE_DISCONNECT||wp==WTS_REMOTE_CONNECT||wp==WTS_REMOTE_DISCONNECT) { reset_transition(); logline(L"Session transition: gesture reset",(DWORD)wp); }
        return 0;
    case WM_POWERBROADCAST:
        if(wp==PBT_APMSUSPEND) { suspended=TRUE; if(state==PENDING||state==LONG_DONE) { KillTimer(w,TIMER); state=CANCELLED; } }
        if(wp==PBT_APMRESUMEAUTOMATIC||wp==PBT_APMRESUMESUSPEND) { suspended=FALSE; reset(); if(down(VK_CAPITAL)) state=CANCELLED; logline(L"Resume: gesture reset",0); } return TRUE;
    case WM_QUERYENDSESSION:return TRUE;
    case WM_ENDSESSION:if(wp) DestroyWindow(w);return 0;
    case WM_DESTROY:stopping=TRUE; KillTimer(w,TIMER); KillTimer(w,TRAY_RETRY); if(session_registered) WTSUnRegisterSessionNotification(w); if(desktop_hook) UnhookWinEvent(desktop_hook); if(hook) UnhookWindowsHookEx(hook); hook=NULL; if(tray_added) Shell_NotifyIconW(NIM_DELETE,&tray); for(int i=0;i<3;i++) if(icons[i]) DestroyIcon(icons[i]); PostQuitMessage(0);return 0;
    }
    return DefWindowProcW(w,msg,wp,lp);
}
int WINAPI wWinMain(HINSTANCE h,HINSTANCE prev,LPWSTR cmd,int show) {
    (void)prev;(void)cmd;(void)show; instance=h;
    HANDLE mutex=CreateMutexW(NULL,FALSE,L"Local\\CapsSwitch"); DWORD err=GetLastError();
    if(!mutex||err==ERROR_ALREADY_EXISTS) { if(mutex) CloseHandle(mutex); return 1; }
    if(!paths()) { CloseHandle(mutex); return 1; }
    int argc; LPWSTR *argv=CommandLineToArgvW(GetCommandLineW(),&argc);
    if(argv) { for(int i=1;i<argc;i++) if(!_wcsicmp(argv[i],L"-verbose")) verbose_on_launch=TRUE; LocalFree(argv); }
    config(); logline(L"CapsSwitch 0.3-dev.3 started",0);
    WNDCLASSW cls={0}; cls.lpfnWndProc=wndproc; cls.hInstance=h; cls.lpszClassName=APP;
    if(!RegisterClassW(&cls)) { CloseHandle(mutex); return 1; }
    window=CreateWindowExW(0,APP,APP,WS_OVERLAPPED,0,0,0,0,NULL,NULL,h,NULL);
    if(!window) { CloseHandle(mutex); return 1; }
    taskbar=RegisterWindowMessageW(L"TaskbarCreated");
    for(int i=0;i<3;i++) icons[i]=(HICON)LoadImageW(h,MAKEINTRESOURCEW(1+i),IMAGE_ICON,GetSystemMetrics(SM_CXSMICON),GetSystemMetrics(SM_CYSMICON),0);
    tray.cbSize=sizeof(tray); tray.hWnd=window; tray.uID=1; tray.uFlags=NIF_MESSAGE|NIF_ICON|NIF_TIP; tray.uCallbackMessage=TRAY; tray.hIcon=icons[1]; wcscpy_s(tray.szTip,128,APP);
    session_registered=WTSRegisterSessionNotification(window,NOTIFY_FOR_THIS_SESSION);
    if(!session_registered) logline(L"Session notification registration failed",GetLastError());
    desktop_hook=SetWinEventHook(EVENT_SYSTEM_DESKTOPSWITCH,EVENT_SYSTEM_DESKTOPSWITCH,NULL,desktop_changed,0,0,WINEVENT_OUTOFCONTEXT);
    if(!desktop_hook) logline(L"Desktop switch hook registration failed",GetLastError());
    add_tray();
    if(tray_added) set_enabled(wanted);
    MSG m; BOOL result; while((result=GetMessageW(&m,NULL,0,0))>0) { TranslateMessage(&m); DispatchMessageW(&m); }
    if(result==-1&&IsWindow(window)) DestroyWindow(window);
    logline(L"Stopped",0); CloseHandle(mutex); return result==-1?1:0;
}
