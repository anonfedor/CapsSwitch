$ErrorActionPreference = 'Stop'
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
if (!(Test-Path -LiteralPath $vswhere)) { throw 'vswhere.exe not found. Install Visual Studio Build Tools.' }
$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath | Select-Object -First 1
if (!$vs) { throw 'MSVC x64/x86 Build Tools not found.' }
$vcvars = Join-Path $vs 'VC\Auxiliary\Build\vcvars64.bat'
if (!(Test-Path -LiteralPath $vcvars)) { throw 'vcvars64.bat not found.' }
Push-Location -LiteralPath $PSScriptRoot
try {
    $env:CAPSSWITCH_VCVARS = $vcvars
    & $env:ComSpec /d /c 'call "%CAPSSWITCH_VCVARS%" && rc /nologo CapsSwitch.rc && cl /nologo /TC /std:c17 /W4 /O1 /MT /utf-8 /c CapsSwitch.c && link /nologo /SUBSYSTEM:WINDOWS /OUT:CapsSwitch.exe CapsSwitch.obj CapsSwitch.res user32.lib shell32.lib advapi32.lib wtsapi32.lib comctl32.lib'
    if ($LASTEXITCODE -ne 0) { throw "Build failed: $LASTEXITCODE" }
    Remove-Item -LiteralPath 'CapsSwitch.obj','CapsSwitch.res' -ErrorAction SilentlyContinue
    Get-Item -LiteralPath 'CapsSwitch.exe' | Select-Object FullName,Length
} finally {
    Remove-Item Env:CAPSSWITCH_VCVARS -ErrorAction SilentlyContinue
    Pop-Location
}
