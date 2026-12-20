# Load a portable map package in stock BZCC, VSR or VRV without touching the
# owner's profiles. A unique profile/config is created, the game is started
# only for this test and stopped by its own PID, and logs are copied to
# build/portable-tests/<run>/. Exit 0 only when the map loaded and (for mission
# mode) entered RUN without a load/crash error.
[CmdletBinding()]
param(
    [Parameter(Mandatory)][string]$Package,
    [ValidateSet('stock','vsr','vrv')][string]$Environment='stock',
    [ValidateSet('mission','editor')][string]$Mode='mission',
    [string]$GameDir='V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R',
    [string]$WorkshopDir='V:\__STORE_V\_SOFT\Steam\steamapps\workshop\content\624970',
    [string]$Repo=(Split-Path $PSScriptRoot -Parent),
    [string]$OutputRoot,
    [int]$TimeoutSeconds=35,
    [int]$SettleSeconds=6,
    [ValidateSet('Hidden','Minimized','Normal')][string]$WindowStyle='Minimized'
)
$ErrorActionPreference='Stop'
$repo=(Resolve-Path -LiteralPath $Repo).Path
if(!$OutputRoot){$OutputRoot=Join-Path $repo 'build/portable-tests'}
$pkg=(Resolve-Path -LiteralPath $Package).Path
if(!(Test-Path -LiteralPath (Join-Path $pkg 'manifest.json') -PathType Leaf)){throw 'Package manifest.json missing.'}
$manifest=Get-Content -LiteralPath (Join-Path $pkg 'manifest.json') -Raw | ConvertFrom-Json
$mapBzn=[string]$manifest.map.bzn
if(!$mapBzn){throw 'Package manifest has no map bzn.'}
$gameDir=(Resolve-Path -LiteralPath $GameDir).Path
$exe=Join-Path $gameDir 'battlezone2.exe'
if(!(Test-Path -LiteralPath $exe -PathType Leaf)){throw "battlezone2.exe not found in $gameDir"}
if(Get-Process battlezone2 -ErrorAction SilentlyContinue){throw 'A game is already running; this test leaves it alone.'}
$id=[guid]::NewGuid().ToString('N')
$profileName='VRV-PortableTest-'+$id.Substring(0,10)
$myGames=Join-Path ([Environment]::GetFolderPath('MyDocuments')) 'My Games/Battlezone Combat Commander'
$profile=Join-Path $myGames $profileName
$cfgName='VRV-PortableTest-'+$id.Substring(0,10)+'.cfg'
$cfgPath=Join-Path $gameDir $cfgName
$runName=('{0}-{1}-{2}-{3}' -f $Environment,$Mode,$manifest.map.name,(Get-Date -Format 'yyyyMMddTHHmmss'))
$runDir=Join-Path $OutputRoot $runName
New-Item -ItemType Directory -Path $runDir -Force | Out-Null
$game=$null
$started=Get-Date
$createdAppId=$false
$appId=Join-Path $gameDir 'steam_appid.txt'
function Quote([string]$s){ return '"' + ($s -replace '"','\"') + '"' }
function Add-Mount([System.Collections.Generic.List[string]]$lines,[string]$path){
    if(Test-Path -LiteralPath $path){ $lines.Add("        AddDirRecurse($(Quote $path));") }
}
try {
    New-Item -ItemType Directory -Path (Join-Path $profile 'addon') -Force | Out-Null
    $mapFolder=Join-Path $profile ('addon\' + $manifest.map.name)
    Copy-Item -LiteralPath $pkg -Destination $mapFolder -Recurse -Force
    # Keep the package's own files together, including optional .vrvmeta.
    $base=[System.Collections.Generic.List[string]]::new()
    $base.Add('        AddDirRecurse("@mydocsdir\addon");')
    if($Environment -eq 'vsr'){
        Add-Mount $base (Join-Path $WorkshopDir '1325933293\VSR')
        $ini=Join-Path $WorkshopDir '1325933293\1325933293.ini'
        if(Test-Path -LiteralPath $ini){
            $text=Get-Content -LiteralPath $ini -Raw
            if($text -match 'assetDependencies\s*=\s*"([^"]*)"'){
                foreach($dep in ($Matches[1] -split ',')){
                    $d=$dep.Trim()
                    if($d -match '^\d+$'){ Add-Mount $base (Join-Path $WorkshopDir $d) }
                }
            }
        }
    } elseif($Environment -eq 'vrv'){
        Add-Mount $base (Join-Path $repo 'dist\workshop\VRV\VRV')
        Add-Mount $base (Join-Path $repo 'dist\workshop\VRV\Maps')
        Add-Mount $base (Join-Path $repo 'dist\workshop\VRV\Catalogue')
        Add-Mount $base (Join-Path $WorkshopDir '1325933293\VSR')
        $vrvCfg=Join-Path $repo 'dist\workshop\VRV\3820486276.cfg'
        if(Test-Path -LiteralPath $vrvCfg){
            foreach($m in [regex]::Matches((Get-Content -LiteralPath $vrvCfg -Raw),'AddDirRecurse\("@workshop\\(\d+)"\)')){
                $d=$m.Groups[1].Value
                if($d -ne '1325933293'){ Add-Mount $base (Join-Path $WorkshopDir $d) }
            }
        }
        # VSR asset packs (VRV's own package config already lists its deps).
        $ini=Join-Path $WorkshopDir '1325933293\1325933293.ini'
        if(Test-Path -LiteralPath $ini){
            $text=Get-Content -LiteralPath $ini -Raw
            if($text -match 'assetDependencies\s*=\s*"([^"]*)"'){
                foreach($dep in ($Matches[1] -split ',')){
                    $d=$dep.Trim()
                    if($d -match '^\d+$'){ Add-Mount $base (Join-Path $WorkshopDir $d) }
                }
            }
        }
    }
    Add-Mount $base (Join-Path $gameDir 'bz2r_res')
    Add-Mount $base (Join-Path $gameDir 'maps')
    $cfg=@"
ConfigureFileSystem()
{
    AppendToMyDocs("$profileName");
    ConfigureStream("base")
    {
$($base -join "`r`n")
        AddLangDir("@rootdir\bz2r_loc");
        AddDir("@rootdir\bz2r_loc");
    }
    SetActiveStream("base");
    SetPilotsDirectory("@mydocsdir\pilots");
    SetSavesDirectory("@mydocsdir\saved");
}
"@
    [IO.File]::WriteAllText($cfgPath,$cfg,[Text.Encoding]::ASCII)
    [IO.File]::WriteAllText((Join-Path $profile 'addon\LocalPrefs.ini'),"[UserPrefs]`r`nPauseSPOnAlttab = false`r`nAudioWhenAltTabbed = false`r`n",[Text.Encoding]::ASCII)
    [IO.File]::WriteAllText((Join-Path $runDir 'config.cfg'),$cfg,[Text.Encoding]::ASCII)
    if(Test-Path -LiteralPath $appId){
        if([IO.File]::ReadAllText($appId).Trim() -ne '624970'){ throw 'Existing steam_appid.txt differs; preserved it.' }
    } else {
        [IO.File]::WriteAllText($appId,"624970`r`n",[Text.Encoding]::ASCII)
        $createdAppId=$true
    }
    $launchArgs=@($mapBzn,'/nointro','/config',$cfgName)
    if($Mode -eq 'editor'){ $launchArgs=@('/edit',$mapBzn,'/nointro','/config',$cfgName) }
    $game=Start-Process -FilePath $exe -WorkingDirectory $gameDir -ArgumentList $launchArgs -WindowStyle $WindowStyle -PassThru
    $loaded=$false; $missionRun=$false; $errors=[System.Collections.Generic.List[string]]::new()
    $log=$null; $logText=''
    $loadedAt=$null; $deadline=(Get-Date).AddSeconds($TimeoutSeconds)
    $errorPattern='(?i)(Unable to load|SAVEGAME CORRUPT|Failed to load map|Error loading|Unhandled exception|0xc0000005|Fatal error|not found.*[.]bzn|Could not load DLL)'
    function Get-TestLog {
        $found=@()
        foreach($d in @($myGames,$profile)){
            if(Test-Path -LiteralPath $d){
                $found += Get-ChildItem -LiteralPath $d -Filter 'Battlezone*.log' -File -ErrorAction SilentlyContinue |
                    Where-Object { $_.LastWriteTime -ge $started.AddSeconds(-2) }
            }
        }
        $best=$null; $bestTime=[DateTime]::MinValue; $bestText=''
        foreach($f in $found){
            try { $text=[IO.File]::ReadAllText($f.FullName,[Text.Encoding]::Default) } catch { continue }
            if(!($text.Contains($cfgName))){ continue }
            if($f.LastWriteTime -gt $bestTime){ $best=$f; $bestTime=$f.LastWriteTime; $bestText=$text }
        }
        if($best){ return @($best,$bestText) }
        return $null
    }
    while((Get-Date) -lt $deadline){
        Start-Sleep -Milliseconds 500
        $game.Refresh()
        $got=Get-TestLog
        if($got){ $log=$got[0]; $logText=[string]$got[1] }
        if($logText){
            if($logText.Contains("Loaded from file $mapBzn") -or $logText.Contains("Loaded from file $($mapBzn.ToLower())")){ $loaded=$true }
            if($logText -match '\[Mission\] Entering run code \[RUN\]' -or $logText -match 'Mission TPS:'){ $missionRun=$true }
            foreach($m in [regex]::Matches($logText,$errorPattern)){
                $line=($m.Value); if(!$errors.Contains($line)){ $errors.Add($line) }
            }
        }
        if($loaded -and !$loadedAt){ $loadedAt=Get-Date }
        if($game.HasExited){ break }
        if($Mode -eq 'editor'){
            if($loaded -and $loadedAt -and ((Get-Date) - $loadedAt).TotalSeconds -ge $SettleSeconds){ break }
        } elseif($missionRun -and $loadedAt -and ((Get-Date) - $loadedAt).TotalSeconds -ge $SettleSeconds){ break }
        if($errors.Count -gt 0 -and $loadedAt -and ((Get-Date) - $loadedAt).TotalSeconds -ge 3){ break }
    }
    $game.Refresh()
    $alive=!$game.HasExited
    if($alive){
        $null=$game.CloseMainWindow()
        if(!$game.WaitForExit(5000)){ Stop-Process -Id $game.Id -Force -ErrorAction SilentlyContinue; $null=$game.WaitForExit(3000) }
    }
    # Re-read the final log after the process released it.
    $got=Get-TestLog
    if($got){ $log=$got[0]; $logText=[string]$got[1] }
    if($log -and (Test-Path -LiteralPath $log.FullName)){
        $logDest=Join-Path $runDir ($log.Name -replace '[^\w.\- ]','_')
        Copy-Item -LiteralPath $log.FullName -Destination $logDest -Force
        $logFile=Split-Path -Leaf $logDest
    } else { $logFile=$null }
    $loaded=$logText -and ($logText.Contains("Loaded from file $mapBzn") -or $logText.Contains("Loaded from file $($mapBzn.ToLower())"))
    $missionRun=$logText -and ($logText -match '\[Mission\] Entering run code \[RUN\]' -or $logText -match 'Mission TPS:')
    $errors=[System.Collections.Generic.List[string]]::new()
    if($logText){
        foreach($m in [regex]::Matches($logText,$errorPattern)){ if(!$errors.Contains($m.Value)){ $errors.Add($m.Value) } }
    }
    $vrvLogText=''
    $vrvLogPath=Join-Path $profile 'VRV.log'
    if(Test-Path -LiteralPath $vrvLogPath){
        try { $vrvLogText=[IO.File]::ReadAllText($vrvLogPath,[Text.Encoding]::Default) } catch {}
    }
    $relevant=@()
    if($logText){
        $relevant=@($logText -split "`r?`n" | Where-Object { $_ -match 'Loaded from file|Entering run code \[(RUN|QUIT)\]|Unable to load|SAVEGAME CORRUPT|Unhandled exception|Mission Load|Loading world base|Reading Sky File' } | Select-Object -First 120)
    }
    $editorEvidence = ($logText -match '(?i)(Entering run code \[EDIT\]|Edit Mode Entered|Editor:|Editor terrain|VrvEditor|bzeditor_enter|opens the editor|entered editor|editor mode|editor load|VrvEditorSave|Map Creator: editing)')
    if($vrvLogText){ $editorEvidence = $editorEvidence -or ($vrvLogText -match '(?i)(Editor:|VrvEditor|bzditor|editor load|open.*editor|entered.*editor)') }
    if($Mode -eq 'editor'){
        if($errors.Count -ne 0){ $verdict='FAIL' }
        elseif($loaded -and $editorEvidence){ $verdict='PASS' }
        elseif($loaded){ $verdict='UNVERIFIED_EDITOR_NOT_CONFIRMED' }
        else { $verdict='FAIL' }
    } else {
        $verdict = if($loaded -and $missionRun -and $errors.Count -eq 0){'PASS'}else{'FAIL'}
    }
    if(Test-Path -LiteralPath $vrvLogPath){
        try { Copy-Item -LiteralPath $vrvLogPath -Destination (Join-Path $runDir 'VRV.log') -Force } catch {}
    }
    $result=[ordered]@{
        environment=$Environment; mode=$Mode; package=$pkg; map=$mapBzn; cfg=$cfgName;
        profile=$profileName; gamePid=$game.Id; gameAliveAtEnd=$alive;
        packageStatus=[string]$manifest.status;
        loaded=$loaded; missionRun=$missionRun; errors=@($errors);
        elapsedSeconds=[math]::Round(((Get-Date)-$started).TotalSeconds,2);
        gameExeSha256=(Get-FileHash -LiteralPath $exe -Algorithm SHA256).Hash;
        configHash=(Get-FileHash -LiteralPath $cfgPath -Algorithm SHA256).Hash;
        log=$logFile;
        mounted=@($base | ForEach-Object { ($_ -replace '^\s*AddDirRecurse\("','' -replace '"\);$','') });
        logExcerpt=@($relevant);
        result=$verdict
    }
    $result | ConvertTo-Json -Depth 8 | Set-Content (Join-Path $runDir 'result.json') -Encoding UTF8
    Write-Output ($result.result + ': ' + $runDir)
    if($result.result -ne 'PASS'){
        $result.logExcerpt | Select-Object -Last 30 | ForEach-Object { Write-Output ("LOG: " + $_) }
        exit 1
    }
    exit 0
} finally {
    if($game){
        try { $game.Refresh(); if(!$game.HasExited){ Stop-Process -Id $game.Id -Force -ErrorAction SilentlyContinue } } catch {}
    }
    if(Test-Path -LiteralPath $cfgPath){ Remove-Item -LiteralPath $cfgPath -Force -ErrorAction SilentlyContinue }
    if($createdAppId -and (Test-Path -LiteralPath $appId)){ Remove-Item -LiteralPath $appId -Force -ErrorAction SilentlyContinue }
    if(Test-Path -LiteralPath $profile){ Remove-Item -LiteralPath $profile -Recurse -Force -ErrorAction SilentlyContinue }
}
