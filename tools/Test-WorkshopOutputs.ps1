<# Actual publisher retention and failure cleanup, confined to generated fixtures. #>
[CmdletBinding()]
param([string]$PublisherScript)
# Under [CmdletBinding()] the param default is evaluated before Windows
# PowerShell 5.1 sets $PSScriptRoot, so it is resolved here instead.
if(-not $PublisherScript) { $PublisherScript = Join-Path $PSScriptRoot 'New-WorkshopRelease.ps1' }
$ErrorActionPreference='Stop'
. (Join-Path $PSScriptRoot 'WorkshopOutputRetention.ps1')
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-publisher-test-'+[guid]::NewGuid().ToString('N'))
$dist=Join-Path $work 'dist'
$checks=0
function Check([bool]$Ok,[string]$Why) {if(-not $Ok) {throw "FAIL: $Why"};$script:checks++}
# Windows PowerShell 5.1 throws NullReferenceException removing a junction
# with Remove-Item on some hosts; the .NET call removes the link itself.
function Remove-VrvJunction([string]$Path) {
    if(-not $Path -or -not (Test-Path -LiteralPath $Path)) {return}
    try {Remove-Item -LiteralPath $Path -Force -ErrorAction Stop} catch {[IO.Directory]::Delete($Path,$false)}
}
function Write-VrvFixture([string]$Path,[string]$Body) {New-Item -ItemType Directory -Force -Path (Split-Path $Path) | Out-Null;[IO.File]::WriteAllText($Path,$Body)}
# T-1115 (disk incident 2026-12-15): an interrupted earlier run can leave a
# VRV-publisher-test-* fixture with a junction in TEMP (managed-TEMP
# quarantine). Sweep stale fixtures first: the junction goes (never its
# target), then the whole tree.
function Clear-VrvPublisherFixtures([string]$Root) {
    if(-not (Test-Path -LiteralPath $Root)) {return}
    foreach($stale in @(Get-ChildItem -LiteralPath $Root -Directory -Filter 'VRV-publisher-test-*' -ErrorAction SilentlyContinue)) {
        $staging=Join-Path $stale.FullName 'dist\staging'
        if(Test-Path -LiteralPath $staging) {
            foreach($pub in @(Get-ChildItem -LiteralPath $staging -Directory -ErrorAction SilentlyContinue)) {
                Remove-VrvJunction (Join-Path $pub.FullName 'linked')
            }
        }
        Remove-Item -LiteralPath $stale.FullName -Recurse -Force -ErrorAction SilentlyContinue
    }
}
Clear-VrvPublisherFixtures $tempRoot
try {
    $leftover=@(Get-ChildItem -LiteralPath $tempRoot -Directory -Filter 'VRV-publisher-test-*' -ErrorAction SilentlyContinue)
    Check ($leftover.Count -eq 0) 'no stale VRV-publisher-test-* fixture remains in TEMP'
    Write-VrvFixture (Join-Path $dist 'workshop/VRV/payload.txt') 'current'
    Write-VrvFixture (Join-Path $dist 'VRV.zip') 'zip'
    $archives=@(1..3 | ForEach-Object {Join-Path $dist ('archive/Publisher-20261101-00000'+$_+'-'+('a'*31)+$_)})
    foreach($archive in $archives) {Write-VrvFixture (Join-Path $archive 'payload.txt') 'old'}
    Write-VrvFixture (Join-Path $dist 'archive/operator-notes/keep.txt') 'keep'
    Limit-VrvPublisherArchives $dist $archives[2]
    Check (@(Get-ChildItem (Join-Path $dist 'archive') -Directory -Filter 'Publisher-*').Count -eq 1) 'retain exactly one rollback generation'
    Check ((Get-Content (Join-Path $dist 'archive/operator-notes/keep.txt') -Raw) -ceq 'keep') 'unclassified user files survive retention'
    Check ((Get-Content (Join-Path $dist 'workshop/VRV/payload.txt') -Raw) -ceq 'current') 'current payload is unchanged'
    Check ((Get-Content (Join-Path $dist 'VRV.zip') -Raw) -ceq 'zip') 'current archive is unchanged'
    $stage=Join-Path $dist ('staging/Publisher-'+('b'*32))
    $stale=Join-Path $dist ('staging/Publisher-'+('c'*32))
    Write-VrvFixture (Join-Path $stage 'partial.txt') 'partial';Write-VrvFixture (Join-Path $stale 'partial.txt') 'stale'
    Clear-VrvPublisherStaging $dist $stage
    Check ((Test-Path $stage) -and -not (Test-Path $stale)) 'clear only orphan publisher stages while retaining the active stage'
    Remove-VrvPublisherStage $dist $stage
    Check (-not (Test-Path $stage)) 'failed nonempty attempt is removed'
    $outside=Join-Path $work ('Publisher-'+('d'*32));Write-VrvFixture (Join-Path $outside 'keep.txt') 'keep'
    $refused=$false;try {Remove-VrvPublisherStage $dist $outside} catch {$refused=$true}
    Check ($refused -and (Test-Path (Join-Path $outside 'keep.txt'))) 'reject deletion outside the exact dist staging parent'
    $unowned=Join-Path $dist 'staging/notes';Write-VrvFixture (Join-Path $unowned 'keep.txt') 'keep'
    $refused=$false;try {Remove-VrvPublisherStage $dist $unowned} catch {$refused=$true}
    Check ($refused -and (Test-Path (Join-Path $unowned 'keep.txt'))) 'reject unowned names inside staging'
    $linked=Join-Path $dist ('staging/Publisher-'+('e'*32))
    New-Item -ItemType Directory -Path $linked | Out-Null
    $link=Join-Path $linked 'linked'
    New-Item -ItemType Junction -Path $link -Target $outside | Out-Null
    $refused=$false;try {Remove-VrvPublisherStage $dist $linked} catch {$refused=$true}
    Check ($refused -and (Test-Path (Join-Path $outside 'keep.txt'))) 'reject junction descendants before removing any bytes'
    Remove-VrvJunction $link
    Remove-VrvPublisherStage $dist $linked
    # Execute the real producer with a builder that writes a partial attempt
    # and then fails. Current outputs must survive; finally owns its stage.
    $fixture=Join-Path $work 'producer'
    Write-VrvFixture (Join-Path $fixture 'VERSION') '0.3.19'
    Write-VrvFixture (Join-Path $fixture 'dist/workshop/VRV/payload.txt') 'current'
    New-Item -ItemType Directory -Force -Path (Join-Path $fixture 'tools') | Out-Null
    Copy-Item -LiteralPath $PublisherScript -Destination (Join-Path $fixture 'tools/New-WorkshopRelease.ps1')
    Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'WorkshopOutputRetention.ps1') -Destination (Join-Path $fixture 'tools/WorkshopOutputRetention.ps1')
    Write-VrvFixture (Join-Path $fixture 'tools/New-WorkshopItem.ps1') @'
