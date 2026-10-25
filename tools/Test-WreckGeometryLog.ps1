[CmdletBinding()]
param([Parameter(Mandatory)][string]$EngineLog)
$ErrorActionPreference='Stop'
$path=(Resolve-Path -LiteralPath $EngineLog).Path
$text=[IO.File]::ReadAllText($path)
$missing=@([regex]::Matches($text,'(?m)^.*Missing geometry "[^"]+" in file "vrv_wreck_[^"]+\.odf".*$'))
if($missing.Count) {
    $missing | Select-Object -First 8 | ForEach-Object {$_.Value}
    throw "$($missing.Count) VRV wreck geometries did not load."
}
'PASS: no missing VRV wreck geometry in engine log.'
