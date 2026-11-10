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
    Write-Output "PASS: $($global:VrvNewUserProcessFixture.checks) new-user launcher normal/fast, early exit and restoration checks."
} finally {
    $global:VrvNewUserProcessFixture=$previousFixture
    $safe=[IO.Path]::GetFullPath($work)
    if ((Split-Path $safe -Parent) -ine $tempRoot -or (Split-Path $safe -Leaf) -notlike 'VRV-newuser-launcher-*') { throw 'Unexpected new-user launcher fixture cleanup path.' }
    if (Test-Path -LiteralPath $safe) { Remove-Item -LiteralPath $safe -Recurse -Force }
}
