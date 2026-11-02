<# Execute the host-policy catalogue, bounded carrier and three-preset codec.
   These checks do not establish native launch, consumer or live MPI acceptance. #>
[CmdletBinding()]
param([string]$CoreSource, [string]$MenuSource)
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-hostpolicy-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    if ($CoreSource -or $MenuSource) {
        # Keep relative includes in the same subject tree; otherwise the menu
        # header also includes a second, unmodified HostPolicy definition.
        $core = if ($CoreSource) { $CoreSource } else { Join-Path $repo 'src/shared/HostPolicy.h' }
        $menu = if ($MenuSource) { $MenuSource } else { Join-Path $repo 'src/shared/HostPolicyMenu.h' }
        Copy-Item -LiteralPath $core -Destination (Join-Path $work 'HostPolicy.h')
        Copy-Item -LiteralPath $menu -Destination (Join-Path $work 'HostPolicyMenu.h')
    }
    $vcvars = $env:VCVARS
    if (-not $vcvars) {
        $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $fixture = Join-Path $PSScriptRoot 'tests/HostPolicyTests.cpp'
    foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
        $exe = Join-Path $work 'hostpolicy.exe'; $runner = Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$work`" /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/hostpolicy.obj`" `"$fixture`"`r`n", [Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if ($LASTEXITCODE) { throw 'Host-policy fixture did not compile.' }
        & $exe
        if ($LASTEXITCODE) { throw 'Host-policy fixture failed.' }
    }
} finally {
    if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-hostpolicy-*') { throw 'Unexpected host-policy cleanup path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}
