<# Execute the real launcher against an isolated config and a simulated game process. #>
[CmdletBinding()]
param([string]$SourceRoot)
$ErrorActionPreference = 'Stop'
$repo = if ($SourceRoot) { (Resolve-Path -LiteralPath $SourceRoot).Path } else { Split-Path $PSScriptRoot -Parent }
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-newuser-launcher-' + [guid]::NewGuid().ToString('N'))
$previousFixture = $global:VrvNewUserProcessFixture
$global:VrvNewUserProcessFixture = @{ checks=0 }
function Assert([bool]$Value, [string]$Message) {
    $global:VrvNewUserProcessFixture.checks++
    if (-not $Value) { throw $Message }
}
try {
    $gameDir = Join-Path $work 'steamapps/common/BZ2R'
    $itemDir = Join-Path $work 'steamapps/workshop/content/624970/3820486276'
    $toolsDir = Join-Path $work 'tools'
    New-Item -ItemType Directory -Path $gameDir,$itemDir,$toolsDir | Out-Null
    $launcher = Join-Path $toolsDir 'Start-VrvNewUser.ps1'
    Copy-Item -LiteralPath (Join-Path $repo 'tools/Start-VrvNewUser.ps1') -Destination $launcher
    $cfg = Join-Path $itemDir '3820486276.cfg'
    $appid = Join-Path $gameDir 'steam_appid.txt'
    $original = 'ConfigureFileSystem() { AppendToMyDocs("VRV"); }'
    $profile = 'VRVTest' + [guid]::NewGuid().ToString('N').Substring(0,12)

    # The launcher writes its real backup/config/app id. Only OS process calls
    # are replaced; no game, player profile or installed item is touched.
    function Get-Process {
        param([string]$Name, [string]$ErrorAction)
        $state=$global:VrvNewUserProcessFixture
        if ($state.started -and -not $state.earlyExit) {
            $state.polls++
            if ($state.polls -eq 1) { return [pscustomobject]@{ Id = 123 } }
        }
    }
    function Start-Process {
        param([string]$FilePath, [string[]]$ArgumentList, [string]$WorkingDirectory, [switch]$PassThru)
        Assert ([IO.File]::ReadAllText($cfg).Contains("AppendToMyDocs(`"$profile`")")) 'Test profile was not selected before launch.'
        Assert (([IO.File]::ReadAllText($appid)).Trim() -eq '624970') 'Direct launch did not set the Steam app id.'
        $state=$global:VrvNewUserProcessFixture
        Assert (($ArgumentList -contains '/fast') -eq $state.fast) 'Fast option did not reach the game.'
        $state.started = $true
        if ($PassThru) { return [pscustomobject]@{ HasExited = $state.earlyExit; ExitCode = 37 } }
    }
    # Bound the old launcher's 120-second timeout too, so the broken preimage
    # fails the same oracle promptly instead of sleeping for two minutes.
    function Get-Date {
        $global:VrvNewUserProcessFixture.clock += 121
        return [datetime]::new(2026,1,1).AddSeconds($global:VrvNewUserProcessFixture.clock)
    }
    function Start-Sleep { param([int]$Seconds) throw 'Unexpected launcher wait in process fixture.' }

    foreach ($earlyExit in @($false,$true)) {
        foreach ($fast in @($false,$true)) {
            foreach ($existingAppid in @($false,$true)) {
                [IO.File]::WriteAllText($cfg,$original)
                if ($existingAppid) { [IO.File]::WriteAllText($appid,"previous app id`r`n") }
                elseif (Test-Path -LiteralPath $appid) { Remove-Item -LiteralPath $appid }
                $state=$global:VrvNewUserProcessFixture
                $state.earlyExit=$earlyExit; $state.fast=$fast
                $state.started=$false; $state.polls=0; $state.clock=0
                $failure=''
                try { & $launcher -GameDir $gameDir -ProfileName $profile -SplashProfile $work -NoSeed -Fast:$fast 3>$null 6>$null }
                catch { $failure=$_.Exception.Message }
                if ($earlyExit) {
                    Assert ($failure -like 'Battlezone exited before starting (exit code 37).*') "Early game exit was hidden: $failure"
                } else { Assert (-not $failure) "Normal game exit failed: $failure" }
                Assert ([IO.File]::ReadAllText($cfg) -ceq $original) 'Launcher did not restore the installed config.'
                Assert (-not (Test-Path -LiteralPath "$cfg.vrv-newuser-backup")) 'Config backup was left behind.'
                if ($existingAppid) { Assert ([IO.File]::ReadAllText($appid) -ceq "previous app id`r`n") 'Previous app id changed.' }
                else { Assert (-not (Test-Path -LiteralPath $appid)) 'Temporary app id was left behind.' }
                Assert (-not (Test-Path -LiteralPath "$appid.vrv-newuser-backup")) 'App id backup was left behind.'
            }
        }
    }
    # T-862: the kept test profile follows the package's first-start defaults.
    $profiles = Join-Path $work 'profiles'
    $defaults = Join-Path $itemDir 'VRV'
    New-Item -ItemType Directory -Force -Path $defaults | Out-Null
    [IO.File]::WriteAllLines((Join-Path $defaults 'vrv_defaults.list'),
        [string[]]@('vrv_defaults_0001.bin|VRV-prefs.txt', 'vrv_defaults_0002.bin|addon\VRV Menu\vrv_menu_values.cfg'))
    $seedProfile = Join-Path $profiles $profile
    $prefs = Join-Path $seedProfile 'VRV-prefs.txt'
    $menu = Join-Path $seedProfile 'addon\VRV Menu\vrv_menu_values.cfg'
    $record = Join-Path $seedProfile 'vrv-newuser-seed.txt'
    function Invoke-Seeded([string]$Prefs, [switch]$Keep) {
        [IO.File]::WriteAllText((Join-Path $defaults 'vrv_defaults_0001.bin'), $Prefs)
        [IO.File]::WriteAllText((Join-Path $defaults 'vrv_defaults_0002.bin'), "menu $Prefs")
        [IO.File]::WriteAllText($cfg, $original)
        $state=$global:VrvNewUserProcessFixture
        $state.earlyExit=$false; $state.fast=$false; $state.started=$false; $state.polls=0; $state.clock=0
        & $launcher -GameDir $gameDir -ProfileName $profile -SplashProfile $work -ProfileRoot $profiles -KeepSettings:$Keep 3>$null 6>$null
    }
    Invoke-Seeded 'holes.life 1600'
    Assert ([IO.File]::ReadAllText($prefs) -ceq 'holes.life 1600') 'A fresh test profile did not get the package defaults.'
    Assert ([IO.File]::ReadAllText($menu) -ceq 'menu holes.life 1600') 'A nested defaults file was not seeded.'
    Assert (Test-Path -LiteralPath $record) 'The seed record was not written.'
    [IO.File]::WriteAllText($prefs, 'played')
    Invoke-Seeded 'holes.life 1600'
    Assert ([IO.File]::ReadAllText($prefs) -ceq 'played') 'Unchanged package defaults overwrote the kept profile.'
    Invoke-Seeded 'holes.life 900' -Keep
    Assert ([IO.File]::ReadAllText($prefs) -ceq 'played') '-KeepSettings did not keep the profile settings.'
    Invoke-Seeded 'holes.life 900'
    Assert ([IO.File]::ReadAllText($prefs) -ceq 'holes.life 900') 'Changed package defaults did not reach the kept profile.'
    Assert ([IO.File]::ReadAllText($menu) -ceq 'menu holes.life 900') 'Changed nested defaults did not reach the kept profile.'
    # A profile seeded before the record existed (the owner's VRVNewUser) is seeded again.
    Remove-Item -LiteralPath $record
    [IO.File]::WriteAllText($prefs, 'old')
    Invoke-Seeded 'holes.life 900'
    Assert ([IO.File]::ReadAllText($prefs) -ceq 'holes.life 900') 'A profile without a seed record kept older settings.'

    # T-862: vrv_latest_new_user.bat builds the package first when the
    # imported defaults are not in it (exit 3), otherwise syncs it (exit 0).
    $checker = Join-Path $repo 'tools/Test-DefaultsPackaged.ps1'
    $root = Join-Path $work 'repo'
    $data = Join-Path $root 'mod\Data'
    $packaged = Join-Path $root 'dist\workshop\VRV\VRV'
    New-Item -ItemType Directory -Force -Path $data,$packaged | Out-Null
    # The production batch uses Windows PowerShell -File without -Root.
    # Parameter defaults run before that host initializes $PSScriptRoot.
    $checkerTools = Join-Path $root 'tools'
    New-Item -ItemType Directory -Path $checkerTools | Out-Null
    $defaultChecker = Join-Path $checkerTools 'Test-DefaultsPackaged.ps1'
    Copy-Item -LiteralPath $checker -Destination $defaultChecker
    function Get-DefaultPackagedState {
        Push-Location $work
        try {
            $result = & powershell.exe -NoProfile -ExecutionPolicy Bypass -File $defaultChecker 2>&1
            if ($LASTEXITCODE -notin 0,3) { Write-Host ($result -join "`n") }
            return $LASTEXITCODE
        } finally { Pop-Location }
    }
    function Get-PackagedState { & $checker -Root $root 6>$null; return $LASTEXITCODE }
    Assert ((Get-PackagedState) -eq 0) 'No imported defaults must not force a package build.'
    Assert ((Get-DefaultPackagedState) -eq 0) 'Windows PowerShell batch entry without Root must resolve its script directory, independently of cwd.'
    [IO.File]::WriteAllText((Join-Path $data 'vrv_defaults.list'), "vrv_defaults_0001.bin|VRV-prefs.txt`r`n")
    [IO.File]::WriteAllText((Join-Path $data 'vrv_defaults_0001.bin'), 'holes.life 1600')
    Assert ((Get-PackagedState) -eq 3) 'Imported defaults missing from the package were not reported.'
    Assert ((Get-DefaultPackagedState) -eq 3) 'Default-root batch entry must detect unpackaged imports.'
    Copy-Item -Path (Join-Path $data 'vrv_defaults*') -Destination $packaged
    Assert ((Get-PackagedState) -eq 0) 'A package with the imported defaults was reported stale.'
    Assert ((Get-DefaultPackagedState) -eq 0) 'Default-root batch entry must accept matching packaged defaults.'
    [IO.File]::WriteAllText((Join-Path $data 'vrv_defaults_0001.bin'), 'holes.life 900')
    Assert ((Get-PackagedState) -eq 3) 'A newer import was not reported (the T-862 stale package).'
    Assert ((Get-DefaultPackagedState) -eq 3) 'Default-root batch entry must detect changed imported defaults.'
    Copy-Item -Path (Join-Path $data 'vrv_defaults*') -Destination $packaged -Force
    [IO.File]::WriteAllText((Join-Path $packaged 'vrv_defaults_0002.bin'), 'left over')
    Assert ((Get-PackagedState) -eq 3) 'A leftover defaults file in the package was not reported.'
    Assert ((Get-DefaultPackagedState) -eq 3) 'Default-root batch entry must detect stale files in the payload.'

    # T-942: the launcher copies only the imported defaults into the installed
    # test item, so a new-user run no longer rebuilds the whole package. The
    # upload folder stays untouched, and staging left by an interrupted build
    # is removed only while no build holds the release lock.
    $syncRoot = Join-Path $work 'syncrepo'
    $syncData = Join-Path $syncRoot 'mod\Data'
    $syncItem = Join-Path $work 'syncitem'
    $syncTarget = Join-Path $syncItem 'VRV'
    $syncDist = Join-Path $syncRoot 'dist'
    $stage = Join-Path $syncDist ('staging/Publisher-' + ('b' * 32))
    $lock = Join-Path $syncDist '.workshop-release.lock'
    New-Item -ItemType Directory -Force -Path $syncData,$syncTarget,$stage | Out-Null
    [IO.File]::WriteAllText((Join-Path $syncData 'vrv_defaults.list'), "vrv_defaults_0001.bin|VRV-prefs.txt`r`n")
    [IO.File]::WriteAllText((Join-Path $syncData 'vrv_defaults_0001.bin'), 'holes.life 900')
    [IO.File]::WriteAllText((Join-Path $syncTarget 'vrv_defaults.list'), "vrv_defaults_0001.bin|VRV-prefs.txt`r`n")
    [IO.File]::WriteAllText((Join-Path $syncTarget 'vrv_defaults_0001.bin'), 'holes.life 1600')
    [IO.File]::WriteAllText((Join-Path $syncTarget 'vrv_defaults_0099.bin'), 'stale')
    [IO.File]::WriteAllText((Join-Path $syncTarget 'keep.txt'), 'unlisted bytes')
    [IO.File]::WriteAllText((Join-Path $stage 'item.txt'), 'interrupted build')
    $sync = Join-Path $repo 'tools/Sync-NewUserDefaults.ps1'
    & $sync -Root $syncRoot -Target $syncItem 6>$null
    Assert ((Get-Content -LiteralPath (Join-Path $syncTarget 'vrv_defaults_0001.bin') -Raw).Trim() -ceq 'holes.life 900') 'The installed item kept older defaults.'
    Assert (-not (Test-Path -LiteralPath (Join-Path $syncTarget 'vrv_defaults_0099.bin'))) 'A stale defaults file survived the sync.'
    Assert ((Get-Content -LiteralPath (Join-Path $syncTarget 'keep.txt') -Raw) -ceq 'unlisted bytes') 'The defaults sync touched an unlisted file.'
    Assert (-not (Test-Path -LiteralPath $stage)) 'Leftover publisher staging was not removed.'
    # A concurrent build holds the lock: staging must stay and the sync must
    # still succeed (it only writes the item's defaults).
    New-Item -ItemType Directory -Force -Path $stage | Out-Null
    $busy = [IO.File]::Open($lock, [IO.FileMode]::OpenOrCreate, [IO.FileAccess]::ReadWrite, [IO.FileShare]::None)
    try { & $sync -Root $syncRoot -Target $syncItem 6>$null }
    finally { $busy.Dispose() }
    Assert (Test-Path -LiteralPath $stage) 'Staging was removed while a package build held the lock.'
    & $sync -Root $syncRoot -Target $syncItem 6>$null
    Assert (-not (Test-Path -LiteralPath $stage)) 'Staging survived a sync after the lock was free.'
    Write-Output "PASS: $($global:VrvNewUserProcessFixture.checks) new-user launcher normal/fast, early exit, restoration, defaults seeding, stale-package and defaults-sync checks."
} finally {
    $global:VrvNewUserProcessFixture=$previousFixture
    $safe=[IO.Path]::GetFullPath($work)
    if ((Split-Path $safe -Parent) -ine $tempRoot -or (Split-Path $safe -Leaf) -notlike 'VRV-newuser-launcher-*') { throw 'Unexpected new-user launcher fixture cleanup path.' }
    if (Test-Path -LiteralPath $safe) { Remove-Item -LiteralPath $safe -Recurse -Force }
}
