<# Local-only two-account Steam/BZCC experiment. No credentials are collected. #>
[CmdletBinding()]
param(
    [ValidateSet('Prepare','Setup','Install','HostA','ClientB','SteamB','StopB','Collect','Status','Remove')]
    [string]$Action='Status',
    [string]$SteamRoot='V:\__STORE_V\_SOFT\Steam',
    [switch]$Elevated,
    [switch]$Windowed,
    [switch]$OpenFolder
)
$ErrorActionPreference='Stop'
. (Join-Path $PSScriptRoot 'MpiLab.Common.ps1')
$repo=Split-Path $PSScriptRoot -Parent
$lab=Get-MpiLabRoot $repo
$sandbox=Join-Path $lab 'Sandboxie'
$steamB=Join-Path $lab 'SteamB'
$gameB=Join-Path $steamB 'steamapps\common\BZ2R'
$frozenPayload=Join-Path $lab 'Payload\steamapps\workshop\content\624970\3820486276'
$box='VRVClientB'
$version='1.18.8'
$installerHash='f27078ff74a07906fd51476079e1a7a8f5e20c8bb75a9d2ae86169d47179ae76'
$installer=Join-Path $lab "downloads\Sandboxie-Plus-x64-v$version.exe"
$config=Join-Path $sandbox 'Sandboxie.ini'

