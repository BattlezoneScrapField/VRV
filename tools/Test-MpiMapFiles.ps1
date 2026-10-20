<#
.SYNOPSIS
Checks that Add-MpiMapFiles.ps1 places map geometry beside its description.

.DESCRIPTION
The multiplayer map list is built from BZN files under Missions\Multiplayer,
so an INF alone never appears in it. This fixture builds a pack and an MPI
folder that reproduce the defect (description present, map absent) and then
asserts the script's rules:

  - a map with an MPI description gets its BZN copied byte for byte;
  - a map without a description is left out;
  - an Instant Action copy (<map>_vrv.bzn) is never treated as a map;
  - destination spelling follows the existing INF, not the pack file;
  - neither the pack's files nor its descriptions are removed;
  - a second run copies nothing;
  - a changed source replaces the destination;
  - paths that are links are refused.

No game install or Steam item is touched.
#>
[CmdletBinding()]
param()

$ErrorActionPreference = 'Stop'
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-mpimaps-' + [guid]::NewGuid().ToString('N'))
$script:checks = 0
function Assert([bool]$Condition, [string]$Message) {
	$script:checks++
	if (-not $Condition) { throw $Message }
}

try {
	$pack = Join-Path $work 'pack'
	$mpi = Join-Path $work 'mpi'
	New-Item -ItemType Directory -Path (Join-Path $pack 'Listed') -Force | Out-Null
	New-Item -ItemType Directory -Path (Join-Path (Join-Path $pack 'Listed') 'nested') -Force | Out-Null
	New-Item -ItemType Directory -Path (Join-Path $pack 'Unlisted') -Force | Out-Null
	New-Item -ItemType Directory -Path $mpi -Force | Out-Null

	$listed = Join-Path (Join-Path $pack 'Listed') 'MyMap.bzn'
	$listedInf = Join-Path (Join-Path $pack 'Listed') 'MyMap.inf'
	[IO.File]::WriteAllText($listed, "binarySave [1] = false`ndllName = strategy02.dll`n")
	[IO.File]::WriteAllText($listedInf, "[DESCRIPTION]`nmissionName = `"My Map`"`n[NetVars]`nivar12 = 0`n")
	[IO.File]::WriteAllText((Join-Path (Join-Path (Join-Path $pack 'Listed') 'nested') 'MyMap_vrv.bzn'), 'instant action copy')
	[IO.File]::WriteAllText((Join-Path (Join-Path $pack 'Unlisted') 'Other.bzn'), 'no description for this one')

	# The description already exists under a different spelling of the base
	# name; Windows finds it case-insensitively, a copied folder must keep it.
	[IO.File]::WriteAllText((Join-Path $mpi 'mymap.inf'), "[DESCRIPTION]`nmissionName = `"[VRV MPI] My Map`"`n[NetVars]`nivar12 = 1`n")

	$written = & (Join-Path $PSScriptRoot 'Add-MpiMapFiles.ps1') -MapsDir $pack -MpiDir $mpi
	Assert ($written -eq 1) "Expected one map copied, got $written."
	$dest = Join-Path $mpi 'mymap.bzn'
	Assert (Test-Path -LiteralPath $dest -PathType Leaf) 'The described map must be copied beside its .inf.'
	Assert ((Get-FileHash -LiteralPath $dest).Hash -eq (Get-FileHash -LiteralPath $listed).Hash) 'The map must be copied unchanged.'
	Assert (-not (Test-Path -LiteralPath (Join-Path $mpi 'Other.bzn'))) 'A map without a description must stay out of the list.'
	Assert (-not (Test-Path -LiteralPath (Join-Path $mpi 'MyMap_vrv.bzn'))) 'An Instant Action copy must never be listed as a multiplayer map.'
	Assert (-not (Test-Path -LiteralPath (Join-Path $mpi 'Other.inf'))) 'The script must not invent descriptions.'
	Assert (Test-Path -LiteralPath $listedInf -PathType Leaf) 'The pack must keep its own description.'
	Assert (Test-Path -LiteralPath $listed -PathType Leaf) 'The pack must keep its own map.'

	$again = & (Join-Path $PSScriptRoot 'Add-MpiMapFiles.ps1') -MapsDir $pack -MpiDir $mpi
	Assert ($again -eq 0) "A repeated run must copy nothing, got $again."

	[IO.File]::WriteAllText($listed, "binarySave [1] = false`ndllName = strategy02.dll`n// edited`n")
	$changed = & (Join-Path $PSScriptRoot 'Add-MpiMapFiles.ps1') -MapsDir $pack -MpiDir $mpi
	Assert ($changed -eq 1) 'A changed source map must replace the copy.'
	Assert ((Get-FileHash -LiteralPath $dest).Hash -eq (Get-FileHash -LiteralPath $listed).Hash) 'The replaced copy must match the source.'

	$missing = $null
	try { & (Join-Path $PSScriptRoot 'Add-MpiMapFiles.ps1') -MapsDir (Join-Path $work 'absent') -MpiDir $mpi } catch { $missing = $_ }
	Assert ($null -ne $missing) 'A missing map pack must be refused.'

	# A linked pack root is refused: the script must not follow a junction out
	# of the folder it was given.
	$link = Join-Path $work 'link'
	$created = $false
	try { New-Item -ItemType Junction -Path $link -Value $pack -ErrorAction Stop | Out-Null; $created = $true } catch { }
	if ($created) {
		$linked = $null
		try { & (Join-Path $PSScriptRoot 'Add-MpiMapFiles.ps1') -MapsDir $link -MpiDir $mpi } catch { $linked = $_ }
		Assert ($null -ne $linked) 'A linked map pack must be refused.'
		# Remove-Item throws a NullReferenceException on a junction in
		# Windows PowerShell 5.1; the directory API removes the link itself
		# and leaves the target alone.
		[IO.Directory]::Delete($link, $false)
	}

	Write-Host "PASS: $script:checks multiplayer map-file checks."
} finally {
	if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-mpimaps-*') { throw 'Unexpected fixture cleanup path.' }
	if (Test-Path -LiteralPath $work) { Remove-Item -LiteralPath $work -Recurse -Force }
}
