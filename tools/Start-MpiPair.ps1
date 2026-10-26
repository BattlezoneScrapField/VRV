<# Start the two native Steam clients without changing window geometry. #>
[CmdletBinding()]
param([switch]$CheckOnly)
$ErrorActionPreference='Stop'
. (Join-Path $PSScriptRoot 'MpiLab.Common.ps1')
$repo=Split-Path $PSScriptRoot -Parent
$lab=Get-MpiLabRoot $repo
$state=Read-MpiLabState $lab
$source=[IO.Path]::GetFullPath((Join-Path $repo 'dist/workshop/VRV/VRV')).TrimEnd('\')
$profiles=@(
    (Join-Path ([Environment]::GetFolderPath('MyDocuments')) 'My Games/Battlezone Combat Commander/VRV/addon'),
    (Join-Path $lab 'Box/user/current/Documents/My Games/Battlezone Combat Commander/VRV/addon')
)
$executables=@(
    (Join-Path $state.PrimaryGameRoot 'battlezone2.exe'),
    (Join-Path $lab 'SteamB/steamapps/common/BZ2R/battlezone2.exe')
)

function Resolve-CandidateFile([string]$Root,[string]$Relative) {
    if([IO.Path]::IsPathRooted($Relative) -or $Relative -match '(^|[\\/])\.\.([\\/]|$)') {throw 'Invalid candidate inventory path.'}
    $rootPath=[IO.Path]::GetFullPath($Root).TrimEnd('\')
    $full=[IO.Path]::GetFullPath((Join-Path $rootPath $Relative))
    if(-not $full.StartsWith($rootPath+'\',[StringComparison]::OrdinalIgnoreCase)) {throw 'Candidate path escaped its profile.'}
    for($current=$full;$current;$current=Split-Path $current -Parent) {
        if((Test-Path -LiteralPath $current) -and
            ((Get-Item -LiteralPath $current -Force).Attributes -band [IO.FileAttributes]::ReparsePoint)) {throw "Linked candidate path refused: $current"}
        if($current -eq [IO.Path]::GetPathRoot($current)) {break}
    }
    return $full
}

# Checking these files never replaces a running game's assets or profile.
$labelPath=Resolve-CandidateFile $source 'Config/vrv_build.txt'
$label=([IO.File]::ReadAllText($labelPath)).Trim()
$sourceFiles=@(Get-ChildItem -LiteralPath $source -File -Recurse)
foreach($index in 0..1) {
    if((Get-FileHash -LiteralPath $executables[$index]).Hash -ne $state.EngineSha256) {throw "Client $index engine differs from the prepared lab. Prepare matching game installations first."}
    $manifest=Assert-MpiLabChild $lab (Join-Path $lab ('candidate-overlays/'+$index+'.json'))
    if(-not(Test-Path -LiteralPath $manifest -PathType Leaf)) {throw 'Both local candidate overlays must be installed before a paired candidate test.'}
    $owner=Get-Content -LiteralPath $manifest -Raw | ConvertFrom-Json
    $root=[IO.Path]::GetFullPath($profiles[$index]).TrimEnd('\')
    if($owner.Kind -ne 'VRV local MPI candidate' -or $owner.Schema -ne 1 -or
        $owner.Root -ine $root -or $owner.Source -ine $source -or $owner.Version -ne $label -or
        $owner.Files.Count -ne $sourceFiles.Count) {throw "Client $index has a different candidate. Install the current build in both profiles first."}
    $seen=[Collections.Generic.HashSet[string]]::new([StringComparer]::OrdinalIgnoreCase)
    foreach($file in $owner.Files) {
        if(-not $seen.Add([string]$file.Relative) -or $file.Sha256 -notmatch '^[a-fA-F0-9]{64}$') {throw 'Invalid candidate inventory.'}
        $target=Resolve-CandidateFile $root $file.Relative
        $original=Resolve-CandidateFile $source $file.Relative
        if((Get-FileHash -LiteralPath $target).Hash -ine $file.Sha256 -or
            (Get-FileHash -LiteralPath $original).Hash -ine $file.Sha256) {throw "Client $index candidate file differs: $($file.Relative)"}
    }
}
if((Get-Service SbieSvc -ErrorAction Stop).Status -ne 'Running') {throw 'Run VRV-MPI-Lab/Setup.cmd to start the existing laboratory runtime.'}
Write-Host ("Verified {0}: {1} matching candidate files per client." -f $label,$sourceFiles.Count)
if($CheckOnly) {return}

function Find-PairProcesses {
    @(Get-CimInstance Win32_Process -Filter "Name='battlezone2.exe'" | Where-Object {
        $_.ExecutablePath -ieq $executables[0] -or $_.ExecutablePath -ieq $executables[1]
    })
}
$running=@(Find-PairProcesses)
foreach($game in $running) {
    if($game.CommandLine -match '(?i)(?:^|\s)/config\s') {throw 'An existing game uses an explicit config override. Close it before starting the native pair; it was left running.'}
}
$manager=Join-Path $PSScriptRoot 'Manage-MpiLab.ps1'
foreach($index in 0..1) {
    if(@($running | Where-Object {$_.ExecutablePath -ieq $executables[$index]}).Count) {continue}
    $action=if($index -eq 0) {'HostA'} else {'ClientB'}
    & $manager -Action $action -Windowed
    if(-not $?) {throw "Client $index launch failed. Any already opened window was left running."}
}

$until=[DateTime]::UtcNow.AddSeconds(45)
$pair=@()
do {
    $running=@(Find-PairProcesses)
    $pair=@()
    foreach($exe in $executables) {
        $candidate=$running | Where-Object {$_.ExecutablePath -ieq $exe} | Select-Object -First 1
        if($candidate) {
            $process=Get-Process -Id $candidate.ProcessId -ErrorAction SilentlyContinue
            # A new process exposes an untitled startup window before the
            # real game window exists. Wait for the named game window only.
            if($process -and $process.MainWindowHandle -and
                $process.MainWindowTitle -like '*Battlezone Combat Commander*') {$pair+=$process}
        }
    }
    if($pair.Count -eq 2) {break}
    Start-Sleep -Milliseconds 500
} while([DateTime]::UtcNow -lt $until)
if($pair.Count -ne 2) {throw 'Both game windows did not appear within 45 seconds. Existing windows remain open; check Steam login and retry Start-Both.cmd.'}
# Steam may return an existing game for a second click. Keep its geometry.
$result=@()
foreach($index in 0..1) {
    $process=$pair[$index];$process.Refresh()
    $details=$running | Where-Object {$_.ProcessId -eq $process.Id} | Select-Object -First 1
    $result+=[ordered]@{Peer=$(if($index -eq 0){'A'}else{'B'});Pid=$process.Id;Executable=$details.ExecutablePath;Arguments=$details.CommandLine;Window=$process.MainWindowTitle}
}
$record=Assert-MpiLabChild $lab (Join-Path $lab 'last-pair-launch.json')
[IO.File]::WriteAllText($record,([ordered]@{Utc=[DateTime]::UtcNow.ToString('o');Candidate=$label;Processes=$result;Gameplay='awaiting paired test'}|ConvertTo-Json -Depth 5),[Text.UTF8Encoding]::new($false))
Write-Host "$label -- both clients are open. Window sizes and positions are preserved."
Write-Host 'Select VRV in Mods if necessary. Create a private Internet game on A and join from B.'
Write-Host 'After testing, close both games and run VRV-MPI-Logs.cmd to save and open the logs.'
