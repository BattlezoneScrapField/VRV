<#
.SYNOPSIS
Writes VRV's Instant Action screens: the main screen (bzshell_instant.cfg)
and its second page, "Computers & Alliances" (bzshell_instant_xo_VRV*.cfg).

.DESCRIPTION
Main screen (replaces the game's Instant Action screen): map list, preview,
description, races, Difficulty / Computer Force / Player Force, VSR mode, AI
plan set, sniper, respawn, scrap bonus and AI Commander. The game fills List, Map,
MapSpecs, MyRaceList and CPURaceList by name, shows Aware12Items or
Aware13Items by the map's Aware_v13 flag, and opens the page the map's .inf
names (ExtraOptions = "<name>" runs bzshell_instant_xo_<name>.cfg) from the
ExtraOptions button, here "Computers & Alliances":

  VRV         maps with one computer base: a note and the hover aces
  VRVffa<N>   FFA maps with N = 2..14 computer bases: races of computers
              #2..#N, the alliance groups of every side and the hover aces

Hover aces (four rows at the bottom of every page 2), for the hostile
computers and, separately, for your side and its allied computers: on/off,
the share of hover craft that are aces, their height, bob, air time, rest,
the enemy range that starts a hover and their lift. Four presets next to
"<< Main Settings" (Light, Medium, Flying, Vets Around) set both at once.
The in-game Esc menu gets the presets and each side's on/off and chance too
(vrv_escape_aces.cfg, shown on the Play page by the escape screen that
New-EscapeMenu.ps1 writes at install), with a button to VRV's own Esc page,
VRV Orders (vrv_escape_orders.cfg): scavenger autonomy, the repair health,
the auto Service Pod interval, the job of new units, stacked groups and
whether units on these jobs talk on the radio, and AutoBuild at Cap (the
producer and which of its build items, with the names of the player's race).

Variables are the ones Instant.dll reads (see src/instant/InstantMission.cpp):
Difficulty, Computer Force and Player Force keep the game's own variables and
mean, in a skirmish, the computers' AI skill, their force and scrap cheat, and
the human starting force. Output: mod\Data\Config\Shell and, for the Esc
menu, mod\Data\Config\Escape.
#>
[CmdletBinding()]
Param(
	[string]$OutDir,
	[string]$EscapeOutDir
)

$ErrorActionPreference = "Stop"
# Read literal data without module auto-loading: a Windows PowerShell child
# of pwsh can inherit module paths that hide Import-PowerShellDataFile.
# The version is shown in the in-game Esc pages so a player can confirm
# which build the running mod loaded.
$vrvVersion = 'dev'
$versionFile = Join-Path (Split-Path $PSScriptRoot -Parent) 'VERSION'
if (Test-Path -LiteralPath $versionFile) { $vrvVersion = (Get-Content -LiteralPath $versionFile -TotalCount 1).Trim() }
$presetAst = [scriptblock]::Create([IO.File]::ReadAllText((Join-Path $PSScriptRoot 'VrvDefaults.psd1'))).Ast
if ($presetAst.EndBlock.Statements.Count -ne 1) { throw 'VrvDefaults.psd1 must contain one literal hashtable.' }
$preset = $presetAst.EndBlock.Statements[0].PipelineElements[0].Expression.SafeGetValue()
if (-not $OutDir) {
	$OutDir = Join-Path (Split-Path $PSScriptRoot -Parent) "mod\Data\Config\Shell"
}
if (-not $EscapeOutDir) {
	$EscapeOutDir = Join-Path (Split-Path $OutDir -Parent) "Escape"
}

# Both screens: the same large window (virtual units; the screen is about
# 840 x 470). The game draws the window title tab and border around it.
$WindowWidth = 790
# T-791: one more settings row (concurrent extractors) on the main screen and
# the same row of room on the computers page.
$WindowHeight = 389
$WindowY = 22
$RowHeight = 12
# Horizontal room between neighbouring buttons (their borders included).
$ButtonGap = 14

# Races a computer can play; the value is the race letter in ASCII.
$Races = @(
	@{ Name = "None";    Value = 0 },
	@{ Name = "ISDF";    Value = 105 },
	@{ Name = "Scion";   Value = 102 },
	@{ Name = "Hadean";  Value = 101 },
	@{ Name = "Cerberi"; Value = 99 }
)

# AI plan sets: the base names of VSR's MPI AIPs (<base><race><team>_<n>.aip).
$AipSets = @(
	@{ Name = "VSR";            Base = "vsr_" },
	@{ Name = "Boxhead Easy";   Base = "vsr_bh_e_new_" },
	@{ Name = "Boxhead Medium"; Base = "vsr_bh_d_new_" },
	@{ Name = "Boxhead Hard";   Base = "vsr_bh_h_new_" },
	@{ Name = "Aegeis 4";       Base = "vsr_lvl4_" },
	@{ Name = "Aegeis 5";       Base = "vsr_lvl5_" },
	@{ Name = "Stock";          Base = "stock_" }
)

# VSR mode buttons, as the MPI shell's (ivar127): starting recycler and list.
$Modes = @(
	@{ Name = "Standard";     Value = 0; Recycler = "ivrecy_vsr";    List = "stratstartingvsr.odf" },
	@{ Name = "Plus";         Value = 1; Recycler = "ivrecy_12svsr"; List = "stratstartingvsr.odf" },
	@{ Name = "Experimental"; Value = 2; Recycler = "ivrecy_12xvsr"; List = "stratstartingvsr.odf" },
	@{ Name = "Stock";        Value = 3; Recycler = "ivrecy_mb";     List = "vsr-stock13stratstarting.odf" }
)

$script:out = $null
function W([string]$Line) { [void]$script:out.AppendLine($Line) }

# Pictures in their own colours (T-802, src\shared\PictureGroup.h): the game
# draws a control's image multiplied by its colour group, and VRV's HUD colours
# tint GROUPICON with the player's look. VRVPICTURE stays white; a page that
# uses it defines it before its controls, as the stock bzgame_scrap.cfg does.
function Write-PictureGroup {
	W "ConfigureInterface()"
	W "{"
	W "`tDefineColorGroup(`"VRVPICTURE`")"
	W "`t{"
	for ($state = 0; $state -lt 4; $state++) {
		W "`t`tForeground($state, 255, 255, 255, 255);"
		W "`t`tBackground($state, 255, 255, 255, 255);"
		W "`t`tGradient($state, 255, 255, 255, 255);"
	}
	W "`t}"
	W "}"
}
function Write-Header([string]$What) {
	W "// ================"
	W "// BATTLEZONE SHELL"
	W "// ================"
	W "//"
	W "// VRV Instant Action: $What"
	W "// Generated by vrv\tools\New-InstantPages.ps1 - edit that script, not this file."
	W "//"
}

# Label text, left aligned.
function Write-Title([string]$Name, [int]$X, [int]$Y, [int]$Width, [string]$Text, [string]$Font = "SMALL", [string]$Var = $null) {
	W "`t`tCreateControl(`"$Name`", `"STATIC`")"
	W "`t`t{"
	W "`t`t`tGeometry(`"LEFT`", `"TOP`");"
	W "`t`t`tPosition($X, $Y);"
	W "`t`t`tSize($Width, $RowHeight);"
	W "`t`t`tStyle(`"TRANSPARENT`");"
	W "`t`t`tFont(`"$Font`");"
	W "`t`t`tJustifyText(`"LEFT`");"
	W "`t`t`tText(`"$Text`");"
	if ($Var) { W "`t`t`tUseVar(`"$Var`");" }
	W "`t`t}"
}

# A radio button on a variable; with Commands it also runs them when chosen.
function Write-Radio([string]$Name, [int]$X, [int]$Y, [int]$Width, [string]$Text, [string]$Var, [int]$Value, [string[]]$Commands = @()) {
	W "`t`tCreateControl(`"$Name`", `"BUTTON`")"
	W "`t`t{"
	W "`t`t`tColorGroup(`"LISTBOX`");"
	W "`t`t`tGeometry(`"LEFT`", `"TOP`");"
	# These arguments describe the whole outer frame. Native borders extend
	# outside Size(), so inset the content to keep every row disjoint.
	W "`t`t`tPosition($($X + 3), $($Y + 3));"
	W "`t`t`tSize($($Width - 6), $($RowHeight - 6));"
	W "`t`t`tBorderSize(3);"
	W "`t`t`tBevelSize(0);"
	W "`t`t`tStyle(`"ROLLOVER`", `"RADIO`", `"OUTLINE`");"
	W "`t`t`tFont(`"TINY`");"
	W "`t`t`tText(`"$Text`");"
	W "`t`t`tCursor(`"Highlight`");"
	W "`t`t`tUseVar(`"$Var`");"
	# The engine reads Value() as an integer: a float literal aborts the game.
	W "`t`t`tValue($Value);"
	if ($Commands.Count -gt 0) { W "`t`t`tNotifyParent(`"Button::Select`", `"Set$Name`");" }
	W "`t`t}"
	if ($Commands.Count -gt 0) {
		W "`t`tOnEvent(`"Set$Name`")"
		W "`t`t{"
		foreach ($c in $Commands) { W "`t`t`tCmd(`"$c`");" }
		W "`t`t}"
	}
}

function Write-Slider([string]$Name, [int]$X, [int]$Y, [int]$Width, [string]$Var) {
	W "`t`tCreateControl(`"$Name`", `"SLIDER`")"
	W "`t`t{"
	W "`t`t`tColorGroup(`"BLACKBLUE`");"
	W "`t`t`tGeometry(`"LEFT`", `"TOP`");"
	W "`t`t`tPosition($X, $Y);"
	W "`t`t`tSize($Width, $RowHeight);"
	W "`t`t`tStyle(`"ROLLOVER`");"
	W "`t`t`tCursor(`"Highlight`");"
	W "`t`t`tUseVar(`"$Var`");"
	W "`t`t}"
}

# One labelled row of radio buttons: Buttons = @(@{ Name; Text; Value; Commands }).
function Write-RadioRow([string]$Prefix, [int]$X, [int]$Y, [int]$LabelWidth, [string]$Label, [string]$Var, $Buttons, [int]$ButtonWidth) {
	Write-Title "${Prefix}Title" $X $Y $LabelWidth $Label
	$bx = $X + $LabelWidth
	foreach ($b in $Buttons) {
		$cmds = if ($b.Commands) { [string[]]$b.Commands } else { [string[]]@() }
		# Borders draw outside the size: keep a clear gap between buttons.
		Write-Radio $b.Name ($bx + 2) $Y ($ButtonWidth - $ButtonGap) $b.Text $Var $b.Value $cmds
		$bx += $ButtonWidth
	}
}

function Write-Window([string]$Title) {
	W "`tCreateControl(`"Instant`", `"WINDOW`")"
	W "`t{"
	W "`t`tGeometry(`"HCENTRE`", `"VCENTRE`");"
	W "`t`tColorGroup(`"MAGENTA`");"
	W "`t`tPosition(0, $WindowY);"
	W "`t`tSize($WindowWidth, $WindowHeight);"
	W "`t`tBorderSize(10);"
	W "`t`tBevelSize(5);"
	W "`t`tTabSize(180, 10);"
	W "`t`tStyle(`"RIGHTTAB`", `"OUTLINE`");"
	W "`t`tTitle(`"$Title`");"
	W "`t`tTitleFont(`"MEDIUM`");"
	W ""
}

# Main and Launch at the top of the screen, as on every shell screen.
function Write-TopButtons([string[]]$BackCommands) {
	foreach ($b in @(@{ Name = "Launch"; Geo = "RIGHT"; X = -20; Text = "Launch" }, @{ Name = "Back"; Geo = "LEFT"; X = 20; Text = "Main" })) {
		W "`tCreateControl(`"$($b.Name)`", `"BUTTON`")"
		W "`t{"
		W "`t`tColorGroup(`"MAGENTA`");"
		W "`t`tGeometry(`"$($b.Geo)`", `"TOP`");"
		W "`t`tPosition($($b.X), 20);"
		W "`t`tSize(139, 0);"
		W "`t`tBorderSize(10);"
		W "`t`tBevelSize(5);"
		W "`t`tText(`"$($b.Text)`");"
		W "`t`tFont(`"MEDIUM`");"
		W "`t`tStyle(`"ROLLOVER`", `"OUTLINE`");"
		W "`t`tCursor(`"Highlight`");"
		W "`t`tNotifyParent(`"Button::Press`", `"$($b.Name)`");"
		W "`t}"
	}
	W ""
	W "`tOnEvent(`"Launch`")"
	W "`t{"
	W "`t`tcmd(`"shell.stopSound mire22_4.wav`");"
	# T-836: the game this starts writes the screen's settings into the
	# profile (InstantMemory.h); a PLAY NOW roll does not set it.
	W "`t`tCmd(`"vrv.ia.pending 1`");"
	W "`t`tCmd(`"shell.instant.goaltype 1`");"
	W "`t`tCmd(`"shell.instant.launch`");"
	W "`t}"
	W "`tOnEvent(`"Back`")"
	W "`t{"
	foreach ($c in $BackCommands) { W "`t`tcmd(`"$c`");" }
	W "`t`tcmd(`"shell.stopSound mire22_4.wav`");"
	W "`t`tFadeOut(`"|ShellInstant`");"
	W "`t`tFadeIn(`"|ShellMain`");"
	W "`t}"
}

function Save-Page([string]$FileName) {
	New-Item -ItemType Directory -Force $OutDir | Out-Null
	$path = Join-Path $OutDir $FileName
	[System.IO.File]::WriteAllText($path, $script:out.ToString().Replace("`r`n", "`n").Replace("`n", "`r`n"), [System.Text.Encoding]::ASCII)
	$script:written += $FileName
}

# --------------------------------------------------------------------------
# Main screen

function Write-RaceList([string]$Prefix, [int]$X, [int]$Width, [string]$Title, [string]$Var) {
	W "`t`t`tCreateControl(`"${Prefix}Title`", `"STATIC`")"
	W "`t`t`t{"
	W "`t`t`t`tGeometry(`"LEFT`", `"TOP`");"
	W "`t`t`t`tPosition($X, 0);"
	W "`t`t`t`tSize($Width, $RowHeight);"
	W "`t`t`t`tStyle(`"TRANSPARENT`");"
	W "`t`t`t`tFont(`"SMALL`");"
	W "`t`t`t`tJustifyText(`"LEFT`");"
	W "`t`t`t`tText(`"$Title`");"
	W "`t`t`t}"
	W "`t`t`tCreateControl(`"${Prefix}Fixed`", `"STATIC`")"
	W "`t`t`t{"
	W "`t`t`t`tGeometry(`"LEFT`", `"TOP`");"
	W "`t`t`t`tPosition($X, 14);"
	W "`t`t`t`tSize($Width, $RowHeight);"
	W "`t`t`t`tStyle(`"TRANSPARENT`");"
	W "`t`t`t`tFont(`"SMALL`");"
	W "`t`t`t`tJustifyText(`"LEFT`");"
	W "`t`t`t`tText(`"`");"
	W "`t`t`t}"
	W "`t`t`tCreateControl(`"${Prefix}List`", `"LISTBOX`")"
	W "`t`t`t{"
	W "`t`t`t`tColorGroup(`"LISTBOX`");"
	W "`t`t`t`tGeometry(`"LEFT`", `"TOP`");"
	W "`t`t`t`tPosition($X, 14);"
	W "`t`t`t`tSize($Width, 55);"
	W "`t`t`t`tCellSize($($Width - 10), 11);"
	W "`t`t`t`tBorderSize(5);"
	W "`t`t`t`tBevelSize(2);"
	W "`t`t`t`tStyle(`"OUTLINE`");"
	W "`t`t`t`tCursor(`"Highlight`");"
	W "`t`t`t`tFont(`"TINY`");"
	W "`t`t`t`tStyle(`"VSLIDER`");"
	W "`t`t`t`tUseVar(`"$Var`");"
	W "`t`t`t}"
}

function Write-MainPage([string]$FileName) {
	$script:out = [System.Text.StringBuilder]::new()
	Write-Header "the Instant Action screen"
	# options.instant.bool21 (Computer Scrap) takes 0..4; a bool variable's
	# own range would clamp it to 0..1.
	W "ConfigureVarSys()"
	W "{"
	W "`tSetIntegerRange(`"options.instant.bool21`", 0, 4);"
	# Health and ammo multipliers hold tens of percent (10..20 = 100%..200%),
	# the slider's own unit; the extractor switch is an Off/On integer.
	foreach ($key in @('doublehp', 'doubleammo')) {
		W "`tCreateInteger(`"vrv.match.$key`", 10);"
		W "`tSetIntegerRange(`"vrv.match.$key`", 10, 20);"
	}
	W "`tCreateInteger(`"vrv.match.concurrentextractor`", 0);"
	W "`tSetIntegerRange(`"vrv.match.concurrentextractor`", 0, 1);"
	# T-739: Enhance AI weapons, Off by default (computers start on stock weapons).
	W "`tCreateInteger(`"vrv.match.enhanceaiweapons`", 0);"
	W "`tSetIntegerRange(`"vrv.match.enhanceaiweapons`", 0, 1);"
	# T-836: 1 from Launch until the game it starts has remembered the screen.
	W "`tCreateInteger(`"vrv.ia.pending`", 0);"
	W "}"
	W ""
	W "CreateControl(`"ShellInstant`", `"WINDOW`")"
	W "{"
	W "`tGeometry(`"PARENTWIDTH`", `"PARENTHEIGHT`");"
	W "`tStyle(`"TRANSPARENT`", `"INERT`");"
	W ""
	Write-Window "Instant Action"

	# Left column: maps, preview, description.
	$leftWidth = 270
	W "`t`tCreateControl(`"List`", `"LISTBOX`")"
	W "`t`t{"
	W "`t`t`tColorGroup(`"LISTBOX`");"
	W "`t`t`tGeometry(`"LEFT`", `"TOP`");"
	W "`t`t`tPosition(0, 0);"
	W "`t`t`tSize($leftWidth, 182);"
	W "`t`t`tCellSize($($leftWidth - 10), 12);"
	W "`t`t`tBorderSize(5);"
	W "`t`t`tBevelSize(3);"
	W "`t`t`tFont(`"TINY`");"
	W "`t`t`tNotifyParent(`"ListBox::DblClick`", `"Launch`");"
	W "`t`t`tUseVar(`"shell.instant.name`");"
	W "`t`t`tNotifyParent(`"ListBox::SelChange`", `"FillData`");"
	W "`t`t`tStyle(`"VSLIDER`");"
	W "`t`t`tCursor(`"Highlight`");"
	W "`t`t}"
	W "`t`tOnEvent(`"Launch`")"
	W "`t`t{"
	W "`t`t`tcmd(`"shell.stopSound mire22_4.wav`");"
	W "`t`t`tCmd(`"vrv.ia.pending 1`");"
	W "`t`t`tCmd(`"shell.instant.goaltype 1`");"
	W "`t`t`tCmd(`"shell.instant.launch`");"
	W "`t`t}"
	W "`t`tOnEvent(`"FillData`")"
	W "`t`t{"
	W "`t`t`tcmd(`"shell.instant.loadDataSelChanged`");"
	W "`t`t}"
	W "`t`tCreateControl(`"Map`", `"STATIC`")"
	W "`t`t{"
	W "`t`t`tColorGroup(`"WHITE`");"
	W "`t`t`tGeometry(`"LEFT`", `"TOP`");"
	W "`t`t`tPosition(0, 192);"
	W "`t`t`tSize(128, 128);"
	W "`t`t}"
	# T-1019: Random Map button directly below the minimap preview (native MenuKeys.cpp picks from List).
	W "`t`tCreateControl(`"RandomMap`", `"BUTTON`")"
	W "`t`t{"
	W "`t`t`tColorGroup(`"LISTBOX`");"
	W "`t`t`tGeometry(`"LEFT`", `"TOP`");"
	W "`t`t`tPosition(3, 326);"
	W "`t`t`tSize(122, 12);"
	W "`t`t`tBorderSize(3);"
	W "`t`t`tBevelSize(0);"
	W "`t`t`tStyle(`"ROLLOVER`", `"OUTLINE`");"
	W "`t`t`tFont(`"TINY`");"
	W "`t`t`tText(`"Random Map`");"
	W "`t`t`tCursor(`"Highlight`");"
	W "`t`t`tNotifyParent(`"Button::Press`", `"RandomMap`");"
	W "`t`t}"
	W "`t`tOnEvent(`"RandomMap`")"
	W "`t`t{"
	W "`t`t}"
	W "`t`tCreateControl(`"MapSpecs`", `"LISTBOX`")"
	W "`t`t{"
	W "`t`t`tColorGroup(`"BACKGROUND`");"
	W "`t`t`tGeometry(`"LEFT`", `"TOP`");"
	W "`t`t`tPosition(134, 192);"
	W "`t`t`tSize($($leftWidth - 134), 152);"
	W "`t`t`tCellSize($($leftWidth - 144), 11);"
	W "`t`t`tBorderSize(5);"
	W "`t`t`tBevelSize(3);"
	W "`t`t`tFont(`"TINY`");"
	W "`t`t`tStyle(`"NOSELECTION`");"
	W "`t`t`tStyle(`"VSLIDER`");"
	W "`t`t`tItemConfig()"
	W "`t`t`t{"
	W "`t`t`t`tStyle(`"TRANSPARENT`");"
	W "`t`t`t}"
	W "`t`t}"
	W ""

	# Right part: races and the button to page 2 (the game finds them in
	# Aware13Items), then the settings.
	$x0 = $leftWidth + 16
	$rightWidth = $WindowWidth - 20 - $x0
	$half = [int](($rightWidth - 12) / 2)
	W "`t`tCreateControl(`"Aware13Items`", `"STATIC`")"
	W "`t`t{"
	W "`t`t`tGeometry(`"LEFT`", `"TOP`");"
	W "`t`t`tPosition($x0, 0);"
	W "`t`t`tSize($rightWidth, 98);"
	W "`t`t`tStyle(`"TRANSPARENT`");"
	Write-RaceList "MyRace" 0 $half "Your Race:" "options.instant.myraceidx"
	Write-RaceList "CPURace" ($half + 12) $half "Computer #1 Race:" "options.instant.hisraceidx"
	W "`t`t`tCreateControl(`"ExtraOptions`", `"BUTTON`")"
	W "`t`t`t{"
	W "`t`t`t`tColorGroup(`"LISTBOX`");"
	W "`t`t`t`tGeometry(`"LEFT`", `"TOP`");"
	W "`t`t`t`tPosition(0, 80);"
	W "`t`t`t`tSize($rightWidth, $RowHeight);"
	W "`t`t`t`tBorderSize(3);"
	W "`t`t`t`tBevelSize(3);"
	W "`t`t`t`tStyle(`"ROLLOVER`", `"OUTLINE`");"
	W "`t`t`t`tFont(`"TINY`");"
	W "`t`t`t`tText(`"Computers, Alliances & Hover Aces  (more computers on FFA maps) >>`");"
	W "`t`t`t`tCursor(`"Highlight`");"
	W "`t`t`t`tNotifyParent(`"Button::Press`", `"OpenExtras`");"
	W "`t`t`t}"
	W "`t`t`tOnEvent(`"OpenExtras`")"
	W "`t`t`t{"
	W "`t`t`t`tcmd(`"shell.instant.openextras`");"
	W "`t`t`t}"
	W "`t`t}"
	W ""

	# One grid for every row of settings: 17-unit rows start at 102, below
	# the race lists and their "Computers, Alliances & Hover Aces" button,
	# which ends at 95. A row's frame is exactly its 12 units (Write-Radio
	# insets the size by its 3-unit border on each side), so no two rows
	# touch (the owner: buttons in a sprawl, some on top of others, T-798).
	$label = 118
	$step = 17
	$y = 102
	$three = [int](($rightWidth - $label) / 3)
	$four = [int](($rightWidth - $label) / 4)
	Write-RadioRow "Difficulty" $x0 $y $label "Difficulty:" "shell.instant.difficulty" @(
		@{ Name = "Easy"; Text = "Easy"; Value = 0 }, @{ Name = "Medium"; Text = "Medium"; Value = 1 }, @{ Name = "Hard"; Text = "Hard"; Value = 2 }) $three
	$y += $step
	Write-RadioRow "Computer" $x0 $y $label "Computer Force:" "shell.instant.computerforce" @(
		@{ Name = "CPUSmall"; Text = "Small"; Value = 0 }, @{ Name = "CPUMedium"; Text = "Medium"; Value = 1 }, @{ Name = "CPULarge"; Text = "Large"; Value = 2 }) $three
	$y += $step
	# Computer Scrap: the computers' income, apart from their force
	# (Instant.dll: CpuTactics::ScrapPerMinute). 0 is None, the default.
	$five = [int](($rightWidth - $label) / 5)
	Write-RadioRow "CPUScrap" $x0 $y $label "Computer Scrap:" "options.instant.bool21" @(
		@{ Name = "CPUScrapNone"; Text = "None"; Value = 0 }, @{ Name = "CPUScrapLow"; Text = "Low"; Value = 1 },
		@{ Name = "CPUScrapNormal"; Text = "Normal"; Value = 2 }, @{ Name = "CPUScrapHigh"; Text = "High"; Value = 3 },
		@{ Name = "CPUScrapMax"; Text = "Max"; Value = 4 }) $five
	$y += $step
	Write-RadioRow "Player" $x0 $y $label "Player Force:" "shell.instant.playerforce" @(
		@{ Name = "PlayerSmall"; Text = "Small"; Value = 0 }, @{ Name = "PlayerMedium"; Text = "Large"; Value = 1 }, @{ Name = "PlayerLarge"; Text = "Huge"; Value = 2 }) $three
	$y += $step

	$modeButtons = @($Modes | ForEach-Object {
		@{ Name = "Mode$($_.Name)"; Text = $_.Name; Value = $_.Value; Commands = @("options.instant.string1 $($_.Recycler)", "options.instant.string3 $($_.List)") } })
	Write-RadioRow "Mode" $x0 $y $label "VSR Mode:" "options.instant.int29" $modeButtons $four
	$y += $step

	$aipButtons = @()
	for ($i = 0; $i -lt $AipSets.Count; $i++) {
		$aipButtons += @{ Name = "Aip$i"; Text = $AipSets[$i].Name; Value = $i; Commands = @("options.instant.string0 $($AipSets[$i].Base)") }
	}
	# Three per row, so the longer names fit with gaps between them.
	for ($first = 0; $first -lt $aipButtons.Count; $first += 3) {
		$last = [Math]::Min($first + 2, $aipButtons.Count - 1)
		$title = if ($first -eq 0) { "AI Plans:" } else { "" }
		Write-RadioRow "AipRow$first" $x0 $y $label $title "options.instant.int30" $aipButtons[$first..$last] $three
		$y += $step
	}

	Write-RadioRow "Sniper" $x0 $y $label "Sniper:" "options.instant.int28" @(
		@{ Name = "SniperOff"; Text = "Off"; Value = 2 }, @{ Name = "SniperStart"; Text = "Start"; Value = 0 }, @{ Name = "SniperRespawn"; Text = "Respawn"; Value = 1 }) $three
	$y += $step
	Write-RadioRow "Respawn" $x0 $y $label "Your Respawn:" "options.instant.bool0" @(
		@{ Name = "RespawnOff"; Text = "Off"; Value = 0 }, @{ Name = "RespawnOn"; Text = "On"; Value = 1 }) $three
	$y += $step
	Write-RadioRow "Scrap" $x0 $y $label "Scrap Bonus:" "options.instant.int5" @(
		@{ Name = "Scrap0"; Text = "None"; Value = 0 }, @{ Name = "Scrap1"; Text = "+1"; Value = 1 }, @{ Name = "Scrap2"; Text = "+2"; Value = 2 }, @{ Name = "Scrap3"; Text = "+3"; Value = 3 }) $four
	$y += $step
	# Health and ammo multipliers (T-791): a slider over 100..200% in ten-percent
	# steps, 100% by default. The variable is the slider's own unit, tens of
	# percent, so the label prints it as <value>0%.
	foreach ($stat in @(@('DoubleHP', 'Health:', 'doublehp'), @('DoubleAmmo', 'Ammo:', 'doubleammo'))) {
		Write-Title "$($stat[0])Title" $x0 $y $label "$($stat[1]) %d0%%" "SMALL" "vrv.match.$($stat[2])"
		Write-Slider "$($stat[0])Slider" ($x0 + $label + 2) $y ($three * 2 + $ButtonGap) "vrv.match.$($stat[2])"
		$y += $step
	}
	# Concurrent scrap (ParallelScrap.h, T-791): every scavenger pool pays its
	# own share into the team's scrap at the same time, instead of waiting for
	# the scrap bar to reach its segment. Off by default. The label keeps the
	# column and the button grid of the rows above it.
	Write-RadioRow "ConcurrentExtractor" $x0 $y $label "Concurrent scrap:" "vrv.match.concurrentextractor" @(
		@{ Name = "ConcurrentExtractorOff"; Text = "Off"; Value = 0 }, @{ Name = "ConcurrentExtractorOn"; Text = "On"; Value = 1 }) $three
	$y += $step
	# AI_Unit's AI Commander: each computer team gets a named commander.
	Write-RadioRow "AiCommander" $x0 $y $label "AI Commander:" "options.instant.bool3" @(
		@{ Name = "AiCommanderOff"; Text = "Off"; Value = 0 }, @{ Name = "AiCommanderOn"; Text = "On"; Value = 1 }) $three
	$y += $step
	# Enhance AI weapons (AiDispatch.h, T-739): the old random starting weapon
	# upgrades of the computers' craft and turrets. Off by default: they start
	# with the player's stock weapons and earn upgrades in play. A starting
	# value of the game, not an Esc page switch (the owner, 08.11.2026).
	Write-RadioRow "EnhanceAiWeapons" $x0 $y $label "Enhance AI weapons:" "vrv.match.enhanceaiweapons" @(
		@{ Name = "EnhanceAiWeaponsOff"; Text = "Off"; Value = 0 }, @{ Name = "EnhanceAiWeaponsOn"; Text = "On"; Value = 1 }) $three
	$y += $step

	# Old (1.2) maps only: the game mode, always commander.
	W "`t`tCreateControl(`"Aware12Items`", `"STATIC`")"
	W "`t`t{"
	W "`t`t`tGeometry(`"LEFT`", `"TOP`");"
	W "`t`t`tPosition($x0, $y);"
	W "`t`t`tSize($rightWidth, $RowHeight);"
	W "`t`t`tStyle(`"TRANSPARENT`");"
	Write-Title "Mode" 0 0 $label "Game Mode:"
	# The owner: pilot mode is not supported, every game is a commander game.
	Write-Title "ModeCommander" ($label + 2) 0 ($three * 2) "Commander"
	W "`t`t}"

	W "`t} // end of Instant window"
	W ""
	Write-TopButtons @()
	W "`tOnEvent(`"Control::StartFadeInSelf`")"
	W "`t{"
	W "`t`tDeactivate(`"|ShellMain`");"
	W "`t`tDeactivate(`"|InstantDeBrief`");"
	W "`t`tDeactivate(`"|InstantDeBrief2`");"
	W "`t`tDeactivate(`"|ShellSingle`");"
	W "`t`tDeactivate(`"|ShellMulti`");"
	W "`t`tDeactivate(`"|ShellMultiEnd`");"
	W "`t`tCmd(`"shell.instant.load`");"
	W "`t`tcmd(`"shell.instant.loadData`");"
	foreach ($setting in @($preset.InstantShell.Keys | Sort-Object)) {
		W "`t`tCmd(`"shell.instant.$setting $($preset.InstantShell[$setting])`");"
	}
	# T-836: the settings of the last Instant Action launch over the defaults
	# above (InstantMemory.h). The item carries a placeholder, so Exec always
	# finds the file; a profile's own copy and the menu's mount come first.
	W "`t`tExec(`"vrv_instant_values.cfg`");"
	W "`t}"
	W "`tOnEvent(`"Control::ActivateSelf`")"
	W "`t{"
	W "`t`tDeactivate(`"|ShellMain`");"
	W "`t`tDeactivate(`"|InstantDeBrief`");"
	W "`t`tDeactivate(`"|InstantDeBrief2`");"
	W "`t`tDeactivate(`"|ShellSingle`");"
	W "`t`tDeactivate(`"|ShellMulti`");"
	W "`t`tDeactivate(`"|ShellMultiEnd`");"
	W "`t`tcmd(`"shell.backgroundSound mire22_4.wav`");"
	W "`t`tcmd(`"shell.background instant.tga BackStarField.tga`");"
	W "`t}"
	W "}"
	Save-Page $FileName
}

