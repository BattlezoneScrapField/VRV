<# Executes production menu persistence and versioned save/load methods. No game SDK needed. #>
[CmdletBinding()]
param([string]$SourceRoot, [string]$OrdersSource,
    [ValidateSet('Both','Debug','Release')][string]$Mode='Both')
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) { (Resolve-Path -LiteralPath $SourceRoot).Path } else { Split-Path $PSScriptRoot -Parent }
$current=Split-Path $PSScriptRoot -Parent
$vcvars=$env:VCVARS
if(-not $vcvars) {
    $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
    if($vs) { $vcvars=Join-Path $vs 'VC\Auxiliary\Build\vcvars32.bat' }
}
if(-not $vcvars -or -not(Test-Path -LiteralPath $vcvars)) { throw 'MSVC Build Tools are required.' }
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-preferences-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $orders=[IO.File]::ReadAllText($(if($OrdersSource) {(Resolve-Path -LiteralPath $OrdersSource).Path} else {Join-Path $repo 'src\shared\UnitOrders.cpp'}))
    $hover=[IO.File]::ReadAllText((Join-Path $repo 'src\shared\HoverAces.cpp'))
    $heal=[IO.File]::ReadAllText((Join-Path $current 'src\shared\HealAll.cpp'))
    function Method([string]$Text,[string]$Signature) {
        $body=[regex]::Match($Text,'(?s)'+[regex]::Escape($Signature)+'.*?\n\}').Value
        if(-not $body) { throw "Production method missing: $Signature" }
        return $body+"`n"
    }
    $impl=([regex]::Matches($orders.Substring(0,$orders.IndexOf('UnitOrders::UnitOrders')), '(?ms)^static const .*?;') | ForEach-Object Value) -join "`n"
    if($orders.Contains('using AirRollValues')) {
        $impl+="`n"+(([regex]::Matches($orders,'(?ms)^static constexpr (?:int |const char \*)kFLIGHT_KEY_(?:OPTIONS|NAMES)\[\].*?;') | ForEach-Object Value) -join "`n")+"`n"
        $impl+="`n"+[regex]::Match($orders,'(?s)using AirRollValues.*?(?=static AirRollValues MenuAirRollValues)').Value
    }
    $impl+="`n"+[regex]::Match($orders,'enum \{ kTURRET_SECURE_SHARE_DEFAULT[^;]+;').Value+"`n"
    foreach($sig in @('static void NormalizeMenuSliders(', 'UnitOrders::UnitOrders(', 'void UnitOrders::Init(',
        'void UnitOrders::ResetTail(', 'static void ReadHealMenu(', 'static void WriteHealMenu(', 'static void LogHeal(',
        'void UnitOrders::HealOptions(', 'void UnitOrders::AutoBuildOptions(', 'void UnitOrders::Options(', 'bool UnitOrders::SaveTail(', 'bool UnitOrders::LoadTail(', 'bool UnitOrders::PostLoadTail(')) { $impl+=Method $orders $sig }
    if($orders.Contains('static bool &PodToggleRequest(')) { $impl+=[regex]::Match($orders,'(?s)static bool &PodToggleRequest\(void\)\s*\{.*?\r?\n\}').Value }
    if($orders.Contains('static int &AutoBuildToggleRequest(')) { $impl+=[regex]::Match($orders,'(?s)static int &AutoBuildToggleRequest\(void\)\s*\{.*?\n\}').Value }
    if($orders.Contains('bool UnitOrders::ToggleImmediateBuild(')) { $impl+=Method $orders 'bool UnitOrders::ToggleImmediateBuild(' }
    if($orders.Contains('bool UnitOrders::EscapeCommand(')) { $impl+=Method $orders 'bool UnitOrders::EscapeCommand(' }
    $impl+="static vrv::editorenv::State s_EditorEnv;`nstatic int s_EditorEnvSent;`n"+(Method $orders 'static void EditorEnvironment(')
    $impl+=Method $orders 'void UnitOrders::RefreshEscape('
    $impl+=Method $orders 'void UnitOrders::JetKeys('
    $impl+=Method $orders 'void UnitOrders::PocketKey('
    $impl+=Method $orders 'void UnitOrders::TestCheats('
    $impl+=Method $orders 'void UnitOrders::EditorKey('
    foreach($sig in @('UnitOrders::~UnitOrders(', 'void UnitOrders::PersistMenuPreferences(', 'void UnitOrders::FlushOptions(')) {
        if($orders.Contains($sig)) { $impl+=Method $orders $sig }
        elseif($sig.StartsWith('UnitOrders::~')) { $impl+="UnitOrders::~UnitOrders() {}`n" }
    }
    $impl+="template<class T>`n"+(Method $orders 'static bool TransferOrderState(bool Loading, T')+(Method $orders 'bool UnitOrders::TransferRuntime(')+(Method $orders 'bool UnitOrders::TransferJets(')+(Method $orders 'bool UnitOrders::TransferShields(')
    $impl+=Method $orders 'bool UnitOrders::TransferNetworkOrders('
    $impl+=Method $orders 'bool UnitOrders::TransferScopedRules('
    $impl+=Method $orders 'bool UnitOrders::TransferSecureNav('
    $impl+=Method $orders 'bool UnitOrders::TransferExtendedRules('
    if($orders.Contains('bool UnitOrders::TransferAirRollRules(')) { $impl+=Method $orders 'bool UnitOrders::TransferAirRollRules(' }
    $impl+=Method $orders 'void UnitOrders::ConvertExtendedRules('
    $impl+=Method $orders 'bool UnitOrders::TransferScoutOrders('
    $impl+=Method $orders 'bool UnitOrders::TransferWaypoints('
    $impl+=Method $orders 'bool UnitOrders::TransferAiJets('
    $impl+=Method $orders 'bool UnitOrders::TransferDoubleStats('
    $impl+=Method $orders 'bool UnitOrders::TransferArmoryScouts('
    $impl+=Method $orders 'bool UnitOrders::TransferPocket('
    $impl+=Method $orders 'bool UnitOrders::TransferMatchState('
    $impl+=Method $orders 'void UnitOrders::ConvertPocket('
    $impl+=Method $orders 'bool UnitOrders::TransferUntouchable('
    $impl+=Method $orders 'void UnitOrders::ConvertUntouchable('
    $impl+=Method $orders 'bool UnitOrders::Talkative('
    $impl+=(Method $heal 'void HealAll::DefaultSettings(')+(Method $heal 'bool HealAll::CheckSettings(')

    $hunt=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/HuntTactics.cpp'))
    $huntTransfer="#include <set>`n#include <math.h>`n"+(Method $hunt 'static bool HuntVector(')+(Method $hunt 'bool HuntTactics::Transfer(')+(Method $hunt 'void HuntTactics::PostLoad(')
    $impl+=$huntTransfer
    [IO.File]::WriteAllText((Join-Path $work 'orders_impl.inc'),$impl,[Text.UTF8Encoding]::new($false))
    # Execute the generated button events too: direct EscapeCommand calls
    # cannot detect cfg callbacks that bypass the exclusive page transition.
    $pages=Join-Path $work 'Pages'
    & (Join-Path $repo 'tools/New-InstantPages.ps1') -OutDir $pages | Out-Null
    $events=''
    foreach($event in @(
        @{Name='navOrders'; File='vrv_escape_aces.cfg'; Event='OpenOrders'},
        @{Name='navAdvanced'; File='vrv_escape_aces.cfg'; Event='OpenAdvanced'},
        @{Name='navHeal'; File='vrv_escape_aces.cfg'; Event='OpenHeal'},
        @{Name='navScreen'; File='vrv_escape_aces.cfg'; Event='OpenScreen'},
        @{Name='screenBack'; File='vrv_escape_screen.cfg'; Event='BackToGame'},
        @{Name='navKeys'; File='vrv_escape_aces.cfg'; Event='OpenKeys'},
        @{Name='networkKeys'; File='vrv_escape_aces.cfg'; Event='OpenNetworkKeys'},
        @{Name='keysBack'; File='vrv_escape_keys.cfg'; Event='BackToGame'},
        @{Name='screenCrosshair'; File='vrv_escape_screen.cfg'; Event='OpenCrosshair'},
        @{Name='crosshairScreen'; File='vrv_escape_crosshair.cfg'; Event='BackToScreen'},
        @{Name='crosshairBack'; File='vrv_escape_crosshair.cfg'; Event='BackToGame'},
        @{Name='screenExtras'; File='vrv_escape_screen.cfg'; Event='OpenExtras'},
        @{Name='screenPrefs'; File='vrv_escape_screen.cfg'; Event='OpenPrefs'},
        @{Name='extrasScreen'; File='vrv_escape_extras.cfg'; Event='BackToScreen'},
        @{Name='extrasBack'; File='vrv_escape_extras.cfg'; Event='BackToGame'},
        @{Name='ordersHeal'; File='vrv_escape_orders.cfg'; Event='OpenHeal'},
        @{Name='ordersBack'; File='vrv_escape_orders.cfg'; Event='BackToPlay'},
        @{Name='healOrders'; File='vrv_escape_heal.cfg'; Event='BackToOrders'},
        @{Name='healBack'; File='vrv_escape_heal.cfg'; Event='BackToGame'},
        @{Name='jetBind1'; File='vrv_escape_jet.cfg'; Event='KeyBind1'},
        @{Name='jetBind2'; File='vrv_escape_jet.cfg'; Event='KeyBind2'})) {
        $cfg=[IO.File]::ReadAllText((Join-Path $work ('Escape/'+$event.File)))
        $body=[regex]::Match($cfg,'(?s)OnEvent\("'+$event.Event+'"\)\s*\{([^}]+)\}').Groups[1].Value
        if(-not $body) {throw "Escape callback missing: $($event.File):$($event.Event)"}
        $events+='static const MenuOperation '+$event.Name+'[] = {'+"`n"
        foreach($operation in [regex]::Matches($body,'(Cmd|FadeIn|FadeOut|Activate|Deactivate)\("([^"\r\n]+)"\)')) {
            $events+='{ "'+$operation.Groups[1].Value+'", "'+$operation.Groups[2].Value+'" },'+"`n"
        }
        $events+="};`n"
    }
    [IO.File]::WriteAllText((Join-Path $work 'escape_events.inc'),$events,[Text.UTF8Encoding]::new($false))
    $first=$hover.IndexOf('enum'); $last=$hover.IndexOf('static bool IsClass(')
    $impl=$hover.Substring($first,$last-$first)
    foreach($sig in @('static int &Field(', 'static int ClampOption(', 'void HoverAces::Defaults(', 'static int FirstInstantBool(',
        'static void ReadInstantOptions(', 'void HoverAces::FromInstantOptions(', 'HoverAces::HoverAces(',
        'void HoverAces::Init(', 'void HoverAces::SetSettings(', 'void HoverAces::PrimeInstantOptions(',
        'void HoverAces::PollInstantOptions(', 'bool HoverAces::Save(', 'bool HoverAces::Load(')) { $impl+=Method $hover $sig }
    if($hover.Contains('HoverAces::~HoverAces(')) { $impl+=Method $hover 'HoverAces::~HoverAces(' }
    else { $impl+="HoverAces::~HoverAces() {}`n" }
    [IO.File]::WriteAllText((Join-Path $work 'hover_impl.inc'),$impl,[Text.UTF8Encoding]::new($false))
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'),@'
#pragma once
#include <stddef.h>
typedef int Handle;
enum { MAX_TEAMS=16 };
struct Vector { float x,y,z; Vector(float X=0,float Y=0,float Z=0):x(X),y(Y),z(Z){} };
bool IsNetworkOn();
float GetTime();
bool GetOutputPath(size_t&,wchar_t*);
int IFace_GetInteger(const char*);
void IFace_SetInteger(const char*,int);
bool Read(void*,int);
bool Write(const void*,int);
void ConvertHandles(Handle*,int);
inline bool Read(int *p,int n) { return Read((void*)p,n*(int)sizeof(int)); }
inline bool Read(float *p,int n) { return Read((void*)p,n*(int)sizeof(float)); }
inline bool Read(bool *p,int n) { return Read((void*)p,n*(int)sizeof(bool)); }
inline bool Write(int *p,int n) { return Write((const void*)p,n*(int)sizeof(int)); }
inline bool Write(float *p,int n) { return Write((const void*)p,n*(int)sizeof(float)); }
inline bool Write(bool *p,int n) { return Write((const void*)p,n*(int)sizeof(bool)); }
'@,[Text.Encoding]::ASCII)
    $shared=Join-Path $current 'src\shared'; $fixture=Join-Path $PSScriptRoot 'tests\PreferencesTests.cpp'
    $runner=Join-Path $work 'build.cmd'; $exe=Join-Path $work 'preferences.exe'
    foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
    if ($Mode -eq 'Debug' -and $flags.Contains('/O2')) { continue }
    if ($Mode -eq 'Release' -and $flags.Contains('/Od')) { continue }
    Write-Output "Preferences: $flags"
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W3 /std:c++17 $flags /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\preferences.obj`" `"$fixture`" /link /STACK:16777216`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) { throw 'Preferences fixture did not compile.' }
    & $exe $work
    if($LASTEXITCODE) { throw 'Preferences fixture failed.' }
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-preferences-*') { throw 'Unexpected fixture cleanup path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}
