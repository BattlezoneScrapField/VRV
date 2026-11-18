<# The map editor's Save details (src/shared/EditorSave.h): the .des the game's
maps carry reads back as it is written, a map's .inf keeps its other lines and
gains the preview names, and the size classes follow the ground's span. The
game's side (EditorSaveHost.cpp) is checked by build.cmd and in play. #>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-editor-save-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
	$vcvars = $env:VCVARS
	if (-not $vcvars) {
		$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
		$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
		$vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
	}
	foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
		$exe = Join-Path $work 'editorsave.exe'
		$runner = Join-Path $work 'build.cmd'
		[IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/editorsave.obj`" `"$PSScriptRoot/tests/EditorSaveTests.cpp`"`r`n", [Text.Encoding]::ASCII)
		& $env:ComSpec /d /c $runner
		if ($LASTEXITCODE) { throw 'Editor save fixture did not compile.' }
		& $exe
		if ($LASTEXITCODE) { throw 'Editor save fixture failed.' }
	}
	$package = [IO.File]::ReadAllText((Join-Path $PSScriptRoot 'Get-PackageData.ps1'))
	if (-not $package.Contains("'Data/Config/Editor/bzeditor_enter.cfg'")) { throw 'The package does not carry the editor save dialog.' }
	# T-837: CameraReady in the editor queues the engine's CINERACTIVE view,
	# which takes over when the editor closes (no HUD, the game near a turn a
	# second). The picture drives the editor's own camera instead.
	$hostCode = ([IO.File]::ReadAllLines((Join-Path $repo 'src/shared/EditorSaveHost.cpp')) | ForEach-Object { ($_ -split '//', 2)[0] }) -join "`n"
	foreach ($call in @('CameraReady(', 'CameraFinish(', 'SetCameraPosition(', 'CameraObject(')) {
		if ($hostCode.Contains($call)) { throw "EditorSaveHost.cpp calls $call; in the editor that latches the CINERACTIVE view." }
	}
	if (-not $hostCode.Contains('CameraCodeKnown(image)')) { throw 'The picture must check the EDITOR camera code before writing it.' }
	if (-not $hostCode.Contains('LoadName(p.stem)') -or $hostCode.Contains('replace_extension(L"_load.dds")')) { throw 'The loading picture must be <stem>_load.dds.' }
	$orders = [IO.File]::ReadAllText((Join-Path $repo 'src/shared/UnitOrders.cpp'))
	if (-not $orders.Contains('vrv::editorsave::Release();')) { throw 'The mission end must give a running picture''s camera back.' }
	Write-Host 'PASS: editor save metadata and preview names.'
} finally {
	if (Test-Path -LiteralPath $work) { Remove-Item -LiteralPath $work -Recurse -Force }
}