param([switch]$Native,[string[]]$Source,[string]$OutDir,[string]$TestTag)
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null
[IO.File]::WriteAllText((Join-Path $OutDir 'partial.txt'),'partial')
throw 'simulated builder failure'
'@
    $failed=$false
    try {& (Join-Path $fixture 'tools/New-WorkshopRelease.ps1') -Source @($work) | Out-Null} catch {
        if($_.Exception.Message -notlike '*simulated builder failure*') {throw};$failed=$true
    }
    Check $failed 'producer preserves the original builder failure'
    Check ((Get-Content (Join-Path $fixture 'dist/workshop/VRV/payload.txt') -Raw) -ceq 'current') 'failed producer preserves current release'
    Check (@(Get-ChildItem (Join-Path $fixture 'dist/staging') -Directory -Filter 'Publisher-*').Count -eq 0) 'actual producer finally removes partial output'
    Write-Host "PASS: $checks publisher retention and failure-cleanup checks."
} finally {
    # This fixture owns this exact temp subtree. Remove the junction itself
    # before recursive cleanup, including when an assertion interrupted it.
    Remove-VrvJunction $link
    $full=[IO.Path]::GetFullPath($work)
    if((Split-Path $full -Parent) -ine $tempRoot -or (Split-Path $full -Leaf) -notlike 'VRV-publisher-test-*') {throw 'Unexpected publisher fixture cleanup path.'}
    if(Test-Path -LiteralPath $full) {Remove-Item -LiteralPath $full -Recurse -Force}
}
