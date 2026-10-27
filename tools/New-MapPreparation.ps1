<# Generate VRV's empty startup mission; no borrowed objects or terrain bytes. #>
[CmdletBinding()]
param([Parameter(Mandatory)][string]$OutDir)
$ErrorActionPreference='Stop'
New-Item -ItemType Directory -Path $OutDir -Force | Out-Null
function Write-Record([byte]$Kind,[byte[]]$Data) {
    $writer.Write($Kind);$writer.Write([uint16]$Data.Length);$writer.Write($Data)
}
function Write-Integer([int]$Value) {Write-Record 4 ([BitConverter]::GetBytes($Value))}
function Write-String([string]$Value) {
    $bytes=[Text.Encoding]::ASCII.GetBytes($Value)
    Write-Record 2 ([byte[]]@([byte]$bytes.Length));Write-Record 2 $bytes
}
# The same empty mission under a second name: the menu's short trip
# (src/shared/MapPreparation.cpp Trip) for PLAY NOW, MPI NOW and the presets.
foreach ($mission in 'vrv_prepare.bzn', 'vrv_trip.bzn') {
$memory=[IO.MemoryStream]::new()
$writer=[IO.BinaryWriter]::new($memory)
try {
    $writer.Write([Text.Encoding]::ASCII.GetBytes("version [1] =`r`n1196`r`nsaveType [1] =`r`n0`r`nbinarySave [1] =`r`ntrue`r`n"))
    Write-String $mission
    Write-Integer 1;Write-Integer 0
    # Terrain is already supplied by vacuum34's reviewed owned map pack.
    $terrain=[byte[]]::new(100);[Text.Encoding]::ASCII.GetBytes('braveliltoaster').CopyTo($terrain,0)
    Write-Record 2 $terrain
    Write-Integer 0 # Objects.
    Write-Record 0 ([byte[]]::new(640)) # Group targets.
    Write-String 'VrvPrepare.dll'
    Write-Integer 0 # Areas of interest.
    Write-Integer 0 # AI paths.
    Write-Record 1 ([byte[]]@(0)) # Satellite view inactive.
    1..3 | ForEach-Object {Write-Integer 0} # Native satellite-view fields.
    Write-Record 0 ([byte[]]::new(5824))
    Write-Record 0 ([byte[]]::new(2176))
    $writer.Flush()
    [IO.File]::WriteAllBytes((Join-Path $OutDir $mission),$memory.ToArray())
} finally {$writer.Dispose();$memory.Dispose()}
# Its loading screen: without a description the game shows a campaign
# planet's picture (Pluto) and the player thinks a campaign started. VRV's
# splash of this start (src/shared/SplashScreen.cpp) is shown instead. Not a
# listed map: the lists only take maps under missions\.
[IO.File]::WriteAllText((Join-Path $OutDir ([IO.Path]::ChangeExtension($mission,'.inf'))),"[DESCRIPTION]`r`nmapLoadTga = `"intro.dds`"`r`n",[Text.Encoding]::ASCII)
}
