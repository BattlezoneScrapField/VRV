# Shared filesystem boundaries for the local two-client experiment.
Set-StrictMode -Version 2

function Get-MpiLabRoot([string]$Repo) {
    [IO.Path]::GetFullPath((Join-Path (Split-Path $Repo -Parent) '.freebuff\vrv-mpi-lab')).TrimEnd('\')
}

function Assert-MpiLabChild([string]$Root, [string]$Path, [switch]$AllowRoot) {
    $fullRoot=[IO.Path]::GetFullPath($Root).TrimEnd('\')
    $full=[IO.Path]::GetFullPath($Path).TrimEnd('\')
    if($fullRoot.Length -le 3 -or
        (-not $full.StartsWith($fullRoot+'\',[StringComparison]::OrdinalIgnoreCase) -and
        -not ($AllowRoot -and $full.Equals($fullRoot,[StringComparison]::OrdinalIgnoreCase)))) {
        throw "Path escaped the owned MPI lab: $full"
    }
    # Check ancestors before traversing or deleting anything.
    for($current=$full; $current; $current=Split-Path $current -Parent) {
        if(Test-Path -LiteralPath $current) {
            $entry=Get-Item -LiteralPath $current -Force
            if($entry.Attributes -band [IO.FileAttributes]::ReparsePoint) { throw "Linked lab path refused: $current" }
        }
        if($current -eq [IO.Path]::GetPathRoot($current)) { break }
    }
    return $full
}

function Read-MpiLabState([string]$Root) {
    $path=Assert-MpiLabChild $Root (Join-Path $Root 'lab.json')
    $state=[IO.File]::ReadAllText($path) | ConvertFrom-Json
    $id=[guid]::Empty
    if($state.Schema -ne 1 -or $state.Kind -ne 'VRV-MPI-Lab' -or
        -not [guid]::TryParse([string]$state.Id,[ref]$id) -or $id -eq [guid]::Empty -or
        -not ([string]$state.Root).Equals([IO.Path]::GetFullPath($Root).TrimEnd('\'),[StringComparison]::OrdinalIgnoreCase) -or
        $state.BoxName -ne 'VRVClientB') { throw 'MPI lab ownership record is invalid.' }
    return $state
}

function Save-MpiLabState([string]$Root, $State) {
    $path=Assert-MpiLabChild $Root (Join-Path $Root 'lab.json')
    $temp=Assert-MpiLabChild $Root (Join-Path $Root 'lab.json.tmp')
    [IO.File]::WriteAllText($temp,($State|ConvertTo-Json -Depth 8)+"`r`n",[Text.UTF8Encoding]::new($false))
    Move-Item -LiteralPath $temp -Destination $path -Force
}

function Set-MpiLabField($State,[string]$Name,$Value) {
    $State | Add-Member -NotePropertyName $Name -NotePropertyValue $Value -Force
}

function Copy-MpiLabTree([string]$Source,[string]$Destination,[string]$Root,[string[]]$ExcludeTop=@()) {
    $sourcePath=[IO.Path]::GetFullPath($Source).TrimEnd('\')
    $destinationPath=Assert-MpiLabChild $Root $Destination
    if(-not (Test-Path -LiteralPath $sourcePath -PathType Container)) { throw "Source folder missing: $sourcePath" }
    if($destinationPath.StartsWith($sourcePath+'\',[StringComparison]::OrdinalIgnoreCase) -or
        $sourcePath.StartsWith($destinationPath+'\',[StringComparison]::OrdinalIgnoreCase) -or $sourcePath -eq $destinationPath) {
        throw 'Copy source and destination must be separate trees.'
    }
    $pending=[Collections.Generic.Stack[string]]::new()
    $pending.Push($sourcePath)
    $count=0; [long]$bytes=0
    while($pending.Count) {
        $dir=$pending.Pop()
        $sourceEntry=Get-Item -LiteralPath $dir -Force
        if($sourceEntry.Attributes -band [IO.FileAttributes]::ReparsePoint) { throw "Linked source refused: $dir" }
        $relative=$dir.Substring($sourcePath.Length).TrimStart('\')
        $target=if($relative) {Join-Path $destinationPath $relative} else {$destinationPath}
        $null=Assert-MpiLabChild $Root $target
        New-Item -ItemType Directory -Path $target -Force | Out-Null
        foreach($entry in Get-ChildItem -LiteralPath $dir -Force) {
            if(-not $relative -and $entry.Name -in $ExcludeTop) {continue}
            if($entry.Attributes -band [IO.FileAttributes]::ReparsePoint) { throw "Linked source refused: $($entry.FullName)" }
            if($entry.PSIsContainer) {$pending.Push($entry.FullName);continue}
            $out=Join-Path $target $entry.Name
            # target and all its ancestors were checked once for this directory.
            # Name comes from a real directory entry, so it is one component.
            $exists=$false
            try {$attributes=[IO.File]::GetAttributes($out);$exists=$true} catch [IO.FileNotFoundException] {} catch [IO.DirectoryNotFoundException] {}
            if($exists -and ($attributes -band ([IO.FileAttributes]::ReparsePoint -bor [IO.FileAttributes]::Directory))) {throw "Linked or non-file copy target refused: $out"}
            $copy=-not $exists
            if($exists) { $old=[IO.FileInfo]::new($out); $copy=$old.Length -ne $entry.Length -or $old.LastWriteTimeUtc -ne $entry.LastWriteTimeUtc }
            if($copy) {
                if($exists) {[IO.File]::SetAttributes($out,[IO.FileAttributes]::Normal)}
                [IO.File]::Copy($entry.FullName,$out,$true);[IO.File]::SetLastWriteTimeUtc($out,$entry.LastWriteTimeUtc)
            }
            ++$count; $bytes+=$entry.Length
        }
    }
    return [pscustomobject]@{Files=$count;Bytes=$bytes}
}

function Remove-MpiLabTree([string]$Root) {
    $null=Read-MpiLabState $Root
    $null=Assert-MpiLabChild $Root $Root -AllowRoot
    # Delete junctions themselves, never their targets. Refuse a linked root
    # above; sandbox-created links *inside* its owned storage can be unlinked.
    $pending=[Collections.Generic.Stack[string]]::new();$pending.Push($Root)
    $directories=[Collections.Generic.List[string]]::new()
    while($pending.Count) {
        $dir=$pending.Pop();$directories.Add($dir)
        $null=Assert-MpiLabChild $Root $dir -AllowRoot
        foreach($entry in Get-ChildItem -LiteralPath $dir -Force) {
            if($entry.Attributes -band [IO.FileAttributes]::ReparsePoint) {
                # Validate the containing directory without following the link.
                $null=Assert-MpiLabChild $Root (Split-Path $entry.FullName -Parent) -AllowRoot
                if($entry.PSIsContainer) {[IO.Directory]::Delete($entry.FullName,$false)} else {[IO.File]::Delete($entry.FullName)}
            } elseif($entry.PSIsContainer) {$pending.Push($entry.FullName)}
            elseif($entry.FullName -ine (Join-Path $Root 'lab.json')) {
                [IO.File]::SetAttributes($entry.FullName,[IO.FileAttributes]::Normal);[IO.File]::Delete($entry.FullName)
            }
        }
    }
    for($i=$directories.Count-1;$i -gt 0;--$i) { [IO.Directory]::Delete($directories[$i],$false) }
    [IO.File]::Delete((Join-Path $Root 'lab.json'))
    [IO.Directory]::Delete($Root,$false)
}

function Get-MpiLabForeignBoxes([string]$Ini) {
    @([regex]::Matches($Ini,'(?m)^\[([^\]\r\n]+)\]') | ForEach-Object {$_.Groups[1].Value} |
        Where-Object {$_ -ne 'GlobalSettings' -and $_ -ne 'VRVClientB' -and $_ -notlike 'UserSettings_*' -and $_ -notlike 'Template*'})
}

function Test-MpiLabServicePath([string]$ImagePath,[string]$Expected) {
    $actual=[Environment]::ExpandEnvironmentVariables($ImagePath.Trim().Trim('"'))
    if($actual.StartsWith('\??\')) {$actual=$actual.Substring(4)}
    try {return [IO.Path]::GetFullPath($actual).Equals([IO.Path]::GetFullPath($Expected),[StringComparison]::OrdinalIgnoreCase)}
    catch {return $false}
}

function New-MpiLabConfig([string]$Template,[string]$Payload,[string]$Workshop) {
    $text=$Template.Replace('@workshop\',$Workshop.TrimEnd('\')+'\')
    foreach($folder in @('VRV','Maps','Catalogue')) {
        $text=$text.Replace(('AddLocalWorkshopDirRecurse("'+$folder+'");'),('AddDirRecurse("'+(Join-Path $Payload $folder)+'");'))
    }
    if($text.Contains('@workshop\') -or $text.Contains('AddLocalWorkshopDirRecurse(')) {throw 'Unresolved Workshop mount in lab config.'}
    return $text
}

function Test-MpiLabHostProcess([string]$Executable,[string]$CommandLine,[string]$Expected,[string]$ConfigName) {
    if(-not (Test-MpiLabServicePath $Executable $Expected)) {return $false}
    return $CommandLine -match ('(?i)(?:^|\s)/config\s+"?'+[regex]::Escape($ConfigName)+'"?(?:\s|$)')
}

function Get-MpiLabHostConfigPath($State) {
    $game=[IO.Path]::GetFullPath($State.PrimaryGameRoot).TrimEnd('\')
    $expectedGame=[IO.Path]::GetFullPath((Join-Path $State.PrimarySteamRoot 'steamapps\common\BZ2R')).TrimEnd('\')
    $name='VRVMPILabA-'+([guid]$State.Id).ToString('N')+'.cfg'
    if($game -ine $expectedGame -or $State.HostConfigName -ne $name) {throw 'Unexpected external host config location or name.'}
    return Assert-MpiLabChild $game (Join-Path $game $name)
}

function Remove-MpiLabHostConfig($State) {
    $target=Get-MpiLabHostConfigPath $State
    if(Test-Path -LiteralPath $target) {
        $entry=Get-Item -LiteralPath $target -Force
        if($entry.PSIsContainer -or (Get-FileHash -LiteralPath $target -Algorithm SHA256).Hash -ne $State.HostConfigSha256) {throw 'Changed host config preserved.'}
        Remove-Item -LiteralPath $target
    }
}
