<#
.SYNOPSIS
Executes the production group/spawn policy and checks MPI input/save boundaries.
Needs MSVC Build Tools; no game installation or BZCC SDK is required.
#>
[CmdletBinding()]
Param([string]$SourceRoot, [switch]$RuntimeOnly, [string]$OrdersSource, [string]$InstantSource, [string]$StatsSource, [string]$StrategySource)

$ErrorActionPreference = 'Stop'
$repo = if ($SourceRoot) { (Resolve-Path -LiteralPath $SourceRoot).Path } else { Split-Path $PSScriptRoot -Parent }
$script:checks = 0
function Assert([bool]$Condition, [string]$Message) {
	$script:checks++
	if (-not $Condition) { throw $Message }
}
$orders = [IO.File]::ReadAllText($(if($OrdersSource) {(Resolve-Path -LiteralPath $OrdersSource).Path} else {Join-Path $repo 'src\shared\UnitOrders.cpp'}))
$heal = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\HealAll.cpp'))
$dll = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\DllBase.cpp'))
if (-not $RuntimeOnly) {
$execute = [regex]::Match($orders, '(?s)void UnitOrders::Execute\(.*?\n\}').Value
Assert ($execute.Contains('const bool localInputs = !IsNetworkOn();')) 'MPI must separate local input from simulation.'
Assert (-not $execute.Contains('vrv::recycler::Step(')) 'Recycler placement requires a player command; Execute must not run an implicit deploy controller.'
foreach ($guard in @('localAutomation && m_MenuOptions', 'localInputs && (IFace_GetInteger(kPOD_VAR)',
	'localInputs && (IFace_GetInteger(kFORCE_GOTO_VAR)', 'localInputs && ((GetAsyncKeyState(',
	'localInputs ? IFace_GetInteger(kDEFEND_VAR)', 'localInputs ? IFace_GetInteger(kSECURE_VAR)',
	'if(m_ReactiveGoto && localInputs)')) {
	Assert ($execute.Contains($guard)) "Local input/build guard missing: $guard"
}
Assert ($execute.Contains('const bool localAutomation = localInputs || (GetCurWorld()==0 && CanUseTacticalInput() && !nativeNetwork);') -and
    $execute.Contains('if(m_ReactiveGoto && nativeNetwork && GetCurWorld()==0) NetworkAutomationStep(TPS);')) 'Native MPI automation runs per team in world zero; local menus never drive it directly.'
# Native Hunt is a synchronized engine command, so the lockstep world adopts it
# on every peer; the seats that decide sectors and roles come from craft state.
Assert ($execute.Contains('if(localInputs || (GetCurWorld() == 0)) AdoptHunts(TPS);')) 'The lockstep world must adopt native Hunt orders in MPI, not only a local game.'
# The keyboard reaches VRV only through the engine's own command dispatch.
# That callback runs inside the command machinery, so it may only queue a
# key: an IFace or mission call there re-entered the dispatcher and left every
# key and even view mouse commands rejected (T-321 report).
$inputHeader = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\EngineCommandInput.h'))
Assert ($orders.Contains('const int queued=vrv::input::QueuedKeys() & tactical;') -and
	$execute.Contains('ApplyTacticalInput(TPS);') -and
	$execute.Contains('FlushTacticalMenuClose();')) 'World zero must apply queued command snapshots after native dispatch settles.'
Assert ($orders.Contains('vrv::input::PublishSelection(selectedCount);')) 'The panel must publish how many member rows the engine lists, so a squad list keeps its digits.'
$dispatch = [regex]::Match($dll, '(?s)bool NativeCommandInput\(.*?\n\}').Value
Assert ($dispatch -and $dispatch.Contains('vrv::input::QueueKey(key)')) 'A listed tactical key must be queued in the native command callback.'
Assert ($dispatch -and -not ($dispatch -match 'CalcCRC|VrvLog|IFace_|UpdateCommandPanel|PanelKey|Mission->')) 'The native command callback may only compare precomputed CRCs and queue a key: any engine call or log write inside the dispatch broke the engine''s own command handling.'
Assert ($dll.Contains('commandCRC[i]=CalcCRC(name);')) 'The command CRCs must be computed outside the engine dispatch, when the hook is installed.'
Assert (-not ($execute -match 'sprintf_s\(cmd,"control\.command\.item')) 'World zero must not re-trigger a native command the engine already ran at the key press.'
Assert ($execute.Contains('FlushTacticalMenuClose();') -and $orders.Contains('static void FlushTacticalMenuClose(void)')) 'A tactical row must retry its own menu close from world zero after panel dispatch.'
Assert (-not ($dispatch -match 'IFace_|UpdateCommandPanel|PanelKey|Mission->')) 'The native command callback must never re-enter the command or UI machinery.'
Assert ($inputHeader.Contains('inline bool NativeUnitRow(int key)') -and
	$inputHeader.Contains('return index >= 1 && index <= SelectionRows() && !RowListed(key);') -and
	$inputHeader.Contains('if(!RowListed(key)) return false;')) 'A drawn VRV row takes its own digit, covering the engine member line under it; a number VRV draws nothing on stays the engine''s (T-333).'
Assert ($inputHeader.Contains('if(GetEnvironmentVariableA("VRV_NATIVE_COMMAND_PROBE",value,sizeof(value))!=1) return true;') -and
	$inputHeader.Contains('return value[0]!=''0'';')) 'The keyboard route must be installed by default; only an explicit opt-out leaves the engine dispatcher untouched (T-327).'
$adopt = [regex]::Match($orders, '(?s)void UnitOrders::AdoptHunts\(.*?\n\}').Value
Assert ($adopt -and -not $adopt.Contains('IsNetworkOn()')) 'Native Hunt adoption must not be disabled by the network flag.'
$hunt = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\HuntTactics.cpp'))
Assert ($hunt.Contains('static bool HuntSeatBefore(const HuntSeat &a,const HuntSeat &b)') -and
	$hunt.Contains('static bool HuntSeatSame(const HuntSeat &a,const HuntSeat &b)')) 'Hunt cohorts must seat craft by a canonical comparison of synchronized state.'
$seatCompare = [regex]::Match($hunt, '(?s)static bool HuntSeatBefore.*?\n\}').Value
Assert ($seatCompare -and -not ($seatCompare -match '\ba\.h\b') -and -not ($seatCompare -match '\bb\.h\b') -and
	-not $seatCompare.Contains('Handle')) 'A seat may not be chosen from a handle or an enumeration index.'
Assert ($hunt.Contains('std::stable_sort(m_Members.begin(),m_Members.end()') -and
	$hunt.Contains('const int place=m.slot; const Vector pos=HuntPosition(m.h);')) 'Hunt execution must walk members in canonical seat order and use the seat for formation geometry.'
# A cohort carries the settings it was ordered with. Every peer then executes the
# same thresholds, instead of each client reading its own menu.
$huntHeader = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\HuntTactics.h'))
Assert ($huntHeader -match '\bint repair;' -and $hunt.Contains('g.repair=(RepairPercent>=1 && RepairPercent<=50)')) 'A Hunt cohort must remember the repair threshold of its own order.'
Assert ($hunt.Contains('void HuntTactics::Execute(int Turn,int TPS,UnitDefense &Defense,bool Force,const HealAll *Medics)') -and
	$hunt.Contains('Resupply(m,g.team,Turn,TPS,Defense,g.repair,Medics)')) 'Hunt execution must use the cohort''s repair threshold, never a caller''s menu.'
Assert (-not [regex]::Match($hunt, '(?s)void HuntTactics::Execute\(.*?RepairPercent').Value) 'No caller-supplied repair threshold may reach Execution.'
Assert ($hunt.Contains('static const int kTag = 0x31544748;') -and $hunt.Contains('static const int kTag2 = 0x32544748;') -and
	$hunt.Contains('if(extended && ((g.repair<0) || (g.repair>50)))')) 'HGT2 must save each cohort''s repair threshold and still read an HGT1 save.'
# The defense manager assigns posts, patrol seats and pools from synchronized
# craft state. Registration order differs per peer, so it cannot decide anything.
$defenseSource = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\UnitDefense.cpp'))
$patrol = [regex]::Match($defenseSource, '(?s)void UnitDefense::Patrol\(.*?\n\}').Value
Assert ($patrol -and -not ($patrol -match '\bu\s*%\s*5\b')) 'A patrol phase may not come from the registration index.'
Assert ($patrol.Contains('floorf(here.x / 37.0f)') -and $patrol.Contains('+ slot')) 'A patrol phase must come from the craft''s synchronized place and its canonical slot.'
$secureUnits = [regex]::Match($defenseSource, '(?s)int UnitDefense::StartSecureUnits\(.*?\n\}').Value
Assert ($secureUnits -and $secureUnits.Contains('std::sort(fresh.begin(), fresh.begin() + numFresh') -and
	$secureUnits.Contains('CompareCraftPlace(m_Unit[a].h, m_Unit[b].h)')) 'Secure Pools must assign pools in canonical craft order.'
$secureTurrets = [regex]::Match($defenseSource, '(?s)int UnitDefense::StartSecureTurrets\(.*?\n\}').Value
Assert ($secureTurrets -and $secureTurrets.Contains('CompareCraftPlace(m_Turret[a].h, m_Turret[b].h)')) 'Secure Pools must assign turret pools in canonical craft order.'
Assert ($secureUnits.Contains('CompareGroundPlace(candPos[c], candPos[best], candPool[c], candPool[best])') -and
	$secureTurrets.Contains('CompareGroundPlace(candPos[c], candPos[best], candPool[c], candPool[best])')) 'Equal pool candidates must be separated by synchronized place, never by list index.'
foreach ($pick in @('void UnitDefense::HelpPosts(', 'void UnitDefense::DefendBase(', 'void UnitDefense::AssignStrikes(')) {
	$method = [regex]::Match($defenseSource, '(?s)' + [regex]::Escape($pick) + '.*?\n\}').Value
	Assert ($method -and $method.Contains('CompareCraftPlace(') ) "A defense pick tie must be broken by craft state: $pick"
}
Assert ($execute.Contains('UpdatePickMeUp(team, TPS);')) 'Pickup must run for every human team.'
Assert ($orders.Contains('m_RescueUnit[Team]')) 'Players must have independent pickup windows.'
$pickup = [regex]::Match($orders, '(?s)void UnitOrders::UpdatePickMeUp\(.*?\n\}').Value
Assert ($pickup.Contains('kPICKUP_HEALTHY') -and $pickup.Contains('kPICKUP_MIN')) 'Pickup must rank whole craft above barely-alive ones.'
Assert ($pickup.Contains('if(tier[i] < bestTier)')) 'Pickup must drop lower health tiers before scoring distance.'
Assert ($pickup.Contains('std::sort(rescue.begin(), rescue.end(), before)') -and
	$pickup.Contains('(score == bestScore) && before(h, best)')) 'Pick Me Up must rank and restore equal candidates by shared object sequence, never by scan order.'
$drivable = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\DrivableCraft.h'))
Assert ($drivable.Contains('inline bool HandleBefore(Handle a, Handle b)') -and
	$drivable.Contains('HandleBefore(all[i], best)') -and
	$drivable.Contains('std::sort(born.begin(), born.end(), HandleBefore)') -and
	$drivable.Contains('HandleBefore(s.apc, owner->apc)')) 'Driven service patients, newborn squads and squad owners must tie-break by shared sequence.'
$drivableUpdate = [regex]::Match($orders, '(?s)void UnitOrders::UpdateDrivable\(.*?\n\}').Value
Assert ($drivableUpdate.Contains('std::sort(all.begin(), all.end(), HandleBefore)')) 'Empty-flyer landing scans must run in shared sequence order.'
Assert ($hunt.Contains('if(!t.unique) continue;')) 'Heavy Hunt move-fire must defer coincident indistinguishable targets instead of picking one by scan order.'
$pilotRetreat = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\PilotRetreat.h'))
Assert ($pilotRetreat.Contains('(gap==best && SequenceBefore(foe.handle,target))')) 'Pilot retreat must tie-break equal-distance enemies by shared sequence.'
$wrecks = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\ClassicWrecks.cpp'))
Assert ($wrecks.Contains('static_cast<unsigned>(a.h) & 0xfffffu') -and $wrecks.Contains('return (sa != sb) ? (sa < sb) : (a.h < b.h);')) 'Wreck bump neighbours must tie-break by shared sequence.'
$scouts = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\ArmoryScouts.h'))
Assert ($scouts.Contains('static_cast<unsigned>(a.handle)&0xfffffu') -and $scouts.Contains('return sa!=sb?sa<sb:a.handle<b.handle;')) 'Free pod/scout sites must order coincident sites by shared sequence.'
$portals = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\Portals.cpp'))
Assert ($portals.Contains('PortalHandleBefore(m_Portal[p], m_Portal[nearest])') -and
	$portals.Contains('PortalHandleBefore(m_Portal[value], m_Portal[candidates[b - 1]])')) 'Portal nearest/random selection must use shared sequence order.'
$carriers = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\Carriers.cpp'))
Assert ($carriers.Contains('std::sort(order, order + n, [this](int a, int b) { return HandleBefore(m_Drone[a], m_Drone[b]); })') -and
	$carriers.Contains('HandleBefore(carrier, m_Carrier[best])')) 'Carrier random wave draws and nearest ties must use shared sequence order.'
Assert ($orders.Contains('RelocateIdleTurret(h, vrv::orders::TeamValue(team,17,m_DefendDeepness))') -and
	$orders.Contains('SetDefendDepth(vrv::orders::TeamValue(Team,17,m_DefendDeepness))')) 'Idle Defend relocation and Secure Pools fallback must use the team''s shared Defend Deepness.'
$panelMethod = [regex]::Match($orders, '(?s)void UnitOrders::UpdateCommandPanel\(.*?\n\}').Value
Assert (-not $panelMethod.Contains('IFace_SetString(')) 'Custom rows must not fight native caption updates.'
Assert ($panelMethod.Contains('if(IFace_IsActive(names[i]) == show)')) 'Stable controls must not be reactivated; stale activity must still be reconciled.'
Assert ($panelMethod.Contains('const int role = PanelRole(h);') -and $orders.Contains('if(IsClass(cls, "CLASS_RECYCLER")) return 4;')) 'Sole-host Recycler must expose the Auto Pod row.'
$escapeMethod = [regex]::Match($orders, '(?s)bool UnitOrders::EscapeCommand\(.*?\n\}').Value
Assert ($escapeMethod.Contains('PodToggleRequest() = true;') -and $escapeMethod.Contains('vrv::input::QueuedKeys() & vrv::input::KEY9')) 'MPI key 9 must hand the Auto Pod request to simulation without duplicating the same native press.'
$clearMethod = [regex]::Match($orders, '(?s)void UnitOrders::ClearTacticalInput\(.*?\r?\n\}').Value
Assert ($clearMethod.Contains('PodToggleRequest() = false;')) 'Mission reset must clear a pending Auto Pod request.'
$applyInput=[regex]::Match($orders,'(?s)void UnitOrders::ApplyTacticalInput\(.*?\n\}').Value
Assert ($applyInput.Contains('if(GetCurWorld() != 0) return;') -and $applyInput.Contains('const bool podRequest=PodToggleRequest();PodToggleRequest()=false;') -and $applyInput.Contains('ToggleAutoPods();')) 'The simulation world must consume the Auto Pod request exactly once.'
Assert ($applyInput.Contains('if(!CanUseTacticalInput()) { ClearTacticalInput(); return; }')) 'A joining player must invalidate the pending Auto Pod request.'
Assert (-not (Test-Path -LiteralPath (Join-Path $repo 'mod\Data\Config\Game\bzgame_command.cfg'))) 'Generate a panel from the user installation; do not ship a copied game UI.'
Assert ($heal.Contains('if(m_Truck[i].h == h)')) 'Discovering an existing medic must preserve its job.'
$runtime = [regex]::Match($orders, '(?s)bool UnitOrders::TransferRuntime\(.*?\n\}').Value
foreach ($field in @('m_NewUnit', 'm_NewUnitTurn', 'm_NewUnitCmd', 'm_NumNewUnits', 'm_FighterGotoWho',
	'm_HuntRepairSpot', 'm_HuntRepairStarted', 'm_HuntFlankUntil', 'm_FighterPrevWho', 'm_RescueUnit',
	'm_RescueWindowUntil', 'm_FighterTarget', 'm_FighterBreakTurn')) {
	Assert ($runtime.Contains("TransferOrderState(Loading, $field,") -or
		$runtime.Contains("TransferOrderState(Loading, &$field,")) "Join state missing: $field"
}
Assert (($orders.Contains('int tag = kTAIL_TAG25;') -or $orders.Contains('int tag = kTAIL_TAG26;') -or $orders.Contains('int tag = kTAIL_TAG27;') -or $orders.Contains('int tag = kTAIL_TAG28;') -or $orders.Contains('int tag = kTAIL_TAG29;') -or $orders.Contains('int tag = kTAIL_TAG30;') -or $orders.Contains('int tag = kTAIL_TAG31;') -or $orders.Contains('int tag = kTAIL_TAG32;') -or $orders.Contains('int tag = kTAIL_TAG33;') -or $orders.Contains('int tag = kTAIL_TAG34;') -or $orders.Contains('int tag = kTAIL_TAG35;') -or $orders.Contains('int tag = kTAIL_TAG36;') -or $orders.Contains('int tag = kTAIL_TAG37;') -or $orders.Contains('int tag = kTAIL_TAG38;') -or $orders.Contains('int tag = kTAIL_TAG39;') -or $orders.Contains('int tag = kTAIL_TAG40;') -or $orders.Contains('int tag = kTAIL_TAG41;') -or $orders.Contains('int tag = kTAIL_TAG42;')) -and $orders.Contains('if(hasNetwork) tag=kTAIL_TAG21;') -and $orders.Contains('if(hasOrderTurns) tag = kTAIL_TAG18;') -and $orders.Contains('if(hasTeamModes) tag = kTAIL_TAG17;') -and $orders.Contains('if(hasShields) tag = kTAIL_TAG16;') -and
	$orders.Contains('if(hasJets) tag = kTAIL_TAG14;') -and
	$orders.Contains('if(hasNewTurrets) tag = kTAIL_TAG13;') -and
	$orders.Contains('if(m_ApcTailFollows) tag = kTAIL_TAG12;') -and
	$orders.Contains('if(hasBaseNav) tag = kTAIL_TAG11;')) 'HNTH keeps the HNTG layout (HNTD orders, full HNTB prefix, base navigation, new-turret job, jets) and appends the shields.'
# Jets in network games: the lockstep world only, one set of rules for
# everybody, fired by the synced control (never a local key), saved for a
# joining player with each team's ship converted.
$jets = [regex]::Match($orders, '(?s)void UnitOrders::PlayerJets\(.*?\n\}').Value
Assert ($jets.Contains('if(network) { NativePlayerJets(TPS); return; }') -and
	$jets.Contains('const bool local = CanUseTacticalInput() && m_HealVars;') -and
	$jets.Contains('own && local && (((JetKeyState(key1)')) 'MPI returns through native predicted weapon physics before scripted local thrust; custom hardware keys stay in local games.'
$nativeJets=[regex]::Match($orders,'(?s)void UnitOrders::NativePlayerJets\(.*?\n\}').Value
Assert ($nativeJets.Contains('if(GetCurWorld()!=0) return;') -and $nativeJets.Contains('ReadNativeJetState(ship,m_Jets[team],true)') -and
    $nativeJets -notmatch 'GiveWeapon|Choose\(|NativeJetNodes|SetVelocity|SetControls|JetKeyState|ImServer|CountPlayers') 'Every player has slot-free native Jet state; mission code only mirrors physics, without borrowing weapons or local input.'
Assert ($orders.Contains('_strnicmp(category, "SPEC", 4) == 0')) 'Native loadout planning recognizes inherited special weapons.'
Assert ($orders.Contains('ret = ret && TransferJets(false, kJET_TRANSFER_INTS);') -and $orders.Contains('if(hasJets && !TransferJets(true, jetInts))') -and
	[regex]::Match($orders, '(?s)bool UnitOrders::PostLoadTail\(.*?\r?\n\}').Value.Contains('ConvertHandles(m_JetShip, MAX_TEAMS);')) 'A joining player continues every jet''s burn and cooldown.'
# T-683: the glints of a shield are objects: a turn has a limit, set again where every machine sets it.
$shieldLook = [regex]::Match($orders, '(?s)void UnitOrders::ShieldShimmer\(.*?\n\}').Value
$shieldTurn = [regex]::Match($orders, '(?s)void UnitOrders::Shields\(.*?\n\}').Value
Assert ($shieldLook.Contains('Shield::TakeGlints(m_GlintsLeft, Points)') -and ([regex]::Matches($shieldTurn, 'm_GlintsLeft = Shield::kGLINTS_PER_TURN').Count -eq 2)) 'shield glints have a limit per turn'
# Shields: the same rules on every machine, every world keeps its own; only
# the lockstep world builds the glints; a joining player gets every shield
# with the craft's handles converted.
$shieldHit = [regex]::Match($orders, '(?s)float UnitOrders::ShieldDamage\(.*?\n\}').Value
Assert ($shieldHit.Contains('Shield::DefaultRules()') -or $orders.Contains('static const Shield::Rules rules = Shield::DefaultRules();')) 'Shields run on one set of rules for everybody.'
Assert ($shieldHit.Contains('if((World == 0) && (absorbed > 0.0f)')) 'Only the lockstep world builds shield glints.'
Assert ($orders.Contains('ret = ret && TransferShields(false);') -and $orders.Contains('if(hasShields && !TransferShields(true))') -and
	[regex]::Match($orders, '(?s)bool UnitOrders::PostLoadTail\(.*?\n\}').Value.Contains('ConvertHandles(&h, 1); converted[h] = e.second;')) 'A joining player continues every shield.'
# The visual worlds (the game's own simulation ahead, on handles of their
# own) never touch the lockstep shields, and nothing of theirs is saved.
Assert ($shieldHit.Contains('(World == 0) ? ShieldOf(Victim) : VisualShieldOf(Victim)') -and
	[regex]::Match($orders, '(?s)void UnitOrders::Shields\(.*?\n\}').Value.Contains('m_VisualShields.clear();') -and
	-not [regex]::Match($orders, '(?s)bool UnitOrders::TransferShields\(.*?\n\}').Value.Contains('m_VisualShields')) 'Visual worlds hit copies of the lockstep shields, dropped every turn and never saved.'
# The HUD looks shields up and never makes one: the player's ship and target
# are each machine's own, and a shield made for them would be that machine's
# alone.
$shieldHud = [regex]::Match($orders, '(?s)void UnitOrders::ShieldHud\(.*?\n\}').Value + [regex]::Match($orders, '(?s)void UnitOrders::TargetHud\(.*?\n\}').Value
Assert ($shieldHud -and -not $shieldHud.Contains('ShieldOf(')) 'The shield and target HUD only look shields up.'
# Auto Target sets the player's target on this machine alone: with other
# players it would part their weapons.
$execute = [regex]::Match($orders, '(?s)void UnitOrders::Execute\(int TPS\).*?\n\}').Value
Assert ($orders.Contains('vrv::orders::stream.Queue({4,best & 0xfffff})') -and
    $orders.Contains('SetUserTarget(team,target);')) 'MPI Auto Target proposals must enter native history before changing any team target.'
# HNTI: every team's Secure Pools mode reaches a joining player.
Assert (($orders.Contains('int tag = kTAIL_TAG25;') -or $orders.Contains('int tag = kTAIL_TAG26;') -or $orders.Contains('int tag = kTAIL_TAG27;') -or $orders.Contains('int tag = kTAIL_TAG28;') -or $orders.Contains('int tag = kTAIL_TAG29;') -or $orders.Contains('int tag = kTAIL_TAG30;') -or $orders.Contains('int tag = kTAIL_TAG31;') -or $orders.Contains('int tag = kTAIL_TAG32;') -or $orders.Contains('int tag = kTAIL_TAG33;') -or $orders.Contains('int tag = kTAIL_TAG34;') -or $orders.Contains('int tag = kTAIL_TAG35;') -or $orders.Contains('int tag = kTAIL_TAG36;') -or $orders.Contains('int tag = kTAIL_TAG37;') -or $orders.Contains('int tag = kTAIL_TAG38;') -or $orders.Contains('int tag = kTAIL_TAG39;') -or $orders.Contains('int tag = kTAIL_TAG40;') -or $orders.Contains('int tag = kTAIL_TAG41;') -or $orders.Contains('int tag = kTAIL_TAG42;')) -and $orders.Contains('int mode = m_Defense.GetSecureMode(team);') -and
	$orders.Contains('if(hasTeamModes) tag = kTAIL_TAG17;') -and $orders.Contains('m_Defense.SetSecureMode(team, mode);')) 'A joining player gets every team''s Secure Pools mode (HNTI).'
# HNTJ: each Heal All truck's handoff window (the turn of its last order)
# reaches a joining player, who would otherwise end a medic's job on a
# command still queued that the host keeps.
Assert ($orders.Contains('ret = ret && m_Heal.TransferOrderTurns(false);') -and $orders.Contains('if(hasOrderTurns && !m_Heal.TransferOrderTurns(true))') -and
	$heal.Contains('return Loading ? Read(m_OrderTurn, MAX_TRUCKS) : Write(m_OrderTurn, MAX_TRUCKS);')) 'A joining player gets every medic''s handoff window (HNTJ).'
# A handle's value is no decision: a joining player converts every handle,
# so a side, a delay or an order chosen from it parts the machines.
foreach ($file in Get-ChildItem -LiteralPath (Join-Path $repo 'src\shared') -Filter '*.cpp') {
	$text = [IO.File]::ReadAllText($file.FullName)
	foreach ($m in [regex]::Matches($text, '(?m)^[^/\r\n]*(\.h\s*%\s*\d|\(\s*h\s*&\s*1\s*\)|\bh\s*%\s*\d)')) {
		if ($m.Value -notmatch 's_ThreatReach') { Assert $false "$($file.Name): a decision from a handle's value: $($m.Value.Trim())" }
	}
}
# A network game preloads VRV's wrecks and effect carriers as the stock
# mission preloads its recyclers (no "MP late-loading" stall in play).
$boot = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\WorkshopBootstrap.cpp'))
Assert ($boot.Contains('GetVarItemStr("network.session.svar8")') -and $boot.Contains('PreloadODF(wreck.c_str());') -and
	$boot.Contains('PreloadODF(carrier.c_str());') -and $boot.Contains('ProjectPreloadCarriers(projected)')) 'A network game preloads VRV''s wrecks and effects.'
$cpu = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\CpuDirector.cpp'))
Assert ($cpu.Contains('ret = ret && m_Ai.SaveApcs();') -and $cpu.Contains('m_Orders.ApcTailFollows()')) 'A network join receives the APC circles and assaults after the mission tail.'
Assert ($orders.Contains('((tag == kTAIL_TAG5) || (tag == kTAIL_TAG6) || (tag == kTAIL_TAG7) || (tag == kTAIL_TAG8) || (tag == kTAIL_TAG9) || ((tag == kTAIL_TAG10 || tag == kTAIL_TAG11))) && !TransferRuntime(true)')) 'HNT5 and newer read the runtime block.'
Assert ($orders.Contains('((tag == kTAIL_TAG6) || (tag == kTAIL_TAG7) || (tag == kTAIL_TAG8) || (tag == kTAIL_TAG9) || ((tag == kTAIL_TAG10 || tag == kTAIL_TAG11))) && !Read(&m_AutoTarget, 1)')) 'HNT6 and newer read Auto Target.'
Assert ($orders.Contains('((tag == kTAIL_TAG7) || (tag == kTAIL_TAG8) || (tag == kTAIL_TAG9) || ((tag == kTAIL_TAG10 || tag == kTAIL_TAG11))) && !Read(&m_SecureMode, 1)')) 'HNT7 and newer read Secure Pools mode.'
$postLoad = [regex]::Match($orders, '(?s)bool UnitOrders::PostLoadTail\(.*?\n\}').Value
foreach ($field in @('m_NewUnit', 'm_FighterGotoWho', 'm_HuntRepairSpot', 'm_FighterPrevWho', 'm_RescueUnit', 'm_FighterTarget')) {
	Assert ($postLoad.Contains("ConvertHandles($field,")) "Joined handle was not converted: $field"
}
# T-945: the scrap pickup and a bomb's owner are answers from synchronized
# world state, never this peer's own player; prediction worlds add nothing.
$scrapHost = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\ScrapRestoreHost.h'))
# The header's own comments name the call they forbid; only code counts.
$scrapCode = ($scrapHost -split '\r?\n' | Where-Object { $_ -notmatch '^\s*//' }) -join "`n"
Assert ($scrapCode.Contains('me = NearestPlayerCraft(Scrap);') -and
	-not $scrapCode.Contains('GetPlayerHandle')) 'The scrap bonus takes its taker from synchronized state, never from the local player.'
$mdm = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\MdmDetonator.h'))
$mdmCode = ($mdm -split '\r?\n' | Where-Object { $_ -notmatch '^\s*//' }) -join "`n"
$mdmAdd = [regex]::Match($mdm, '(?s)inline void Add\(Handle h\).*?\n\}').Value
$mdmRemove = [regex]::Match($mdm, '(?s)inline void Remove\(Handle h\).*?\n\}').Value
Assert ($mdmCode.Contains('inline bool PlayerLaunched(Handle Bomb, int Team)') -and
	-not $mdmCode.Contains('GetPlayerHandle') -and -not $mdmCode.Contains('GetLocalPlayerTeamNumber')) 'A bomb is a player''s from synchronized craft state, never from the local player.'
Assert ($mdmAdd.Contains('if(GetCurWorld() != 0) return;') -and
	$mdmRemove.Contains('if(GetCurWorld() != 0) return;')) 'The bomb list holds lockstep objects: prediction worlds must not add or remove them.'
# T-945: a callback's team write belongs to the authoritative world; the
# answer it returns stays the same on every peer.
foreach ($name in @('strategy\VRVStrat', 'stratctf\stratctf', 'mpinstant\StratInstant', 'deathmatch\deathmatch01')) {
	$header = [IO.File]::ReadAllText((Join-Path $repo ('src\' + $name + '.h')))
	$body = [regex]::Match([IO.File]::ReadAllText((Join-Path $repo ('src\' + $name + '.cpp'))), '(?s)::PreSnipe\(const int curWorld.*?\n\}').Value
	Assert ($header.Contains('PreSnipeReturnCodes PreSnipe(const int curWorld, Handle shooterHandle, Handle victimHandle, int ordnanceTeam, const char* pOrdnanceODF)') -and
		$body.Contains('if(curWorld == 0)') -and $body.Contains('SetPerceivedTeam(victimHandle, 0);')) "PreSnipe in $name must keep the engine's const signature and write in world zero only."
}
$preGetIn = [regex]::Match([IO.File]::ReadAllText((Join-Path $repo 'src\stratctf\stratctf.cpp')), '(?s)PreGetInReturnCodes StratCTF::PreGetIn\(.*?\n\}').Value
Assert ($preGetIn.Contains('if(curWorld == 0)') -and $preGetIn.Contains('SetTeamNum(pilotHandle, GetTeamNum(emptyCraftHandle));')) 'The PreGetIn team write must stay in world zero.'
# T-945: float sums, slot registration and a tie-break may not follow the
# peer's object scan; the shared object sequence orders them instead.
$groupRefresh = [regex]::Match($orders, '(?s)Ensure all human-team fighters.*?RegisterFighter\(oh, cls\);').Value
Assert ($groupRefresh.Contains('std::sort(allH.begin(), allH.begin() + nAll') -and
	$groupRefresh.Contains('const unsigned sa = static_cast<unsigned>(a) & 0xfffffu, sb = static_cast<unsigned>(b) & 0xfffffu;')) 'Fighter registration must follow the shared object sequence, never the peer scan.'
Assert ($heal.Contains('std::sort(handles.begin(), handles.begin() + count, [](Handle a, Handle b)') -and
	$heal.Contains('const unsigned sa = static_cast<unsigned>(a) & 0xfffffu, sb = static_cast<unsigned>(b) & 0xfffffu;')) 'The FightAround float sums must run in shared-sequence order on every peer.'
$cpuTactics = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\CpuTactics.cpp'))
Assert ($cpuTactics.Contains('const unsigned sa=static_cast<unsigned>(a.h)&0xfffffu, sb=static_cast<unsigned>(b.h)&0xfffffu;')) 'Equal-score tactics picks must break the tie by the shared object sequence.'
$defense = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\UnitDefense.cpp'))
Assert ($defense.Contains('const unsigned sa = static_cast<unsigned>(a) & 0xfffffu, sb = static_cast<unsigned>(b) & 0xfffffu;') -and
	$defense.Contains('CompareGroundPlace(const Vector &a, const Vector &b, Handle ha = 0, Handle hb = 0)')) 'Coincident secure-pool places must be ordered by the shared object sequence.'
}

$vcvars = $env:VCVARS
if (-not $vcvars) {
	$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
	$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
	if ($vs) { $vcvars = Join-Path $vs 'VC\Auxiliary\Build\vcvars32.bat' }
}
if (-not $vcvars -or -not (Test-Path -LiteralPath $vcvars)) { throw 'MSVC Build Tools not found; set VCVARS to vcvars32.bat.' }
$work = Join-Path ([IO.Path]::GetTempPath()) ('VRV-mpi-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
	# CommandUiTests supplies the public command constants before including
	# the production recycler request helper.
	[IO.File]::WriteAllText((Join-Path $work 'AiCmds.h'),"#pragma once`r`n",[Text.Encoding]::ASCII)
	$fixture = Join-Path $PSScriptRoot 'tests\SkirmishLayoutTests.cpp'
	$shared = Join-Path $repo 'src\shared'
	$exe = Join-Path $work 'layout.exe'
	$obj = Join-Path $work 'layout.obj'
	$runner = Join-Path $work 'build.cmd'
	$commands = "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /std:c++17 /MT /I`"$shared`" /Fe:`"$exe`" /Fo:`"$obj`" `"$fixture`"`r`n"
	[IO.File]::WriteAllText($runner, $commands, [Text.Encoding]::ASCII)
	& $env:ComSpec /d /c $runner
	if ($LASTEXITCODE) { throw 'Group/spawn fixture did not compile.' }
	& $exe
	if ($LASTEXITCODE) { throw 'Group/spawn fixture failed.' }

	# Compile the actual transfer methods with real mission declarations and
	# a byte-buffer implementation of Read/Write/ConvertHandles. Extracting
	# bounded method bodies avoids linking movement/audio from the game SDK.
	$defense = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\UnitDefense.cpp'))
	function Section([string]$Text, [string]$Start, [string]$End) {
		$a = $Text.IndexOf($Start)
		$b = if ($a -ge 0) { $Text.IndexOf($End, $a) } else { -1 }
		if ($a -lt 0 -or $b -lt 0) { throw "Fixture source boundary missing: $Start" }
		return $Text.Substring($a, $b - $a)
	}
	function Method([string]$Text, [string]$Signature) {
		$body = [regex]::Match($Text, '(?s)' + [regex]::Escape($Signature) + '[^;{]*\{.*?\n\}').Value
		if (-not $body) { throw "Fixture method missing: $Signature" }
		return $body
	}
	$statsPath=if($StatsSource) {(Resolve-Path -LiteralPath $StatsSource).Path} else {Join-Path $repo 'src/mpinstant/StratInstant.cpp'}
	$stats=[IO.File]::ReadAllText($statsPath)
	$statsBody=Method $stats 'static void ResetUnsetPlayerStats('
	[IO.File]::WriteAllText((Join-Path $work 'mpi_stats_impl.inc'),$statsBody,[Text.UTF8Encoding]::new($false))
	$statsFixture=Join-Path $PSScriptRoot 'tests/MpiStatsTests.cpp'
	$statsExe=Join-Path $work 'stats.exe'
	$statsObj=Join-Path $work 'stats.obj'
	$statsCommands="@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /std:c++17 /MT /I`"$work`" /Fe:`"$statsExe`" /Fo:`"$statsObj`" `"$statsFixture`"`r`n"
	[IO.File]::WriteAllText($runner,$statsCommands,[Text.Encoding]::ASCII)
	& $env:ComSpec /d /c $runner
	if($LASTEXITCODE) {throw 'MPI statistics fixture did not compile.'}
	& $statsExe
	if($LASTEXITCODE) {throw 'MPI statistics fixture failed.'}
	$scoringPath=if($StrategySource) {(Resolve-Path -LiteralPath $StrategySource).Path} else {Join-Path $repo 'src/strategy/VRVStrat.cpp'}
	$scoringSource=[IO.File]::ReadAllText($scoringPath)
	$scoringBody=''
	if($scoringSource.Contains('static int ScoringScrapCost(')) {$scoringBody+=Method $scoringSource 'static int ScoringScrapCost('}
	$ctfSource=[IO.File]::ReadAllText((Join-Path $repo 'src/stratctf/stratctf.cpp'))
	$scoreHeader=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/StrategyScoring.h'))
	$scoringBody+="`nnamespace vrv { namespace strategyscore {`n"
	foreach($signature in @('inline int ScrapCost(', 'inline void ScoreDeath(', 'inline void ScoreEjection(', 'inline void ScoreSpawnKill(')) {
		$scoringBody+=(Method $scoreHeader $signature)+"`n"
	}
	$scoringBody+="} }`n"
	$scoringBody+=(Method $scoringSource 'EjectKillRetCodes Strategy02::DeadObject(')+(Method $scoringSource 'EjectKillRetCodes Strategy02::PlayerEjected(')+
		(Method $scoringSource 'EjectKillRetCodes Strategy02::ObjectKilled(')+(Method $scoringSource 'EjectKillRetCodes Strategy02::ObjectSniped(')
	$scoringBody+=(Method $ctfSource 'EjectKillRetCodes StratCTF::DeadObject(')+(Method $ctfSource 'EjectKillRetCodes StratCTF::PlayerEjected(')+
		(Method $ctfSource 'EjectKillRetCodes StratCTF::ObjectKilled(')
	[IO.File]::WriteAllText((Join-Path $work 'strategy_scoring_impl.inc'),$scoringBody,[Text.UTF8Encoding]::new($false))
	$scoringFixture=Join-Path $PSScriptRoot 'tests/StrategyScoringTests.cpp'
	$scoringExe=Join-Path $work 'scoring.exe';$scoringObj=Join-Path $work 'scoring.obj'
	$scoringCommands="@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /std:c++17 /O2 /Oy- /MT /D NDEBUG /I`"$work`" /Fe:`"$scoringExe`" /Fo:`"$scoringObj`" `"$scoringFixture`"`r`n"
	[IO.File]::WriteAllText($runner,$scoringCommands,[Text.Encoding]::ASCII)
	& $env:ComSpec /d /c $runner
	if($LASTEXITCODE) {throw 'Strategy scoring fixture did not compile.'}
	& $scoringExe
	if($LASTEXITCODE) {throw 'Strategy scoring fixture failed.'}
	$legacyMpi=[IO.File]::ReadAllText((Join-Path $repo 'src/mpinstant/MPInstant.cpp'))
	$cpuSource=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/CpuDirector.cpp'))
	$mapUtils=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/MapUtils.h'))
	$gbdMethods=(Method $mapUtils 'inline void ReadSpawnpointRanges(')+
		(Method $legacyMpi 'Handle instantMission::BuildStartingVehicleNear(')+
		(Method $cpuSource 'bool CpuDirector::StartLateGame(')+(Method $cpuSource 'bool CpuDirector::ApplyLateGamePlan(')+
		(Method $ctfSource 'void StratCTF::CheckFfaWinner(')+(Method $ctfSource 'void StratCTF::ReadMapSpawnSettings(')
	[IO.File]::WriteAllText((Join-Path $work 'gbd_mission_impl.inc'),$gbdMethods,[Text.UTF8Encoding]::new($false))
	$gbdFixture=Join-Path $PSScriptRoot 'tests/GbdMissionTests.cpp'
	$gbdExe=Join-Path $work 'gbd-mission.exe'; $gbdObj=Join-Path $work 'gbd-mission.obj'
	$gbdCommands="@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /std:c++17 /O2 /MT /I`"$work`" /Fe:`"$gbdExe`" /Fo:`"$gbdObj`" `"$gbdFixture`"`r`n"
	[IO.File]::WriteAllText($runner,$gbdCommands,[Text.Encoding]::ASCII)
	& $env:ComSpec /d /c $runner
	if($LASTEXITCODE) {throw 'GBD mission fixture did not compile.'}
	& $gbdExe
	if($LASTEXITCODE) {throw 'GBD mission fixture failed.'}
	$implementation = [regex]::Match($orders, '(?m)^static const int kJET_TRANSFER_INTS[^\r\n]+;').Value + "`n" +
		"template<class T>`n" + (Section $orders 'static bool TransferOrderState(' '// "HNT1"') + "`n" +
		"template<class T>`n" + (Section $defense 'static bool TransferDefenseList(' 'bool UnitDefense::SaveTail(') + "`n" +
		(Method $defense 'bool UnitDefense::PostLoadTail(') + "`n" +
		(Method $heal 'bool HealAll::PostLoadTail(') + "`n" +
		(Method $orders 'bool UnitOrders::PostLoadTail(') + "`n" +
		(Method $orders 'bool UnitOrders::TransferDoubleStats(') + "`n" +
		(Method $orders 'bool UnitOrders::TransferArmoryScouts(') + "`n" +
		(Method $orders 'bool UnitOrders::TransferPocket(') + "`n" +
		(Method $orders 'bool UnitOrders::TransferMatchState(') + "`n" +
		(Method $orders 'void UnitOrders::ConvertPocket(') + "`n" +
		(Method $orders 'bool UnitOrders::TransferUntouchable(') + "`n" +
		(Method $orders 'void UnitOrders::ConvertUntouchable(') + "`n" +
		(Method $orders 'void UnitOrders::ConvertExtendedRules(')
	$implementation += "`n" + (([regex]::Matches($defense, '(?m)^static const int kTAIL_TAG[0-9]* =[^\r\n]+;') | ForEach-Object Value) -join "`n")
	# Audit X: LoadTail invalidates the planning snapshot; this join-state
	# fixture carries only the save/load slice, so the invalidation is a no-op.
	$implementation += "`nstatic void PlanInvalidate() {}`n"
	$implementation += "`n" + (Method $defense 'bool UnitDefense::SaveTail(') + "`n" + (Method $defense 'bool UnitDefense::LoadTail(')

    $hunt=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/HuntTactics.cpp'))
    $huntTransfer="#include <set>`n#include <math.h>`n"+(Method $hunt 'static bool HuntVector(')+(Method $hunt 'bool HuntTactics::Transfer(')+(Method $hunt 'void HuntTactics::PostLoad(')
	$implementation+="`n"+$huntTransfer
	[IO.File]::WriteAllText((Join-Path $work 'mpi_state_impl.inc'), $implementation, [Text.UTF8Encoding]::new($false))
	$shim = @'
#pragma once
#include <stddef.h>
#include <cmath>
typedef int Handle;
enum { MAX_TEAMS = 16 };
struct Vector { float x, y, z; Vector(float X=0, float Y=0, float Z=0): x(X), y(Y), z(Z) {} };
bool Read(void *Data, int Bytes);
bool Write(const void *Data, int Bytes);
inline bool Write(void *Data, int Bytes) { return Write((const void *)Data, Bytes); }
template<class T> bool Read(T *Data, int Count) { return Read((void *)Data, Count * (int)sizeof(T)); }
template<class T> bool Write(T *Data, int Count) { return Write((const void *)Data, Count * (int)sizeof(T)); }
void ConvertHandles(Handle *Data, int Count);
float GetTime();
bool GetOutputPath(size_t&,wchar_t*);
'@
	[IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'), $shim, [Text.Encoding]::ASCII)
	$fixture = Join-Path $PSScriptRoot 'tests\OrderStateTests.cpp'
	$shared = Join-Path $repo 'src\shared'
	$exe = Join-Path $work 'state.exe'
	$obj = Join-Path $work 'state.obj'
	$commands = "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /std:c++17 /MT /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$obj`" `"$fixture`"`r`n"
	[IO.File]::WriteAllText($runner, $commands, [Text.Encoding]::ASCII)
	& $env:ComSpec /d /c $runner
	if ($LASTEXITCODE) { throw 'Join-state fixture did not compile.' }
	& $exe
	if ($LASTEXITCODE) { throw 'Join-state fixture failed.' }
	$uiImplementation = ([regex]::Matches($orders, '(?m)^static const char \*kOPT_[^\r\n]+;') | ForEach-Object Value) -join "`n"
	$uiImplementation += "`n" + [regex]::Match($orders, '(?m)^static const int kREPAIR_PERCENT_MIN[^\r\n]+;').Value
	$uiImplementation += "`n" + [regex]::Match($orders, '(?m)^enum \{ kTURRET_SECURE_SHARE_DEFAULT[^\r\n]+;').Value
	foreach($constant in @('kNEW_UNIT_SECONDS','kNEW_UNIT_EXIT_SECONDS','kBOARDED_BASE','kBOARDED_WAIT_SECONDS','kTURRET_DEFEND_SHARE_DEFAULT','kGOTO_FIGHTING','kNEW_GOTO_DISTANCE','kCTRL_NAV_SECONDS','kFORCE_WINDOW_SECONDS')) {
		$uiImplementation += "`n" + [regex]::Match($orders,'(?m)^static const (?:float|int) '+$constant+'[^\r\n]+;').Value
	}
	$uiImplementation += "`n" + (Method $orders 'void UnitOrders::StartNewUnits(')
	$uiImplementation += "`n" + (Method $orders 'static bool IsFighterClass(')
	$uiImplementation += "`n" + (Method $orders 'static std::vector<Handle> CaptureLocalSelection(')
	if($orders.Contains('static std::vector<Handle> CaptureTacticalSelection(')) { $uiImplementation += "`n" + (Method $orders 'static std::vector<Handle> CaptureTacticalSelection(') }
	if($orders.Contains('static Handle SelectedAutoBuildProducer(')) { $uiImplementation += "`n" + (Method $orders 'static Handle SelectedAutoBuildProducer(') }
	$uiImplementation += "`n" + (Method $orders 'static bool IncompatibleHuntSelection(')
	$uiImplementation += "`n" + (Method $orders 'static bool CanUseTacticalInput(')
	$uiImplementation += "`n" + (Method $orders 'static bool NetworkSharedOption(')
	$uiImplementation += "`n" + [regex]::Match($orders,'(?s)static constexpr int kAIR_ROLL_PACKET.*?(?=static vrv::airroll::Settings)').Value
	$uiImplementation += "`n" + (Method $orders 'bool UnitOrders::Talkative(')
	foreach($signature in @('void UnitOrders::PollNetworkOptions(', 'void UnitOrders::ApplyNetworkOrders(', 'void UnitOrders::ExchangeAutomation(')) {
		$uiImplementation += "`n" + (Method $orders $signature)
	}
	$uiImplementation += "`n" + [regex]::Match($orders,'(?s)struct SoloTacticalCommand\s*\{.*?\};').Value
	$uiImplementation += "`n" + (Method $orders 'static std::vector<SoloTacticalCommand> &SoloTacticalQueue(')
	$uiImplementation += "`n" + (Method $orders 'static std::vector<SoloTacticalCommand> &PublishedTacticalCommands(')
	foreach($signature in @('static int &PublishedPodTeam(', 'static bool &PublishedPodReady(')) {
		if($orders.Contains($signature)) {$uiImplementation+="`n"+(Method $orders $signature)}
	}
	$uiImplementation += "`n" + (Method $orders 'static SoloTacticalCommand CapturePanelCommand(')
if($orders.Contains('static bool &PodToggleRequest(')) { $uiImplementation += "`n" + [regex]::Match($orders, '(?s)static bool &PodToggleRequest\(void\)\s*\{.*?\r?\n\}').Value }
	if($orders.Contains('static bool &MenuCloseRequest(')) { $uiImplementation += "`n" + [regex]::Match($orders, '(?s)static bool &MenuCloseRequest\(void\)\s*\{.*?\r?\n\}').Value }
	if($orders.Contains('static int &AutoBuildToggleRequest(')) { $uiImplementation += "`n" + [regex]::Match($orders,'(?s)static int &AutoBuildToggleRequest\(void\)\s*\{.*?\n\}').Value }
	foreach($signature in @('static std::uint64_t &MenuCloseEpoch(', 'static void CloseTacticalMenu(', 'static void FlushTacticalMenuClose(')) {$uiImplementation += "`n" + (Method $orders $signature)}
	if($orders.Contains('static std::string ConstructorScoutFor(')) {
		$uiImplementation += "`n#define FIXTURE_CONSTRUCTOR_SCOUT 1`n"
		foreach($signature in @('static std::string ConstructorScoutFor(', 'static bool ConstructorScoutListed(', 'static bool ConstructorRootMenu(', 'void UnitOrders::StartConstructorScout(', 'void UnitOrders::UpdateConstructorScouts(')) {
			$uiImplementation += "`n" + (Method $orders $signature)
		}
	}
	# AutoDeploy's two-turn wait (T-488): its queue and the turn that issues it.
	if($orders.Contains('struct PendingDeploy {')) { foreach($line in @('(?m)^struct PendingDeploy \{[^
]+', '(?m)^static std::vector<PendingDeploy> &PendingDeploys\(\)[^
]+')) { $uiImplementation += "`n" + [regex]::Match($orders,$line).Value }; $uiImplementation += "`n" + (Method $orders 'void UnitOrders::IssueAutoDeploys(') }
	foreach($name in @('HUNT','DEFEND','SECURE','FORCE_GOTO')) {$uiImplementation += "`n" + [regex]::Match($orders,"(?m)^static const char \*k$($name)_VAR[^\r\n]+;").Value}
	if($orders.Contains('bool UnitOrders::NativeCommandKey(')) { $uiImplementation += "`n" + (Method $orders 'bool UnitOrders::NativeCommandKey(') }
	else { $uiImplementation += "`nbool UnitOrders::NativeCommandKey(int) {return false;}`n" }
	if($orders.Contains('bool UnitOrders::ToggleImmediateBuild(')) { $uiImplementation += "`n" + (Method $orders 'bool UnitOrders::ToggleImmediateBuild(') }
	$uiImplementation+="`n"+(Method $orders 'void UnitOrders::ToggleAutoPods(')
	foreach($signature in @('void UnitOrders::ClearTacticalInput(', 'void UnitOrders::UpdateFighter(', 'void UnitOrders::PollForcedGoto(', 'void UnitOrders::PollTacticalInput(', 'void UnitOrders::ApplyTacticalInput(', 'int UnitOrders::StartRoleOrder(', 'int UnitOrders::ApplyTacticalOrder(', 'void UnitOrders::FollowAimed(', 'void UnitOrders::PollNativeFollow(', 'int UnitOrders::StartFollowOrder(', 'bool UnitOrders::Load(')) {
		$uiImplementation += "`n" + (Method $orders $signature)
	}
	foreach($signature in @('static bool IsDefendClass(', 'static bool IsHumanTeam(')) { $uiImplementation += "`n" + (Method $defense $signature) }
	$uiImplementation += "`n" + (Method $orders 'void UnitOrders::QueueStartingUnit(')
	$uiImplementation += "`ntemplate<class T>`n" + (Method $defense 'static int FreeEntry(T *Array')
	if($defense.Contains('static int FreeEntry(std::vector<T>')) { $uiImplementation += "`ntemplate<class T>`n" + (Method $defense 'static int FreeEntry(std::vector<T>') }
	foreach($signature in @('int UnitDefense::Register(', 'bool UnitDefense::CanAcceptOrder(', 'bool UnitDefense::PrepareOrder(')) {
		if($defense.Contains($signature)) { $uiImplementation += "`n" + (Method $defense $signature) }
	}
	$uiImplementation += "`n" + [regex]::Match($defense,'(?s)enum \{ TURRET_NONE,.*?\};').Value
	$uiImplementation += "`n" + (Method $defense 'bool UnitDefense::HoldTurretDefend(')
	# The VRV Screen sliders NormalizeMenuSliders keeps in range.
	foreach($match in [regex]::Matches($orders, '(?m)^static const char \*(const )?k(HIT_FLASH_VAR|HIT_TIME_VAR|POD_FLASH_VARS|AMMO_FLASH_VARS|SHIELD_FLASH_VARS)\b[^\r\n]+;')) { $uiImplementation += "`n" + $match.Value }
	$uiImplementation += "`n" + (Method $orders 'static void NormalizeMenuSliders(') + "`n" + (Method $orders 'void UnitOrders::UpdateCommandPanel(') +
		"`n" + (Method $orders 'void UnitOrders::PanelKey(') + "`n" + (Method $orders 'void UnitOrders::DefendSelected(') +
		"`n" + (Method $orders 'void UnitOrders::SecureSelected(') + "`n" + (Method $orders 'void UnitOrders::RoleOrderSelected(')
	if($orders.Contains('int UnitOrders::StartHuntOrder(')) { $uiImplementation += "`n" + (Method $orders 'int UnitOrders::StartHuntOrder(') }
	if($orders.Contains('void UnitOrders::UpdatePickMeUp(')) {
		$uiImplementation += "`n" + [regex]::Match($orders,'(?m)^static const float kPICKUP_HEALTHY[^\r\n]+;').Value
		$uiImplementation += "`n" + [regex]::Match($orders,'(?m)^static const float kPICKUP_MIN[^\r\n]+;').Value
		$uiImplementation += "`n" + (Method $orders 'void UnitOrders::UpdatePickMeUp(')
	}
	foreach($signature in @('int UnitOrders::StartDefendOrder(', 'int UnitOrders::StartSecureOrder(')) {
		if($orders.Contains($signature)) { $uiImplementation += "`n" + (Method $orders $signature) }
	}
	# Audit X: the order entry points open a planning batch; this UI fixture
	# carries no terrain cache, so its scope is a no-op.
	$uiImplementation += "`nDefensePlanScope::DefensePlanScope() {}`nDefensePlanScope::~DefensePlanScope() {}`n"
	# Historical subjects compile the same oracle; lack of custom Hunt
	# dispatch must fail behaviorally rather than at source extraction.
	if($orders.Contains('void UnitOrders::HuntSelected(')) { $uiImplementation += "`n" + (Method $orders 'void UnitOrders::HuntSelected(') }
	if($orders.Contains('void UnitOrders::ApplyAutoPocketNetAction(')) {
		$uiImplementation += "`n" + (Method $orders 'void UnitOrders::ApplyAutoPocketNetAction(')
	}
	$radio = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\UnitRadio.cpp'))
	if($radio.Contains('static bool NativeOrderRadio(')) { $uiImplementation += "`n" + (Method $radio 'static bool NativeOrderRadio(') }
	elseif($radio.Contains('static bool NativeRecyclerRadio(')) { $uiImplementation += "`n" + (Method $radio 'static bool NativeRecyclerRadio(') }
	$uiImplementation += "`n" + [regex]::Match($radio,'(?m)^static const char \*kRADIO_SECTION[^\r\n]+;').Value
	$uiImplementation += "`n" + [regex]::Match($radio,'(?s)static const char \*const kREPORT_KEY\[\].*?;').Value
	$uiImplementation += "`n" + (Method $radio 'int UnitRadio::TypeOf(')
	foreach($signature in @('static std::set<int> &RadioSelection(', 'void UnitRadio::ObserveSelection(', 'static bool SelectedForRadio(')) { $uiImplementation += "`n" + (Method $radio $signature) }
	$uiImplementation += "`n" + (Method $radio 'int UnitRadio::ReportFor(') + "`n" + (Method $radio 'const char *UnitRadio::Wav(')
	[IO.File]::WriteAllText((Join-Path $work 'mpi_ui_impl.inc'), $uiImplementation, [Text.UTF8Encoding]::new($false))
	$nativeObserver=[regex]::Match($dll,'(?s)unsigned long commandCRC\[\d+\]=\{\};.*?(?=void PrepareNativeCommands\(\))').Value
	if(-not $nativeObserver) {throw 'Production native observer boundary missing.'}
	[IO.File]::WriteAllText((Join-Path $work 'native_commands_impl.inc'),$nativeObserver,[Text.UTF8Encoding]::new($false))
	$instantPath=if($InstantSource) {(Resolve-Path -LiteralPath $InstantSource).Path} else {Join-Path $repo 'src/instant/InstantMission.cpp'}
	$instant=[IO.File]::ReadAllText($instantPath)
	$strategy=[IO.File]::ReadAllText((Join-Path $repo 'src/strategy/VRVStrat.cpp'))
	$postRun=(Method $instant 'void instantMission::PostRun(')+(Method $strategy 'void Strategy02::PostRun(')
	[IO.File]::WriteAllText((Join-Path $work 'mission_postrun_impl.inc'),$postRun,[Text.UTF8Encoding]::new($false))
	$fixture = Join-Path $PSScriptRoot 'tests\CommandUiTests.cpp'
	$exe = Join-Path $work 'ui.exe'
	$obj = Join-Path $work 'ui.obj'
	foreach($optimization in @('/Od','/O2 /Oy- /D NDEBUG')) {
		$commands = "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /std:c++17 /MT $optimization /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$obj`" `"$fixture`" /link /STACK:0x400000`r`n"
		[IO.File]::WriteAllText($runner, $commands, [Text.Encoding]::ASCII)
		& $env:ComSpec /d /c $runner
		if ($LASTEXITCODE) { throw 'Command UI fixture did not compile.' }
		& $exe
		if ($LASTEXITCODE) { throw "Command UI fixture failed ($optimization)." }
	}
	[IO.File]::WriteAllText((Join-Path $work 'strategy_factory_impl.inc'), (Method $strategy 'DLLBase *BuildMission('), [Text.UTF8Encoding]::new($false))
	$fixture = Join-Path $PSScriptRoot 'tests\StrategyFactoryTests.cpp'
	foreach ($define in @('', '/DVRV_DIRECT_SOURCE_MAPS')) {
		$exe = Join-Path $work 'factory.exe'
		$obj = Join-Path $work 'factory.obj'
		$commands = "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /MT $define /I`"$work`" /Fe:`"$exe`" /Fo:`"$obj`" `"$fixture`"`r`n"
		[IO.File]::WriteAllText($runner, $commands, [Text.Encoding]::ASCII)
		& $env:ComSpec /d /c $runner
		if ($LASTEXITCODE) { throw 'Strategy factory fixture did not compile.' }
		$out = & $exe 2>&1
		Write-Host "EXE OUTPUT: $out"
		if ($LASTEXITCODE) { throw 'Strategy factory fixture failed.' }
	}
	Write-Host "PASS: $script:checks MPI input, command panel and join-state checks."
} finally {
	$resolved = [IO.Path]::GetFullPath($work)
	$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\') + '\'
	if (-not $resolved.StartsWith($tempRoot, [StringComparison]::OrdinalIgnoreCase) -or
		[IO.Path]::GetFileName($resolved) -notlike 'VRV-mpi-*') { throw 'Invalid fixture cleanup path.' }
	Remove-Item -LiteralPath $resolved -Recurse -Force
}
