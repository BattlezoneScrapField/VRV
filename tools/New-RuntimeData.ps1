<# Build experimental native-runtime inputs: VRV edits and original resources only.
   This is a developer command. Its output contains no copied upstream UI/ODF.
   Recipes are applied to currently installed originals by WorkshopBootstrap.
#>
[CmdletBinding()]
param([Parameter(Mandatory)][string[]]$Source, [Parameter(Mandatory)][string]$OutDir)
$ErrorActionPreference='Stop'
$latin1=[Text.Encoding]::GetEncoding(28591)
if(Test-Path -LiteralPath $OutDir) { throw 'Runtime recipe output must be a new directory.' }
$work=Join-Path ([IO.Path]::GetTempPath()) ('VRV-runtime-data-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work,$OutDir | Out-Null
try {
    $ai=Join-Path $work 'AI'; $keys=Join-Path $work 'Keys'
    & (Join-Path $PSScriptRoot 'New-AiOverrides.ps1') -Source $Source -OutDir $ai -PolicyOnly | Out-Null
    foreach($file in Get-ChildItem -LiteralPath $ai -File | Sort-Object Name) {
        Copy-Item -LiteralPath $file.FullName -Destination $OutDir
    }
    & (Join-Path $PSScriptRoot 'New-KeyBindings.ps1') -Source $Source -OutDir $keys | Out-Null
    $keyText=$latin1.GetString([IO.File]::ReadAllBytes((Join-Path $keys 'bzgame_keys.cfg')))
    $keyAt=$keyText.IndexOf('// VRV key bindings')
    if($keyAt -lt 0) { throw 'VRV key additions missing.' }
    # Drop the generator comment: it mentions the source, not the edit itself.
    $keyFragment=($keyText.Substring($keyAt) -split '\r?\n' | Select-Object -Skip 1) -join "`r`n"
    [IO.File]::WriteAllBytes((Join-Path $OutDir 'vrv_runtime_keys.cfg'),$latin1.GetBytes("// VRV key bindings`r`n"+$keyFragment))
    $commandPath=Join-Path $keys 'bzgame_command.cfg'
    if(-not(Test-Path -LiteralPath $commandPath)) { throw 'Native command panel missing.' }
    $panel=$latin1.GetString([IO.File]::ReadAllBytes($commandPath))
    $fragment=[regex]::Match($panel,'(?s)// VRV COMMAND ROOTS BEGIN.*?// VRV COMMAND ROOTS END')
    if(-not $fragment.Success) { throw 'VRV command additions missing.' }
    [IO.File]::WriteAllBytes((Join-Path $OutDir 'vrv_runtime_command.cfg'),$latin1.GetBytes($fragment.Value+"`r`n"))
    [IO.File]::WriteAllText((Join-Path $OutDir 'vrv_runtime.list'),"# VRV dynamic AI policy 1`r`n",[Text.Encoding]::ASCII)
    # Names only: native cfg contents remain in installed dependencies.
    $uiRoots=@($Source)+@((Join-Path (Split-Path $PSScriptRoot -Parent) 'mod/Data/Config'))
    $uiNames=@($uiRoots | ForEach-Object { Get-ChildItem -LiteralPath $_ -Recurse -File -Filter '*.cfg' } |
        ForEach-Object { $_.Name.ToLowerInvariant() } | Where-Object { $_ -match '^[a-z0-9_.-]+\.cfg$' } | Sort-Object -Unique)
    [IO.File]::WriteAllText((Join-Path $OutDir 'vrv_ui_files.list'),($uiNames -join "`r`n")+"`r`n",[Text.Encoding]::ASCII)
    $modIni=[IO.File]::ReadAllText((Join-Path (Split-Path $PSScriptRoot -Parent) 'workshop/item/Mod.ini'))
    $assets=[regex]::Match($modIni,'(?m)^assetDependencies\s*=\s*"([0-9, ]+)"').Groups[1].Value
    if(-not $assets) {throw 'Workshop dependency roots were not found.'}
    $roots=@('1325933293/VSR')+@($assets -split ',\s*' | ForEach-Object {$_.Trim()})
    [IO.File]::WriteAllText((Join-Path $OutDir 'vrv_ai_roots.list'),($roots -join "`r`n")+"`r`n",[Text.Encoding]::ASCII)
    [IO.File]::WriteAllText((Join-Path $OutDir 'vrv_runtime_source.cfg'),'ConfigureFileSystem() { SetActiveStream("base"); DeleteStream("vrv_runtime"); DeleteStream("vrv_runtime_loader"); }',[Text.Encoding]::ASCII)
    [IO.File]::WriteAllText((Join-Path $OutDir 'vrv_runtime_loader.cfg'),'ConfigureFileSystem() { ConfigureStream("vrv_runtime_loader") { AddDir("@mydocsdir\Runtime"); AddStream("base"); } SetActiveStream("vrv_runtime_loader"); }',[Text.Encoding]::ASCII)
    Write-Host 'Native runtime bundle: dynamic AI policy and own UI edits; local originals are not included.'
} finally {
    $tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-runtime-data-*') { throw 'Unexpected temporary path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}
