<# T-865: every map's embedded name must match its file name (the 2.0.206 load path). #>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$pyCmd = Get-Command python -ErrorAction SilentlyContinue
$pyExe = if ($pyCmd) { $pyCmd.Source } elseif (Test-Path 'C:\ProgramData\SAI\SAIPEN\python\3.11.9-64\python.exe') { 'C:\ProgramData\SAI\SAIPEN\python\3.11.9-64\python.exe' } else { 'python' }

& $pyExe -I -m unittest discover -s (Join-Path $PSScriptRoot 'tests') -p test_fix_map_pack_names.py
if ($LASTEXITCODE) { throw 'Map name fixer unit tests failed.' }

# The repository copies are the fixed reference bytes.
& $pyExe -I (Join-Path $PSScriptRoot 'Fix-MapPackNames.py') (Join-Path $repo 'mod/Data/Maps')
if ($LASTEXITCODE) { throw 'A repository map embeds another map name.' }

# The owner's native Workshop map pack, when this workspace has it. The pack
# lives outside Git (docs/LICENSING.md), so its absence is not a failure.
$pack = 'V:\___VAC\_BATTLEZONE\___vacuum34\_MAPPACK1\vacuum34_workshop_version'
if (Test-Path -LiteralPath $pack) {
    & $pyExe -I (Join-Path $PSScriptRoot 'Fix-MapPackNames.py') $pack
    if ($LASTEXITCODE) { throw 'The native Workshop map pack embeds another map name.' }
    Write-Output 'PASS: the native Workshop map pack maps embed their own names.'
} else {
    Write-Output 'Skipped: the native Workshop map pack is not on this machine.'
}
Write-Output 'PASS: map pack embedded names (T-865).'