function Write-LabText([string]$Path,[string]$Text,[switch]$Unicode) {
    $null=Assert-MpiLabChild $lab $Path
    New-Item -ItemType Directory -Path (Split-Path $Path -Parent) -Force | Out-Null
    $encoding=if($Unicode) {[Text.Encoding]::Unicode} else {[Text.UTF8Encoding]::new($false)}
    [IO.File]::WriteAllText($Path,$Text,$encoding)
}
function Invoke-Checked([string]$Exe,[string[]]$Arguments) {
    & $Exe @Arguments
    # Strict mode 2: a native call that never sets LASTEXITCODE must not abort a
    # half-registered service install with a misleading message.
    $code=if(Test-Path variable:LASTEXITCODE) {$LASTEXITCODE} else {0}
    if($code -ne 0) { throw "Command failed ($code): $([IO.Path]::GetFileName($Exe)) $($Arguments -join ' ')" }
}
function Test-Admin {
    ([Security.Principal.WindowsPrincipal]::new([Security.Principal.WindowsIdentity]::GetCurrent())).IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)
}
function Invoke-ElevatedLab([string]$Operation) {
    $commandArgs=@('-NoProfile','-ExecutionPolicy','Bypass','-File',('"'+$PSCommandPath+'"'),'-Action',$Operation,'-Elevated')
    $powershell=Join-Path $env:SystemRoot 'System32\WindowsPowerShell\v1.0\powershell.exe'
    $process=Start-Process -FilePath $powershell -Verb RunAs -ArgumentList $commandArgs -PassThru -Wait -WindowStyle Hidden
    if($process.ExitCode) {throw "Administrator step failed ($($process.ExitCode)); see $lab\admin-result.json"}
}
function Assert-ServiceOwnership {
    $state=Read-MpiLabState $lab
    if(-not $state.ServicesOwned) {throw 'This lab has no ownership of installed Sandboxie services.'}
    foreach($name in @('SbieSvc','SbieDrv')) {
        $key=Get-ItemProperty -LiteralPath "HKLM:\SYSTEM\CurrentControlSet\Services\$name" -ErrorAction SilentlyContinue
        $expected=Join-Path $sandbox $(if($name -eq 'SbieSvc') {'SbieSvc.exe'} else {'SbieDrv.sys'})
        if($key -and -not (Test-MpiLabServicePath ([string]$key.ImagePath) $expected)) {
            throw "Foreign $name service preserved. Its executable is outside this lab."
        }
    }
    if(Test-Path -LiteralPath $config) {
        $foreign=@(Get-MpiLabForeignBoxes ([IO.File]::ReadAllText($config)))
        if($foreign.Count) {throw "Other sandbox configuration preserved: $($foreign -join ', ')"}
    }
}
function Get-BoxPids {
    $start=Join-Path $sandbox 'Start.exe'
    $output=@(& $start "/box:$box" /listpids)
    $code=if(Test-Path variable:LASTEXITCODE) {$LASTEXITCODE} else {0}
    if($code) {throw 'Cannot determine Client B processes; no process will be stopped.'}
    $numbers=@($output | ForEach-Object {if(([string]$_).Trim() -match '^\d+$') {[int]([string]$_).Trim()}})
    if(-not $numbers.Count -or $numbers[0] -ne $numbers.Count-1) {throw 'Sandbox process-list format is unknown.'}
    @($numbers | Select-Object -Skip 1)
}
function Stop-ClientB {
    $state=Read-MpiLabState $lab
    if(-not $state.ServicesOwned) {return}
    Assert-ServiceOwnership
    $pids=@(Get-BoxPids)
    if($pids.Count) {
        # Termination is confined by the vendor to the named, owned sandbox.
        Invoke-Checked (Join-Path $sandbox 'Start.exe') @("/box:$box",'/terminate')
        $until=[DateTime]::UtcNow.AddSeconds(15)
        do {Start-Sleep -Milliseconds 300;$pids=@(Get-BoxPids)} while($pids.Count -and [DateTime]::UtcNow -lt $until)
        if($pids.Count) {throw 'Client B did not stop; its files and services were retained.'}
    }
}
function Assert-VendorInstaller {
    if((Get-FileHash -LiteralPath $installer -Algorithm SHA256).Hash.ToLowerInvariant() -ne $installerHash) {throw 'Sandboxie installer digest mismatch.'}
    $signature=Get-AuthenticodeSignature -LiteralPath $installer
    if($signature.Status -ne 'Valid') {throw 'Sandboxie installer signature is not valid.'}
}
function Initialize-Lab {
    if(Test-Path -LiteralPath (Join-Path $lab 'lab.json')) {return Read-MpiLabState $lab}
    if(Test-Path -LiteralPath $lab) {throw 'Existing folder has no MPI lab ownership record; automatic adoption refused.'}
    New-Item -ItemType Directory -Path $lab | Out-Null
    $state=[pscustomobject]@{Schema=1;Kind='VRV-MPI-Lab';Id=[guid]::NewGuid().ToString();Root=$lab;BoxName=$box;
        CreatedUtc=[DateTime]::UtcNow.ToString('o');Stage='created';ServicesOwned=$false;Prepared=$false}
    Save-MpiLabState $lab $state
    return $state
}
function Get-LabHostProcesses {
    $state=Read-MpiLabState $lab
    if(-not $state.PSObject.Properties['HostConfigName']) {return}
    $expected=Join-Path $state.PrimaryGameRoot 'battlezone2.exe'
    @(Get-CimInstance Win32_Process -Filter "Name='battlezone2.exe'" | Where-Object {
        Test-MpiLabHostProcess ([string]$_.ExecutablePath) ([string]$_.CommandLine) $expected $state.HostConfigName
    })
}
function Assert-LabSnapshot {
    $state=Read-MpiLabState $lab
    if(-not $state.Prepared) {throw 'Prepare the lab first.'}
    if((Get-FileHash -LiteralPath (Join-Path $gameB 'battlezone2.exe') -Algorithm SHA256).Hash -ne $state.EngineSha256) {throw 'Client B engine changed; prepare the lab again.'}
    $inventory=Join-Path $lab 'payload.sha256'
    foreach($line in [IO.File]::ReadAllLines($inventory)) {
        if($line -notmatch '^([a-fA-F0-9]{64})  (.+)$') {throw 'Invalid frozen payload inventory.'}
        $expected=$Matches[1];$file=Join-Path $frozenPayload $Matches[2]
        $null=Assert-MpiLabChild $frozenPayload $file
        if((Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash -ne $expected) {throw "Frozen test payload changed: $file"}
    }
}
function Prepare-Lab {
    $state=Initialize-Lab
    if($state.ServicesOwned -and @(Get-BoxPids).Count) {throw 'Stop Client B before refreshing its private game data.'}
    if(@(Get-LabHostProcesses).Count) {throw 'Close the lab host before refreshing its frozen test payload.'}
    foreach($path in @($lab,$SteamRoot)) {if($path -match '[&|<>^%!"\r\n]') {throw 'Unsupported command-script character in installation path.'}}
    $primary=[IO.Path]::GetFullPath($SteamRoot).TrimEnd('\')
    $primaryGame=Join-Path $primary 'steamapps\common\BZ2R'
    foreach($path in @((Join-Path $primary 'steam.exe'),(Join-Path $primaryGame 'battlezone2.exe'),(Join-Path $repo 'dist\workshop\VRV\3820486276.cfg'))) {
        if(-not (Test-Path -LiteralPath $path -PathType Leaf)) {throw "Required local source is missing: $path"}
    }
    Set-MpiLabField $state 'PrimarySteamRoot' $primary
    Set-MpiLabField $state 'PrimaryGameRoot' $primaryGame
    Set-MpiLabField $state 'Stage' 'copying'
    Save-MpiLabState $lab $state
    New-Item -ItemType Directory -Path (Join-Path $lab 'downloads'),$steamB,(Join-Path $lab 'captures') -Force | Out-Null
    if(-not (Test-Path -LiteralPath $installer)) {
        Invoke-WebRequest -Uri "https://github.com/sandboxie-plus/Sandboxie/releases/download/v$version/Sandboxie-Plus-x64-v$version.exe" -OutFile $installer -UseBasicParsing
    }
    Assert-VendorInstaller
    # A clean Steam bootstrap only; never copy config, userdata, ssfn or logins.
    # A clean Steam client: the program tree is needed because a bare
    # steam.exe cannot load steamui.dll. Never copy config, userdata, logs,
    # app manifests, login tokens or another account's session.
    Write-Host 'Copying a separate Steam client...'
    $clientCopy=Copy-MpiLabTree $primary $steamB $lab @('config','userdata','logs','steamapps','loginusers.vdf','registry.vdf')
    foreach($token in @(Get-ChildItem -LiteralPath $steamB -Filter 'ssfn*' -File -Force -ErrorAction SilentlyContinue)) {
        Remove-Item -LiteralPath $token.FullName -Force
    }
    Write-Host 'Copying a separate BZCC installation...'
    $gameCopy=Copy-MpiLabTree $primaryGame $gameB $lab @('VRV','steam_appid.txt','VRV.cfg','VRV.bat','VRV-MPI.bat','VRV.steam_appid.created','ScriptUtils.h','AiCmds.h','battlezone2.lib')
    $ids=@('1325933293','3532748119','1329659846','2785557433','2785542655','2814914461','2049956570','3493379153','2467249743')
    [long]$bytes=$clientCopy.Bytes+$gameCopy.Bytes; $files=$clientCopy.Files+$gameCopy.Files
    foreach($id in $ids) {
        Write-Host "Copying dependency $id..."
        $copy=Copy-MpiLabTree (Join-Path $primary "steamapps\workshop\content\624970\$id") (Join-Path $steamB "steamapps\workshop\content\624970\$id") $lab
        $bytes+=$copy.Bytes;$files+=$copy.Files
    }
    $payload=Join-Path $repo 'dist\workshop\VRV'
    $privateItem=Join-Path $steamB 'steamapps\workshop\content\624970\3820486276'
    $copy=Copy-MpiLabTree $payload $privateItem $lab;$bytes+=$copy.Bytes;$files+=$copy.Files
    # Keep the actual test DLLs outside both Steams' managed Workshop paths.
    $copy=Copy-MpiLabTree $payload $frozenPayload $lab;$bytes+=$copy.Bytes;$files+=$copy.Files
    Write-LabText (Join-Path $lab 'payload.sha256') ([IO.File]::ReadAllText((Join-Path $repo 'dist\releases\VRV\ITEM_SHA256SUMS.txt')))
    foreach($relative in @('steamapps\appmanifest_624970.acf','steamapps\workshop\appworkshop_624970.acf')) {
        $source=Join-Path $primary $relative
        if(Test-Path -LiteralPath $source) {
            $acf=[IO.File]::ReadAllText($source)
            $acf=[regex]::Replace($acf,'(?m)^\s*"LastOwner"\s+"[^"\r\n]*"\s*\r?\n','')
            Write-LabText (Join-Path $steamB $relative) $acf
        }
    }
    # Bootstrap registry changes execute only inside the named sandbox.
    $inside=@('@echo off','setlocal',
        ('reg add "HKCU\Software\Valve\Steam" /v SteamPath /t REG_SZ /d "'+$steamB.Replace('\','/')+'" /f >nul'),
        ('reg add "HKCU\Software\Valve\Steam" /v SteamExe /t REG_SZ /d "'+(Join-Path $steamB 'steam.exe').Replace('\','/')+'" /f >nul'),
        ('start "VRV Client B Steam" "'+(Join-Path $steamB 'steam.exe')+'" %*'),'endlocal') -join "`r`n"
    Write-LabText (Join-Path $lab 'StartBInside.cmd') ($inside+"`r`n")
    # Parenthesise every concatenation: the comma operator binds tighter than
    # '+', so 'Name='+$value in an array literal splits the value onto its own
    # line and Sandboxie answers "Invalid box name parameter".
    $boxRoot=Join-Path $lab 'Box'
    $ini=@('[GlobalSettings]',('DefaultBox='+$box),('FileRootPath='+$boxRoot),'',"[$box]",'Enabled=y',
        'ConfigLevel=10','UseFileDeleteV2=y','UseRegDeleteV2=y','AutoRecover=n','AutoDelete=n',
        ('FileRootPath='+$boxRoot),'BorderColor=#00a0ff,ttl,6','BoxNameTitle=y',
        ('ClosedFilePath='+(Join-Path $primary 'config\*')),
        ('ClosedFilePath='+(Join-Path $primary 'userdata\*')),
        ('ClosedFilePath='+(Join-Path $primary 'steamapps\*')),
        ('Comment=Owned by VRV MPI Lab '+$state.Id),'') -join "`r`n"
    if(-not (Test-Path -LiteralPath $config)) {Write-LabText $config $ini -Unicode}
    $portable=@('[Options]','PortableMode=true','StartIfStopped=false','RunInTray=true','CheckForUpdates=0','') -join "`r`n"
    if(-not (Test-Path -LiteralPath (Join-Path $sandbox 'Sandboxie-Plus.ini'))) {Write-LabText (Join-Path $sandbox 'Sandboxie-Plus.ini') $portable -Unicode}
    # A private config explicitly mounted from this item also works before
    # account B has chosen the mod in its fresh Steam/game profile.
    $template=[IO.File]::ReadAllText((Join-Path $frozenPayload '3820486276.cfg'))
    $privateWorkshop=Join-Path $steamB 'steamapps\workshop\content\624970'
    $privateConfig=New-MpiLabConfig $template $frozenPayload $privateWorkshop
    Write-LabText (Join-Path $gameB 'VRV-MPI-B.cfg') $privateConfig
    Write-LabText (Join-Path $lab 'Host-A.cfg') (New-MpiLabConfig $template $frozenPayload (Join-Path $primary 'steamapps\workshop\content\624970'))
    $engine=(Get-FileHash -LiteralPath (Join-Path $gameB 'battlezone2.exe') -Algorithm SHA256).Hash
    if($engine -ne (Get-FileHash -LiteralPath (Join-Path $primaryGame 'battlezone2.exe') -Algorithm SHA256).Hash) {throw 'The source game changed during copying.'}
    foreach($name in @('Strategy02.dll','Instant.dll')) {
        $rel="VRV\Missions\$name"
        if((Get-FileHash -LiteralPath (Join-Path $privateItem $rel)).Hash -ne (Get-FileHash -LiteralPath (Join-Path $payload $rel)).Hash) {throw "Wrong Client B payload: $name"}
    }
    Set-MpiLabField $state 'Prepared' $true;Set-MpiLabField $state 'Stage' 'prepared'
    Set-MpiLabField $state 'CopiedFiles' $files;Set-MpiLabField $state 'CopiedBytes' $bytes
    Set-MpiLabField $state 'EngineSha256' $engine;Set-MpiLabField $state 'SandboxieVersion' $version
    Set-MpiLabField $state 'HostConfigName' ('VRVMPILabA-'+$state.Id.Replace('-','')+'.cfg')
    if(-not $state.PSObject.Properties['HostConfigCreated']) {Set-MpiLabField $state 'HostConfigCreated' $false}
    Save-MpiLabState $lab $state
    Assert-LabSnapshot
    Write-Host ("Prepared Client B: {0} files, {1:N2} GiB. Setup installs the owned Sandboxie runtime; Steam Guard stays manual." -f $files,($bytes/1GB))
}
function Install-LabServices {
    if(-not (Test-Admin)) {Invoke-ElevatedLab 'Install';return}
    $state=Read-MpiLabState $lab
    if(-not $state.Prepared) {throw 'Prepare the lab first.'}
    if(-not (Test-Path -LiteralPath (Join-Path $sandbox 'KmdUtil.exe'))) {throw 'Extract Sandboxie with Setup first.'}
    if($state.ServicesOwned) {Assert-ServiceOwnership}
    else {
        foreach($name in @('SbieSvc','SbieDrv')) {
            if(Test-Path -LiteralPath "HKLM:\SYSTEM\CurrentControlSet\Services\$name") {throw "Existing $name preserved; this private experiment will not replace another Sandboxie installation."}
        }
    }
    # Record intent before the first system mutation so partial install is removable.
    Set-MpiLabField $state 'ServicesOwned' $true;Set-MpiLabField $state 'Stage' 'installing-services';Save-MpiLabState $lab $state
    $kmd=Join-Path $sandbox 'KmdUtil.exe'
    if(-not (Test-Path -LiteralPath 'HKLM:\SYSTEM\CurrentControlSet\Services\SbieDrv')) {
        Invoke-Checked $kmd @('install','SbieDrv',(Join-Path $sandbox 'SbieDrv.sys'),'type=kernel','start=demand',('msgfile='+ (Join-Path $sandbox 'SbieMsg.dll')),'altitude=86900')
    }
    New-ItemProperty -LiteralPath 'HKLM:\SYSTEM\CurrentControlSet\Services\SbieDrv' -Name IniPath -Value $config -PropertyType String -Force | Out-Null
    if(-not (Test-Path -LiteralPath 'HKLM:\SYSTEM\CurrentControlSet\Services\SbieSvc')) {
        Invoke-Checked $kmd @('install','SbieSvc',(Join-Path $sandbox 'SbieSvc.exe'),'type=own','start=demand',('msgfile='+ (Join-Path $sandbox 'SbieMsg.dll')),'display=VRV MPI Lab Sandboxie')
    }
    # SbieSvc resolves box names from its own IniPath; with only the driver
    # pointed at the lab config every Start.exe call rejects the box name.
    New-ItemProperty -LiteralPath 'HKLM:\SYSTEM\CurrentControlSet\Services\SbieSvc' -Name IniPath -Value $config -PropertyType String -Force | Out-Null
    Invoke-Checked $kmd @('start','SbieSvc')
    Set-MpiLabField $state 'Stage' 'installed';Save-MpiLabState $lab $state
    Write-LabText (Join-Path $lab 'admin-result.json') '{"operation":"Install","status":"PASS"}'
}
function Setup-Lab {
    if(-not (Test-Path -LiteralPath (Join-Path $lab 'lab.json')) -or -not (Read-MpiLabState $lab).Prepared) {Prepare-Lab}
    Assert-LabSnapshot
    Assert-VendorInstaller
    if(-not (Test-Path -LiteralPath (Join-Path $sandbox 'Start.exe'))) {
        $commandArgs=@('/PORTABLE=1','/CURRENTUSER','/VERYSILENT','/SUPPRESSMSGBOXES','/NORESTART','/SP-','/NOICONS',('/DIR="'+$sandbox+'"'),('/LOG="'+(Join-Path $lab 'downloads\sandboxie-extract.log')+'"'))
        $process=Start-Process -FilePath $installer -ArgumentList $commandArgs -PassThru -Wait -WindowStyle Hidden
        if($process.ExitCode) {throw "Sandboxie extraction failed ($($process.ExitCode))."}
    }
    Install-LabServices
    Start-ClientB
}
function Start-ClientB([switch]$Game) {
    $state=Read-MpiLabState $lab
    Assert-LabSnapshot
    Assert-ServiceOwnership
    $service=Get-Service SbieSvc -ErrorAction Stop
    if($service.Status -ne 'Running') {throw 'Run Setup once to start the private runtime.'}
    # Both clients run the same subscribed item, so the launch is the ordinary
    # native one: no lab config override. Mounting a second VRV tree from the
    # frozen payload gave two different DLL sets and Bad assets.
    $commandArgs=@("/box:$box",$env:ComSpec,'/d','/c',('"'+(Join-Path $lab 'StartBInside.cmd')+'"'))
    if($Game) {
        $commandArgs+=@('-applaunch','624970','/nointro')
        if($Windowed) {$commandArgs+='/win'}
    }
    Start-Process -FilePath (Join-Path $sandbox 'Start.exe') -ArgumentList $commandArgs -WindowStyle Hidden | Out-Null
    Write-Host 'Client B launched inside VRVClientB. Sign in to the second account and confirm Steam Guard yourself.'
}
function Start-HostA {
    $state=Read-MpiLabState $lab;Assert-LabSnapshot
    $exe=Join-Path $state.PrimaryGameRoot 'battlezone2.exe'
    if((Get-FileHash -LiteralPath $exe -Algorithm SHA256).Hash -ne $state.EngineSha256) {throw 'The primary engine changed. Prepare the lab again before starting a matched pair.'}
    $running=@(Get-CimInstance Win32_Process -Filter "Name='battlezone2.exe'" | Where-Object {$_.ExecutablePath -ieq $exe})
    if($running.Count) {throw 'Close the existing A game before starting a matched lab host. It was left running.'}
    $arguments=@('-applaunch','624970','/nointro')
    if($Windowed) {$arguments+='/win'}
    Start-Process -FilePath (Join-Path $state.PrimarySteamRoot 'steam.exe') -ArgumentList $arguments -WindowStyle Normal | Out-Null
    Write-Host 'Host A launched through the ordinary Steam with its own subscribed VRV item.'
}
function Collect-LabLogs {
    $state=Read-MpiLabState $lab
    if(@(Get-Process battlezone2 -ErrorAction SilentlyContinue).Count) {throw 'Close both game windows before collecting their finished logs.'}
    $capture=Join-Path $lab ('captures\'+[DateTime]::Now.ToString('yyyyMMdd-HHmmss-fff'))
    New-Item -ItemType Directory -Path $capture | Out-Null
    $mainProfile=Join-Path ([Environment]::GetFolderPath('MyDocuments')) 'My Games\Battlezone Combat Commander'
    foreach($entry in @(@{Name='A';Root=$mainProfile},@{Name='B';Root=(Join-Path $lab 'Box')})) {
        if(-not (Test-Path -LiteralPath $entry.Root)) {continue}
        $logs=@(Get-ChildItem -LiteralPath $entry.Root -File -Recurse -Filter '*.log' | Where-Object { $_.Name -eq 'VRV.log' -or $_.Name -like 'Battlezone*.log' } | Sort-Object LastWriteTimeUtc -Descending | Select-Object -First 6)
        $n=0;foreach($file in $logs) {++$n;Copy-Item -LiteralPath $file.FullName -Destination (Join-Path $capture ($entry.Name+'-'+$n+'-'+$file.Name))}
    }
    Write-LabText (Join-Path $capture 'capture.json') (([ordered]@{Time=[DateTime]::UtcNow.ToString('o');EngineSha256=$state.EngineSha256;Scope='paired logs; no automatic desync verdict'})|ConvertTo-Json)
    $launch=Join-Path $lab 'last-pair-launch.json'
    if(Test-Path -LiteralPath $launch -PathType Leaf) {Copy-Item -LiteralPath $launch -Destination $capture}
    Write-Host "Logs saved: $capture"
    if($OpenFolder) {Start-Process -FilePath explorer.exe -ArgumentList ('"'+$capture+'"') -WindowStyle Normal | Out-Null}
}
function Remove-Lab {
    if(-not (Test-Path -LiteralPath $lab)) {Write-Host 'MPI lab already removed.';return}
    $state=Read-MpiLabState $lab
    foreach($process in @(Get-LabHostProcesses)) {Stop-Process -Id $process.ProcessId -ErrorAction Stop}
    if($state.PSObject.Properties['HostConfigCreated'] -and $state.HostConfigCreated) {
        Remove-MpiLabHostConfig $state
        Set-MpiLabField $state 'HostConfigCreated' $false;Save-MpiLabState $lab $state
    }
    if($state.ServicesOwned) {
        if(-not (Test-Admin)) {Invoke-ElevatedLab 'Remove';return}
        Assert-ServiceOwnership;Stop-ClientB
        foreach($process in Get-Process SandMan,SbieCtrl -ErrorAction SilentlyContinue) {
            if($process.Path -and $process.Path.StartsWith($sandbox+'\',[StringComparison]::OrdinalIgnoreCase)) {Stop-Process -Id $process.Id -ErrorAction Stop}
        }
        $kmd=Join-Path $sandbox 'KmdUtil.exe'
        foreach($name in @('SbieSvc','SbieDrv')) {
            if(Test-Path -LiteralPath "HKLM:\SYSTEM\CurrentControlSet\Services\$name") {
                & $kmd stop $name | Out-Null
                Invoke-Checked $kmd @('delete',$name)
            }
        }
        foreach($name in @('SbieSvc','SbieDrv')) {
            & (Join-Path $env:SystemRoot 'System32\sc.exe') query $name 2>&1 | Out-Null
            if($LASTEXITCODE -ne 1060) {throw "Removal of $name is pending; restart Windows, then run Remove again. Lab files retained."}
        }
        Set-MpiLabField $state 'ServicesOwned' $false;Save-MpiLabState $lab $state
    }
    Remove-MpiLabTree $lab
    Write-Host 'Removed the private Steam/game copies, sandbox, downloads and captures. Primary Steam/game/profile were not deletion targets.'
}

try {
    switch($Action) {
        'Prepare' {Prepare-Lab}
        'Setup' {Setup-Lab}
        'Install' {Install-LabServices}
        'HostA' {Start-HostA}
        'ClientB' {Start-ClientB -Game}
        'SteamB' {Start-ClientB}
        'StopB' {Stop-ClientB}
        'Collect' {Collect-LabLogs}
        'Remove' {Remove-Lab}
        'Status' {if(Test-Path -LiteralPath (Join-Path $lab 'lab.json')) {Read-MpiLabState $lab|ConvertTo-Json -Depth 8} else {Write-Output 'MPI lab is not prepared.'}}
    }
} catch {
    if($Elevated -and (Test-Path -LiteralPath $lab)) {
        Write-LabText (Join-Path $lab 'admin-result.json') (([ordered]@{operation=$Action;status='FAIL';error=$_.Exception.Message})|ConvertTo-Json)
    }
    Write-Error $_
    exit 1
}
