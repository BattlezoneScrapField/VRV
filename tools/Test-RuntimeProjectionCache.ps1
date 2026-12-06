$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$src  = Join-Path $PSScriptRoot 'tests\RuntimeProjectionCacheTests.cpp'
$inc  = Join-Path $repo 'src\shared'

$vcvars = $env:VCVARS
if (-not $vcvars) {
    $vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
    if (Test-Path $vswhere) {
        $inst = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        if ($inst) { $vcvars = Join-Path $inst 'VC\Auxiliary\Build\vcvars32.bat' }
    }
}
if (-not $vcvars -or -not (Test-Path -LiteralPath $vcvars)) {
    throw "vcvars32 not found; set `$env:VCVARS."
}

$tmp = Join-Path ([IO.Path]::GetTempPath()) ("VRV-projcache-" + [guid]::NewGuid().ToString('N').Substring(0,8))
New-Item -ItemType Directory -Force -Path $tmp | Out-Null
try {
    foreach ($mode in @('Debug', 'Release')) {
        $exe = Join-Path $tmp "RuntimeProjectionCacheTests-$mode.exe"
        $opt = if ($mode -eq 'Debug') { '/Od /MTd /D_DEBUG' } else { '/O2 /MT /DNDEBUG' }
        $cmd = "call `"$vcvars`" >nul && cl /nologo /EHsc /std:c++17 /W4 /WX $opt /I`"$inc`" `"$src`" /Fe:`"$exe`" /Fo:`"$tmp\\`" /Fd:`"$tmp\\`" && `"$exe`""
        & cmd.exe /c $cmd
        if ($LASTEXITCODE -ne 0) { throw "RuntimeProjectionCacheTests ($mode) failed with exit $LASTEXITCODE" }
    }
} finally {
    Remove-Item -LiteralPath $tmp -Recurse -Force -ErrorAction SilentlyContinue
}
