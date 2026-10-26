<# Executes lab copy/removal against real NTFS junction and foreign-data fixtures. #>
[CmdletBinding()]
param()
$ErrorActionPreference='Stop'
. (Join-Path $PSScriptRoot 'MpiLab.Common.ps1')
$checks=0
function Check([bool]$Good,[string]$Message) {
    ++$script:checks
    if(-not $Good) {throw "FAIL: $Message"}
}
function Refuses([scriptblock]$Code,[string]$Message) {
    $refused=$false
    try {& $Code | Out-Null} catch {$refused=$true}
    Check $refused $Message
}
function New-TestLab([string]$Root) {
    New-Item -ItemType Directory -Path $Root -Force | Out-Null
    $state=[pscustomobject]@{Schema=1;Kind='VRV-MPI-Lab';Id=[guid]::NewGuid().ToString();Root=$Root;BoxName='VRVClientB';ServicesOwned=$false}
    Save-MpiLabState $Root $state
    return $state
}
$temp=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $temp ('VRV-MpiLab-Test-'+[guid]::NewGuid().ToString('N'))
$null=New-TestLab $work
try {
    $lab=Join-Path $work 'lab';$state=New-TestLab $lab
    $foreign=Join-Path $work 'foreign';New-Item -ItemType Directory -Path $foreign | Out-Null
    [IO.File]::WriteAllText((Join-Path $foreign 'keep.txt'),'primary-data')
    Check ((Read-MpiLabState $lab).Id -eq $state.Id) 'ownership round trip'
    $null=Assert-MpiLabChild $lab (Join-Path $lab 'data\file.txt')
    Check $true 'ordinary owned descendant admitted'
    Refuses {Assert-MpiLabChild $lab $lab} 'root requires explicit allowance'
    Refuses {Assert-MpiLabChild $lab (Join-Path $lab '..\foreign\keep.txt')} 'parent traversal refused'
    Refuses {Assert-MpiLabChild $lab ($lab+'-other\keep.txt')} 'sibling prefix collision refused'
    Refuses {Assert-MpiLabChild ([IO.Path]::GetPathRoot($lab)) $lab -AllowRoot} 'drive root cannot be an owned lab'
    $state.Root=$foreign;Save-MpiLabState $lab $state
    Refuses {Remove-MpiLabTree $lab} 'tampered ownership path cannot redirect removal'
    Check ([IO.File]::ReadAllText((Join-Path $foreign 'keep.txt')) -eq 'primary-data') 'foreign data survives tampered manifest'
    $state.Root=$lab;$state.Kind='other';Save-MpiLabState $lab $state
    Refuses {Remove-MpiLabTree $lab} 'foreign ownership kind refused'
    $state.Kind='VRV-MPI-Lab';$state.Id='not-an-id';Save-MpiLabState $lab $state
    Refuses {Read-MpiLabState $lab} 'invalid owner identity refused'
    $state.Id=[guid]::NewGuid().ToString();Save-MpiLabState $lab $state

    $source=Join-Path $work 'source';New-Item -ItemType Directory -Path (Join-Path $source 'Data') | Out-Null
    [IO.File]::WriteAllText((Join-Path $source 'Data\unit.dat'),'asset-data')
    New-Item -ItemType Directory -Path (Join-Path $source 'VRV') | Out-Null
    [IO.File]::WriteAllText((Join-Path $source 'VRV\legacy.txt'),'do-not-copy')
    $copy=Copy-MpiLabTree $source (Join-Path $lab 'game') $lab @('VRV')
    Check ($copy.Files -eq 1 -and [IO.File]::ReadAllText((Join-Path $lab 'game\Data\unit.dat')) -eq 'asset-data') 'copy includes runtime data'
    Check (-not (Test-Path -LiteralPath (Join-Path $lab 'game\VRV'))) 'legacy tree exclusion honored'
    $repeat=Copy-MpiLabTree $source (Join-Path $lab 'game') $lab @('VRV')
    Check ($repeat.Files -eq 1) 'repeat preparation reuses its private tree'
    Refuses {Copy-MpiLabTree $source $foreign $lab} 'copy cannot write outside the lab'
    Refuses {Copy-MpiLabTree $lab (Join-Path $lab 'recursive') $lab} 'recursive self-copy refused'

    $sourceLink=Join-Path $source 'escape';New-Item -ItemType Junction -Path $sourceLink -Target $foreign | Out-Null
    Refuses {Copy-MpiLabTree $source (Join-Path $lab 'copy-link') $lab} 'linked source tree is not traversed'
    [IO.Directory]::Delete($sourceLink,$false)
    $destinationLink=Join-Path $lab 'outside';New-Item -ItemType Junction -Path $destinationLink -Target $foreign | Out-Null
    Refuses {Copy-MpiLabTree $source (Join-Path $destinationLink 'copy') $lab} 'linked destination refused'
    $rootLink=Join-Path $work 'root-link';New-Item -ItemType Junction -Path $rootLink -Target $lab | Out-Null
    Refuses {Remove-MpiLabTree $rootLink} 'linked lab root cannot borrow another ownership marker'
    [IO.Directory]::Delete($rootLink,$false)

    $locked=Join-Path $lab 'locked.dat';[IO.File]::WriteAllText($locked,'busy')
    $handle=[IO.File]::Open($locked,[IO.FileMode]::Open,[IO.FileAccess]::Read,[IO.FileShare]::None)
    try {Refuses {Remove-MpiLabTree $lab} 'failed removal retains recoverable state'} finally {$handle.Dispose()}
    Check (Test-Path -LiteralPath (Join-Path $lab 'lab.json')) 'ownership marker survives interrupted removal'
    Remove-MpiLabTree $lab
    Check (-not (Test-Path -LiteralPath $lab)) 'owned tree completely removed'
    Check ([IO.File]::ReadAllText((Join-Path $foreign 'keep.txt')) -eq 'primary-data') 'junction target survives cleanup'
    Check (-not (Test-Path -LiteralPath (Join-Path $foreign 'copy'))) 'copy did not write through a junction'

    $ownPath=Join-Path $work 'Sandboxie\SbieSvc.exe'
    Check (Test-MpiLabServicePath ('"'+$ownPath+'"') $ownPath) 'quoted service path accepted'
    Check (Test-MpiLabServicePath ('\??\'+$ownPath) $ownPath) 'kernel service prefix accepted'
    Check (-not (Test-MpiLabServicePath ($ownPath+'-foreign') $ownPath)) 'service prefix spoof refused'
    Check (-not (Test-MpiLabServicePath ($ownPath+' -foreign-argument') $ownPath)) 'unexpected service arguments refused'
    Check (@(Get-MpiLabForeignBoxes "[GlobalSettings]`n[VRVClientB]`nEnabled=y`n[UserSettings_X]`n").Count -eq 0) 'owned portable configuration recognized'
    Check (@(Get-MpiLabForeignBoxes "[VRVClientB]`n[OtherBox]`nEnabled=y`n").Count -eq 1) 'foreign sandbox prevents global-runtime removal'
    $template='AppendToMyDocs("VRV"); AddLocalWorkshopDirRecurse("VRV"); AddLocalWorkshopDirRecurse("Maps"); AddLocalWorkshopDirRecurse("Catalogue"); AddDirRecurse("@workshop\1325933293\VSR");'
    $payload=Join-Path $work 'frozen';$workshop=Join-Path $work 'SteamB\steamapps\workshop\content\624970'
    $resolved=New-MpiLabConfig $template $payload $workshop
    Check ($resolved.Contains((Join-Path $payload 'VRV')) -and $resolved.Contains((Join-Path $workshop '1325933293\VSR'))) 'explicit mounts select frozen test DLLs and private dependencies'
    Check (-not $resolved.Contains('AddLocalWorkshopDirRecurse') -and -not $resolved.Contains('@workshop\')) 'initial mod selection is not required for explicit mounts'
    Refuses {New-MpiLabConfig 'AddLocalWorkshopDirRecurse("Unknown");' $payload $workshop} 'unknown mod mounts cannot silently use another item'
    Check (Test-MpiLabHostProcess $ownPath ('game /config "owned.cfg" /nointro') $ownPath 'owned.cfg') 'exact lab host command recognized'
    Check (-not (Test-MpiLabHostProcess $ownPath 'game /config other.cfg' $ownPath 'owned.cfg')) 'ordinary game process is not owned by the lab'
    Check (-not (Test-MpiLabHostProcess ($ownPath+'-other') 'game /config owned.cfg' $ownPath 'owned.cfg')) 'a matching argument cannot borrow another executable'

    $originalSteam=Join-Path $work 'original-steam';$originalGame=Join-Path $originalSteam 'steamapps\common\BZ2R'
    New-Item -ItemType Directory -Path $originalGame -Force | Out-Null
    $hostState=[pscustomobject]@{Id=[guid]::NewGuid().ToString();PrimarySteamRoot=$originalSteam;PrimaryGameRoot=$originalGame;HostConfigName='';HostConfigSha256=''}
    $hostState.HostConfigName='VRVMPILabA-'+([guid]$hostState.Id).ToString('N')+'.cfg'
    $hostConfig=Get-MpiLabHostConfigPath $hostState
    [IO.File]::WriteAllText((Join-Path $originalGame 'keep.cfg'),'original-user-config')
    [IO.File]::WriteAllText($hostConfig,'owned-lab-config');$hostState.HostConfigSha256=(Get-FileHash -LiteralPath $hostConfig).Hash
    [IO.File]::WriteAllText($hostConfig,'user-edited-config')
    Refuses {Remove-MpiLabHostConfig $hostState} 'user edits to the external lab config are preserved'
    $originalName=$hostState.HostConfigName;$hostState.HostConfigName='keep.cfg'
    Refuses {Remove-MpiLabHostConfig $hostState} 'external deletion cannot target a different config name'
    $hostState.HostConfigName=$originalName;$hostState.PrimaryGameRoot=$foreign
    Refuses {Remove-MpiLabHostConfig $hostState} 'external deletion cannot redirect the game root'
    $hostState.PrimaryGameRoot=$originalGame;[IO.File]::WriteAllText($hostConfig,'owned-lab-config')
    Remove-MpiLabHostConfig $hostState
    Check (-not (Test-Path -LiteralPath $hostConfig) -and [IO.File]::ReadAllText((Join-Path $originalGame 'keep.cfg')) -eq 'original-user-config') 'only the unchanged owned external config is removed'
    Write-Host "PASS: $checks MPI lab copy/removal and ownership checks."
} finally {
    if((Split-Path $work -Parent) -ine $temp -or (Split-Path $work -Leaf) -notlike 'VRV-MpiLab-Test-*') {throw 'Unexpected fixture cleanup root.'}
    if(Test-Path -LiteralPath $work) {Remove-MpiLabTree $work}
}
