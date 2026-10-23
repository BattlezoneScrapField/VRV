<# Runs the production controller, UI/input, persistence and generated-config checks. #>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
foreach ($test in @('Test-HoverMotion.ps1', 'Test-ClassicWrecks.ps1', 'Test-ApcHover.ps1', 'Test-Defense.ps1', 'Test-HealAll.ps1', 'Test-Automation.ps1', 'Test-MpiRules.ps1', 'Test-Preferences.ps1',
    'Test-Hunt.ps1', 'Test-Scavenger.ps1', 'Test-GroupOrders.ps1', 'Test-MpiIntent.ps1', 'Test-ObjectScan.ps1',
    'Test-KeyBindings.ps1', 'Test-EscapeMenu.ps1', 'Test-Publishable.ps1')) {
    & (Join-Path $PSScriptRoot $test)
}
Write-Host 'PASS: tactical orders verification suite.'
