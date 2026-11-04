<# Execute the map editor's Mirror and Shape tabs (src/shared/TerrainFile.h,
TerrainShape.h, ObjectSymmetry.h, EditorTerrain.h) without the game, in the
debug and the release build: the .ter file, symmetry, Smooth, Rough, Relief,
the objects' copies and a press of the tabs' buttons. With the game or its Workshop items installed, every
version 5 .ter there must read and write back byte for byte. T-651: the version 5 files
are split into up to -Parts lists (files of one size in one list, so a list
sees every copy of a map and checks it once) and run at the same time. #>
[CmdletBinding()]
param([string[]]$Roots = @('V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R\bz2r_res', 'V:\__STORE_V\_SOFT\Steam\steamapps\workshop\content\624970'),
    [int]$Parts = [Math]::Max(1, [Math]::Min(8, [int]([Environment]::ProcessorCount / 2))))
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-terrain-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shared=Join-Path $repo 'src/shared'
    $all=@(foreach($r in $Roots) { if(Test-Path -LiteralPath $r) { Get-ChildItem -LiteralPath $r -Recurse -File -Filter '*.ter' } })
    # Version 5 only (byte 4), as the fixture reads them.
    $files=@(foreach($f in $all) {
        if($f.Length -lt 8) { continue }
        $s=[IO.File]::OpenRead($f.FullName)
        try { $head=[byte[]]::new(8); $n=$s.Read($head,0,8) } finally { $s.Dispose() }
        if($n -eq 8 -and $head[4] -eq 5) { $f }
    })
    # Lists of about the same bytes; one size stays in one list.
    $Parts=[Math]::Max(1,[Math]::Min($Parts,$files.Count))
    $lists=@(for($i=0;$i -lt $Parts;++$i) { [pscustomobject]@{ Path=(Join-Path $work "ter$i.txt"); Files=[Collections.Generic.List[string]]::new(); Bytes=[long]0 } })
    foreach($group in ($files | Group-Object Length | Sort-Object { [long]$_.Name } -Descending)) {
        $target=$lists | Sort-Object Bytes | Select-Object -First 1
        foreach($f in $group.Group) { $target.Files.Add($f.FullName) }
        $target.Bytes+=[long]$group.Name
    }
    foreach($l in $lists) { [IO.File]::WriteAllLines($l.Path,[string[]]$l.Files) }
    $fixture=Join-Path $PSScriptRoot 'tests/TerrainTests.cpp'
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        $exe=Join-Path $work 'terrain.exe';$runner=Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/terrain.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner | Out-Host
        if($LASTEXITCODE) {throw 'Terrain fixture did not compile.'}
        & $exe 2>&1 | Out-Host
        if($LASTEXITCODE) {throw 'Terrain fixture failed.'}
        if($files.Count -and $flags -like '/O2*') {
            $runs=@(foreach($l in $lists) { if($l.Files.Count) {
                $out=$l.Path+'.out'; $err=$l.Path+'.err'
                $p=Start-Process -FilePath $exe -ArgumentList ('"{0}"' -f $l.Path) -NoNewWindow -PassThru -RedirectStandardOutput $out -RedirectStandardError $err
                $null=$p.Handle
                [pscustomobject]@{ Process=$p; Out=$out; Err=$err }
            } })
            $checked=0; $copies=0; $failed=$false
            foreach($r in $runs) {
                $r.Process.WaitForExit()
                $text=([IO.File]::ReadAllText($r.Out)+[IO.File]::ReadAllText($r.Err)).Trim()
                if($r.Process.ExitCode) { $failed=$true; Write-Host $text; continue }
                $m=[regex]::Match($text,'PASS: (\d+) \.ter files read and written back byte for byte \((\d+) copies')
                if(-not $m.Success) { $failed=$true; Write-Host $text; continue }
                $checked+=[int]$m.Groups[1].Value; $copies+=[int]$m.Groups[2].Value
            }
            if($failed -or $checked -le 0) {throw 'Terrain fixture failed on the game files.'}
            Write-Host ("PASS: {0} .ter files read and written back byte for byte ({1} copies of them skipped, {2} lists at once)" -f $checked,$copies,$runs.Count)
        }
    }
    if(-not $files.Count) { Write-Host 'SKIP: no game or Workshop .ter files to read back.' }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-terrain-*') {throw 'Unexpected fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
