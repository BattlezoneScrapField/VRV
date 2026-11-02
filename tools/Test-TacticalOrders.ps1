<# Runs the production controller, UI/input, persistence and generated-config checks. #>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$pyDir = 'C:\ProgramData\SAI\SAIPEN\python\3.11.9-64'
if ((Test-Path $pyDir) -and -not (Get-Command python -ErrorAction SilentlyContinue)) {
    $env:PATH = "$pyDir;$env:PATH"
}
& (Join-Path $PSScriptRoot 'Test-MapCompatibility.ps1')
& (Join-Path $PSScriptRoot 'Test-WorkshopPreload.ps1')
& (Join-Path $PSScriptRoot 'Test-EngineWreck.ps1')
& (Join-Path $PSScriptRoot 'Test-ClassicAudio.ps1')
& (Join-Path $PSScriptRoot 'Test-RuntimeSession.ps1')
& (Join-Path $PSScriptRoot 'Test-MpiLab.ps1')
& (Join-Path $PSScriptRoot 'Test-MpiLive.ps1')
& (Join-Path $PSScriptRoot 'Test-RuntimeUi.ps1')
& (Join-Path $PSScriptRoot 'Test-HudCursor.ps1')
& (Join-Path $PSScriptRoot 'Test-MotionTrace.ps1')
& (Join-Path $PSScriptRoot 'Test-EngineCommandInput.ps1')
& (Join-Path $PSScriptRoot 'Test-CommandMarker.ps1')
& (Join-Path $PSScriptRoot 'Test-NativeOrderStream.ps1')
& (Join-Path $PSScriptRoot 'Test-MpiDifficulty.ps1')
& (Join-Path $PSScriptRoot 'Test-EngineEvents.ps1')
& (Join-Path $PSScriptRoot 'Test-ObjectTrace.ps1')
& (Join-Path $PSScriptRoot 'Test-ChecksumTrace.ps1')
& (Join-Path $PSScriptRoot 'Test-RecyclerDeploy.ps1')
& (Join-Path $PSScriptRoot 'Test-EngineBuildQueue.ps1')
& (Join-Path $PSScriptRoot 'Test-LocalSettings.ps1')
& (Join-Path $PSScriptRoot 'Test-NativeMissionRouter.ps1')
& (Join-Path $PSScriptRoot 'Test-StartingPlayer.ps1')
& (Join-Path $PSScriptRoot 'Test-WorkshopOutputs.ps1')
& (Join-Path $PSScriptRoot 'Test-Announcer.ps1')
& (Join-Path $PSScriptRoot 'Test-Killfeed.ps1')
& (Join-Path $PSScriptRoot 'Test-DamageDirection.ps1')
foreach ($test in @('Test-RuntimeData.ps1', 'Test-NativeJet.ps1', 'Test-Boarding.ps1', 'Test-EngineMessages.ps1', 'Test-EnginePhysics.ps1', 'Test-PackageData.ps1', 'Test-HoverMotion.ps1', 'Test-ClassicWrecks.ps1', 'Test-ApcHover.ps1', 'Test-Defense.ps1', 'Test-HealAll.ps1', 'Test-Automation.ps1', 'Test-MpiRules.ps1', 'Test-Preferences.ps1',
    'Test-Hunt.ps1', 'Test-Scavenger.ps1', 'Test-GroupOrders.ps1', 'Test-EngineGroupCapacity.ps1', 'Test-MpiIntent.ps1', 'Test-ObjectScan.ps1',
    'Test-KeyBindings.ps1', 'Test-EscapeMenu.ps1', 'Test-Publishable.ps1')) {
    & (Join-Path $PSScriptRoot $test)
}
foreach ($test in @('Test-AiOverrides.ps1', 'Test-MpiPreset.ps1', 'Test-HostPolicy.ps1', 'Test-EngineHostCommands.ps1', 'Test-MpiProbe.ps1', 'Test-NativeCatalogue.ps1',
    'Test-SaveCompatibility.ps1', 'Test-SaveShape.ps1', 'Test-SkirmishCapacity.ps1', 'Test-SplashScreen.ps1', 'Test-MapCreator.ps1', 'Test-Chillzone.ps1', 'Test-EditorEnvironment.ps1', 'Test-Terrain.ps1',
    'Test-Hitmarker.ps1', 'Test-HudTuner.ps1', 'Test-GamePrefs.ps1', 'Test-HudBoxes.ps1', 'Test-Crosshair.ps1', 'Test-Extras.ps1', 'Test-Tactics.ps1', 'Test-TargetHud.ps1', 'Test-HopAim.ps1', 'Test-SatelliteRts.ps1', 'Test-ComBunker.ps1', 'Test-PilotFalling.ps1', 'Test-LaserRocket.ps1', 'Test-WorkshopSetup.ps1')) {
    & (Join-Path $PSScriptRoot $test)
}
& (Join-Path $PSScriptRoot 'Test-Publishable.ps1') -SelfTest
Write-Host 'PASS: tactical orders verification suite.'