# --------------------------------------------------------------------------
# Page 2: Computers & Alliances. NumCpus = the map's computer bases.

# Radio buttons need integer variables. Computers #11..#14 take the integer
# slots that the map .inf no longer uses (capacity and the AIP-0 timer moved
# to float0/float1); keep this list equal to kExtraRaceInts in Instant.dll.
$ExtraRaceInts = @(4, 6, 27, 31)

function Get-CpuRaceVar([int]$Computer) {
	if ($Computer -ge 11) { return "options.instant.int$($ExtraRaceInts[$Computer - 11])" }
	return "options.instant.int$(5 + $Computer)"
}

function Get-AllianceGroupVar([int]$Computer) {
	if ($Computer -ge 11) { return "options.instant.int$($Computer - 11)" }
	return "options.instant.int$(16 + $Computer)"
}

# Hover aces (src/shared/HoverAces.cpp): some hover craft fly like veteran
# pilots. Two groups with their own settings: the hostile computers
# (options.instant.bool4..bool11) and the human side with its allied
# computers (bool12..bool19). The shell's bool slots are integer variables,
# and every integer slot is taken. Keep the order, the ranges and the
# defaults equal to kOPTION in HoverAces.cpp and the .inf defaults in
# New-SkirmishMaps.ps1. On is a pair of radio buttons, the others are
# sliders whose label shows the value.
$HoverGroups = @(
	@{ Prefix = "Hover"; Label = "Enemy Aces:"; FirstBool = 4 },
	@{ Prefix = "Ally";  Label = "Ally Aces:";  FirstBool = 12 }
)
$HoverOptions = @(
	@{ Name = "On";     Min = 0;  Max = 1;   Default = 1;   Label = "" },
	@{ Name = "Chance"; Min = 0;  Max = 100; Default = 30;  Label = "Chance %d%%" },
	@{ Name = "Height"; Min = 4;  Max = 30;  Default = 12;  Label = "Height %d m" },
	@{ Name = "Bob";    Min = 0;  Max = 6;   Default = 2;   Label = "Bob +-%d m" },
	@{ Name = "Air";    Min = 2;  Max = 60;  Default = 11;  Label = "Air time %d s" },
	@{ Name = "Rest";   Min = 0;  Max = 30;  Default = 4;   Label = "Rest %d s" },
	@{ Name = "Range";  Min = 50; Max = 500; Default = 220; Label = "Range %d m" },
	@{ Name = "Lift";   Min = 2;  Max = 12;  Default = 6;   Label = "Lift %d m/s" }
)
# Presets, in the bottom row next to "<< Main Settings": one press switches
# both groups on and sets all their values, from rare and low to veterans
# everywhere. Values in $HoverOptions order (On, Chance, Height, Bob, Air,
# Rest, Range, Lift); Flying is the default (kOPTION in HoverAces.cpp).
$HoverPresets = @(
	@{ Name = "Light";  Text = "Light 5%";        Values = @(1, 5, 8, 1, 7, 7, 180, 4) },
	@{ Name = "Medium"; Text = "Medium 12%";      Values = @(1, 12, 10, 2, 9, 5, 200, 5) },
	@{ Name = "Flying"; Text = "Flying 30%";      Values = @(1, 30, 12, 2, 11, 4, 220, 6) },
	@{ Name = "Vets";   Text = "Vets Around 60%"; Values = @(1, 60, 16, 3, 14, 3, 260, 8) }
)
$PresetX = 296
$PresetStep = 118

# Two rows of four per group at the bottom of page 2, above "<< Main
# Settings": the hostile computers, then the allies.
$HoverRowY = @(286, 304, 322, 340)
$HoverCellWidth = 192

function Get-HoverVar([int]$Group, [int]$Option) { return "options.instant.bool$($HoverGroups[$Group].FirstBool + $Option)" }

function Write-HoverSection {
	for ($g = 0; $g -lt $HoverGroups.Count; $g++) {
		$p = $HoverGroups[$g].Prefix
		for ($i = 0; $i -lt $HoverOptions.Count; $i++) {
			$o = $HoverOptions[$i]
			$x = $HoverCellWidth * ($i % 4)
			$y = $HoverRowY[2 * $g + [Math]::Floor($i / 4)]
			$var = Get-HoverVar $g $i
			if ($o.Name -eq "On") {
				Write-Title "${p}OnTitle" $x $y 86 $HoverGroups[$g].Label
				Write-Radio "${p}Off" ($x + 88) $y (52 - $ButtonGap) "Off" $var 0
				Write-Radio "${p}On" ($x + 140) $y (52 - $ButtonGap) "On" $var 1
			} else {
				Write-Title "$p$($o.Name)Value" $x $y 86 $o.Label "TINY" $var
				Write-Slider "$p$($o.Name)Slider" ($x + 88) $y 96 $var
			}
		}
	}
}

