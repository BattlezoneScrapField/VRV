# Shared immutable build/arm identity helpers for the performance lab.
# SAIHANDOFF XIII Wave III: campaign manifests, run manifests and pair binding
# use one canonical hash for an arm manifest; Run-Abba.ps1 and
# Measure-Map-Perf.ps1 both call these helpers.

$script:VrvPerfArmModules = @(
    'Instant.dll', 'Strategy02.dll', 'VrvPrepare.dll',
    'mpinstant.dll', 'StratCTF.dll', 'deathmatch01.dll'
)

function Get-VrvBytesSha256 {
    param([Parameter(Mandatory)][AllowEmptyCollection()][byte[]]$Bytes)
    $sha = [Security.Cryptography.SHA256]::Create()
    try {
        return ([BitConverter]::ToString($sha.ComputeHash($Bytes))).Replace('-', '')
    } finally { $sha.Dispose() }
}

function Get-VrvTextSha256 {
    param([Parameter(Mandatory)][AllowEmptyString()][string]$Text)
    return Get-VrvBytesSha256 ([Text.Encoding]::UTF8.GetBytes($Text))
}

function Get-VrvFileSha256 {
    param([Parameter(Mandatory)][string]$Path)
    return (Get-FileHash -LiteralPath $Path -Algorithm SHA256).Hash.ToUpperInvariant()
}

function Get-VrvArmManifest {
    <#
    .SYNOPSIS
    Immutable manifest object for one arm directory: label, DLL hashes and
    build manifest hash. Every required mission DLL must exist.
    #>
    [CmdletBinding()]
    param(
        [Parameter(Mandatory)][string]$ArmDir,
        [Parameter(Mandatory)][string]$Label
    )
    $dir = (Resolve-Path -LiteralPath $ArmDir).Path
    $arm = [ordered]@{}
    foreach ($name in $script:VrvPerfArmModules) {
        $path = Join-Path $dir $name
        if (!(Test-Path -LiteralPath $path -PathType Leaf)) {
            throw "Arm DLL missing: $path"
        }
        $arm[$name] = Get-VrvFileSha256 $path
    }
    $buildManifest = Join-Path $dir 'vrv-build-manifest.json'
    $buildHash = if (Test-Path -LiteralPath $buildManifest -PathType Leaf) {
        Get-VrvFileSha256 $buildManifest
    } else { '' }
    return [ordered]@{
        label = $Label
        arm = $arm
        buildManifestSha256 = $buildHash
    }
}

function Get-VrvManifestSha256 {
    <#
    .SYNOPSIS
    Canonical SHA-256 of an arm manifest, byte-identical with the Python
    manifest_identity_sha256() in tools/Summarize-Perf.py.
    #>
    [CmdletBinding()]
    param([Parameter(Mandatory)]$Manifest)
    $label = if ($Manifest -is [hashtable] -or $Manifest -is [Collections.IDictionary]) {
        [string]$Manifest['label']
    } else { [string]$Manifest.label }
    $build = if ($Manifest -is [hashtable] -or $Manifest -is [Collections.IDictionary]) {
        [string]$Manifest['buildManifestSha256']
    } else { [string]$Manifest.buildManifestSha256 }
    $arm = if ($Manifest -is [hashtable] -or $Manifest -is [Collections.IDictionary]) {
        $Manifest['arm']
    } else { $Manifest.arm }
    $lines = [Collections.Generic.List[string]]::new()
    $lines.Add("label=$label")
    $lines.Add("buildManifestSha256=$build")
    $keys = @($arm.Keys | Sort-Object { $_.ToLowerInvariant() })
    foreach ($key in $keys) {
        $value = if ($arm -is [hashtable] -or $arm -is [Collections.IDictionary]) { $arm[$key] } else { $arm.$key }
        $lines.Add(($key.ToLowerInvariant() + '=' + ([string]$value).ToUpperInvariant()))
    }
    return Get-VrvTextSha256 ($lines -join "`n")
}
