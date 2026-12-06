<# T-1068: Adversarial fairness, scheduled builder approach, overflow-safe clock,
   navigation invalidation, complete cost accounting, and publication clock accuracy. #>
[CmdletBinding()]
param([ValidateSet('Both','Debug','Release')][string]$Mode='Both')
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-route-sched-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars = $env:VCVARS
    if (-not $vcvars) {
        $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shared = Join-Path $repo 'src/shared'
    $fixture = Join-Path $PSScriptRoot 'tests/VisualRouteSchedulerTests.cpp'
    $builds = @(@{Name='Debug';Flags='/Od /MTd /D _DEBUG'},@{Name='Release';Flags='/O2 /Oy- /MT /D NDEBUG'})
    foreach ($b in $builds) {
        if ($Mode -ne 'Both' -and $Mode -ne $b.Name) { continue }
        $exe = Join-Path $work 'sched.exe'
        $runner = Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $($b.Flags) /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/sched.obj`" `"$fixture`"`r`n", [Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner | Out-Host
        if ($LASTEXITCODE) { throw "VisualRouteSchedulerTests did not compile ($($b.Name))." }
        & $exe 2>&1 | Out-Host
        if ($LASTEXITCODE) { throw "VisualRouteSchedulerTests failed ($($b.Name))." }
    }
} finally {
    if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-route-sched-*') { throw 'Unexpected cleanup path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}