function Write-HoverPresets {
	W "`t`tCreateControl(`"PresetTitle`", `"STATIC`")"
	W "`t`t{"
	W "`t`t`tGeometry(`"LEFT`", `"BOTTOM`");"
	W "`t`t`tPosition($($PresetX - 82), 0);"
	W "`t`t`tSize(80, $RowHeight);"
	W "`t`t`tStyle(`"TRANSPARENT`");"
	W "`t`t`tFont(`"SMALL`");"
	W "`t`t`tJustifyText(`"LEFT`");"
	W "`t`t`tText(`"Ace presets:`");"
	W "`t`t}"
	for ($p = 0; $p -lt $HoverPresets.Count; $p++) {
		$preset = $HoverPresets[$p]
		W "`t`tCreateControl(`"Preset$($preset.Name)`", `"BUTTON`")"
		W "`t`t{"
		W "`t`t`tColorGroup(`"LISTBOX`");"
		W "`t`t`tGeometry(`"LEFT`", `"BOTTOM`");"
		W "`t`t`tPosition($($PresetX + $PresetStep * $p), 0);"
		W "`t`t`tSize($($PresetStep - $ButtonGap), $RowHeight);"
		W "`t`t`tBorderSize(3);"
		W "`t`t`tBevelSize(3);"
		W "`t`t`tStyle(`"ROLLOVER`", `"OUTLINE`");"
		W "`t`t`tFont(`"TINY`");"
		W "`t`t`tText(`"$($preset.Text)`");"
		W "`t`t`tCursor(`"Highlight`");"
		W "`t`t`tNotifyParent(`"Button::Press`", `"SetPreset$($preset.Name)`");"
		W "`t`t}"
		W "`t`tOnEvent(`"SetPreset$($preset.Name)`")"
		W "`t`t{"
		for ($g = 0; $g -lt $HoverGroups.Count; $g++) {
			for ($i = 0; $i -lt $HoverOptions.Count; $i++) {
				W "`t`t`tCmd(`"$(Get-HoverVar $g $i) $($preset.Values[$i])`");"
			}
		}
		W "`t`t}"
	}
}

function Write-TeamsPage([string]$FileName, [int]$NumCpus) {
	$script:out = [System.Text.StringBuilder]::new()
	Write-Header "page 2, computers, alliances and hover aces ($NumCpus computer base(s) on this map)"
	W "ConfigureVarSys()"
	W "{"
	if ($NumCpus -ge 2) {
		foreach ($row in 0..$NumCpus) {
			$groupVar = Get-AllianceGroupVar $row
			W "`tSetIntegerRange(`"$groupVar`", 1, $($NumCpus + 1));"
		}
	}
	for ($g = 0; $g -lt $HoverGroups.Count; $g++) {
		for ($i = 0; $i -lt $HoverOptions.Count; $i++) {
			W "`tSetIntegerRange(`"$(Get-HoverVar $g $i)`", $($HoverOptions[$i].Min), $($HoverOptions[$i].Max));"
		}
	}
	W "}"
	W ""
	W "CreateControl(`"ExtraOptions`", `"WINDOW`")"
	W "{"
	W "`tGeometry(`"PARENTWIDTH`", `"PARENTHEIGHT`");"
	W "`tStyle(`"TRANSPARENT`", `"INERT`");"
	W ""
	Write-Window "Computers & Alliances"

	if ($NumCpus -lt 2) {
		Write-Title "Note1" 0 0 760 "This map has one computer base: computer #1 (its race is on the main screen) plays alone."
		Write-Title "Note2" 0 16 760 "More computers and alliance groups are set here on FFA maps." "TINY"
		Write-Title "AcesNote" 0 ($HoverRowY[0] - 20) 760 "Hover aces rise into the air in a fight like veteran pilots. Enemy: hostile computers. Ally: your side's craft (never the one you fly) and allied computers." "TINY"
	} else {
		Write-Title "RaceTitle" 0 0 450 "Race ($NumCpus computer bases; computer #1's race is on the main screen)"
		Write-Title "GroupTitle" 520 0 250 "Alliance group (same group = allies)"
		# The last row (its button borders included) ends above the hover aces.
		$rowStep = [Math]::Min(26, [Math]::Floor(($HoverRowY[0] - 4 - 22 - 15) / $NumCpus))
		foreach ($row in 0..$NumCpus) {
			$y = 22 + $rowStep * $row
			$name = if ($row -eq 0) { "You" } else { "Computer #$row" }
			Write-Title "Row${row}Label" 0 $y 90 $name
			if ($row -ge 2) {
				$var = Get-CpuRaceVar $row
				$x = 92
				foreach ($r in $Races) {
					Write-Radio "Row${row}Race$($r.Name)" $x $y (84 - $ButtonGap) $r.Name $var $r.Value
					$x += 84
				}
			}
			$groupVar = Get-AllianceGroupVar $row
			Write-Title "Row${row}Group" 520 $y 70 "Group %d" "TINY" $groupVar
			Write-Slider "Row${row}GroupSlider" 590 $y 180 $groupVar
		}
	}
	Write-HoverSection
	Write-HoverPresets

	# Back to the main screen.
	W "`t`tCreateControl(`"CloseExtraOptions`", `"BUTTON`")"
	W "`t`t{"
	W "`t`t`tColorGroup(`"LISTBOX`");"
	W "`t`t`tGeometry(`"LEFT`", `"BOTTOM`");"
	W "`t`t`tPosition(0, 0);"
	W "`t`t`tSize(200, $RowHeight);"
	W "`t`t`tBorderSize(3);"
	W "`t`t`tBevelSize(3);"
	W "`t`t`tStyle(`"ROLLOVER`", `"OUTLINE`");"
	W "`t`t`tFont(`"TINY`");"
	W "`t`t`tText(`"<< Main Settings`");"
	W "`t`t`tCursor(`"Highlight`");"
	W "`t`t`tNotifyParent(`"Button::Press`", `"CloseExtras`");"
	W "`t`t}"
	W "`t`tOnEvent(`"CloseExtras`")"
	W "`t`t{"
	W "`t`t`tcmd(`"shell.instant.closeextras`");"
	W "`t`t}"
	W "`t} // end of Instant window"
	W ""
	Write-TopButtons @("shell.instant.closeextras_2main")
	W "`tOnEvent(`"Control::ActivateSelf`")"
	W "`t{"
	W "`t`tcmd(`"shell.backgroundSound mire22_4.wav`");"
	W "`t`tcmd(`"shell.background instant.tga BackStarField.tga`");"
	W "`t`tCmd(`"shell.instant.load`");"
	W "`t}"
	W "}"
	Save-Page $FileName
}

# --------------------------------------------------------------------------

# Start clean: page sets of earlier versions are no longer referenced.
if (Test-Path $OutDir) {
	Get-ChildItem $OutDir -Filter "bzshell_instant_xo_VRV*.cfg" | Remove-Item -Force
}
$script:written = @()

# --------------------------------------------------------------------------
# Hover aces in the game's Esc menu (Instant Action, changed while the game
# runs; Instant.dll looks once a second). A window the size of the Play page
# (bzescape_play.cfg: 760 x 345, centred), shown with it: the escape screen
# that New-EscapeMenu.ps1 writes at install runs this file and fades the
# window in and out with the Play tab. Its rows sit in the Play page's empty
# lower left, under "3rd person laser sight" (the in-game page has no
# language selection there), styled like the page's own rows.

function Write-EscapeAces([string]$Path) {
	$script:out = [System.Text.StringBuilder]::new()
	W "// ========================"
	W "// BATTLEZONE ESCAPE SCREEN"
	W "// ========================"
	W "//"
	W "// VRV: hover aces on the Play page of the in-game Esc menu (Instant Action)."
	W "// Generated by vrv\tools\New-InstantPages.ps1 - edit that script, not this file."
	W "//"
	W "Exec(`"vrv_heal_vars.cfg`");"
	W "ConfigureVarSys()"
	W "{"
	for ($g = 0; $g -lt $HoverGroups.Count; $g++) {
		for ($i = 0; $i -lt $HoverOptions.Count; $i++) {
			W "`tSetIntegerRange(`"$(Get-HoverVar $g $i)`", $($HoverOptions[$i].Min), $($HoverOptions[$i].Max));"
		}
	}
	W "}"
	W ""
	W "CreateControl(`"VrvEscapeAces`", `"WINDOW`")"
	W "{"
	W "`tGeometry(`"HCENTRE`", `"VCENTRE`");"
	W "`tPosition(0, 0);"
	W "`tSize(760, 345);"
	W "`tStyle(`"TRANSPARENT`", `"INERT`");"
	W ""
	W "`tCreateControl(`"Aces`", `"WINDOW`")"
	W "`t{"
	W "`t`tPosition(50, 230);"
	W "`t`tSize(320, 115);"
	W "`t`tStyle(`"TRANSPARENT`", `"INERT`");"
	$title = {
		param([string]$Name, [int]$Y, [string]$Text, [string]$Var)
		W "`t`tCreateControl(`"$Name`", `"STATIC`")"
		W "`t`t{"
		W "`t`t`tPosition(0, $Y);"
		W "`t`t`tSize(320, 8);"
		W "`t`t`tFont(`"Small`");"
		W "`t`t`tJustifyText(`"LEFT`");"
		W "`t`t`tText(`"$Text`");"
		if ($Var) { W "`t`t`tUseVar(`"$Var`");" }
		W "`t`t`tStyle(`"TRANSPARENT`");"
		W "`t`t}"
	}
	$button = {
		param([string]$Name, [int]$X, [int]$Y, [string]$Text, [string]$Var, [int]$Value, [string]$Event)
		W "`t`tCreateControl(`"$Name`", `"BUTTON`")"
		W "`t`t{"
		W "`t`t`tColorGroup(`"LISTBOX`");"
		W "`t`t`tPosition($X, $Y);"
		W "`t`t`tSize(65, 4);"
		W "`t`t`tBorderSize(4);"
		W "`t`t`tBevelSize(2);"
		if ($Var) { W "`t`t`tStyle(`"ROLLOVER`", `"RADIO`", `"OUTLINE`");" } else { W "`t`t`tStyle(`"ROLLOVER`", `"OUTLINE`");" }
		W "`t`t`tFont(`"TINY`");"
		W "`t`t`tText(`"$Text`");"
		W "`t`t`tCursor(`"Highlight`");"
		if ($Var) {
			W "`t`t`tUseVar(`"$Var`");"
			W "`t`t`tValue($Value);"
		} else {
			W "`t`t`tNotifyParent(`"Button::Press`", `"$Event`");"
		}
		W "`t`t}"
	}

	& $title "PresetTitle" 0 "Hover aces (Instant Action, live):" $null
	# VRV's own page of unit orders settings, in place of the Play page.
	for ($p = 0; $p -lt $HoverPresets.Count; $p++) {
		$preset = $HoverPresets[$p]
		$short = if ($preset.Name -eq "Vets") { "Vets $($preset.Values[1])%" } else { $preset.Text }
		& $button "Preset$($preset.Name)" (5 + 80 * $p) 16 $short $null 0 "SetPreset$($preset.Name)"
		W "`t`tOnEvent(`"SetPreset$($preset.Name)`")"
		W "`t`t{"
		for ($g = 0; $g -lt $HoverGroups.Count; $g++) {
			for ($i = 0; $i -lt $HoverOptions.Count; $i++) {
				# Live and setup presets use the same moderate motion settings.
				$value = $preset.Values[$i]
				W "`t`t`tCmd(`"$(Get-HoverVar $g $i) $value`");"
			}
		}
		W "`t`t}"
	}
	$sides = @(
		@{ Prefix = "Hover"; Y = 30; Text = "Enemy aces: %d%% of hover craft" },
		@{ Prefix = "Ally";  Y = 60; Text = "Your side's aces: %d%% of hover craft" }
	)
	for ($g = 0; $g -lt $sides.Count; $g++) {
		$s = $sides[$g]
		& $title "$($s.Prefix)Title" $s.Y $s.Text (Get-HoverVar $g 1)
		& $button "$($s.Prefix)Off" 5 ($s.Y + 16) "Off" (Get-HoverVar $g 0) 0 $null
		& $button "$($s.Prefix)On" 85 ($s.Y + 16) "On" (Get-HoverVar $g 0) 1 $null
		W "`t`tCreateControl(`"$($s.Prefix)ChanceSlider`", `"SLIDER`")"
		W "`t`t{"
		W "`t`t`tColorGroup(`"LISTBOX`");"
		W "`t`t`tPosition(165, $($s.Y + 15));"
		W "`t`t`tSize(145, 6);"
		W "`t`t`tBorderSize(3);"
		W "`t`t`tBevelSize(3);"
		W "`t`t`tStyle(`"ROLLOVER`");"
		W "`t`t`tCursor(`"Highlight`");"
		W "`t`t`tUseVar(`"$(Get-HoverVar $g 1)`");"
		W "`t`t}"
	}
	# The stock page puts every row on a 30-unit rhythm (title, then buttons
	# 16 below) and every button on an 80-unit column grid; this row follows.
	& $title "AdvancedTitle" 90 "Hover aces in detail:" $null
	& $button "Advanced" 5 106 "Advanced >>" $null 0 "OpenAdvanced"
	W '`t`tOnEvent("OpenAdvanced") { Cmd("script.vrv.escape.openaces"); }'.Replace('`t',"`t")
	# The screen effects page (Write-EscapeScreen).
	& $button "Screen" 85 106 "Screen >>" $null 0 "OpenScreen"
	W '`t`tOnEvent("OpenScreen") { Cmd("script.vrv.escape.openscreen"); }'.Replace('`t',"`t")
	# The Alt jet's page (Write-EscapeJet).
	& $button "Jet" 165 106 "Jet >>" $null 0 "OpenJet"
	W '`t`tOnEvent("OpenJet") { Cmd("script.vrv.escape.openjet"); }'.Replace('`t',"`t")
	# VRV's keys (Write-EscapeKeys).
	& $button "Keys" 245 106 "Hotkeys >>" $null 0 "OpenKeys"
	W '`t`tOnEvent("OpenKeys") { Cmd("script.vrv.escape.openkeys"); }'.Replace('`t',"`t")
	W "`t}"
	# Screenshot authority: two marked buttons at lower right of the Play
	# page, with the landing radios beneath them. Both sit on the stock grid
	# of the right column (RightPlayOptionsPanel 140 + row 250 + button 5 =
	# x 395, columns every 80 units, Size 65, BorderSize 4) and on its rows:
	# the buttons share the Mouse Acceleration buttons' line (y 306) and the
	# radios take the next row (title y 320, buttons y 336).
	W @'
	CreateControl("Navigation", "WINDOW")
	{
		Position(550, 300);
		Size(160, 16);
		Style("TRANSPARENT", "INERT");
		CreateControl("OpenOrders", "BUTTON")
		{
			ColorGroup("LISTBOX"); Position(5, 6); Size(65, 4);
			BorderSize(4); BevelSize(2); Style("ROLLOVER", "OUTLINE");
			Font("TINY"); Text("VRV Orders >>"); Cursor("Highlight");
			NotifyParent("Button::Press", "OpenOrders");
		}
		CreateControl("OpenHeal", "BUTTON")
		{
			ColorGroup("LISTBOX"); Position(85, 6); Size(65, 4);
			BorderSize(4); BevelSize(2); Style("ROLLOVER", "OUTLINE");
			Font("TINY"); Text("Heal All >>"); Cursor("Highlight");
			NotifyParent("Button::Press", "OpenHeal");
		}
		OnEvent("OpenOrders")
		{
			Cmd("script.vrv.escape.openorders");
		}
		OnEvent("OpenHeal")
		{
			Cmd("script.vrv.escape.openheal");
		}
	}
	CreateControl("Landing", "WINDOW")
	{
		Position(390, 320);
		Size(250, 25);
		Style("TRANSPARENT", "INERT");
		CreateControl("Title", "STATIC")
		{
			Position(0, 0); Size(250, 8); Font("Small"); JustifyText("LEFT");
			Text("Esc menu opens on:"); Style("TRANSPARENT");
		}
'@
	foreach($landing in @(@{Name='Play'; Text='Play'; X=5; Value=0; Cmd='play'}, @{Name='Orders'; Text='VRV Orders'; X=85; Value=1; Cmd='orders'}, @{Name='Heal'; Text='Heal All'; X=165; Value=2; Cmd='heal'})) {
		W @"
		CreateControl("Land$($landing.Name)", "BUTTON")
		{
			ColorGroup("LISTBOX"); Position($($landing.X), 16); Size(65, 4);
			BorderSize(4); BevelSize(2); Style("ROLLOVER", "RADIO", "OUTLINE");
			Font("TINY"); Text("$($landing.Text)"); Cursor("Highlight");
			UseVar("vrv.escape.landing"); Value($($landing.Value));
			NotifyParent("Button::Select", "Land$($landing.Name)");
		}
		OnEvent("Land$($landing.Name)") { Cmd("script.vrv.escape.$($landing.Cmd)"); }
"@
	}
	W "`t}"
	# T-1018 (SRC-891): Experimental (IA Only) Play settings switches in the empty
	# upper-right of the Play page (x 550..750, y 230..290; Navigation starts at y 300).
	# Stock grid: buttons at abs x = 555/635, y = 246/276, Size(65, 4), BorderSize(4).
	W @'
	CreateControl("Experimental", "WINDOW")
	{
		Position(550, 230);
		Size(200, 60);
		Style("TRANSPARENT", "INERT");
		CreateControl("RagdollTitle", "STATIC")
		{
			Position(0, 0); Size(200, 8); Font("Small"); JustifyText("LEFT");
			Text("Ragdoll (IA)"); Style("TRANSPARENT");
		}
		CreateControl("OpenRoll", "BUTTON") { Position(125, 0); Size(70, 12); Font("TINY"); Text("Air Roll >>"); NotifyParent("Button::Press", "OpenRoll"); }
		OnEvent("OpenRoll") { Cmd("script.vrv.escape.openroll"); }
		CreateControl("RagdollOff", "BUTTON")
		{
			ColorGroup("LISTBOX"); Position(5, 16); Size(65, 4);
			BorderSize(4); BevelSize(2); Style("ROLLOVER", "RADIO", "OUTLINE");
			Font("TINY"); Text("Off"); Cursor("Highlight");
			UseVar("vrv.exp.ragdoll"); Value(0);
		}
		CreateControl("RagdollOn", "BUTTON")
		{
			ColorGroup("LISTBOX"); Position(85, 16); Size(65, 4);
			BorderSize(4); BevelSize(2); Style("ROLLOVER", "RADIO", "OUTLINE");
			Font("TINY"); Text("On"); Cursor("Highlight");
			UseVar("vrv.exp.ragdoll"); Value(1);
		}
		CreateControl("RadarTitle", "STATIC")
		{
			Position(0, 30); Size(200, 8); Font("Small"); JustifyText("LEFT");
			Text("Tactical Radar (IA)"); Style("TRANSPARENT");
		}
		CreateControl("OpenTactical", "BUTTON") { Position(125, 30); Size(70, 12); Font("TINY"); Text("Settings >>"); NotifyParent("Button::Press", "OpenTactical"); }
		OnEvent("OpenTactical") { Cmd("script.vrv.escape.opentactical"); }
		CreateControl("RadarOff", "BUTTON")
		{
			ColorGroup("LISTBOX"); Position(5, 46); Size(65, 4);
			BorderSize(4); BevelSize(2); Style("ROLLOVER", "RADIO", "OUTLINE");
			Font("TINY"); Text("Off"); Cursor("Highlight");
			UseVar("vrv.exp.radar"); Value(0);
		}
		CreateControl("RadarOn", "BUTTON")
		{
			ColorGroup("LISTBOX"); Position(85, 46); Size(65, 4);
			BorderSize(4); BevelSize(2); Style("ROLLOVER", "RADIO", "OUTLINE");
			Font("TINY"); Text("On"); Cursor("Highlight");
			UseVar("vrv.exp.radar"); Value(1);
		}
	}
'@
	W "}"

	W @'
CreateControl("VrvEscapeNetwork", "WINDOW")
{
	Geometry("HCENTRE", "VCENTRE"); Position(0, 0); Size(760, 345);
	Style("TRANSPARENT", "INERT");
	CreateControl("Navigation", "WINDOW")
	{
		Position(125, 10); Size(610, 16); Style("TRANSPARENT", "INERT");
'@
	# Hotkeys fits between the stock chat heading and match timer.
	foreach($link in @(
		@{Name='OpenNetworkKeys'; X=0; Text='Hotkeys'; Cmd='openkeys'},
		@{Name='Orders'; X=380; Text='VRV Orders'; Cmd='openorders'},
		@{Name='Heal'; X=460; Text='Heal All'; Cmd='openheal'},
		@{Name='Aces'; X=540; Text='Aces'; Cmd='openaces'})) {
		W @"
		CreateControl("$($link.Name)", "BUTTON")
		{
			ColorGroup("LISTBOX"); Position($($link.X), 0); Size(66, 4);
			BorderSize(4); BevelSize(2); Style("ROLLOVER", "OUTLINE");
			Font("TINY"); Text("$($link.Text)"); Cursor("Highlight");
			NotifyParent("Button::Press", "$($link.Name)");
		}
		OnEvent("$($link.Name)") { Cmd("script.vrv.escape.$($link.Cmd)"); }
"@
	}
	W "`t}"
	W @'
	CreateControl("Betty", "WINDOW")
	{
		// Inline in the native gap below chat (bznopause_game.cfg: RecentChat
		// y 20..141) and above the player-table headers (y 160). The row's own
		// borders reach 4 units beyond Size, so it sits on y 143 for a margin.
		Position(425, 143); Size(320, 16); Style("TRANSPARENT", "INERT");
		CreateControl("Title", "STATIC") { Position(0, 2); Size(150, 9); Font("Small"); Text("Betty alerts (MPI):"); Style("TRANSPARENT"); }
		CreateControl("Off", "BUTTON") { Position(165, 6); Size(65, 4); BorderSize(4); BevelSize(2); ColorGroup("LISTBOX"); Font("TINY"); Text("Off"); Style("ROLLOVER", "RADIO", "OUTLINE"); UseVar("vrv.betty.mpi"); Value(0); }
		CreateControl("On", "BUTTON") { Position(245, 6); Size(65, 4); BorderSize(4); BevelSize(2); ColorGroup("LISTBOX"); Font("TINY"); Text("On"); Style("ROLLOVER", "RADIO", "OUTLINE"); UseVar("vrv.betty.mpi"); Value(1); }
	}
	CreateControl("Boxes", "WINDOW")
	{
		// The same gap left of Betty: the HUD's chat box and scoreboard
		// switched off at once (HudBoxes.h, T-501).
		Position(10, 143); Size(410, 16); Style("TRANSPARENT", "INERT");
		CreateControl("ChatTitle", "STATIC") { Position(0, 2); Size(60, 9); Font("Small"); Text("HUD chat:"); Style("TRANSPARENT"); }
		CreateControl("ChatOff", "BUTTON") { Position(66, 6); Size(50, 4); BorderSize(4); BevelSize(2); ColorGroup("LISTBOX"); Font("TINY"); Text("Off"); Style("ROLLOVER", "RADIO", "OUTLINE"); UseVar("vrv.boxes.objective"); Value(0); }
		CreateControl("ChatOn", "BUTTON") { Position(128, 6); Size(50, 4); BorderSize(4); BevelSize(2); ColorGroup("LISTBOX"); Font("TINY"); Text("On"); Style("ROLLOVER", "RADIO", "OUTLINE"); UseVar("vrv.boxes.objective"); Value(1); }
		CreateControl("ScoresTitle", "STATIC") { Position(200, 2); Size(70, 9); Font("Small"); Text("HUD scores:"); Style("TRANSPARENT"); }
		CreateControl("ScoresOff", "BUTTON") { Position(282, 6); Size(50, 4); BorderSize(4); BevelSize(2); ColorGroup("LISTBOX"); Font("TINY"); Text("Off"); Style("ROLLOVER", "RADIO", "OUTLINE"); UseVar("vrv.boxes.stats"); Value(0); }
		CreateControl("ScoresOn", "BUTTON") { Position(344, 6); Size(50, 4); BorderSize(4); BevelSize(2); ColorGroup("LISTBOX"); Font("TINY"); Text("On"); Style("ROLLOVER", "RADIO", "OUTLINE"); UseVar("vrv.boxes.stats"); Value(1); }
	}
'@
	W "}"

	W @'
CreateControl("VrvEscapeHover", "WINDOW")
{
	Geometry("HCENTRE", "VCENTRE"); Position(0, 0); Size(760, 345);
	BorderSize(10); BevelSize(5); TabSize(180, 10);
'@
	W "`tStyle(`"OUTLINE`", `"INERT`"); Title(`"Hover Aces $vrvVersion`"); TitleFont(`"MEDIUM`");"
	for($group=0;$group -lt 2;$group++) {
		$x=30+360*$group
		W "`tCreateControl(`"Group$group`", `"STATIC`") { Position($x, 18); Size(300, 10); Font(`"Small`"); Text(`"$($HoverGroups[$group].Label)`"); Style(`"TRANSPARENT`"); }"
		for($option=0;$option -lt $HoverOptions.Count;$option++) {
			$y=45+28*$option; $var=Get-HoverVar $group $option
			$label=if($option -eq 0){'Enabled: %d'}else{$HoverOptions[$option].Label}
			W "`tCreateControl(`"Label$group$option`", `"STATIC`") { Position($x, $y); Size(140, 9); Font(`"Small`"); Text(`"$label`"); UseVar(`"$var`"); Style(`"TRANSPARENT`"); }"
			W "`tCreateControl(`"Slider$group$option`", `"SLIDER`") { ColorGroup(`"LISTBOX`"); Position($($x+150), $y); Size(150, 6); BorderSize(3); BevelSize(3); Style(`"ROLLOVER`"); Cursor(`"Highlight`"); UseVar(`"$var`"); }"
		}
	}
	W @'
	CreateControl("Defaults", "BUTTON")
	{
		ColorGroup("LISTBOX"); Position(35, 300); Size(150, 4);
		BorderSize(4); BevelSize(2); Style("ROLLOVER", "OUTLINE");
		Font("TINY"); Text("Restore VRV defaults"); Cursor("Highlight");
		NotifyParent("Button::Press", "Defaults");
	}
	OnEvent("Defaults") { Cmd("script.vrv.escape.defaults"); }
	CreateControl("Orders", "BUTTON")
	{
		ColorGroup("LISTBOX"); Position(215, 300); Size(100, 4);
		BorderSize(4); BevelSize(2); Style("ROLLOVER", "OUTLINE");
		Font("TINY"); Text("VRV Orders"); Cursor("Highlight");
		NotifyParent("Button::Press", "Orders");
	}
	OnEvent("Orders") { Cmd("script.vrv.escape.openorders"); }
	CreateControl("Back", "BUTTON")
	{
		ColorGroup("LISTBOX"); Position(345, 300); Size(100, 4);
		BorderSize(4); BevelSize(2); Style("ROLLOVER", "OUTLINE");
		Font("TINY"); Text("<< Back"); Cursor("Highlight");
		NotifyParent("Button::Press", "Back");
	}
	OnEvent("Back") { Cmd("script.vrv.escape.opengame"); }
}
CreateControl("VrvEscapeRouter", "STATIC")
{
	Size(1,1); Style("TRANSPARENT", "INERT");
	CreateControl("Refresh", "Timer")
	{
		PollInterval(30); NotifyParent("Timer::Timeout", "Refresh");
	}
	OnEvent("Refresh") { Cmd("script.vrv.escape.refresh"); }
}
'@

	New-Item -ItemType Directory -Force (Split-Path $Path -Parent) | Out-Null
	[System.IO.File]::WriteAllText($Path, $script:out.ToString().Replace("`r`n", "`n").Replace("`n", "`r`n"), [System.Text.Encoding]::ASCII)
	$script:written += (Split-Path $Path -Leaf)
}

# --------------------------------------------------------------------------
# VRV Orders in the game's Esc menu (Instant Action; Instant.dll looks once a
# second, src/shared/UnitOrders.cpp): a page of its own, the size of the
# Play page and styled like it, opened by "VRV Orders >>" in the hover aces
# block and left by "<< Play Options" (the Play tab is still the selected
# one). The escape screen that New-EscapeMenu.ps1 writes runs this file and
# fades the page out with every tab and with the screen.

# The crosshair packs and the game's reticles (src\shared\Crosshair.h).
$crosshairHeader = [IO.File]::ReadAllText((Join-Path (Split-Path $PSScriptRoot -Parent) 'src\shared\Crosshair.h'))
$CrosshairReticles = @([regex]::Matches([regex]::Match($crosshairHeader, 'kRETICLES\[\] = \{([^}]+)\}').Groups[1].Value, '"([a-z_]+)"') | ForEach-Object { $_.Groups[1].Value })
$CrosshairPacks = @(foreach ($m in [regex]::Matches($crosshairHeader, '\{ "([^"]+)", "([^"]+)", (nullptr|"([a-z0-9_]+)")(?:, "([a-z_ ]+)")? \}')) {
	[pscustomobject]@{ Name = $m.Groups[1].Value; Label = $m.Groups[2].Value; Prefix = $m.Groups[4].Value; Without = $m.Groups[5].Value }
})
if ($CrosshairReticles.Count -ne 10 -or $CrosshairPacks.Count -lt 2) { throw 'Crosshair.h: unexpected reticles or packs.' }
# The extras' switches (src\shared\Extras.h): name, title, choices.
$extrasHeader = [IO.File]::ReadAllText((Join-Path (Split-Path $PSScriptRoot -Parent) 'src\shared\Extras.h'))
$ExtrasSwitches = @(foreach ($m in [regex]::Matches($extrasHeader, '\{ "([a-z]+)", "([^"]+)", \{ ((?:"[^"]+"(?:, )?)+) \} \}')) {
	[pscustomobject]@{ Name = $m.Groups[1].Value; Title = $m.Groups[2].Value; Choices = @([regex]::Matches($m.Groups[3].Value, '"([^"]+)"') | ForEach-Object { $_.Groups[1].Value }) }
})
if ($ExtrasSwitches.Count -lt 1) { throw 'Extras.h: no switches.' }
$ExtrasPageCount = [int][regex]::Match($extrasHeader, 'kPAGE_COUNT = (\d+);').Groups[1].Value
# The radar styles (src\shared\HudTuner.h kSTYLES), for the radar cards.
$hudTunerHeader = [IO.File]::ReadAllText((Join-Path (Split-Path $PSScriptRoot -Parent) 'src\shared\HudTuner.h'))
$PrefsPageCount = [int][regex]::Match($hudTunerHeader, 'kPAGES = (\d+);').Groups[1].Value - 1
if ($PrefsPageCount -lt 1) { throw 'HudTuner.h: no settings pages.' }
$RadarStyles = @([regex]::Matches([regex]::Match($hudTunerHeader, '(?s)kSTYLES\[\] = \{(.*?)\n\};').Groups[1].Value, '\{ "([A-Za-z0-9]+)", ') | ForEach-Object { $_.Groups[1].Value })
if ($RadarStyles.Count -lt 3 -or $RadarStyles[1] -ne 'Grey' -or $RadarStyles[2] -ne 'BZ1') { throw 'HudTuner.h: unexpected radar styles.' }
# The VRV Extras page's cards (T-495): each of vacuum34's mods VRV carries,
# with the picture the owner made for its Workshop page (New-ModPreviews.ps1,
# Data\Previews\vrv_preview_<Key>.dds), eight a page (Extras.h kPAGE_COUNT,
# a tab each). A card's two radio buttons set Var to Off or On (Also: a
# command its On runs too); Open: a button to that page instead; neither:
# a line where the mod is.
$ExtrasPages = @('HUD and look', 'Sound, radar, more')
$ExtrasCards = @(
	[pscustomobject]@{ Page = 0; Key = 'bzui'; Name = 'BZ1 User Interface'; Line = "BZ1's look, menus and HUD"; Var = 'vrv.extras.bzui'; Off = 0; On = 1 }
	[pscustomobject]@{ Page = 0; Key = 'mirrored'; Name = 'Mirrored UI'; Line = 'the HUD on the other side'; Var = 'vrv.extras.bzui'; Off = 0; On = 2 }
	[pscustomobject]@{ Page = 0; Key = 'gauge'; Name = 'Horizontal Gauge'; Line = 'hull and ammo in a bar'; Var = 'vrv.extras.gauge'; Off = 0; On = 1 }
	[pscustomobject]@{ Page = 0; Key = 'cursor'; Name = 'Basic Cursor'; Line = 'a plain arrow'; Var = 'vrv.extras.cursor'; Off = 0; On = 1 }
	[pscustomobject]@{ Page = 0; Key = 'blackout'; Name = 'Blackout Background'; Line = "the menus' backgrounds black"; Var = 'vrv.extras.blackout'; Off = 0; On = 1 }
	[pscustomobject]@{ Page = 0; Key = 'grey_icons'; Name = 'Grey Group Icons'; Line = 'F1-F10 icons in grey'; Var = 'vrv.extras.icons'; Off = 0; On = 1 }
	[pscustomobject]@{ Page = 0; Key = 'old_icons'; Name = 'Old Icons'; Line = 'the first F1-F10 icons'; Var = 'vrv.extras.icons'; Off = 0; On = 2 }
	[pscustomobject]@{ Page = 0; Key = 'old_icons_grey'; Name = 'Old Icons Grey'; Line = 'the first icons in grey'; Var = 'vrv.extras.icons'; Off = 0; On = 3 }
	[pscustomobject]@{ Page = 1; Key = 'less_sound'; Name = 'Less Sound'; Line = 'many sounds silent'; Var = 'vrv.extras.lesssound'; Off = 0; On = 1 }
	[pscustomobject]@{ Page = 1; Key = 'grey_radar'; Name = 'Grey Radar'; Line = 'the cockpit radar grey'; Var = 'vrv.extras.radar'; Off = 0; On = 1 }
	[pscustomobject]@{ Page = 1; Key = 'bz1_radar'; Name = 'BZ1 Radar'; Line = "BZ1's green radar"; Var = 'vrv.extras.radar'; Off = 0; On = 2 }
	[pscustomobject]@{ Page = 1; Key = 'no_chat'; Name = 'NO CHAT'; Line = 'no objective and chat box'; Var = 'vrv.boxes.objective'; Off = 1; On = 0 }
	[pscustomobject]@{ Page = 1; Key = 'no_chat_stats'; Name = 'NO CHAT&STATS'; Line = 'no chat box, no scoreboard'; Var = 'vrv.boxes.stats'; Off = 1; On = 0; Also = 'vrv.boxes.objective 0' }
	[pscustomobject]@{ Page = 1; Key = 'crosshair'; Name = 'Crosshair Reticles'; Line = '24 reticle mods, pack 0.6'; Open = 'opencrosshair'; Button = 'Crosshair >>' }
	[pscustomobject]@{ Page = 1; Key = 'maps'; Name = 'Vacuum Map Pack'; Line = "vacuum34's 10 maps"; Where = 'in Instant Action and MPI' }
	[pscustomobject]@{ Page = 1; Key = 'bz2_effects'; Name = 'BZ2 Effects'; Line = "BZ2's weapon look, from your BZ2"; Var = 'vrv.extras.classicfx'; Off = 0; On = 1 }
)
if ($ExtrasPages.Count -ne $ExtrasPageCount) { throw "Extras.h kPAGE_COUNT $ExtrasPageCount, the page has $($ExtrasPages.Count) tabs" }
foreach ($card in $ExtrasCards) {
	if (@($ExtrasCards | Where-Object { $_.Page -eq $card.Page }).Count -gt 8) { throw "Extras page $($card.Page): more than eight cards" }
	if ($card.Page -lt 0 -or $card.Page -ge $ExtrasPageCount) { throw "card $($card.Key): no page $($card.Page)" }
	if (-not (Test-Path -LiteralPath (Join-Path (Split-Path $PSScriptRoot -Parent) "mod\Data\Previews\vrv_preview_$($card.Key).dds"))) { throw "card $($card.Key): no picture (New-ModPreviews.ps1)" }
	if ($card.Var -like 'vrv.extras.*' -and $card.Var -ne 'vrv.extras.radar') {
		$switch = $ExtrasSwitches | Where-Object { "vrv.extras.$($_.Name)" -eq $card.Var }
		if (-not $switch -or $card.On -ge $switch.Choices.Count) { throw "card $($card.Key): $($card.Var) has no choice $($card.On)" }
	}
	if ($card.Var -eq 'vrv.extras.radar' -and $card.On -ge $RadarStyles.Count) { throw "card $($card.Key): no radar style $($card.On)" }
}

# The settings: variables as UnitOrders.cpp reads them, their ranges.
$OrderOptions = @(
	@{ Var = "options.instant.bool20"; Min = 0; Max = 1; Default = 0 },  # scavenger autonomy, 0 = on
	@{ Var = "vrv.orders.repairpercent"; Min = 1; Max = 50; Default = 25 }, # separate from the engine's pre-existing zero-valued bools
	@{ Var = "vrv.orders.podseconds"; Min = 5; Max = 15; Default = 10 },
	@{ Var = "options.instant.bool24"; Min = 0; Max = 3; Default = 3 },  # new units: Defend, Hunt, Off, Secure Pools (default)
	@{ Var = "options.instant.bool25"; Min = 0; Max = 1; Default = 0 },  # stacked groups, 0 = on
	@{ Var = "options.instant.bool27"; Min = 0; Max = 1; Default = 0 },  # talkative auto units, 1 = on
	@{ Var = "options.instant.bool28"; Min = 0; Max = 19; Default = 13 } # AutoBuild: Factory 3 Tank; 0 off, 1..9 recycler, 11..19 factory
	@{ Var = "vrv.orders.securemode"; Min = 0; Max = 2; Default = 2 } # Side, Mid, Aggressive (Aggressive is the default)
	@{ Var = "vrv.orders.huntmode"; Min = 0; Max = 3; Default = 2 } # Chaos, Group, Adaptive (default), Destroy
	@{ Var = "vrv.orders.defenddeepness"; Min = 10; Max = 100; Default = 100 }
	@{ Var = "vrv.orders.apcwait"; Min = 10; Max = 120; Default = 30 } # APC ground wait after a drop, seconds (Heal All page)
	# VRV Screen page (UnitOrders::ScreenEffects): the hit flash and the pod flashes.
	@{ Var = "vrv.view.hitflash"; Min = 0; Max = 100; Default = 70 } # incoming-damage edges: opacity
	@{ Var = "vrv.view.hittime"; Min = 1; Max = 20; Default = 6 } # tenths of a second
	@{ Var = "vrv.view.hitred"; Min = 0; Max = 255; Default = 255 }
	@{ Var = "vrv.view.hitgreen"; Min = 0; Max = 255; Default = 0 }
	@{ Var = "vrv.view.hitblue"; Min = 0; Max = 255; Default = 0 }
	@{ Var = "vrv.view.podflash"; Min = 0; Max = 100; Default = 5 } # a service pod repairs: flash strength
	@{ Var = "vrv.view.podtime"; Min = 1; Max = 20; Default = 1 } # tenths of a second
	@{ Var = "vrv.view.podred"; Min = 0; Max = 255; Default = 40 }
	@{ Var = "vrv.view.podgreen"; Min = 0; Max = 255; Default = 120 }
	@{ Var = "vrv.view.podblue"; Min = 0; Max = 255; Default = 255 }
	@{ Var = "vrv.view.ammoflash"; Min = 0; Max = 100; Default = 0 } # an ammo pod rearms: flash strength
	@{ Var = "vrv.view.ammotime"; Min = 1; Max = 20; Default = 1 }
	@{ Var = "vrv.view.ammored"; Min = 0; Max = 255; Default = 0 }
	@{ Var = "vrv.view.ammogreen"; Min = 0; Max = 255; Default = 1 }
	@{ Var = "vrv.view.ammoblue"; Min = 0; Max = 255; Default = 0 }
	# The player's shield back whole (UnitOrders::Shields): a faint purple flash.
	@{ Var = "vrv.view.shieldflash"; Min = 0; Max = 100; Default = 5 }
	@{ Var = "vrv.view.shieldtime"; Min = 1; Max = 20; Default = 3 }
	@{ Var = "vrv.view.shieldred"; Min = 0; Max = 255; Default = 170 }
	@{ Var = "vrv.view.shieldgreen"; Min = 0; Max = 255; Default = 60 }
	@{ Var = "vrv.view.shieldblue"; Min = 0; Max = 255; Default = 255 }
	# Jet (UnitOrders::PlayerJets, JetBoost.h), its own page: on, thrust
	# (m/s each second), burn (tenths of a second), start height (m), cooldown
	# (tenths of a second), two keys (Windows key codes, 0 none; Alt and none).
	@{ Var = "vrv.jet.on"; Min = 0; Max = 1; Default = 1 }
	@{ Var = "vrv.jet.ai"; Min = 0; Max = 1; Default = 1 }
	@{ Var = "vrv.jet.thrust"; Min = 10; Max = 80; Default = 60 }
	@{ Var = "vrv.jet.burn"; Min = 1; Max = 30; Default = 6 }
	@{ Var = "vrv.jet.ground"; Min = 1; Max = 10; Default = 4 }
	@{ Var = "vrv.jet.cooldown"; Min = 0; Max = 300; Default = 100 }
	@{ Var = "vrv.jet.key1"; Min = 0; Max = 255; Default = 18 }
	@{ Var = "vrv.jet.key2"; Min = 0; Max = 255; Default = 0 }
	@{ Var = "vrv.orders.buildrecycleritem"; Min = 1; Max = 9; Default = 1 }
	@{ Var = "vrv.orders.buildfactoryitem"; Min = 1; Max = 10; Default = 3 }
	@{ Var = "vrv.orders.buildpriority"; Min = 0; Max = 2; Default = 2 }
	@{ Var = "vrv.orders.builddelay"; Min = 0; Max = 60; Default = 0 } # seconds the cap waits with the scrap full
	@{ Var = "vrv.orders.minscavengers"; Min = 0; Max = 10; Default = 1 } # minimum automatically built scavengers (outside normal rules)
	@{ Var = "vrv.orders.portablepod"; Min = 0; Max = 1; Default = 0 }
	@{ Var = "vrv.orders.portablepodhp"; Min = 0; Max = 100; Default = 50 }
	@{ Var = "vrv.orders.portablepodammo"; Min = 0; Max = 100; Default = 25 }
	@{ Var = "vrv.orders.turretdefendshare"; Min = 10; Max = 100; Default = 100 }
	@{ Var = "vrv.orders.newturrets"; Min = 0; Max = 2; Default = 2 } # new turrets: Secure Pools by default
	@{ Var = "vrv.orders.hunttrigger"; Min = 0; Max = 1; Default = 0 }
	@{ Var = "vrv.orders.secureturretnav"; Min = 0; Max = 1; Default = 0 }
	@{ Var = "vrv.orders.secureturretnavpriority"; Min = 0; Max = 1; Default = 0 }
	@{ Var = "vrv.orders.secureunitnav"; Min = 0; Max = 1; Default = 0 }
	@{ Var = "vrv.orders.secureunitnavpriority"; Min = 0; Max = 1; Default = 0 }
	# Local radio projection; the DLL transports/persists the legacy flag pairs.
	@{ Var = "vrv.orders.secureturretnavmode"; Min = 0; Max = 2; Default = 0 }
	@{ Var = "vrv.orders.secureturretnavmodeseen"; Min = -1; Max = 2; Default = -1 }
	@{ Var = "vrv.orders.secureunitnavmode"; Min = 0; Max = 2; Default = 0 }
	@{ Var = "vrv.orders.secureunitnavmodeseen"; Min = -1; Max = 2; Default = -1 }
	@{ Var = "vrv.escape.landing"; Min = 0; Max = 2; Default = 0 }
	@{ Var = "vrv.mpi.probe"; Min = 0; Max = 1; Default = 0 } # Local diagnostic; not a gameplay setting.
	@{ Var = "vrv.betty.ia"; Min = 0; Max = 1; Default = 0 }
	@{ Var = "vrv.betty.mpi"; Min = 0; Max = 1; Default = 0 }
	# The objective box (the chat box online) and the scoreboard, 1 shown
	# (HudBoxes.h; the player's in VRV-boxes.txt).
	@{ Var = "vrv.boxes.objective"; Min = 0; Max = 1; Default = 1 }
	@{ Var = "vrv.boxes.stats"; Min = 0; Max = 1; Default = 1 }
	# The crosshair pack, Crosshair.h kPACKS (0 the game's own; the player's
	# in VRV-crosshair.txt).
	@{ Var = "vrv.crosshair.pack"; Min = 0; Max = ($CrosshairPacks.Count - 1); Default = 0 }
	@{ Var = "vrv.crosshair.size"; Min = 1; Max = 12; Default = 4 }
	@{ Var = "vrv.orders.immediaterecycler"; Min = 0; Max = 1; Default = 0 }
	@{ Var = "vrv.orders.immediatefactory"; Min = 0; Max = 1; Default = 0 }
)
# The reticles' and the mouse cursor's colour, CrosshairColour.h (T-508:
# mode 0 as drawn, 1 Hue, 2 Colorize, 3 Theme (cursor default); the player's in VRV-crosshair.txt).
$CrosshairTints = @(
	@{ Name = 'colour'; Title = "Reticles' colour"; ModeMax = 3; ModeDefault = 0 }
	@{ Name = 'cursor'; Title = "Mouse cursor's colour"; ModeMax = 3; ModeDefault = 3 }
	@{ Name = 'radar'; Title = "Cockpit radar's colour"; ModeMax = 2; ModeDefault = 0 }
)
$CrosshairTintFields = @(
	@{ Field = 'mode'; Min = 0; Max = 2; Default = 0 }
	@{ Field = 'hue'; Min = 0; Max = 359; Default = 0; Label = 'Hue: %d' }
	@{ Field = 'sat'; Min = 0; Max = 100; Default = 100; Label = 'Saturation: %d%%' }
	@{ Field = 'light'; Min = 0; Max = 100; Default = 100; Label = 'Light: %d%%' }
)
$OrderOptions += @(foreach ($t in $CrosshairTints) {
	foreach ($f in $CrosshairTintFields) {
		$max = if ($f.Field -eq 'mode') { $t.ModeMax } else { $f.Max }
		$def = if ($f.Field -eq 'mode') { $t.ModeDefault } else { $f.Default }
		@{ Var = "vrv.crosshair.$($t.Name).$($f.Field)"; Min = $f.Min; Max = $max; Default = $def }
	}
})
$OrderOptions += @(@{ Var = "vrv.crosshair.cursor.size"; Min = 1; Max = 12; Default = 4 })
# The page's tab: 0 the packs and the size, 1 the colours.
$OrderOptions += @(@{ Var = "vrv.crosshair.tab"; Min = 0; Max = 1; Default = 0 })
# The extras, Extras.h kSWITCHES (0 the game's own; the player's in
# VRV-extras.txt).
$OrderOptions += @(foreach ($s in $ExtrasSwitches) { @{ Var = "vrv.extras.$($s.Name)"; Min = 0; Max = ($s.Choices.Count - 1); Default = 0 } })
# The page's tab, and its radar cards' style (HudTuner.h kPICK_VAR: a place
# in kSTYLES, their count for colours of no style).
$OrderOptions += @(
	@{ Var = "vrv.extras.page"; Min = 0; Max = ($ExtrasPageCount - 1); Default = 0 }
	@{ Var = "vrv.extras.radar"; Min = 0; Max = $RadarStyles.Count; Default = 0 }
)
# AutoBuild: the DLL writes the names of the recycler's and the factory's
# build items 1..9 into these string variables (UnitOrders.cpp
# kRECYCLER_NAME_STRINGS, kFACTORY_NAME_STRINGS).
$BuildNameStrings = @{
	Recycler = @(29, 30, 31, 4, 9, 11, 12, 13, 14)
	Factory = @(20, 21, 22, 23, 24, 25, 26, 27, 28)
}

# The rows of the VRV Orders and Heal All pages.
$title = {
	param([string]$Name, [int]$Y, [string]$Text, [string]$Var, [string]$Font = "Small")
	W "`t`tCreateControl(`"$Name`", `"STATIC`")"
	W "`t`t{"
	W "`t`t`tPosition(0, $Y);"
	W "`t`t`tSize(660, 8);"
	W "`t`t`tFont(`"$Font`");"
	W "`t`t`tJustifyText(`"LEFT`");"
	W "`t`t`tText(`"$Text`");"
	if ($Var) { W "`t`t`tUseVar(`"$Var`");" }
	W "`t`t`tStyle(`"TRANSPARENT`");"
	W "`t`t}"
}
$button = {
	param([string]$Name, [int]$X, [int]$Y, [int]$Width, [string]$Text, [string]$Var, [int]$Value, [string]$Event)
	W "`t`tCreateControl(`"$Name`", `"BUTTON`")"
	W "`t`t{"
	W "`t`t`tColorGroup(`"LISTBOX`");"
	W "`t`t`tPosition($X, $Y);"
	W "`t`t`tSize($Width, 4);"
	W "`t`t`tBorderSize(4);"
	W "`t`t`tBevelSize(2);"
	if ($Var) { W "`t`t`tStyle(`"ROLLOVER`", `"RADIO`", `"OUTLINE`");" } else { W "`t`t`tStyle(`"ROLLOVER`", `"OUTLINE`");" }
	W "`t`t`tFont(`"TINY`");"
	W "`t`t`tText(`"$Text`");"
	W "`t`t`tCursor(`"Highlight`");"
	if ($Var) {
		W "`t`t`tUseVar(`"$Var`");"
		W "`t`t`tValue($Value);"
	} else {
		W "`t`t`tNotifyParent(`"Button::Press`", `"$Event`");"
	}
	W "`t`t}"
}
$slider = {
	param([string]$Name, [int]$Y, [string]$Var)
	W "`t`tCreateControl(`"$Name`", `"SLIDER`")"
	W "`t`t{"
	W "`t`t`tColorGroup(`"LISTBOX`");"
	W "`t`t`tPosition(5, $($Y + 15));"
	W "`t`t`tSize(225, 6);"
	W "`t`t`tBorderSize(3);"
	W "`t`t`tBevelSize(3);"
	W "`t`t`tStyle(`"ROLLOVER`");"
	W "`t`t`tCursor(`"Highlight`");"
	W "`t`t`tUseVar(`"$Var`");"
	W "`t`t}"
}

function Write-EscapeOrders([string]$Path) {
	$script:out = [System.Text.StringBuilder]::new()
	W "// ========================"
	W "// BATTLEZONE ESCAPE SCREEN"
	W "// ========================"
	W "//"
	W "// VRV: the VRV Orders page of the in-game Esc menu (Instant Action)."
	W "// Generated by vrv\tools\New-InstantPages.ps1 - edit that script, not this file."
	W "//"
	W "Exec(`"vrv_heal_vars.cfg`");"
	W "ConfigureVarSys()"
	W "{"
	foreach ($o in $OrderOptions) {
		if ($o.ContainsKey("Default")) {
			W "`tCreateInteger(`"$($o.Var)`", $($o.Default));"
		}
		W "`tSetIntegerRange(`"$($o.Var)`", $($o.Min), $($o.Max));"
	}
	W "}"
	W ""
	W "CreateControl(`"VrvEscapeOrders`", `"WINDOW`")"
	W "{"
	W "`tGeometry(`"HCENTRE`", `"VCENTRE`");"
	W "`tPosition(0, 0);"
	W "`tSize(760, 373);"
	W "`tBorderSize(10);"
	W "`tBevelSize(5);"
	W "`tTabSize(180, 10);"
	W "`tStyle(`"OUTLINE`", `"INERT`");"
	W "`tTitle(`"VRV Orders $vrvVersion`");"
	W "`tTitleFont(`"MEDIUM`");"
	W ""
	W "`tCreateControl(`"Orders`", `"WINDOW`")"
	W "`t{"
	W "`t`tPosition(50, 20);"
	W "`t`tSize(660, 356);"
	W "`t`tStyle(`"TRANSPARENT`", `"INERT`");"
	# A name the DLL writes into a string variable, centred under a button.
	$label = {
		param([string]$Name, [int]$X, [int]$Y, [int]$Width, [string]$Var)
		W "`t`tCreateControl(`"$Name`", `"STATIC`")"
		W "`t`t{"
		W "`t`t`tPosition($X, $Y);"
		W "`t`t`tSize($Width, 8);"
		W "`t`t`tFont(`"TINY`");"
		W "`t`t`tJustifyText(`"CENTER`");"
		W "`t`t`tText(`"%s`");"
		W "`t`t`tUseVar(`"$Var`");"
		W "`t`t`tStyle(`"TRANSPARENT`");"
		W "`t`t}"
	}

	# Rows 28 apart (the Play page's are 30): everything fits on one page.
	$v = $OrderOptions
	& $title "ScavTitle" 0 "Scavenger autonomy: find safe pools and repair:" $null
	& $button "ScavOff" 5 16 65 "Off" $v[0].Var 1 $null
	& $button "ScavOn" 85 16 65 "On" $v[0].Var 0 $null
	W '`t`tCreateControl("DefendTurretsTitle", "STATIC") { Position(350, 0); Size(310, 8); Font("Small"); JustifyText("LEFT"); Text("Defend Pools: dispatch %d%% turrets"); UseVar("vrv.orders.turretdefendshare"); Style("TRANSPARENT"); }'.Replace('`t',"`t")
	W '`t`tCreateControl("DefendTurretsSlider", "SLIDER") { ColorGroup("LISTBOX"); Position(355, 15); Size(225, 6); BorderSize(3); BevelSize(3); Style("ROLLOVER"); Cursor("Highlight"); UseVar("vrv.orders.turretdefendshare"); }'.Replace('`t',"`t")
	& $title "RepairTitle" 28 "Repair below %d%% health: scavengers / Defend" $v[1].Var
	W '`t`tCreateControl("BaseNavTitle", "STATIC") { Position(350, 28); Size(310, 8); Font("Small"); JustifyText("LEFT"); Text("AutoBaseNav: repair building / initial base"); Style("TRANSPARENT"); }'.Replace('`t',"`t")
	& $button "BaseNavOff" 355 44 65 "Off" "vrv.orders.autobasenav" 0 $null
	& $button "BaseNavOn" 435 44 65 "On" "vrv.orders.autobasenav" 1 $null
	& $slider "RepairSlider" 28 $v[1].Var
	W "`t`tCreateControl(`"PodTitle`", `"STATIC`")"
	W "`t`t{"
	W "`t`t`tPosition(0, 56);"
	W "`t`t`tSize(330, 8);"
	W "`t`t`tFont(`"Small`");"
	W "`t`t`tJustifyText(`"LEFT`");"
	W "`t`t`tText(`"Auto Service Pod (Key 9): every %d s`");"
	W "`t`t`tUseVar(`"$($v[2].Var)`");"
	W "`t`t`tStyle(`"TRANSPARENT`");"
	W "`t`t}"
	& $slider "PodSlider" 56 $v[2].Var
	W "`t`tCreateControl(`"SecureTurretsTitle`", `"STATIC`")"
	W "`t`t{"
	W "`t`t`tPosition(350, 56);"
	W "`t`t`tSize(310, 8);"
	W "`t`t`tFont(`"Small`");"
	W "`t`t`tJustifyText(`"LEFT`");"
	W "`t`t`tText(`"Secure Pools: deploy %d%% turrets (rest Defend)`");"
	W "`t`t`tUseVar(`"vrv.orders.turretsecureshare`");"
	W "`t`t`tStyle(`"TRANSPARENT`");"
	W "`t`t}"
	W "`t`tCreateControl(`"SecureTurretsSlider`", `"SLIDER`")"
	W "`t`t{"
	W "`t`t`tColorGroup(`"LISTBOX`");"
	W "`t`t`tPosition(355, 71);"
	W "`t`t`tSize(225, 6);"
	W "`t`t`tBorderSize(3);"
	W "`t`t`tBevelSize(3);"
	W "`t`t`tStyle(`"ROLLOVER`");"
	W "`t`t`tCursor(`"Highlight`");"
	W "`t`t`tUseVar(`"vrv.orders.turretsecureshare`");"
	W "`t`t}"
	& $title "NewTitle" 84 "New units: automatic combat order" $null
	& $button "NewOff" 5 100 65 "Off" $v[3].Var 2 $null
	& $button "NewDefend" 85 100 65 "Defend" $v[3].Var 0 $null
	& $button "NewHunt" 165 100 65 "Hunt" $v[3].Var 1 $null
	& $button "NewSecure" 245 100 80 "Secure Pools" $v[3].Var 3 $null
	W '`t`tCreateControl("DefendDepthTitle", "STATIC") { Position(350, 84); Size(310, 8); Font("Small"); JustifyText("LEFT"); Text("Next turret Defend Deepness: %d%%"); UseVar("vrv.orders.defenddeepness"); Style("TRANSPARENT"); }'.Replace('`t',"`t")
	W '`t`tCreateControl("DefendDepthSlider", "SLIDER") { ColorGroup("LISTBOX"); Position(355, 99); Size(225, 6); BorderSize(3); BevelSize(3); Style("ROLLOVER"); Cursor("Highlight"); UseVar("vrv.orders.defenddeepness"); }'.Replace('`t',"`t")
	# New turrets: the page has no free row, so the choice shares the note's
	# line: its label ends the note, its buttons stand in the right column
	# between the Deepness slider and Auto Target.
	W '`t`tCreateControl("NewNote", "STATIC") { Position(0, 113); Size(280, 8); Font("TINY"); JustifyText("LEFT"); Text("Off: no auto jobs. Scavs Find Pool; trucks Heal All."); Style("TRANSPARENT"); }'.Replace('`t',"`t")
	W '`t`tCreateControl("NewTurretsLabel", "STATIC") { Position(285, 113); Size(65, 8); Font("TINY"); JustifyText("LEFT"); Text("New turrets:"); Style("TRANSPARENT"); }'.Replace('`t',"`t")
	& $button "NewTurretsDefend" 355 115 60 "Defend" "vrv.orders.newturrets" 0 $null
	& $button "NewTurretsPools" 420 115 80 "Defend Pools" "vrv.orders.newturrets" 1 $null
	& $button "NewTurretsSecure" 505 115 80 "Secure Pools" "vrv.orders.newturrets" 2 $null
	W "`t`tCreateControl(`"StackTitle`", `"STATIC`")"
	W "`t`t{"
	W "`t`t`tPosition(0, 126);"
	W "`t`t`tSize(330, 8);"
	W "`t`t`tFont(`"Small`");"
	W "`t`t`tJustifyText(`"LEFT`");"
	W "`t`t`tText(`"New units join group of their type:`");"
	W "`t`t`tStyle(`"TRANSPARENT`");"
	W "`t`t}"
	& $button "StackOff" 5 142 65 "Off" $v[4].Var 1 $null
	& $button "StackOn" 85 142 65 "On" $v[4].Var 0 $null
	W "`t`tCreateControl(`"AutoTargetTitle`", `"STATIC`")"
	W "`t`t{"
	W "`t`t`tPosition(350, 126);"
	W "`t`t`tSize(310, 8);"
	W "`t`t`tFont(`"Small`");"
	W "`t`t`tJustifyText(`"LEFT`");"
	W "`t`t`tText(`"Auto Target: lock the enemy fighting most:`");"
	W "`t`t`tStyle(`"TRANSPARENT`");"
	W "`t`t}"
	& $button "AutoTargetOff" 355 142 65 "Off" "vrv.orders.autotarget" 0 $null
	& $button "AutoTargetOn" 435 142 65 "On" "vrv.orders.autotarget" 1 $null
	& $title "TalkTitle" 154 "Automatic units: radio / patrol style" $null
	& $button "TalkOff" 5 170 65 "Quiet" $v[5].Var 0 $null
	& $button "TalkOn" 85 170 65 "Radio" $v[5].Var 1 $null
	W "`t`tCreateControl(`"SecureModeTitle`", `"STATIC`")"
	W "`t`t{"
	W "`t`t`tPosition(350, 154);"
	W "`t`t`tSize(310, 8);"
	W "`t`t`tFont(`"Small`");"
	W "`t`t`tJustifyText(`"LEFT`");"
	W "`t`t`tText(`"Secure Pools: tactics for next orders:`");"
	W "`t`t`tStyle(`"TRANSPARENT`");"
	W "`t`t}"
	& $button "SecureSide" 355 170 65 "Side" "vrv.orders.securemode" 0 $null
	& $button "SecureMid" 435 170 65 "Mid" "vrv.orders.securemode" 1 $null
	& $button "SecureAggressive" 515 170 65 "Aggressive" "vrv.orders.securemode" 2 $null
	# Hunt sits in the right column like Secure Pools: heading on the row
	# below AutoBuild, choices on the button line shared with the page
	# navigation, a short explanation centred under each choice.
	& $button "HuntChaos" 355 272 65 "Chaos" "vrv.orders.huntmode" 0 $null
	& $button "HuntGroup" 435 272 65 "Group" "vrv.orders.huntmode" 1 $null
	& $button "HuntAdaptive" 515 272 65 "Adaptive" "vrv.orders.huntmode" 2 $null
	& $button "HuntDestroy" 595 272 65 "Destroy" "vrv.orders.huntmode" 3 $null
	foreach ($hint in @(
		@{ Name = "HuntTitle"; X = 350; Y = 256; Width = 310; Font = "Small"; Justify = "LEFT"; Text = "Hunt (6): tactics for new Hunt orders" },
		@{ Name = "HuntChaosNote"; X = 349; Y = 286; Width = 85; Font = "TINY"; Justify = "CENTER"; Text = "Circle / cut" },
		@{ Name = "HuntGroupNote"; X = 429; Y = 286; Width = 85; Font = "TINY"; Justify = "CENTER"; Text = "Formation" },
		@{ Name = "HuntAdaptiveNote"; X = 509; Y = 286; Width = 85; Font = "TINY"; Justify = "CENTER"; Text = "Flank + heavy" },
		@{ Name = "HuntDestroyNote"; X = 589; Y = 286; Width = 71; Font = "TINY"; Justify = "CENTER"; Text = "Rush base" }
	)) {
		W "`t`tCreateControl(`"$($hint.Name)`", `"STATIC`")"
		W "`t`t{"
		W "`t`t`tPosition($($hint.X), $($hint.Y));"
		W "`t`t`tSize($($hint.Width), 8);"
		W "`t`t`tFont(`"$($hint.Font)`");"
		W "`t`t`tJustifyText(`"$($hint.Justify)`");"
		W "`t`t`tText(`"$($hint.Text)`");"
		W "`t`t`tStyle(`"TRANSPARENT`");"
		W "`t`t}"
	}
	& $title "BuildTitle" 184 "AutoBuild at full scrap; first producer:" $null
	& $button "BuildOff" 355 184 65 "Off" 'vrv.orders.buildpriority' 0 $null
	& $button "BuildRecyclerFirst" 435 184 65 "Recycler" 'vrv.orders.buildpriority' 1 $null
	& $button "BuildFactoryFirst" 515 184 65 "Factory" 'vrv.orders.buildpriority' 2 $null
	$rows = @(@{ Name = "Recycler"; Y = 199; Base = 0; Count = 9 }, @{ Name = "Factory"; Y = 225; Base = 10; Count = 10 })
	foreach ($r in $rows) {
		W ('`t`tCreateControl("Build'+$r.Name+'Label", "STATIC") { Position(0, '+$r.Y+'); Size(60, 8); Font("TINY"); JustifyText("LEFT"); Text("'+$r.Name+'"); Style("TRANSPARENT"); }').Replace('`t',"`t")
		$stride = if ($r.Count -gt 9) { 58 } else { 62 }
		$btnW = if ($r.Count -gt 9) { 46 } else { 50 }
		$lblW = if ($r.Count -gt 9) { 56 } else { 60 }
		for ($n = 1; $n -le $r.Count; $n++) {
			$x = 70 + $stride * ($n - 1)
			$caption = if ($n -eq 10) { "0" } else { "$n" }
			$varName = if ($n -le 9) { "options.instant.string$($BuildNameStrings[$r.Name][$n - 1])" } else { "vrv.orders.buildfactoryname10" }
			& $button "Build$($r.Name)$n" $x $r.Y $btnW $caption "vrv.orders.build$($r.Name.ToLowerInvariant())item" $n $null
			& $label "Build$($r.Name)Name$n" ($x - 5) ($r.Y + 12) $lblW $varName
		}
	}
	& $title "BuildNote" 246 "AutoBuild at cap waits %d s (0 = at once):" 'vrv.orders.builddelay'
	W '`t`tCreateControl("BuildDelaySlider", "SLIDER") { ColorGroup("LISTBOX"); Position(5, 259); Size(225, 4); BorderSize(3); BevelSize(3); Style("ROLLOVER"); Cursor("Highlight"); UseVar("vrv.orders.builddelay"); }'.Replace('`t',"`t")
	& $button "BackToPlay" 5 272 65 "<< Back" $null 0 "BackToPlay"
	& $button "OpenHeal" 85 272 65 "Heal All >>" $null 0 "OpenHeal"
	& $button "Defaults" 165 272 65 "Defaults" $null 0 "Defaults"
	foreach($nav in @(@{Name='Turrets';X=0;Var='secureturretnav'},@{Name='Units';X=350;Var='secureunitnav'})) {
		W ('`t`tCreateControl("SecureNav'+$nav.Name+'Title", "STATIC") { Position('+$nav.X+', 294); Size(310, 8); Font("Small"); JustifyText("LEFT"); Text("Secure Pools '+$nav.Name+' Nav"); Style("TRANSPARENT"); }').Replace('`t',"`t")
		& $button "SecureNav$($nav.Name)Off" ($nav.X+5) 307 65 'Off' "vrv.orders.$($nav.Var)mode" 0 $null
		& $button "SecureNav$($nav.Name)Far" ($nav.X+85) 307 65 'Far first' "vrv.orders.$($nav.Var)mode" 1 $null
		& $button "SecureNav$($nav.Name)Near" ($nav.X+165) 307 65 'Near first' "vrv.orders.$($nav.Var)mode" 2 $null
	}
	& $title 'SecureNavNote' 319 'Frontline first; covered friendly zones yield. Surplus holds the enemy perimeter.' $null 'TINY'
	# T-990 / T-994: minimum mobile field scavengers (excludes deployed extractors; 0..10, default 1).
	W '`t`tCreateControl("MinScavengersTitle", "STATIC") { Position(0, 331); Size(245, 8); Font("Small"); JustifyText("LEFT"); Text("AutoBuild min mobile scavs: %d"); UseVar("vrv.orders.minscavengers"); Style("TRANSPARENT"); }'.Replace('`t',"`t")
	W '`t`tCreateControl("MinScavengersSlider", "SLIDER") { ColorGroup("LISTBOX"); Position(255, 333); Size(145, 4); BorderSize(3); BevelSize(3); Style("ROLLOVER"); Cursor("Highlight"); UseVar("vrv.orders.minscavengers"); }'.Replace('`t',"`t")
	W '`t`tCreateControl("MinScavengersNote", "STATIC") { Position(412, 332); Size(248, 8); Font("TINY"); JustifyText("LEFT"); Text("(0 = off; mobile field scavs only)"); Style("TRANSPARENT"); }'.Replace('`t',"`t")
	W '`t`tCreateControl("PortablePodTitle", "STATIC") { Position(0, 345); Size(155, 8); Font("Small"); JustifyText("LEFT"); Text("Portable Service Pod auto-use"); Style("TRANSPARENT"); }'.Replace('`t',"`t")
	& $button "PortablePodOff" 165 345 65 "Off" "vrv.orders.portablepod" 0 $null
	& $button "PortablePodOn" 245 345 65 "On" "vrv.orders.portablepod" 1 $null
	W '`t`tCreateControl("PortablePodHp", "STATIC") { Position(320, 345); Size(51, 8); Font("TINY"); JustifyText("LEFT"); Text("HP %d%%"); UseVar("vrv.orders.portablepodhp"); Style("TRANSPARENT"); }'.Replace('`t',"`t")
	W '`t`tCreateControl("PortablePodHpSlider", "SLIDER") { ColorGroup("LISTBOX"); Position(374, 346); Size(94, 4); BorderSize(3); BevelSize(3); Style("ROLLOVER"); Cursor("Highlight"); UseVar("vrv.orders.portablepodhp"); }'.Replace('`t',"`t")
	W '`t`tCreateControl("PortablePodAmmo", "STATIC") { Position(481, 345); Size(66, 8); Font("TINY"); JustifyText("LEFT"); Text("Ammo %d%%"); UseVar("vrv.orders.portablepodammo"); Style("TRANSPARENT"); }'.Replace('`t',"`t")
	W '`t`tCreateControl("PortablePodAmmoSlider", "SLIDER") { ColorGroup("LISTBOX"); Position(550, 346); Size(98, 4); BorderSize(3); BevelSize(3); Style("ROLLOVER"); Cursor("Highlight"); UseVar("vrv.orders.portablepodammo"); }'.Replace('`t',"`t")
	W '`t`tOnEvent("Defaults") { Cmd("script.vrv.escape.defaults"); }'.Replace('`t',"`t")
	W "`t`tOnEvent(`"OpenHeal`")"
	W "`t`t{"
	W "`t`t`tCmd(`"script.vrv.escape.openheal`");"
	W "`t`t}"
	W "`t`tOnEvent(`"BackToPlay`")"
	W "`t`t{"
	W "`t`t`tCmd(`"script.vrv.escape.opengame`");"
	W "`t`t}"
	W "`t}"
	W "}"


	New-Item -ItemType Directory -Force (Split-Path $Path -Parent) | Out-Null
	[System.IO.File]::WriteAllText($Path, $script:out.ToString().Replace("`r`n", "`n").Replace("`n", "`r`n"), [System.Text.Encoding]::ASCII)
	$script:written += (Split-Path $Path -Leaf)
}

# --------------------------------------------------------------------------
# Heal All in the game's Esc menu: a page of its own, opened by "Heal All >>"
# on the VRV Orders page. Every options.instant variable is taken, so its
# settings are variables of its own, made by vrv_heal_vars.cfg: the DLL runs
# that file at the start of every mission (src/shared/UnitOrders.cpp), the
# page runs it too, in case the escape screen is made first. Making a
# variable that is there already does nothing from a cfg file.

# The variables as HealAll.cpp reads them (UnitOrders.cpp kOPT_HEAL_*),
# their ranges and HealAll::DefaultSettings.
$HealOptions = @(
	@{ Var = "vrv.heal.mode"; Min = 0; Max = 2; Default = 2 },        # 0 medics, 1 Defend medics, 2 base (default)
	@{ Var = "vrv.heal.recycler"; Min = 0; Max = 95; Default = 65 },  # base call below this health (%), 0 never
	@{ Var = "vrv.heal.factory"; Min = 0; Max = 95; Default = 50 },
	@{ Var = "vrv.heal.buildings"; Min = 0; Max = 95; Default = 35 },
	@{ Var = "vrv.heal.share"; Min = 10; Max = 100; Default = 50 },   # percent of the trucks a base call takes
	@{ Var = "vrv.heal.patient"; Min = 50; Max = 100; Default = 90 }, # medics repair below this health (%)
	@{ Var = "vrv.orders.autotarget"; Min = 0; Max = 1; Default = 1 }, # 0 off, 1 auto target the enemy fighting most (default)
	@{ Var = "vrv.orders.turretsecureshare"; Min = 10; Max = 100; Default = 100 }
	@{ Var = "vrv.orders.turretdefendshare"; Min = 10; Max = 100; Default = 100 }, # percent of turrets sent on secure
	@{ Var = "vrv.orders.autobasenav"; Min = 0; Max = 1; Default = 1 },
	@{ Var = "vrv.orders.repairpercent"; Min = 1; Max = 50; Default = 25 },
	@{ Var = "vrv.orders.podseconds"; Min = 5; Max = 15; Default = 10 }
)

# Graphic Options switches (Esc > Graphic & More Options, Write-EscapeGraphic):
# vrv.lod is read from the profile when a mission's LOD lines are made;
# vrv.graphics.hudsharp toggles VRV 0.4.9b pixel-sharp MapRadar/HUD/fonts live
# (1 = pixel-sharp POINT + snap, 0 = native bilinear).
$LodOptions = @(
	@{ Var = "vrv.lod"; Min = 0; Max = 1; Default = 1 },
	@{ Var = "vrv.graphics.hudsharp"; Min = 0; Max = 1; Default = 1 }
)

function Write-HealVars([string]$Path) {
	$script:out = [System.Text.StringBuilder]::new()
	W "// VRV: the variables of VRV's pages of the in-game Esc menu."
	W "// Run by the mission DLL at the start of every mission and by vrv_escape_heal.cfg."
	W "// Generated by vrv\tools\New-InstantPages.ps1 - edit that script, not this file."
	W "//"
	W "ConfigureVarSys()"
	W "{"
	foreach ($o in @($HealOptions) + @($OrderOptions) + @($LodOptions)) {
		W "`tCreateInteger(`"$($o.Var)`", $($o.Default));"
		W "`tSetIntegerRange(`"$($o.Var)`", $($o.Min), $($o.Max));"
	}
	# T-917: the pocket service charge's key, a Windows key code the Hotkeys
	# page binds (VrvPreferences POCKET_KEY, default CapsLock = 20; 0 none).
	W '`tCreateInteger("vrv.pocket.key", 20);'.Replace('`t',"`t")
	W '`tSetIntegerRange("vrv.pocket.key", 0, 255);'.Replace('`t',"`t")
	foreach ($option in @(
		@('left', 81, 0, 255), @('right', 69, 0, 255), @('rate', 200, 30, 360),
		@('acceleration', 900, 90, 1800), @('bank', 55, 15, 85),
		@('continuous', 0, 0, 1), @('level', 1, 0, 1),
		@('enabled', 1, 0, 1), @('progressive', 1, 0, 1),
		@('startheight', 8, 2, 30), @('rampheight', 15, 2, 50), @('response', 140, 40, 320))) {
		W ("`tCreateInteger(`"vrv.airroll.{0}`", {1});" -f $option[0], $option[1])
		W ("`tSetIntegerRange(`"vrv.airroll.{0}`", {2}, {3});" -f $option)
	}
	# T-1018 (SRC-891): Experimental (IA Only) Play settings switches, default Off.
	W '`tCreateInteger("vrv.exp.ragdoll", 0);'.Replace('`t',"`t")
	W '`tSetIntegerRange("vrv.exp.ragdoll", 0, 1);'.Replace('`t',"`t")
	W '`tCreateInteger("vrv.exp.radar", 0);'.Replace('`t',"`t")
	W '`tSetIntegerRange("vrv.exp.radar", 0, 1);'.Replace('`t',"`t")
	# Native rendering experiment, default Off; read by CombatVisualsHost::Turn.
	W '`tCreateInteger("vrv.exp.markbatch", 0);'.Replace('`t',"`t")
	W '`tSetIntegerRange("vrv.exp.markbatch", 0, 1);'.Replace('`t',"`t")
	W '`tCreateInteger("script.vrv.escape.pages.ready", 0);'.Replace('`t',"`t")
	W '`tCreateInteger("script.vrv.escape.refreshready", 0);'.Replace('`t',"`t")
	W '`tCreateInteger("vrv.escape.observedopen", 0);'.Replace('`t',"`t")
	W '`tCreateInteger("vrv.escape.tabseen", -1);'.Replace('`t',"`t")
	W '`tCreateInteger("vrv.escape.custom", -1);'.Replace('`t',"`t")
	# The main menu's Options were opened (VrvPreferences::AdoptMenu), and the
	# game's colour limit at its start, hundredths (UnitOrders::ScreenEffects).
	W '`tCreateInteger("vrv.menu.shown", 0);'.Replace('`t',"`t")
	# The main menu's copy of the Ctrl+. settings pages (GamePrefs.h MenuCfg):
	# its file's mark once its variables are made, the Options opened, and the
	# page it shows.
	W '`tCreateInteger("vrv.prefs.menu.made", 0);'.Replace('`t',"`t")
	W '`tCreateInteger("vrv.prefs.menu.shown", 0);'.Replace('`t',"`t")
	W '`tCreateInteger("vrv.prefs.menu.page", 1);'.Replace('`t',"`t")
	W "`tSetIntegerRange(`"vrv.prefs.menu.page`", 1, $PrefsPageCount);"
	W '`tCreateInteger("vrv.view.startlimit", -1);'.Replace('`t',"`t")
	# The Alt jet's HUD file was run (UnitOrders::JetHud, WorkshopBootstrap);
	# T-1013 removed its JET word and seconds counter.
	W '`tCreateInteger("vrv.jet.hud", 0);'.Replace('`t',"`t")
	# The shields' HUD file was run (UnitOrders::ShieldHud, WorkshopBootstrap).
	W '`tCreateInteger("vrv.shield.hud", 0);'.Replace('`t',"`t")
	# The jet keys' names on the jet page (VrvPreferences::kJET_KEY_NAMES), and
	# the DLL made the page's Bind commands (UnitOrders.cpp kJET_BIND_COMMANDS).
	W '`tCreateString("vrv.orders.buildfactoryname10", "");'.Replace('`t',"`t")
	W '`tCreateString("vrv.jet.name1", "ALT");'.Replace('`t',"`t")
	W '`tCreateString("vrv.jet.name2", "-");'.Replace('`t',"`t")
	# T-917: the pocket key's name on the Hotkeys page
	# (VrvPreferences::kPOCKET_KEY_NAME), and the DLL made its Bind command
	# (UnitOrders.cpp kFLIGHT_BIND_COMMANDS).
	W '`tCreateString("vrv.pocket.name", "CAPSLOCK");'.Replace('`t',"`t")
	W '`tCreateString("vrv.airroll.leftname", "Q");'.Replace('`t',"`t")
	W '`tCreateString("vrv.airroll.rightname", "E");'.Replace('`t',"`t")
	W '`tCreateInteger("script.vrv.pocket.ready", 0);'.Replace('`t',"`t")
	W '`tCreateString("vrv.crosshair.nowlabel", "Minigun - Now");'.Replace('`t',"`t")
	W '`tCreateString("vrv.crosshair.afterlabel", "After (next start)");'.Replace('`t',"`t")
	W '`tCreateInteger("script.vrv.jet.ready", 0);'.Replace('`t',"`t")
	W "}"
	New-Item -ItemType Directory -Force (Split-Path $Path -Parent) | Out-Null
	[System.IO.File]::WriteAllText($Path, $script:out.ToString().Replace("`r`n", "`n").Replace("`n", "`r`n"), [System.Text.Encoding]::ASCII)
	$script:written += (Split-Path $Path -Leaf)
}

function Write-EscapeHeal([string]$Path) {
	$script:out = [System.Text.StringBuilder]::new()
	W "// ========================"
	W "// BATTLEZONE ESCAPE SCREEN"
	W "// ========================"
	W "//"
	W "// VRV: the Heal All page of the in-game Esc menu (Instant Action)."
	W "// Generated by vrv\tools\New-InstantPages.ps1 - edit that script, not this file."
	W "//"
	W "Exec(`"vrv_heal_vars.cfg`");"
	W ""
	W "CreateControl(`"VrvEscapeHeal`", `"WINDOW`")"
	W "{"
	W "`tGeometry(`"HCENTRE`", `"VCENTRE`");"
	W "`tPosition(0, 0);"
	W "`tSize(760, 345);"
	W "`tBorderSize(10);"
	W "`tBevelSize(5);"
	W "`tTabSize(180, 10);"
	W "`tStyle(`"OUTLINE`", `"INERT`");"
	W "`tTitle(`"VRV Heal All & APC`");"
	W "`tTitleFont(`"MEDIUM`");"
	W ""
	W "`tCreateControl(`"Heal`", `"WINDOW`")"
	W "`t{"
	W "`t`tPosition(50, 20);"
	W "`t`tSize(660, 300);"
	W "`t`tStyle(`"TRANSPARENT`", `"INERT`");"
	$v = $HealOptions
	& $title "ModeTitle" 0 "Service trucks on Heal All (Hunt) work as:" $null
	& $button "ModeMedics" 5 16 65 "Medics" $v[0].Var 0 $null
	& $button "ModeDefend" 85 16 65 "Defend medics" $v[0].Var 1 $null
	& $button "ModeBase" 165 16 65 "Base" $v[0].Var 2 $null
	& $title "ModeNote" 29 "Medics: spread evenly, heavy craft in the field first; they follow and repair them. Defend medics: units on Defend." $null "TINY"
	& $title "RecyclerTitle" 42 "Base call: the recycler below %d%% health calls trucks home to repair it (0: never)" $v[1].Var
	& $slider "RecyclerSlider" 42 $v[1].Var
	& $title "FactoryTitle" 70 "Base call: the factory below %d%% health (0: never)" $v[2].Var
	& $slider "FactorySlider" 70 $v[2].Var
	& $title "BuildingsTitle" 98 "Base call: any other building below %d%% health (0: never)" $v[3].Var
	& $slider "BuildingsSlider" 98 $v[3].Var
	& $title "ShareTitle" 126 "A base call takes %d%% of the trucks, the nearest first; the others stay medics" $v[4].Var
	& $slider "ShareSlider" 126 $v[4].Var
	& $title "PatientTitle" 154 "Medics repair their units, and anyone near them, below %d%% health" $v[5].Var
	& $slider "PatientSlider" 154 $v[5].Var
	& $title "QuietNote" 184 "Trucks on Heal All repair and follow without radio reports; any order from you ends their job." $null "TINY"
	# APCs: how long a craft that put its soldiers down waits on the ground
	# (AiDispatch::ApcWaitSeconds, kept in the mission by CpuDirector).
	& $title "ApcWaitTitle" 200 "APC drop: the craft waits on the ground up to %d s while its soldiers fight, then calls them back" "vrv.orders.apcwait"
	& $slider "ApcWaitSlider" 200 "vrv.orders.apcwait"
	& $button "BackToOrders" 5 272 65 "<< VRV Orders" $null 0 "BackToOrders"
	& $button "BackToGame" 85 272 65 "<< Back" $null 0 "BackToGame"
	W '`t`tOnEvent("BackToGame") { Cmd("script.vrv.escape.opengame"); }'.Replace('`t',"`t")
	W "`t`tOnEvent(`"BackToOrders`")"
	W "`t`t{"
	W "`t`t`tCmd(`"script.vrv.escape.openorders`");"
	W "`t`t}"
	W "`t}"
	W "}"

	New-Item -ItemType Directory -Force (Split-Path $Path -Parent) | Out-Null
	[System.IO.File]::WriteAllText($Path, $script:out.ToString().Replace("`r`n", "`n").Replace("`n", "`r`n"), [System.Text.Encoding]::ASCII)
	$script:written += (Split-Path $Path -Leaf)
}

# The VRV Screen page's switches of the game's boxes (HudBoxes.h).
$ScreenBoxes = @(
	@{ Name = 'Objective'; X = 220; Text = 'Objective and chat box:'; Var = 'vrv.boxes.objective' }
	@{ Name = 'Scores'; X = 440; Text = 'Scoreboard (network games):'; Var = 'vrv.boxes.stats' }
)
# VRV Screen: the screen effects of UnitOrders::ScreenEffects, opened by
# "Screen >>" on the Play page. Three rows of five columns: strength, length
# (the pods), red, green, blue. Local games only (the game ignores screen
# colours in a network game).
function Write-EscapeScreen([string]$Path) {
	$script:out = [System.Text.StringBuilder]::new()
	W "// ========================"
	W "// BATTLEZONE ESCAPE SCREEN"
	W "// ========================"
	W "//"
	W "// VRV: the screen effects page of the in-game Esc menu (Instant Action)."
	W "// Generated by vrv\tools\New-InstantPages.ps1 - edit that script, not this file."
	W "//"
	W "Exec(`"vrv_heal_vars.cfg`");"
	W ""
	W "CreateControl(`"VrvEscapeScreen`", `"WINDOW`")"
	W "{"
	W "`tGeometry(`"HCENTRE`", `"VCENTRE`");"
	W "`tPosition(0, 0);"
	W "`tSize(760, 345);"
	W "`tBorderSize(10);"
	W "`tBevelSize(5);"
	W "`tTabSize(180, 10);"
	W "`tStyle(`"OUTLINE`", `"INERT`");"
	W "`tTitle(`"VRV Screen`");"
	W "`tTitleFont(`"MEDIUM`");"
	W ""
	W "`tCreateControl(`"Screen`", `"WINDOW`")"
	W "`t{"
	W "`t`tPosition(50, 20);"
	W "`t`tSize(660, 300);"
	W "`t`tStyle(`"TRANSPARENT`", `"INERT`");"
	$cell = {
		param([string]$Name, [int]$Column, [int]$Y, [string]$Text, [string]$Var)
		$x = 132 * $Column
		W "`t`tCreateControl(`"$($Name)Title`", `"STATIC`")"
		W "`t`t{"
		W "`t`t`tPosition($x, $Y);"
		W "`t`t`tSize(124, 8);"
		W "`t`t`tFont(`"Small`");"
		W "`t`t`tJustifyText(`"LEFT`");"
		W "`t`t`tText(`"$Text`");"
		W "`t`t`tUseVar(`"$Var`");"
		W "`t`t`tStyle(`"TRANSPARENT`");"
		W "`t`t}"
		W "`t`tCreateControl(`"$($Name)Slider`", `"SLIDER`")"
		W "`t`t{"
		W "`t`t`tColorGroup(`"LISTBOX`");"
		W "`t`t`tPosition($($x + 5), $($Y + 15));"
		W "`t`t`tSize(112, 6);"
		W "`t`t`tBorderSize(3);"
		W "`t`t`tBevelSize(3);"
		W "`t`t`tStyle(`"ROLLOVER`");"
		W "`t`t`tCursor(`"Highlight`");"
		W "`t`t`tUseVar(`"$Var`");"
		W "`t`t}"
	}
	$colours = {
		param([string]$Prefix, [int]$Y, [string]$Var)
		& $cell "$($Prefix)Red" 2 $Y "Red %d" "vrv.view.$($Var)red"
		& $cell "$($Prefix)Green" 3 $Y "Green %d" "vrv.view.$($Var)green"
		& $cell "$($Prefix)Blue" 4 $Y "Blue %d" "vrv.view.$($Var)blue"
	}
	& $title "HitTitle" 0 "Incoming damage: four screen-edge indicators, relative to your current view" $null
	& $cell "Hit" 0 16 "Strength %d%%" "vrv.view.hitflash"
	& $cell "HitTime" 1 16 "Length %d/10 s" "vrv.view.hittime"
	& $colours "Hit" 16 "hit"
	& $title "HitNote" 45 "Front/back: top/bottom; sides: left/right; diagonal hits light two edges. Live settings; 0% hides indicators." $null "TINY"
	& $title "PodTitle" 62 "A service pod repairs you: a flash in its colour" $null
	& $cell "Pod" 0 78 "Strength %d%%" "vrv.view.podflash"
	& $cell "PodTime" 1 78 "Length %d/10 s" "vrv.view.podtime"
	& $colours "Pod" 78 "pod"
	& $title "AmmoTitle" 112 "An ammo pod rearms you: a flash in its colour" $null
	& $cell "Ammo" 0 128 "Strength %d%%" "vrv.view.ammoflash"
	& $cell "AmmoTime" 1 128 "Length %d/10 s" "vrv.view.ammotime"
	& $colours "Ammo" 128 "ammo"
	& $title "PodNote" 157 "Pod flashes: local games, 0% disables. Their colour limit changes next start. Damage edges work online too." $null "TINY"
	& $title "ShieldTitle" 174 "Your shield comes back whole (it takes 10% of the hull's damage first, back 60 s after the last hit): a flash" $null
	& $cell "Shield" 0 190 "Strength %d%%" "vrv.view.shieldflash"
	& $cell "ShieldTime" 1 190 "Length %d/10 s" "vrv.view.shieldtime"
	& $colours "Shield" 190 "shield"
	& $title "BettyTitle" 230 "Betty alerts (Instant Action):" $null
	& $button "BettyOff" 5 246 65 "Off" "vrv.betty.ia" 0 $null
	& $button "BettyOn" 85 246 65 "On" "vrv.betty.ia" 1 $null
	# The game's objective box (online the chat box, on the same spot) and the
	# network game's scoreboard, switched off from the next start of the game
	# (the game builds them as it starts, HudBoxes.h, T-501).
	foreach ($box in $ScreenBoxes) {
		W "`t`tCreateControl(`"$($box.Name)Title`", `"STATIC`") { Position($($box.X), 230); Size(210, 8); Font(`"Small`"); JustifyText(`"LEFT`"); Text(`"$($box.Text)`"); Style(`"TRANSPARENT`"); }"
		& $button "$($box.Name)Off" ($box.X + 5) 246 65 "Off" $box.Var 0 $null
		& $button "$($box.Name)On" ($box.X + 85) 246 65 "On" $box.Var 1 $null
	}
	W "`t`tCreateControl(`"BoxesWhen`", `"STATIC`") { Position(250, 272); Size(320, 8); Font(`"Small`"); JustifyText(`"LEFT`"); Text(`"Objective box and scoreboard: from the next start of the game.`"); Style(`"TRANSPARENT`"); }"
	& $button "BackToGame" 5 272 65 "<< Play" $null 0 "BackToGame"
	W '`t`tOnEvent("BackToGame") { Cmd("script.vrv.escape.opengame"); }'.Replace('`t',"`t")
	# The crosshair packs (Write-EscapeCrosshair).
	& $button "Crosshair" 85 272 65 "Crosshair >>" $null 0 "OpenCrosshair"
	W '`t`tOnEvent("OpenCrosshair") { Cmd("script.vrv.escape.opencrosshair"); }'.Replace('`t',"`t")
	# vacuum34's small mods (Write-EscapeExtras).
	& $button "Extras" 165 272 65 "Extras >>" $null 0 "OpenExtras"
	W '`t`tOnEvent("OpenExtras") { Cmd("script.vrv.escape.openextras"); }'.Replace('`t',"`t")
	# The Ctrl+. panel (T-507, HudTunerHost.h ShowAfterEscape): the menu
	# closes as its Resume does and the panel shows; the main menu's copy
	# opens the settings pages' (GamePrefs.h MenuCfg).
	& $button "Prefs" 585 272 65 "Ctrl+. menu >>" $null 0 "OpenPrefs"
	W '`t`tOnEvent("OpenPrefs") { Cmd("script.vrv.escape.openprefs"); }'.Replace('`t',"`t")
	W "`t}"
	W "}"

	New-Item -ItemType Directory -Force (Split-Path $Path -Parent) | Out-Null
	[System.IO.File]::WriteAllText($Path, $script:out.ToString().Replace("`r`n", "`n").Replace("`n", "`r`n"), [System.Text.Encoding]::ASCII)
	$script:written += (Split-Path $Path -Leaf)
}

# VRV Crosshair (T-499, Crosshair.h): the crosshair packs, opened by
# "Crosshair >>" on VRV Screen. The game's ten reticles, each a 4 x 4 sheet
# drawn whole: first as the game shows them now (its own, or the pack it
# started with), then each pack's own copies; a pack's radio button picks it
# for the next start of the game (the game loads its reticles as it starts).
function Write-EscapeCrosshair([string]$Path) {
	$script:out = [System.Text.StringBuilder]::new()
	W "// ========================"
	W "// BATTLEZONE ESCAPE SCREEN"
	W "// ========================"
	W "//"
	W "// VRV: the Crosshair page of the in-game Esc menu (Instant Action)."
	W "// Generated by vrv\tools\New-InstantPages.ps1 - edit that script, not this file."
	W "//"
	W "Exec(`"vrv_heal_vars.cfg`");"
	Write-PictureGroup
	W ""
	W "CreateControl(`"VrvEscapeCrosshair`", `"WINDOW`")"
	W "{"
	W "`tGeometry(`"HCENTRE`", `"VCENTRE`");"
	W "`tPosition(0, 0);"
	W "`tSize(760, 373);"
	W "`tBorderSize(10);"
	W "`tBevelSize(5);"
	W "`tTabSize(180, 10);"
	W "`tStyle(`"OUTLINE`", `"INERT`");"
	W "`tTitle(`"VRV Crosshair`");"
	W "`tTitleFont(`"MEDIUM`");"
	W ""
	W "`tCreateControl(`"Crosshair`", `"WINDOW`")"
	W "`t{"
	W "`t`tPosition(50, 20);"
	W "`t`tSize(660, 328);"
	W "`t`tStyle(`"TRANSPARENT`", `"INERT`");"
	# Two tabs over the same place (the radio buttons at the bottom, the DLL
	# shows the picked one, CrosshairHost.cpp ShowTab): the packs and the size,
	# or the colours (T-508). The rows under them are the tabs' both.
	$y = 14 + 16 * [math]::Ceiling($CrosshairPacks.Count / 5)
	W "`t`tCreateControl(`"Packs`", `"WINDOW`")"
	W "`t`t{"
	W "`t`t`tPosition(0, 0);"
	W "`t`t`tSize(660, $($y + 24));"
	W "`t`t`tStyle(`"TRANSPARENT`", `"INERT`");"
	& $title "PackTitle" 0 "Reticles: vacuum34's sets one by one. A pick counts from the next start of the game." $null
	# Five packs a row: a button's frame is 4 units outside its size.
	for ($p = 0; $p -lt $CrosshairPacks.Count; $p++) {
		& $button "Pack$p" (4 + 132 * ($p % 5)) (16 + 16 * [math]::Floor($p / 5)) 120 $CrosshairPacks[$p].Label "vrv.crosshair.pack" $p $null
	}
	& $title "SizeTitle" $y "Size: nearest pixels, no smoothing. The Minigun below compares Now / After." $null
	for ($s = 1; $s -le 12; $s++) {
		& $button "Size$s" (4 + 55 * ($s - 1)) ($y + 12) 43 "$($s * 25)%" "vrv.crosshair.size" $s $null
	}
	W "`t`t} // Packs"
	# The reticles' and the mouse cursor's colour (T-508, CrosshairColour.h),
	# a block each: its title and the sliders' values, then the mode's radio
	# buttons and the sliders (frames 4 and 3 units outside their sizes). The
	# After box below shows both (the cursor at its right, CrosshairHost.cpp).
	W "`t`tCreateControl(`"Colours`", `"WINDOW`")"
	W "`t`t{"
	W "`t`t`tPosition(0, 0);"
	W "`t`t`tSize(660, $($y + 24));"
	W "`t`t`tStyle(`"TRANSPARENT`", `"INERT`");"
	& $title "ColourTitle" 0 "Colours: Theme follows HUD colours (white outline), Hue shifts, Colorize sets custom colour." $null
	$row = 20
	foreach ($t in $CrosshairTints | Where-Object Name -ne 'radar') {
		W "`t`tCreateControl(`"$($t.Name)Title`", `"STATIC`") { Position(0, $row); Size(228, 8); Font(`"Small`"); JustifyText(`"LEFT`"); Text(`"$($t.Title)`"); Style(`"TRANSPARENT`"); }"
		$modes = @('Off', 'Hue', 'Colorize', 'Theme')
		for ($m = 0; $m -lt $modes.Count; $m++) {
			& $button "$($t.Name)Mode$m" (4 + 57 * $m) ($row + 14) 47 $modes[$m] "vrv.crosshair.$($t.Name).mode" $m $null
		}
		for ($f = 1; $f -lt $CrosshairTintFields.Count; $f++) {
			$field = $CrosshairTintFields[$f]; $x = 236 + 140 * ($f - 1); $var = "vrv.crosshair.$($t.Name).$($field.Field)"
			W "`t`tCreateControl(`"$($t.Name)$($field.Field)Value`", `"STATIC`") { Position($x, $row); Size(136, 8); Font(`"Small`"); JustifyText(`"LEFT`"); Text(`"$($field.Label)`"); UseVar(`"$var`"); Style(`"TRANSPARENT`"); }"
			W "`t`tCreateControl(`"$($t.Name)$($field.Field)Slider`", `"SLIDER`") { ColorGroup(`"LISTBOX`"); Position($x, $($row + 14)); Size(130, 6); BorderSize(3); BevelSize(3); Style(`"ROLLOVER`"); Cursor(`"Highlight`"); UseVar(`"$var`"); }"
		}
		$row += 28
	}
	& $title "CursorSizeTitle" $row "Cursor size: 25%..300% (100% = 32 px). Applies from the next start." $null
	for ($s = 1; $s -le 12; $s++) {
		& $button "CursorSize$s" (4 + 55 * ($s - 1)) ($row + 14) 43 "$($s * 25)%" "vrv.crosshair.cursor.size" $s $null
	}
	$row += 28
	& $title "RadarWhere" $row "Radar colours moved to Ctrl+. > HUD colours > Radar colours >> (lines and full sprite)." $null "TINY"
	$row += 12
	& $title "CursorNote" $row "Default cursor: VRV arrow (white outline, theme/custom fill) or Basic Cursor if enabled in Extras." $null "TINY"
	W "`t`t} // Colours"
	$y += 30
	# A row of sheets: 30 units each, 33 apart (ten fill the 330), their names
	# under them in two staggered rows (a name is wider than 33 units). The game
	# draws a control's image as its background in its colour group: white
	# VRVPICTURE (Write-PictureGroup); TRANSPARENT would hide it.
	& $title "NowTitle" $y "Now: all reticles" $null
	for ($r = 0; $r -lt $CrosshairReticles.Count; $r++) {
		W "`t`tCreateControl(`"Now$r`", `"STATIC`") { Position($(33 * $r), $($y + 12)); Size(30, 30); Image(`"$($CrosshairReticles[$r]).dds`", 0, 0, 512, 512); ColorGroup(`"VRVPICTURE`"); }"
		W "`t`tCreateControl(`"Name$r`", `"STATIC`") { Position($(if ($r) { 33 * $r - 15 } else { 0 }), $($y + 44 + 8 * ($r % 2))); Size($(if ($r) { 60 } else { 33 }), 8); Font(`"TINY`"); JustifyText(`"CENTRE`"); Text(`"$($CrosshairReticles[$r])`"); Style(`"TRANSPARENT`"); }"
	}
	# The picked pack's preview (New-CrosshairPack.ps1: its ten sheets in a
	# row, 1280 x 128, a cell 66 units under the row above): one window a
	# pack, the DLL shows the picked one (CrosshairHost.cpp ShowPick).
	for ($p = 0; $p -lt $CrosshairPacks.Count; $p++) {
		$pack = $CrosshairPacks[$p]
		W "`t`tCreateControl(`"Pick$p`", `"WINDOW`")"
		W "`t`t{"
		W "`t`t`tPosition(330, $y);"
		W "`t`t`tSize(330, 56);"
		W "`t`t`tStyle(`"TRANSPARENT`", `"INERT`");"
		if ($p -eq 0) {
			& $title "Title" 0 "Picked: the game's own" $null
		} else {
			$left = if ($pack.Without) { " $($pack.Without -replace ' ', ', ') stays the game's." } else { "" }
			& $title "Title" 0 "Picked: $($pack.Label)$left" $null
			W "`t`tCreateControl(`"Sheets`", `"STATIC`") { Position(0, 12); Size(330, 33); Image(`"$($pack.Prefix)preview.dds`", 0, 0, 1280, 128); ColorGroup(`"VRVPICTURE`"); }"
		}
		W "`t`t} // Pick$p"
	}
	$y += 62
	# The two boxes the DLL's window draws the Minigun over, Now and After
	# (CrosshairSize.h PreviewSpot has their place and size).
	W "`t`tCreateControl(`"SizePreview`", `"WINDOW`") { Position(0, $y); Size(660, 110); Style(`"TRANSPARENT`", `"INERT`");"
	foreach ($side in @(@('Now', 0, 'nowlabel'), @('After', 330, 'afterlabel'))) {
		W "`t`t`tCreateControl(`"$($side[0])Label`", `"STATIC`") { Position($($side[1]), 0); Size(330, 12); Font(`"SMALL`"); Text(`"%s`"); UseVar(`"vrv.crosshair.$($side[2])`"); JustifyText(`"CENTRE`"); Style(`"TRANSPARENT`"); }"
		W "`t`t`tCreateControl(`"$($side[0])`", `"WINDOW`") { Position($($side[1]), 12); Size(330, 98); Style(`"TRANSPARENT`", `"INERT`"); }"
	}
	W "`t`t}"
	# The buttons right under the boxes: the page stays as low as VRV Orders,
	# its title clear of the Esc menu's tabs (owner's screenshot, T-508).
	$y += 110
	& $button "Reset" 4 ($y + 4) 120 "Reset to default" $null 0 "Reset"
	$reset = @('Cmd("vrv.crosshair.pack 0");', 'Cmd("vrv.crosshair.size 4");', 'Cmd("vrv.crosshair.cursor.size 4");') + @(foreach ($t in $CrosshairTints) { foreach ($field in $CrosshairTintFields) { $def = if ($field.Field -eq 'mode') { $t.ModeDefault } else { $field.Default }; "Cmd(`"vrv.crosshair.$($t.Name).$($field.Field) $def`");" } })
	W ("`t`tOnEvent(`"Reset`") { " + ($reset -join ' ') + " }")
	& $button "BackToScreen" 136 ($y + 4) 120 "<< Screen" $null 0 "BackToScreen"
	W '`t`tOnEvent("BackToScreen") { Cmd("script.vrv.escape.openscreen"); }'.Replace('`t',"`t")
	& $button "BackToGame" 268 ($y + 4) 120 "<< Play" $null 0 "BackToGame"
	W '`t`tOnEvent("BackToGame") { Cmd("script.vrv.escape.opengame"); }'.Replace('`t',"`t")
	& $button "TabPacks" 400 ($y + 4) 120 "Packs and size" "vrv.crosshair.tab" 0 $null
	& $button "TabColours" 532 ($y + 4) 120 "Colours" "vrv.crosshair.tab" 1 $null
	W "`t}"
	W "}"

	New-Item -ItemType Directory -Force (Split-Path $Path -Parent) | Out-Null
	[System.IO.File]::WriteAllText($Path, $script:out.ToString().Replace("`r`n", "`n").Replace("`n", "`r`n"), [System.Text.Encoding]::ASCII)
	$script:written += (Split-Path $Path -Leaf)
}

# VRV Extras (T-497, Extras.h): vacuum34's mods, opened by "Extras >>" on VRV
# Screen. Cards with the mods' own Workshop pictures, four by two a page
# ($ExtrasCards, T-495), the tabs' radio buttons above them pick the page
# (the DLL shows it, ExtrasHost.cpp ShowPage); a switch's choice counts from
# the next start of the game (the game reads those files as it starts), a
# radar style's colours at once.
function Write-EscapeExtras([string]$Path) {
	$script:out = [System.Text.StringBuilder]::new()
	$inner = 318
	W "// ========================"
	W "// BATTLEZONE ESCAPE SCREEN"
	W "// ========================"
	W "//"
	W "// VRV: the Extras page of the in-game Esc menu (Instant Action)."
	W "// Generated by vrv\tools\New-InstantPages.ps1 - edit that script, not this file."
	W "//"
	W "Exec(`"vrv_heal_vars.cfg`");"
	Write-PictureGroup
	W ""
	W "CreateControl(`"VrvEscapeExtras`", `"WINDOW`")"
	W "{"
	W "`tGeometry(`"HCENTRE`", `"VCENTRE`");"
	W "`tPosition(0, 0);"
	W "`tSize(760, $($inner + 45));"
	W "`tBorderSize(10);"
	W "`tBevelSize(5);"
	W "`tTabSize(180, 10);"
	W "`tStyle(`"OUTLINE`", `"INERT`");"
	W "`tTitle(`"VRV Extras`");"
	W "`tTitleFont(`"MEDIUM`");"
	W ""
	W "`tCreateControl(`"Extras`", `"WINDOW`")"
	W "`t{"
	W "`t`tPosition(50, 20);"
	W "`t`tSize(660, $inner);"
	W "`t`tStyle(`"TRANSPARENT`", `"INERT`");"
	& $title "ExtrasTitle" 0 "vacuum34's mods, each with its Workshop picture. Off or On counts from the next start of the game." $null
	# The tabs, and the page's buttons on their right.
	for ($p = 0; $p -lt $ExtrasPages.Count; $p++) {
		& $button "Tab$p" (4 + 132 * $p) 18 120 $ExtrasPages[$p] "vrv.extras.page" $p $null
	}
	& $button "Reset" 304 18 108 "Reset to default" $null 0 "Reset"
	$reset = @($ExtrasSwitches | ForEach-Object { "Cmd(`"vrv.extras.$($_.Name) 0`");" }) + @('Cmd("vrv.extras.radar 0");', 'Cmd("vrv.boxes.objective 1");', 'Cmd("vrv.boxes.stats 1");')
	W ("`t`tOnEvent(`"Reset`") { " + ($reset -join ' ') + " }")
	& $button "BackToScreen" 424 18 108 "<< Screen" $null 0 "BackToScreen"
	W '`t`tOnEvent("BackToScreen") { Cmd("script.vrv.escape.openscreen"); }'.Replace('`t',"`t")
	& $button "BackToGame" 544 18 108 "<< Play" $null 0 "BackToGame"
	W '`t`tOnEvent("BackToGame") { Cmd("script.vrv.escape.opengame"); }'.Replace('`t',"`t")
	# A card: 160 units of a 165 column, 124 of a 132 row. Its picture (the
	# game draws an image as the control's background in its colour group,
	# VRVPICTURE white), name, line and buttons (frames 4 units outside).
	for ($p = 0; $p -lt $ExtrasPages.Count; $p++) {
		W "`t`tCreateControl(`"Page$p`", `"WINDOW`")"
		W "`t`t{"
		W "`t`t`tPosition(0, 34);"
		W "`t`t`tSize(660, 256);"
		W "`t`t`tStyle(`"TRANSPARENT`", `"INERT`");"
		$cards = @($ExtrasCards | Where-Object { $_.Page -eq $p })
		for ($c = 0; $c -lt $cards.Count; $c++) {
			$card = $cards[$c]
			$x = 2 + 165 * ($c % 4); $y = 132 * [math]::Floor($c / 4)
			$n = "Card$c"
			W "`t`t`tCreateControl(`"$($n)Picture`", `"STATIC`") { Position($($x + 36), $y); Size(88, 88); Image(`"vrv_preview_$($card.Key).dds`", 0, 0, 256, 256); ColorGroup(`"VRVPICTURE`"); }"
			W "`t`t`tCreateControl(`"$($n)Name`", `"STATIC`") { Position($x, $($y + 91)); Size(160, 8); Font(`"Small`"); JustifyText(`"CENTRE`"); Text(`"$($card.Name)`"); Style(`"TRANSPARENT`"); }"
			W "`t`t`tCreateControl(`"$($n)Line`", `"STATIC`") { Position($x, $($y + 101)); Size(160, 8); Font(`"TINY`"); JustifyText(`"CENTRE`"); Text(`"$($card.Line)`"); Style(`"TRANSPARENT`"); }"
			if ($card.Var) {
				W "`t`t`tCreateControl(`"$($n)Off`", `"BUTTON`") { ColorGroup(`"LISTBOX`"); Position($($x + 8), $($y + 115)); Size(66, 4); BorderSize(4); BevelSize(2); Style(`"ROLLOVER`", `"RADIO`", `"OUTLINE`"); Font(`"TINY`"); Text(`"Off`"); Cursor(`"Highlight`"); UseVar(`"$($card.Var)`"); Value($($card.Off)); }"
				# A radio button tells its window of a click (Button::Select), not of a press.
				$also = if ($card.Also) { " NotifyParent(`"Button::Select`", `"$($n)Also`");" } else { "" }
				W "`t`t`tCreateControl(`"$($n)On`", `"BUTTON`") { ColorGroup(`"LISTBOX`"); Position($($x + 86), $($y + 115)); Size(66, 4); BorderSize(4); BevelSize(2); Style(`"ROLLOVER`", `"RADIO`", `"OUTLINE`"); Font(`"TINY`"); Text(`"On`"); Cursor(`"Highlight`"); UseVar(`"$($card.Var)`"); Value($($card.On));$also }"
				if ($card.Also) { W "`t`t`tOnEvent(`"$($n)Also`") { Cmd(`"$($card.Also)`"); }" }
			} elseif ($card.Open) {
				W "`t`t`tCreateControl(`"$($n)Open`", `"BUTTON`") { ColorGroup(`"LISTBOX`"); Position($($x + 30), $($y + 115)); Size(100, 4); BorderSize(4); BevelSize(2); Style(`"ROLLOVER`", `"OUTLINE`"); Font(`"TINY`"); Text(`"$($card.Button)`"); Cursor(`"Highlight`"); NotifyParent(`"Button::Press`", `"$($n)Open`"); }"
				W "`t`t`tOnEvent(`"$($n)Open`") { Cmd(`"script.vrv.escape.$($card.Open)`"); }"
			} else {
				W "`t`t`tCreateControl(`"$($n)Where`", `"STATIC`") { Position($x, $($y + 113)); Size(160, 8); Font(`"TINY`"); JustifyText(`"CENTRE`"); Text(`"$($card.Where)`"); Style(`"TRANSPARENT`"); }"
			}
		}
		W "`t`t} // Page$p"
	}
	& $title "Note" 296 "Radar: its colours at once, its rim from the next start. NO CHAT&STATS hides the chat box too. BZ1 UI or Mirrored UI, not both." $null "TINY"
	& $title "Sources" 306 "The mods: vacuum34's on the Workshop, as published, fixed for this game where they need it (VRV's extras\SOURCES.md, extras\FOLDER.md)." $null "TINY"
	W "`t}"
	W "}"

	New-Item -ItemType Directory -Force (Split-Path $Path -Parent) | Out-Null
	[System.IO.File]::WriteAllText($Path, $script:out.ToString().Replace("`r`n", "`n").Replace("`n", "`r`n"), [System.Text.Encoding]::ASCII)
	$script:written += (Split-Path $Path -Leaf)
}

# VRV Jet: the player's jetpack (UnitOrders::PlayerJets, JetBoost.h),
# opened by "Jet >>" on the Play page: on, thrust, burn, start height,
# cooldown, two keys, a Defaults button for these (the cfg itself, for tuning).
$JetVars = @('vrv.jet.on', 'vrv.jet.ai', 'vrv.jet.thrust', 'vrv.jet.burn', 'vrv.jet.cooldown', 'vrv.jet.key1', 'vrv.jet.key2')
function Write-EscapeJet([string]$Path) {
	$script:out = [System.Text.StringBuilder]::new()
	W "// ========================"
	W "// BATTLEZONE ESCAPE SCREEN"
	W "// ========================"
	W "//"
	W "// VRV: the Jet page of the in-game Esc menu (Instant Action)."
	W "// Generated by vrv\tools\New-InstantPages.ps1 - edit that script, not this file."
	W "//"
	W "Exec(`"vrv_heal_vars.cfg`");"
	W ""
	W "CreateControl(`"VrvEscapeJet`", `"WINDOW`")"
	W "{"
	W "`tGeometry(`"HCENTRE`", `"VCENTRE`");"
	W "`tPosition(0, 0);"
	W "`tSize(760, 345);"
	W "`tBorderSize(10);"
	W "`tBevelSize(5);"
	W "`tTabSize(180, 10);"
	W "`tStyle(`"OUTLINE`", `"INERT`");"
	W "`tTitle(`"VRV Jet`");"
	W "`tTitleFont(`"MEDIUM`");"
	W ""
	W "`tCreateControl(`"Jet`", `"WINDOW`")"
	W "`t{"
	W "`t`tPosition(50, 20);"
	W "`t`tSize(660, 300);"
	W "`t`tStyle(`"TRANSPARENT`", `"INERT`");"
	& $title "OnTitle" 0 "Jet: the jet key pushes your hover craft along its own up: off the ground, off a wall, or, leaning, forward" $null
	& $button "JetOff" 5 16 65 "Off" "vrv.jet.on" 0 $null
	& $button "JetOn" 85 16 65 "On" "vrv.jet.on" 1 $null
	& $title "ThrustTitle" 42 "Thrust: %d m/s faster upward each second of the burn (the game's gravity takes about 12)" "vrv.jet.thrust"
	& $slider "ThrustSlider" 42 "vrv.jet.thrust"
	& $title "BurnTitle" 70 "Burn: at most %d/10 s while the jet key is held" "vrv.jet.burn"
	& $slider "BurnSlider" 70 "vrv.jet.burn"
	& $title "CooldownTitle" 98 "Cooldown: %d/10 s after a whole burn; a shorter one waits its share" "vrv.jet.cooldown"
	& $slider "CooldownSlider" 98 "vrv.jet.cooldown"
	& $title "AiJetTitle" 126 "AI uses Jet: terrain climbs, airborne counters and flanking (Hover Aces keep their own flight)" $null
	& $button "AiJetOff" 5 140 65 "Off" "vrv.jet.ai" 0 $null
	& $button "AiJetOn" 85 140 65 "On" "vrv.jet.ai" 1 $null
	& $title "Note" 156 "One burn per press, anywhere: hold the key for a long push, tap it for a short one; the next needs the key let go and the cooldown run out." $null "TINY"
	& $title "HudNote" 168 "By the hull and ammo gauge: a band along the ammo arc filling up as the cooldown runs." $null "TINY"
	& $title "LocalNote" 180 "Defaults: Alt, 60, 0.6 s, 10 s: about 40 m up from level ground. A key the game uses keeps its own action too." $null "TINY"
	# Network games (UnitOrders::PlayerJets): one set of rules for all, and
	# the game's own synced Special Weapon key.
	& $title "NetworkNote" 236 "Special Weapon (Input > Control) fires it too, unless the craft has a special weapon. Online: only that key, defaults for all." $null "TINY"
	# The jet keys, two slots as the game's Controls page has: a key's name,
	# Bind (the mission DLL takes the next key pressed, UnitOrders::JetKeys)
	# and Clear. The main menu runs no DLL and shows the names only
	# (Write-ShellOptions replaces this block).
	W "`t`t// Jet keys: bound by the mission DLL."
	& $title "KeyTitle" 198 "Jet keys: Bind, then press any key or mouse button; Esc keeps the old key." $null
	for ($k = 1; $k -le 2; $k++) {
		$x = 5 + 325 * ($k - 1)
		W "`t`tCreateControl(`"KeyName$k`", `"STATIC`") { Position($x, 214); Size(110, 8); Font(`"Small`"); JustifyText(`"LEFT`"); Text(`"$($k): %s`"); UseVar(`"vrv.jet.name$k`"); Style(`"TRANSPARENT`"); }"
		& $button "KeyBind$k" ($x + 115) 214 65 "Bind" $null 0 "KeyBind$k"
		W "`t`tOnEvent(`"KeyBind$k`") { Cmd(`"script.vrv.jet.bind$k`"); }"
		& $button "KeyClear$k" ($x + 195) 214 65 "Clear" $null 0 "KeyClear$k"
		W "`t`tOnEvent(`"KeyClear$k`") { Cmd(`"vrv.jet.key$k 0`"); }"
	}
	W "`t`t// Jet keys end."
	& $button "BackToGame" 5 272 65 "<< Play" $null 0 "BackToGame"
	W '`t`tOnEvent("BackToGame") { Cmd("script.vrv.escape.opengame"); }'.Replace('`t',"`t")
	& $button "JetDefaults" 85 272 65 "Defaults" $null 0 "JetDefaults"
	$values = foreach ($var in $JetVars) { ($OrderOptions | Where-Object { $_.Var -eq $var }).Default }
	$cmds = for ($i = 0; $i -lt $JetVars.Count; $i++) { "Cmd(`"$($JetVars[$i]) $($values[$i])`");" }
	W "`t`tOnEvent(`"JetDefaults`") { $($cmds -join ' ') }"
	W "`t}"
	W "}"
	New-Item -ItemType Directory -Force (Split-Path $Path -Parent) | Out-Null
	[System.IO.File]::WriteAllText($Path, $script:out.ToString().Replace("`r`n", "`n").Replace("`n", "`r`n"), [System.Text.Encoding]::ASCII)
	$script:written += (Split-Path $Path -Leaf)
}

# VRV Hotkeys: every key VRV adds, for a player to look up ("Hotkeys >>" on
# the Play page and in the main menu's Options). A new hotkey gets its row
# here and in docs/CONTROLS.md (Test-EscapeMenu checks both). Where: All
# Games, Local Games (Instant Action, or MPI with networking off), IA and
# MPI, Network Games, Editor. The game shows some words its own way (its
# string table: "All games" came out "All Games", "Special Weapon" as
# "SPECIAL WEAPON:"), hence the capitals and "Spec. Weapon".
$Hotkeys = @(
	@{ Section = 'In a mission'; Keys = @(
		@{ Key = 'Ctrl+.'; Text = 'Settings / HUD layout; Hotkeys by mode >> explains each view and input context'; Where = 'All Games' },
		@{ Key = 'Arrows, Enter'; Text = 'Every menu and the HUD panel: gold frame, arrows move it, Enter presses; PgUp/PgDn'; Where = 'Games, Menu' },
		@{ Key = 'WASD, RMB drag'; Text = 'In Satellite: pan camera and wheel zoom; Q/E/F/X/Z/G/T grid (tabs: Ctrl+. > Satellite)'; Where = 'All Games' },
		@{ Key = 'Shift+LMB'; Text = 'In Satellite: queue waypoint (FPS: Ctrl+Shift+Space; Backspace pops last, X clears)'; Where = 'IA and MPI' },
		@{ Key = 'Ctrl+1..0'; Text = 'In Satellite: bind control group; 1..0 recalls (double-tap centers) when menu closed'; Where = 'All Games' },
		@{ Key = '4'; Text = 'Toggle enter Com Bunker / Satellite (if bunker exists; exits from Satellite)'; Where = 'All Games' },
		@{ Key = 'Alt'; Text = 'Jet: your hover craft pushes off along its own up (keys: Esc > Play > Jet >>)'; Where = 'Local Games' },
		@{ Key = 'Spec. Weapon'; Text = 'Jet online: the game''s Special Weapon key, on a craft without a special weapon'; Where = 'Network Games' },
		@{ Key = '6'; Text = 'Hunt / role orders. Constructor builds an empty Scout (IA).'; Where = 'IA and MPI' },
		@{ Key = '7'; Text = 'Defend: craft guard pools, scavengers and base; turrets take perimeter stations'; Where = 'IA and MPI' },
		@{ Key = '8'; Text = 'Secure Pools: craft and turrets take the forward pools (mode: Esc > VRV Orders)'; Where = 'IA and MPI' },
		@{ Key = '9'; Text = 'With your recycler selected: Auto Service Pod on / off'; Where = 'IA and MPI' },
		@{ Key = 'CapsLock'; Text = 'Portable Service Pod: repair and reload with one of two charges (rebind below)'; Where = 'IA and MPI' },
		@{ Key = 'Q / E'; Text = 'Air roll left / right around the nose-to-tail axis (rebind in Air Roll)'; Where = 'IA / MP' },
		@{ Key = 'F'; Text = 'Recycler/factory: AutoBuild on / off; aiming at friendly craft: Follow Me'; Where = 'IA and MPI' },
		@{ Key = 'Space'; Text = 'Attack-move to individual formation places (Ctrl+. > Form)'; Where = 'IA / MP' },
		@{ Key = 'Shift+Space'; Text = 'Aimed ground Go To / Attack-Move (ignores hovered units)'; Where = 'IA / MP' },
		@{ Key = 'Ctrl+Space'; Text = 'Forced Go To in formation, without stopping to answer fire'; Where = 'IA / MP' },
		@{ Key = 'Ctrl+2, nav'; Text = 'Go To Nav that does not stop to answer fire (or 2, then Ctrl+ the nav''s number)'; Where = 'Local Games' },
		@{ Key = 'Ctrl+,'; Text = 'The game''s five test cheats on / off at once, the map editor''s among them'; Where = 'Local Games' }) },
	@{ Section = 'Map editor'; Keys = @(
		@{ Key = 'Ctrl+K'; Text = 'Map editor open / close (switches the editor''s cheat on when it is off)'; Where = 'Local Games' },
		@{ Key = 'Alt+K'; Text = 'In the editor: the list of its own hotkeys (brush size, shape, mode, tools, view)'; Where = 'Editor' },
		@{ Key = 'Ctrl+Z'; Text = 'Undo path edit in Paths; other editor tools keep native undo'; Where = 'Editor' },
		@{ Key = 'Wheel'; Text = 'In the editor: zoom in and out'; Where = 'Editor' }) }
	@{ Section = 'Video filming'; Keys = @(
		@{ Key = 'Shift+F5'; Text = 'Selective filming HUD; choose retained elements under Ctrl+. > Camera view > Video'; Where = 'All Games' },
		@{ Key = 'Ctrl+/'; Text = 'Open / close Video settings directly, with cheats enabled'; Where = 'Solo' },
		@{ Key = 'Ctrl+F6'; Text = 'Pause / resume VRV AI script decisions; existing native orders continue'; Where = 'Solo' },
		@{ Key = 'Z / X / C'; Text = 'Select configured normal camera speed 1 / 2 / 3'; Where = 'Free camera' },
		@{ Key = 'Shift+F12'; Text = 'Free camera; own movement, smoothing, lens, pitch / yaw / roll in Video settings'; Where = 'All Games' },
		@{ Key = 'WASD, R/F'; Text = 'Free camera move / rise / descend; mouse or arrows aim; Shift fast, Ctrl precise'; Where = 'Free camera' },
		@{ Key = 'Ctrl+F8'; Text = 'Freeze / resume world (Camera Pod only); shortcuts can be rebound under Video > Hotkeys'; Where = 'Solo Pod' },
		@{ Key = 'Ctrl+F7 / F9'; Text = 'Slower / faster world time (Camera Pod only); shortcuts can be rebound'; Where = 'Solo Pod' },
		@{ Key = 'Ctrl+F10'; Text = 'Normal world time; also restored on leaving Camera Pod'; Where = 'Solo Pod' },
		@{ Key = 'Alt+Home / L'; Text = 'Return camera to start / level horizon; shortcuts can be rebound'; Where = 'Free camera' },
		@{ Key = 'Alt+Q / E'; Text = 'Hold to roll camera left / right; shortcuts can be rebound'; Where = 'Free camera' },
		@{ Key = 'Alt+Num+ / -'; Text = 'Hold to zoom camera in / out; shortcuts can be rebound'; Where = 'Free camera' },
		@{ Key = 'Ctrl+F11'; Text = 'Native frame recording; folder, layers and FPS on Video > Capture (Ctrl+Shift+F11 stops)'; Where = 'Camera' }) }
)
# The page, as tall as VRV Orders: a row a key (Small) with what it does
# and where (TINY), the sections between, all above the Back button.
function Write-EscapeKeys([string]$Path) {
	$script:out = [System.Text.StringBuilder]::new()
	W "// ========================"
	W "// BATTLEZONE ESCAPE SCREEN"
	W "// ========================"
	W "//"
	W "// VRV: the Hotkeys page of the in-game Esc menu (Instant Action)."
	W "// Generated by vrv\tools\New-InstantPages.ps1 - edit that script, not this file."
	W "//"
	W "CreateControl(`"VrvEscapeKeys`", `"WINDOW`")"
	W "{"
	W "`tGeometry(`"HCENTRE`", `"VCENTRE`");"
	W "`tPosition(0, 0);"
	W "`tSize(760, 373);"
	W "`tBorderSize(10);"
	W "`tBevelSize(5);"
	W "`tTabSize(180, 10);"
	W "`tStyle(`"OUTLINE`", `"INERT`");"
	W "`tTitle(`"VRV Hotkeys`");"
	W "`tTitleFont(`"MEDIUM`");"
	W ""
	W "`tCreateControl(`"Keys`", `"WINDOW`")"
	W "`t{"
	W "`t`tPosition(50, 20);"
	W "`t`tSize(660, 356);"
	W "`t`tStyle(`"TRANSPARENT`", `"INERT`");"
	$cell = {
		param([string]$Name, [int]$X, [int]$Y, [int]$Width, [string]$Font, [string]$Text)
		W "`t`tCreateControl(`"$Name`", `"STATIC`") { Position($X, $Y); Size($Width, 8); Font(`"$Font`"); JustifyText(`"LEFT`"); Text(`"$Text`"); Style(`"TRANSPARENT`"); }"
	}
	$y = 20
	$row = 0
	W '		CreateControl("Page0", "STATIC") { Position(0,0); Size(660,350); Style("TRANSPARENT");'
	& $title "Title" 0 "VRV's keys and where they work. Local games: Instant Action, or multiplayer with networking off." $null
	foreach ($section in $Hotkeys) {
		if($section.Section -eq "Video filming") {
			if($y -gt 328){throw "Hotkeys game page overlaps navigation."}
			if($y -gt 310){throw "Hotkeys: the pocket key row needs the space above y 310."}
			W 'CreateControl("PocketTitle", "STATIC") { Position(0, 310); Size(660, 8); Font("Small"); JustifyText("LEFT"); Text("Portable Service Pod: Bind, then press a key or mouse button. Esc cancels."); Style("TRANSPARENT"); }'
			W 'CreateControl("PocketName", "STATIC") { Position(5, 322); Size(150, 8); Font("Small"); JustifyText("LEFT"); Text("Key: %s"); UseVar("vrv.pocket.name"); Style("TRANSPARENT"); }'
			W 'CreateControl("PocketBind", "BUTTON") { ColorGroup("LISTBOX"); Position(160, 322); Size(65, 4); BorderSize(4); BevelSize(2); Style("ROLLOVER", "OUTLINE"); Font("TINY"); Text("Bind"); Cursor("Highlight"); NotifyParent("Button::Press", "PocketBind"); }'
			W 'OnEvent("PocketBind") { Cmd("script.vrv.pocket.bind"); }'
			W 'CreateControl("PocketClear", "BUTTON") { ColorGroup("LISTBOX"); Position(240, 322); Size(65, 4); BorderSize(4); BevelSize(2); Style("ROLLOVER", "OUTLINE"); Font("TINY"); Text("Clear"); Cursor("Highlight"); NotifyParent("Button::Press", "PocketClear"); }'
			W 'OnEvent("PocketClear") { Cmd("vrv.pocket.key 0"); }'
			W 'CreateControl("AirRoll", "BUTTON") { Position(315,336); Size(155,12); Font("TINY"); Text("Air Roll >>"); NotifyParent("Button::Press","AirRoll"); }'
			W 'OnEvent("AirRoll") { Cmd("iface.deactivate |VrvEscapeKeys.Keys.Page0"); Cmd("iface.activate |VrvEscapeKeys.Keys.Page2"); }'
			W 'CreateControl("Filming", "BUTTON") { Position(480,336); Size(170,12); Font("TINY"); Text("Filming keys >>"); NotifyParent("Button::Press","Filming"); }'
			W 'OnEvent("Filming") { Cmd("iface.deactivate |VrvEscapeKeys.Keys.Page0"); Cmd("iface.activate |VrvEscapeKeys.Keys.Page1"); }'
			W "}"
			W 'CreateControl("Page1", "STATIC") { Position(0,0); Size(660,350); Style("TRANSPARENT");'
			W 'CreateControl("GameKeys", "BUTTON") { Position(480,336); Size(170,12); Font("TINY"); Text("<< Game keys"); NotifyParent("Button::Press","GameKeys"); }'
			W 'OnEvent("GameKeys") { Cmd("iface.deactivate |VrvEscapeKeys.Keys.Page1"); Cmd("iface.activate |VrvEscapeKeys.Keys.Page0"); }'
			$y=20
		}
		& $cell "Section$row" 0 $y 660 "Small" "$($section.Section):"
		$y += 14
		foreach ($k in $section.Keys) {
			# Lengths that still fit their column (Small about 6.6 units a
			# character, TINY about 5.3).
			if ($k.Key.Length -gt 15 -or $k.Text.Length -gt 88 -or $k.Where.Length -gt 14) { throw "Hotkey $($k.Key): a column's text is too long for the page" }
			if ($k.Text.Contains('"') -or $k.Key.Contains('"')) { throw "Hotkey $($k.Key): no quotes in a cfg string" }
			$row++
			& $cell "Key$row" 5 $y 100 "Small" $k.Key
			& $cell "What$row" 110 $y 465 "TINY" $k.Text
			& $cell "Where$row" 580 $y 80 "TINY" $k.Where
			$y += 10
		}
		$y += 4
	}
	if ($y -gt 328) { throw "Hotkeys: $row rows end at y $y, under the Back button (328): split the page" }
	W "}"
	W 'CreateControl("Page2", "STATIC") { Position(0,0); Size(660,350); Style("TRANSPARENT");'
	Write-Title 'RollTitle' 0 0 660 'Air Roll' 'SMALL'
	Write-Title 'RollDescription' 0 18 660 'Roll strength builds as the craft rises. Set the start height above its hover cushion.' 'TINY'
	$bindY = 40
	foreach ($direction in @('Left', 'Right')) {
		$dir = $direction.ToLowerInvariant()
		Write-Title "Roll${direction}Name" 5 $bindY 150 "${direction}: %s" 'SMALL' "vrv.airroll.${dir}name"
		W "CreateControl(`"Roll${direction}Bind`", `"BUTTON`") { ColorGroup(`"LISTBOX`"); Position(160,$bindY); Size(65,4); BorderSize(4); BevelSize(2); Style(`"ROLLOVER`",`"OUTLINE`"); Font(`"TINY`"); Text(`"Bind`"); Cursor(`"Highlight`"); NotifyParent(`"Button::Press`",`"Roll${direction}Bind`"); }"
		W "OnEvent(`"Roll${direction}Bind`") { Cmd(`"script.vrv.airroll.bind$dir`"); }"
		W "CreateControl(`"Roll${direction}Clear`", `"BUTTON`") { ColorGroup(`"LISTBOX`"); Position(240,$bindY); Size(65,4); BorderSize(4); BevelSize(2); Style(`"ROLLOVER`",`"OUTLINE`"); Font(`"TINY`"); Text(`"Clear`"); Cursor(`"Highlight`"); NotifyParent(`"Button::Press`",`"Roll${direction}Clear`"); }"
		W "OnEvent(`"Roll${direction}Clear`") { Cmd(`"vrv.airroll.$dir 0`"); }"
		$bindY += 20
	}
	$rollY = 87
	foreach ($row in @(
		@('Start', 'Start height %d m', 'startheight'),
		@('Ramp', 'Rise to full strength %d m', 'rampheight'),
		@('Response', 'Smoothing time %d ms', 'response'),
		@('Rate', 'Max roll rate %d deg/s', 'rate'),
		@('Acceleration', 'Roll acceleration %d deg/s/s', 'acceleration'),
		@('Bank', 'Max bank angle in Bank mode %d deg', 'bank'))) {
		$var = "vrv.airroll.$($row[2])"
		Write-Title "Roll$($row[0])Title" 5 $rollY 315 $row[1] 'SMALL' $var
		Write-Slider "Roll$($row[0])Slider" 330 $rollY 278 $var
		$rollY += 23
	}
	$airToggle = @(@{ Name = 'Off'; Text = 'Off'; Value = 0 }, @{ Name = 'On'; Text = 'On'; Value = 1 })
	Write-RadioRow 'RollEnabled' 5 229 164 'Air Roll' 'vrv.airroll.enabled' $airToggle 84
	Write-RadioRow 'RollProgress' 5 251 164 'Gradual strength' 'vrv.airroll.progressive' $airToggle 84
	Write-RadioRow 'RollMode' 5 273 164 'While held' 'vrv.airroll.continuous' @(
		@{ Name = 'Bank'; Text = 'Bank'; Value = 0 }, @{ Name = 'Full'; Text = 'Full roll'; Value = 1 }) 84
	Write-RadioRow 'RollLevel' 5 295 164 'Level on release' 'vrv.airroll.level' $airToggle 84
	W 'CreateControl("RollGameKeys", "BUTTON") { Position(480,336); Size(170,12); Font("TINY"); Text("<< Game keys"); NotifyParent("Button::Press","RollGameKeys"); }'
	W 'OnEvent("RollGameKeys") { Cmd("iface.deactivate |VrvEscapeKeys.Keys.Page2"); Cmd("iface.activate |VrvEscapeKeys.Keys.Page0"); }'
	W '}'
	W 'OnEvent("Control::ActivateSelf") { Cmd("iface.activate |VrvEscapeKeys.Keys.Page0"); Cmd("iface.deactivate |VrvEscapeKeys.Keys.Page1"); Cmd("iface.deactivate |VrvEscapeKeys.Keys.Page2"); }'
	& $button "BackToGame" 5 336 65 "<< Back" $null 0 "BackToGame"
	W '`t`tOnEvent("BackToGame") { Cmd("script.vrv.escape.opengame"); }'.Replace('`t',"`t")
	W "`t}"
	W "}"
	New-Item -ItemType Directory -Force (Split-Path $Path -Parent) | Out-Null
	[System.IO.File]::WriteAllText($Path, $script:out.ToString().Replace("`r`n", "`n").Replace("`n", "`r`n"), [System.Text.Encoding]::ASCII)
	$script:written += (Split-Path $Path -Leaf)
}

# --------------------------------------------------------------------------
# VRV's settings in the main menu's Options (vrv_shell_options.cfg). The
# game's options screen shares the Play page with the Esc menu; the mission
# DLL writes a copy of that screen into the profile's addon folder that runs
# this file and the profile's values (src/shared/RuntimeData.h
# ProjectShellOptions, VrvPreferences::StoreMenu). No mission DLL runs in the
# main menu, so the pages are the Esc menu's own with the cfg switching them
# itself, and the next mission takes the changes into the profile
# (VrvPreferences::AdoptMenu). Hover aces are set per game on Instant
# Action's page 2 there, and the block says so.

# VrvPreferences.h: the settings the main menu shows (MenuSetting), with
# their ranges and defaults.
function Get-MenuSettings {
	$header = [IO.File]::ReadAllText((Join-Path (Split-Path $PSScriptRoot -Parent) 'src\shared\VrvPreferences.h'))
	$enum = [regex]::Match($header, 'enum \{([^}]*)\}').Groups[1].Value
	$index = @{}
	foreach ($name in @('COUNT', 'ORDERS', 'INPUT_PITCH', 'INPUT_STEER', 'MIN_SCAVENGERS', 'POCKET_AUTO', 'POCKET_AUTO_AMMO')) {
		$m = [regex]::Match($enum, "\b$name = (\d+)")
		if (-not $m.Success) { throw "VrvPreferences.h: enum value $name missing" }
		$index[$name] = [int]$m.Groups[1].Value
	}
	$table = [regex]::Match($header, '(?s)options\[COUNT\] = \{(.*?)\n\};').Groups[1].Value
	$all = @([regex]::Matches($table, '\{ "([^"]+)", (-?\d+), (-?\d+), (-?\d+) \}') | ForEach-Object {
		[pscustomobject]@{ Var = $_.Groups[1].Value; Min = [int]$_.Groups[2].Value; Max = [int]$_.Groups[3].Value; Default = [int]$_.Groups[4].Value }
	})
	if ($all.Count -ne $index.COUNT) { throw "VrvPreferences.h: $($all.Count) settings read, COUNT is $($index.COUNT)" }
	for ($i = 0; $i -lt $index.ORDERS; $i++) {
		if (($i -ne $index.INPUT_PITCH) -and ($i -ne $index.INPUT_STEER)) { $all[$i] }
	}
	$all[$index.MIN_SCAVENGERS]
	for ($i = $index.POCKET_AUTO; $i -le $index.POCKET_AUTO_AMMO; $i++) { $all[$i] }
}

# VRV's pages there, each one the Esc menu's vrv_escape_<page>.cfg.
$ShellPages = @('Orders', 'Heal', 'Screen', 'Jet', 'Keys')
# The Ctrl+. settings pages (T-507, GamePrefs.h MenuCfg): the package carries
# their defaults; the mission DLL writes the player's copy into addon\VRV Menu.
$ShellPrefsPages = @(1..$PrefsPageCount | ForEach-Object { "Prefs$_" })
# Show one page of the Play tab: the game's Play page with VRV's block
# (Play) or one of VRV's pages.
function Get-ShellOpen([string]$Page) {
	$lines = @()
	foreach ($p in @($ShellPages) + @($ShellPrefsPages)) {
		if ($p -ne $Page) { $lines += "FadeOut(`"|VrvShell$p`");" }
	}
	if ($Page -eq 'Play') {
		$lines += 'FadeIn("|EscapePlay");', 'FadeIn("|VrvShellPlay");'
	} else {
		# The settings pages light their tab by this variable (vrv_heal_vars.cfg).
		if ($ShellPrefsPages -contains $Page) { $lines += "Cmd(`"vrv.prefs.menu.page $($Page.Substring(5))`");" }
		$lines += 'FadeOut("|EscapePlay");', 'FadeOut("|VrvShellPlay");', "FadeIn(`"|VrvShell$Page`");"
	}
	return $lines -join ' '
}

function Write-ShellOptions([string]$Path) {
	$settings = @(Get-MenuSettings)
	# The pages' own ranges and defaults are the profile's.
	foreach ($o in @($HealOptions) + @($OrderOptions)) {
		$s = $settings | Where-Object { $_.Var -eq $o.Var }
		if ($s -and (($s.Min -ne $o.Min) -or ($s.Max -ne $o.Max) -or ($s.Default -ne $o.Default))) {
			throw "$($o.Var): the Esc pages say $($o.Min)..$($o.Max), default $($o.Default); VrvPreferences.h $($s.Min)..$($s.Max), default $($s.Default)"
		}
	}
	$defaults = ($settings | ForEach-Object { "Cmd(`"$($_.Var) $($_.Default)`");" }) -join ' '
	$script:out = [System.Text.StringBuilder]::new()
	W "// ========================"
	W "// BATTLEZONE OPTION SCREEN"
	W "// ========================"
	W "//"
	W "// VRV: its settings in the main menu's Options, run by the options screen the"
	W "// mission DLL writes into the profile (addon\VRV Menu). The Esc menu's pages; the"
	W "// next mission takes the changes into the profile."
	W "// Generated by vrv\tools\New-InstantPages.ps1 - edit that script, not this file."
	W "//"
	W "Exec(`"vrv_heal_vars.cfg`");"
	W ""
	# The block, in the free right end of the Play page's right column, its
	# buttons on the stock rows (186, 216, 246, 276, 306; titles 16 above):
	# Hotkeys >> takes the place of the Esc menu's VRV Orders >>.
	W @'
CreateControl("VrvShellPlay", "WINDOW")
{
	Geometry("HCENTRE", "VCENTRE");
	Position(0, 0);
	Size(760, 345);
	Style("TRANSPARENT", "INERT");
	CreateControl("Vrv", "WINDOW")
	{
		Position(550, 170);
		Size(200, 150);
		Style("TRANSPARENT", "INERT");
'@
	$blockTitle = {
		param([string]$Name, [int]$Y, [string]$Text, [string]$Font)
		W "`t`tCreateControl(`"$Name`", `"STATIC`") { Position(0, $Y); Size(200, 8); Font(`"$Font`"); JustifyText(`"LEFT`"); Text(`"$Text`"); Style(`"TRANSPARENT`"); }"
	}
	$blockButton = {
		param([string]$Name, [int]$X, [int]$Y, [string]$Text, [string]$Var, [int]$Value)
		W "`t`tCreateControl(`"$Name`", `"BUTTON`")"
		W "`t`t{"
		W "`t`t`tColorGroup(`"LISTBOX`"); Position($X, $Y); Size(65, 4);"
		if ($Var) {
			W "`t`t`tBorderSize(4); BevelSize(2); Style(`"ROLLOVER`", `"RADIO`", `"OUTLINE`");"
			W "`t`t`tFont(`"TINY`"); Text(`"$Text`"); Cursor(`"Highlight`");"
			W "`t`t`tUseVar(`"$Var`"); Value($Value);"
		} else {
			W "`t`t`tBorderSize(4); BevelSize(2); Style(`"ROLLOVER`", `"OUTLINE`");"
			W "`t`t`tFont(`"TINY`"); Text(`"$Text`"); Cursor(`"Highlight`");"
			W "`t`t`tNotifyParent(`"Button::Press`", `"$Name`");"
		}
		W "`t`t}"
	}
	& $blockTitle "Title" 0 "VRV settings:" "Small"
	& $blockButton "OpenOrders" 5 16 "VRV Orders >>" $null 0
	& $blockButton "OpenHeal" 85 16 "Heal All >>" $null 0
	& $blockButton "OpenScreen" 5 46 "VRV Screen >>" $null 0
	& $blockButton "OpenJet" 85 46 "VRV Jet >>" $null 0
	& $blockTitle "LandingTitle" 60 "Esc menu opens on:" "Small"
	& $blockButton "LandPlay" 5 76 "Play" "vrv.escape.landing" 0
	& $blockButton "LandOrders" 85 76 "VRV Orders" "vrv.escape.landing" 1
	& $blockButton "LandHeal" 5 106 "Heal All" "vrv.escape.landing" 2
	# T-1057: the Air Roll page one click from Play, where the panel's other
	# doors stand, instead of only through Hotkeys >>.
	& $blockButton "OpenRoll" 85 106 "Air Roll >>" $null 0
	# The block is 200 wide: about 47 TINY characters (the longer note was
	# cut at "Instant Acti", owner screenshot 28.10.2026).
	& $blockTitle "Note" 120 "From the next mission. Aces: IA page 2." "TINY"
	& $blockButton "OpenKeys" 5 136 "Hotkeys >>" $null 0
	# The settings pages of Ctrl+. (T-507), named by their key in play.
	& $blockButton "OpenPrefs" 85 136 "Ctrl+. menu >>" $null 0
	foreach ($page in $ShellPages) {
		W "`t`tOnEvent(`"Open$page`") { $(Get-ShellOpen $page) }"
	}
	W "`t`tOnEvent(`"OpenPrefs`") { $(Get-ShellOpen 'Prefs1') }"
	W "`t`tOnEvent(`"OpenRoll`") { $(Get-ShellOpen 'Keys') Cmd(`"iface.deactivate |VrvShellKeys.Keys.Page0`"); Cmd(`"iface.activate |VrvShellKeys.Keys.Page2`"); }"
	W "`t}"
	# T-1018 (SRC-891): Experimental (IA Only) Play settings switches under the
	# left column (LanguageSelection ends at y 274; RightPlayOptionsPanel starts at x 390).
	W @'
	CreateControl("Experimental", "WINDOW")
	{
		Position(50, 285);
		Size(330, 56);
		Style("TRANSPARENT", "INERT");
		CreateControl("RagdollTitle", "STATIC") { Position(0, 0); Size(320, 8); Font("Small"); JustifyText("LEFT"); Text("Experimental (IA Only): Ragdoll"); Style("TRANSPARENT"); }
		CreateControl("RagdollOff", "BUTTON")
		{
			ColorGroup("LISTBOX"); Position(5, 16); Size(65, 4);
			BorderSize(4); BevelSize(2); Style("ROLLOVER", "RADIO", "OUTLINE");
			Font("TINY"); Text("Off"); Cursor("Highlight");
			UseVar("vrv.exp.ragdoll"); Value(0);
		}
		CreateControl("RagdollOn", "BUTTON")
		{
			ColorGroup("LISTBOX"); Position(85, 16); Size(65, 4);
			BorderSize(4); BevelSize(2); Style("ROLLOVER", "RADIO", "OUTLINE");
			Font("TINY"); Text("On"); Cursor("Highlight");
			UseVar("vrv.exp.ragdoll"); Value(1);
		}
		CreateControl("RadarTitle", "STATIC") { Position(0, 30); Size(320, 8); Font("Small"); JustifyText("LEFT"); Text("Experimental (IA Only): Tactical Radar"); Style("TRANSPARENT"); }
		CreateControl("OpenTactical", "BUTTON") { Position(165, 42); Size(105, 12); Font("TINY"); Text("Radar settings >>"); NotifyParent("Button::Press", "OpenTactical"); }
		CreateControl("RadarOff", "BUTTON")
		{
			ColorGroup("LISTBOX"); Position(5, 46); Size(65, 4);
			BorderSize(4); BevelSize(2); Style("ROLLOVER", "RADIO", "OUTLINE");
			Font("TINY"); Text("Off"); Cursor("Highlight");
			UseVar("vrv.exp.radar"); Value(0);
		}
		CreateControl("RadarOn", "BUTTON")
		{
			ColorGroup("LISTBOX"); Position(85, 46); Size(65, 4);
			BorderSize(4); BevelSize(2); Style("ROLLOVER", "RADIO", "OUTLINE");
			Font("TINY"); Text("On"); Cursor("Highlight");
			UseVar("vrv.exp.radar"); Value(1);
		}
'@
	W "`t`tOnEvent(`"OpenTactical`") { $(Get-ShellOpen 'Prefs16') }"
	W "`t}"
	W "}"
	W ""
	foreach ($page in $ShellPages) {
		$source = [IO.File]::ReadAllText((Join-Path $EscapeOutDir "vrv_escape_$($page.ToLowerInvariant()).cfg"))
		$text = (@($source -split "`r?`n" | Where-Object { $_ -notmatch '^\s*//' })) -join "`r`n"
		$from = "CreateControl(`"VrvEscape$page`", `"WINDOW`")"
		if (-not $text.Contains($from)) { throw "vrv_escape_$($page.ToLowerInvariant()).cfg: $from missing" }
		$text = $text.Replace($from, "CreateControl(`"VrvShell$page`", `"WINDOW`")")
		if($page -eq "Keys"){$text=$text.Replace("|VrvEscapeKeys.Keys.","|VrvShellKeys.Keys.")}
		$text = [regex]::Replace($text, 'Cmd\("script\.vrv\.escape\.open(orders|heal|screen|jet|keys|game|prefs)"\);', {
			param($m)
			Get-ShellOpen (@{ orders = 'Orders'; heal = 'Heal'; screen = 'Screen'; jet = 'Jet'; keys = 'Keys'; game = 'Play'; prefs = 'Prefs1' }[$m.Groups[1].Value])
		})
		$text = $text.Replace('Cmd("script.vrv.escape.defaults");', $defaults)
		if ($page -eq 'Jet') {
			$keys = [regex]::Match($text, '(?s)\r\n\t\tCreateControl\("KeyTitle".*?OnEvent\("KeyClear2"\)[^\r\n]*')
			if (-not $keys.Success) { throw 'vrv_escape_jet.cfg: the jet keys block changed' }
			$shellKeys = @(
				"`t`tCreateControl(`"KeyTitle`", `"STATIC`") { Position(0, 198); Size(660, 8); Font(`"Small`"); JustifyText(`"LEFT`"); Text(`"Jet keys: bound in a mission, Esc > Play > Jet >> (no mission runs here).`"); Style(`"TRANSPARENT`"); }"
				"`t`tCreateControl(`"KeyName1`", `"STATIC`") { Position(5, 214); Size(150, 8); Font(`"Small`"); JustifyText(`"LEFT`"); Text(`"1: %s`"); UseVar(`"vrv.jet.name1`"); Style(`"TRANSPARENT`"); }"
				"`t`tCreateControl(`"KeyName2`", `"STATIC`") { Position(330, 214); Size(150, 8); Font(`"Small`"); JustifyText(`"LEFT`"); Text(`"2: %s`"); UseVar(`"vrv.jet.name2`"); Style(`"TRANSPARENT`"); }")
			$text = $text.Remove($keys.Index, $keys.Length).Insert($keys.Index, "`r`n" + ($shellKeys -join "`r`n"))
		}
		if ($page -eq 'Keys') {
			# T-917: the pocket key's Bind and Clear need the mission DLL; the
			# main menu shows the saved key's name only.
			$pocket = [regex]::Match($text, '(?s)\r\n[\t ]*CreateControl\("PocketTitle".*?OnEvent\("PocketClear"\)[^\r\n]*')
			if (-not $pocket.Success) { throw 'vrv_escape_keys.cfg: the pocket key block changed' }
			$text = $text.Remove($pocket.Index, $pocket.Length).Insert($pocket.Index,
				"`r`n`t`tCreateControl(`"PocketTitle`", `"STATIC`") { Position(0, 310); Size(660, 8); Font(`"Small`"); JustifyText(`"LEFT`"); Text(`"Portable Service Pod: %s (bound in a mission: Esc > Play > Hotkeys >>)`"); UseVar(`"vrv.pocket.name`"); Style(`"TRANSPARENT`"); }")
			$text = [regex]::Replace($text, '(?m)^[\t ]*(?:CreateControl|OnEvent)\("Roll(?:Left|Right)(?:Bind|Clear)"[^\r\n]*\r?\n', '')
		}
		if ($page -eq 'Screen') {
			$note = "Front/back: top/bottom; sides: left/right; diagonal hits light two edges. Live settings; 0% hides indicators."
			if (-not $text.Contains($note)) { throw 'vrv_escape_screen.cfg: the Strength note changed' }
			$text = $text.Replace($note, "Damage edges: settings apply next mission. Front/back: top/bottom; sides: left/right; 0% hides indicators.")
			# The boxes' switches: the next mission sets them from the profile
			# (HudBoxes.h), so here they are only named.
			$boxes = [regex]::Match($text, '(?s)\r\n\t\tCreateControl\("ObjectiveTitle".*?CreateControl\("ScoresOn", "BUTTON"\)\r\n\t\t\{.*?\r\n\t\t\}\r\n\t\tCreateControl\("BoxesWhen"[^\r\n]*')
			if (-not $boxes.Success) { throw 'vrv_escape_screen.cfg: the boxes block changed' }
			$crosshair = [regex]::Match($text, '(?s)\r\n\t\tCreateControl\("Crosshair", "BUTTON"\)\r\n\t\t\{.*?\r\n\t\t\}\r\n\t\tOnEvent\("OpenCrosshair"\)[^\r\n]*')
			if (-not $crosshair.Success) { throw 'vrv_escape_screen.cfg: the Crosshair button changed' }
			$text = $text.Remove($crosshair.Index, $crosshair.Length)
			$extras = [regex]::Match($text, '(?s)\r\n\t\tCreateControl\("Extras", "BUTTON"\)\r\n\t\t\{.*?\r\n\t\t\}\r\n\t\tOnEvent\("OpenExtras"\)[^\r\n]*')
			if (-not $extras.Success) { throw 'vrv_escape_screen.cfg: the Extras button changed' }
			$text = $text.Remove($extras.Index, $extras.Length)
			$text = $text.Remove($boxes.Index, $boxes.Length).Insert($boxes.Index, "`r`n`t`tCreateControl(`"BoxesNote`", `"STATIC`") { Position(220, 230); Size(420, 8); Font(`"Small`"); JustifyText(`"LEFT`"); Text(`"Boxes, vacuum34's mods: in a mission, Esc > Play > Screen >> (next start).`"); Style(`"TRANSPARENT`"); }")
		}
		if ($text.Contains('script.vrv.')) { throw "VrvShell$page still calls the mission DLL" }
		W $text.TrimEnd()
		W ""
	}
	# Root windows may come up shown; the options screen shows them.
	# MenuCfg deactivates its own windows after creating them.
	W "CreateControl(`"VrvShellGraphic`", `"WINDOW`")"
	W "{"
	W "`tGeometry(`"HCENTRE`", `"VCENTRE`");"
	W "`tPosition(0, 0);"
	W "`tSize(760, 345);"
	W "`tBorderSize(10);"
	W "`tBevelSize(5);"
	W "`tStyle(`"TRANSPARENT`", `"INERT`");"
	W "`tCreateControl(`"HudSharpTitle`", `"STATIC`") { Position(410, 236); Size(340, 10); Font(`"SMALL`"); JustifyText(`"LEFT`"); Text(`"VRV Pixel-sharp HUD & Menu:`"); Style(`"TRANSPARENT`"); }"
	W "`tCreateControl(`"HudSharpOff`", `"BUTTON`") { ColorGroup(`"LISTBOX`"); Position(415, 252); Size(85, 4); BorderSize(4); BevelSize(3); Style(`"ROLLOVER`", `"RADIO`", `"OUTLINE`"); Font(`"TINY`"); Text(`"Off (Bilinear)`"); Cursor(`"Highlight`"); UseVar(`"vrv.graphics.hudsharp`"); Value(0); }"
	W "`tCreateControl(`"HudSharpOn`", `"BUTTON`") { ColorGroup(`"LISTBOX`"); Position(515, 252); Size(85, 4); BorderSize(4); BevelSize(3); Style(`"ROLLOVER`", `"RADIO`", `"OUTLINE`"); Font(`"TINY`"); Text(`"On (Pixel)`"); Cursor(`"Highlight`"); UseVar(`"vrv.graphics.hudsharp`"); Value(1); }"
	W "`tCreateControl(`"HudSharpNote`", `"STATIC`") { Position(410, 270); Size(340, 10); Font(`"TINY`"); JustifyText(`"LEFT`"); Text(`"Live: MapRadar, HUD, menu & fonts (Off = bilinear).`"); Style(`"TRANSPARENT`"); }"
	W "}"
	W ""
	foreach ($name in @('VrvShellPlay', 'VrvShellGraphic') + @($ShellPages | ForEach-Object { "VrvShell$_" })) {
		W "Cmd(`"iface.deactivate $name`");"
	}
	New-Item -ItemType Directory -Force (Split-Path $Path -Parent) | Out-Null
	[System.IO.File]::WriteAllText($Path, $script:out.ToString().Replace("`r`n", "`n").Replace("`n", "`r`n"), [System.Text.Encoding]::ASCII)
	$script:written += (Split-Path $Path -Leaf)
}

Write-MainPage "bzshell_instant.cfg"
# ExtraOptions = "VRV": one computer base; "VRVffa<N>": N computer bases.
Write-TeamsPage "bzshell_instant_xo_VRV.cfg" 1
foreach ($n in 2..14) {
	Write-TeamsPage "bzshell_instant_xo_VRVffa$n.cfg" $n
}

# --------------------------------------------------------------------------
# The LOD models switch on the game's Graphic Options page (Esc > Graphic):
# a block of VRV's own in that page's empty lower right, shown with the
# Graphic tab only. Off writes no LOD lines into the mission's ODFs, so from
# the next mission (or Restart) the game draws its full models at every
# distance; PrepareLods reads the profile before the page can be opened.

function Write-EscapeGraphic([string]$Path) {
	$script:out = [System.Text.StringBuilder]::new()
	W "// ========================"
	W "// BATTLEZONE ESCAPE SCREEN"
	W "// ========================"
	W "//"
	W "// VRV: the LOD models switch on the Graphic Options page of the in-game Esc menu."
	W "// Generated by vrv\tools\New-InstantPages.ps1 - edit that script, not this file."
	W "//"
	W "Exec(`"vrv_heal_vars.cfg`");"
	W ""
	W "CreateControl(`"VrvEscapeGraphic`", `"WINDOW`")"
	W "{"
	W "`tGeometry(`"HCENTRE`", `"VCENTRE`");"
	W "`tPosition(0, 0);"
	W "`tSize(760, 345);"
	W "`tBorderSize(10);"
	W "`tBevelSize(5);"
	W "`tStyle(`"TRANSPARENT`", `"INERT`");"
	W "`tCreateControl(`"LodTitle`", `"STATIC`") { Position(410, 236); Size(340, 10); Font(`"SMALL`"); JustifyText(`"LEFT`"); Text(`"VRV LOD models (far objects):`"); Style(`"TRANSPARENT`"); }"
	W "`tCreateControl(`"LodOff`", `"BUTTON`") { ColorGroup(`"LISTBOX`"); Position(415, 252); Size(65, 4); BorderSize(4); BevelSize(3); Style(`"ROLLOVER`", `"RADIO`", `"OUTLINE`"); Font(`"TINY`"); Text(`"Off`"); Cursor(`"Highlight`"); UseVar(`"vrv.lod`"); Value(0); }"
	W "`tCreateControl(`"LodOn`", `"BUTTON`") { ColorGroup(`"LISTBOX`"); Position(495, 252); Size(65, 4); BorderSize(4); BevelSize(3); Style(`"ROLLOVER`", `"RADIO`", `"OUTLINE`"); Font(`"TINY`"); Text(`"On`"); Cursor(`"Highlight`"); UseVar(`"vrv.lod`"); Value(1); }"
	W "`tCreateControl(`"LodNote`", `"STATIC`") { Position(410, 270); Size(340, 10); Font(`"TINY`"); JustifyText(`"LEFT`"); Text(`"Next mission or Restart: full models at every distance.`"); Style(`"TRANSPARENT`"); }"
	W "`tCreateControl(`"HudSharpTitle`", `"STATIC`") { Position(410, 286); Size(340, 10); Font(`"SMALL`"); JustifyText(`"LEFT`"); Text(`"VRV Pixel-sharp HUD & Menu:`"); Style(`"TRANSPARENT`"); }"
	W "`tCreateControl(`"HudSharpOff`", `"BUTTON`") { ColorGroup(`"LISTBOX`"); Position(415, 302); Size(85, 4); BorderSize(4); BevelSize(3); Style(`"ROLLOVER`", `"RADIO`", `"OUTLINE`"); Font(`"TINY`"); Text(`"Off (Bilinear)`"); Cursor(`"Highlight`"); UseVar(`"vrv.graphics.hudsharp`"); Value(0); }"
	W "`tCreateControl(`"HudSharpOn`", `"BUTTON`") { ColorGroup(`"LISTBOX`"); Position(515, 302); Size(85, 4); BorderSize(4); BevelSize(3); Style(`"ROLLOVER`", `"RADIO`", `"OUTLINE`"); Font(`"TINY`"); Text(`"On (Pixel)`"); Cursor(`"Highlight`"); UseVar(`"vrv.graphics.hudsharp`"); Value(1); }"
	W "`tCreateControl(`"HudSharpNote`", `"STATIC`") { Position(410, 320); Size(340, 10); Font(`"TINY`"); JustifyText(`"LEFT`"); Text(`"Live: MapRadar, HUD, menu & fonts (Off = bilinear).`"); Style(`"TRANSPARENT`"); }"
	W "}"
	New-Item -ItemType Directory -Force (Split-Path $Path -Parent) | Out-Null
	[System.IO.File]::WriteAllText($Path, $script:out.ToString().Replace("`r`n", "`n").Replace("`n", "`r`n"), [System.Text.Encoding]::ASCII)
	$script:written += (Split-Path $Path -Leaf)
}

Write-EscapeAces (Join-Path $EscapeOutDir "vrv_escape_aces.cfg")
Write-EscapeOrders (Join-Path $EscapeOutDir "vrv_escape_orders.cfg")
Write-HealVars (Join-Path $EscapeOutDir "vrv_heal_vars.cfg")
Write-EscapeHeal (Join-Path $EscapeOutDir "vrv_escape_heal.cfg")
Write-EscapeScreen (Join-Path $EscapeOutDir "vrv_escape_screen.cfg")
Write-EscapeJet (Join-Path $EscapeOutDir "vrv_escape_jet.cfg")
Write-EscapeKeys (Join-Path $EscapeOutDir "vrv_escape_keys.cfg")
Write-EscapeCrosshair (Join-Path $EscapeOutDir "vrv_escape_crosshair.cfg")
Write-EscapeExtras (Join-Path $EscapeOutDir "vrv_escape_extras.cfg")
Write-EscapeGraphic (Join-Path $EscapeOutDir "vrv_escape_graphic.cfg")
Write-ShellOptions (Join-Path $OutDir "vrv_shell_options.cfg")

Write-Host "Wrote $($script:written.Count) pages to $OutDir and $EscapeOutDir"
