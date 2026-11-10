[CmdletBinding()]
param()
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$source=Join-Path $repo 'media/colorize.tga'
# The owner's ramp (media\colorize.tga, the BZ1 User Interface colour ramp).
if((Get-FileHash -LiteralPath $source).Hash -ine '646EDF9656606C80317B455283845BF3EB4DD0B15DD3F11689DF89CC3995663F'){throw 'Supplied HUD colorize source changed'}
$family=@(
    @{ Name='colorize'; Size=128 }, @{ Name='colorize_x1_5'; Size=192 },
    @{ Name='colorize_x2_0'; Size=256 }, @{ Name='colorize_x2_5'; Size=320 },
    @{ Name='colorize_x3_0'; Size=384 }, @{ Name='colorize_x3_5'; Size=448 },
    @{ Name='colorize_x4_0'; Size=512 }, @{ Name='colorize_x4_5'; Size=576 },
    @{ Name='colorize_x5_0'; Size=640 }
)
foreach($item in $family) {
    $file=Join-Path $repo ('mod/Data/HUD/'+$item.Name+'.dds')
    if(-not(Test-Path -LiteralPath $file -PathType Leaf)){throw "HUD colorize file is missing: $($item.Name).dds"}
    $bytes=[IO.File]::ReadAllBytes($file)
    if([Text.Encoding]::ASCII.GetString($bytes,0,4) -ne 'DDS '){throw "$($item.Name).dds is not a DDS"}
    $height=[BitConverter]::ToUInt32($bytes,12);$width=[BitConverter]::ToUInt32($bytes,16)
    $fourCC=[Text.Encoding]::ASCII.GetString($bytes,84,4)
    if($width -ne $item.Size -or $height -ne $item.Size){throw "$($item.Name).dds is $($width)x$($height), the game asks $($item.Size)"}
    if($fourCC -ne 'DX10'){throw "$($item.Name).dds has no DX10 header"}
    # DXGI_FORMAT_BC3_UNORM_SRGB, the stock format of the family.
    if([BitConverter]::ToUInt32($bytes,128) -ne 78){throw "$($item.Name).dds is not BC3_UNORM_SRGB"}
}
# Regenerating the family from the source gives the packaged bytes again: the
# files are the source's, not an older ramp or a stale scale.
$fixture=Join-Path ([IO.Path]::GetTempPath()) ('VRV-colorize-test-'+[guid]::NewGuid().ToString('N'))
try {
    & (Join-Path $PSScriptRoot 'New-HudColorize.ps1') -OutDir $fixture | Out-Null
    foreach($item in $family) {
        $a=(Get-FileHash -LiteralPath (Join-Path $repo ('mod/Data/HUD/'+$item.Name+'.dds'))).Hash
        $b=(Get-FileHash -LiteralPath (Join-Path $fixture ($item.Name+'.dds'))).Hash
        if($a -ne $b){throw "$($item.Name).dds differs from the source's build"}
    }
} finally {
    $safe=[IO.Path]::GetFullPath($fixture)
    if((Split-Path $safe -Leaf) -notlike 'VRV-colorize-test-*'){throw 'Unexpected colorize fixture path'}
    if(Test-Path -LiteralPath $safe){Remove-Item -LiteralPath $safe -Recurse -Force}
}
Write-Output 'PASS: nine HUD colorize files, stock names, sizes, DX10 BC3_UNORM_SRGB headers, rebuilt from media/colorize.tga byte for byte.'
