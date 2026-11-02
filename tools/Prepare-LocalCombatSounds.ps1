$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$cache=Join-Path ([Environment]::GetFolderPath('MyDocuments')) 'My Games/Battlezone Combat Commander/VRV/Announcer'
$source=Join-Path $repo 'sound/amx_ultrakill/ultrakill_sound'
if(-not (Test-Path -LiteralPath $source -PathType Container)){Write-Host 'Local voice source absent; existing game sounds retained.';return}
$prepareArguments=@((Join-Path $PSScriptRoot 'Prepare-Announcer.py'),'--source',(Join-Path $repo 'sound/amx_ultrakill/ultrakill_sound'),'--output',$cache)
$hits=Join-Path $repo 'sound/hitmark'
if(Test-Path -LiteralPath $hits -PathType Container){$prepareArguments+=@('--hitmarks',$hits)}
if(-not (Test-Path -LiteralPath (Join-Path $cache 'folder-mode-v1.txt'))){$prepareArguments+='--use-folders'}
& python @prepareArguments
if($LASTEXITCODE){throw 'Local combat sound preparation failed.'}
[IO.File]::WriteAllText((Join-Path $cache 'folder-mode-v1.txt'),"Folder pools enabled; refresh with vrv_latest_start.bat.`r`n")
