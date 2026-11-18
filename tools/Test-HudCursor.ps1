<# Executes production cursor callbacks with controlled Win32 boundaries. #>
[CmdletBinding()]
param([string]$CursorSource,[ValidateSet('Both','Debug','Release')][string]$Mode='Both')
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
if(-not $CursorSource){$CursorSource=Join-Path $repo 'src/shared/HudCursor.cpp'}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-hud-cursor-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $source=[IO.File]::ReadAllText($CursorSource)
    $lexical=[regex]::Replace($source,'(?s)/\*.*?\*/|//[^\r\n]*|"(?:\\.|[^"\\])*"|''(?:\\.|[^''\\])*''',
        [Text.RegularExpressions.MatchEvaluator]{param($m)' '*$m.Length})
    # An OS window over the game throws exclusive fullscreen away (T-689): the arrow is the game's to draw.
    foreach($banned in @('CreateWindow','SetWindowPos','WS_EX_TOPMOST','RegisterClass')){
        if($lexical.Contains($banned)){throw "HudCursor.cpp must not use $banned`: a window of its own costs the game exclusive fullscreen"}
    }
    foreach($needed in @('PaintOn();','PaintOff();')){
        if(-not $lexical.Contains($needed)){throw "HudCursor.cpp no longer calls $needed"}
    }
    $constants=$source.IndexOf('const size_t kQUEUE')
    $functions=$source.IndexOf('bool GameInFront(')
    if($constants -lt 0 -or $functions -le $constants){throw 'Missing production cursor constants'}
    $body=$source.Substring($constants,$functions-$constants)
    $body+="struct State; void MouseOff(State &s); void MouseBack(State &s);`n"
    foreach($signature in @('struct Click','struct State','State &Shared(',
        'bool GameInFront(','bool ClientRect(','bool NativeUI(','void SyncInput(','void DrawArrow(','void __cdecl GuardedArrow(','__declspec(naked) void ArrowPaintThunk(',
        'unsigned ButtonOf(','LRESULT CALLBACK MouseHook(','void MouseOff(','void MouseBack(',
        'bool TakeClick(','bool HeldPointer(','void Stop(')){
        $definition=[regex]::Match($source,[regex]::Escape($signature)+'[^;{]*\{')
        $start=if($definition.Success){$definition.Index}else{-1}
        if($start -lt 0){
            if($signature -in @('bool NativeUI(','void SyncInput(')){continue}
            throw "Missing production cursor function: $signature"
        }
        $open=$lexical.IndexOf('{',$start);$depth=1;$end=$open+1
        while($end -lt $source.Length -and $depth){
            if($lexical[$end] -eq '{'){$depth++};if($lexical[$end] -eq '}'){$depth--};$end++
        }
        if($depth){throw "Unclosed production function: $signature"}
        if($signature.StartsWith('struct ')){$end++}
        $body+=$source.Substring($start,$end-$start)+[Environment]::NewLine
    }
    [IO.File]::WriteAllText((Join-Path $work 'hud_cursor_impl.inc'),$body,[Text.UTF8Encoding]::new($false))
    $vcvars=$env:VCVARS
    if(-not $vcvars){
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    foreach($build in @(@{Name='Debug';Flags='/Od /MTd /D _DEBUG'},@{Name='Release';Flags='/O2 /Oy- /MT /D NDEBUG'})){
        if($Mode -ne 'Both' -and $Mode -ne $build.Name){continue}
        $exe=Join-Path $work 'cursor.exe';$runner=Join-Path $work 'build.cmd'
        $lines=@('@echo off',('call "{0}" >nul || exit /b 1' -f $vcvars),
            ('cl /nologo /EHsc /W4 /WX /std:c++17 {0} /I"{1}" /Fe:"{2}" /Fo:"{1}/cursor.obj" "{3}/tests/HudCursorTests.cpp"' -f $build.Flags,$work,$exe,$PSScriptRoot))
        [IO.File]::WriteAllText($runner,($lines -join "`r`n")+"`r`n",[Text.Encoding]::ASCII)
        Write-Output ($build.Name+': production HUD cursor callbacks')
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE){throw 'HUD cursor fixture did not compile.'}
        & $exe
        if($LASTEXITCODE){throw 'HUD cursor production fixture failed.'}
    }
}finally{
    $resolved=[IO.Path]::GetFullPath($work)
    if((Split-Path $resolved -Parent) -ine $tempRoot -or (Split-Path $resolved -Leaf) -notlike 'VRV-hud-cursor-*'){throw 'Unexpected cursor fixture cleanup path.'}
    Remove-Item -LiteralPath $resolved -Recurse -Force
}
