# T-1114 Wave I (P0-01/P0-03): promoted from the T-1112 evidence directory
# into maintained project tooling. The map probe: PLAY NOW (/fast) from the
# local package vrv/dist/workshop/VRV with the six mission DLLs of -ArmDir
# copied into its Missions folder first, so two builds can be compared on the
# same package. A probe profile VRVProbe-T1112-* is cloned from the owner's VRV
# profile settings only (no caches, logs or saves) and removed after its logs
# are copied. P0-01: acceptance is the complete mission provenance decision
# (tools/VrvMissionProvenance.ps1): the scenario-specific mission DLL named by
# the map's BZN must be evidenced at the arm's expected SHA-256; a recognized
# auxiliary module (VrvPrepare.dll) alone never satisfies it. The run's map
# identity (geometry SHA-256), mission DLL and the decision are recorded in
# manifest.json and loaded.json. Elapsed intervals use a monotonic Stopwatch;
# persisted timestamps are UTC. The capture is VRV's own frame CSV
# (VRV_PERF_CAPTURE seconds from the first mission turn).
[CmdletBinding()]
param(
    # Directory holding the six mission DLLs of this arm (default build/native).
    [string]$ArmDir,
    [Parameter(Mandatory)][ValidatePattern('^[A-Za-z0-9_-]+[.]bzn$')][string]$Map,
    [ValidateSet('Default','Off')][string]$Mode='Default',
    [ValidateRange(60,1800)][int]$Seconds=150,
    [ValidateRange(1,4)][int]$MyRace=1,
    [ValidateRange(1,4)][int]$CpuRace=1,
    [string]$OutputRoot,
    # Wave VIII: main-thread EIP samples (bzea/lab/sample.py, 20 per second) from 50 s
    # into the mission. Sampling pauses the main thread for a moment, so these runs go
    # to profile/ and never into the FPS pairs.
    [ValidateRange(0,6000)][int]$Sample=0,
    # With -Sample: wave8/sample_stack.py (EIP plus stack return-address candidates) instead of the flat sampler.
    [switch]$Stacks,
    # A/B/C/D arm name, recorded in the manifest and the run directory.
    [ValidatePattern('^[A-Za-z0-9_-]+$')][string]$Label='A',
    # Direct map launch (like Measure-VrvMission): the map on the command line
    # instead of PLAY NOW. Needed for maps absent from the PLAY NOW catalogue
    # (chilli.bzn is not in vrv_playnow_maps.txt; PLAY NOW silently fell back
    # to other maps - T-1114 finding).
    [switch]$DirectMap,
    # Wave II (T-1114): customer-condition isolation switches, same meaning as
    # Measure-VrvMission.ps1: LOD off (vrv.lod 0 in VRV-preferences.txt) and
    # Killfeed master switch off (Killfeed/settings.txt enabled=0).
    [switch]$LodOff,
    [switch]$KillfeedOff,
    [string]$GameDir='V:/__STORE_V/_SOFT/Steam/steamapps/common/BZ2R',
    # Wave III (SAIHANDOFF XIII): immutable campaign, block, run and pair
    # identities. Run-Abba.ps1 supplies all of them; a standalone probe gets
    # a unique standalone id.
    [string]$CampaignId,
    [string]$BlockId,
    [ValidateRange(1,9999)][int]$BlockOrdinal=1,
    [string]$RunId,
    [string]$PairId,
    [ValidateRange(1,2)][int]$PairPosition=1,
    [ValidateSet('A','B')][string]$ArmRole,
    [string]$ArmADir,
    [string]$ArmBDir,
    [string]$LabelA,
    [string]$LabelB,
    [string]$Seed='0',
    [string]$Workload,
    [switch]$Control
)
$ErrorActionPreference='Stop'
. (Join-Path $PSScriptRoot 'VrvMissionProvenance.ps1')
. (Join-Path $PSScriptRoot 'VrvPerfIdentity.ps1')
$repo=Split-Path $PSScriptRoot -Parent
$item=[IO.Path]::GetFullPath((Join-Path $repo 'dist/workshop/VRV'))
if(!$ArmDir){$ArmDir=Join-Path $repo 'build/native'}
$native=(Resolve-Path -LiteralPath $ArmDir).Path
$gameDir=(Resolve-Path -LiteralPath $GameDir).Path
$exe=Join-Path $gameDir 'battlezone2.exe'
if(!(Test-Path "$item/3820486276.cfg")){throw "No local package at $item"}
if(Get-Process battlezone2 -ErrorAction SilentlyContinue){throw 'A game is already running. The probe leaves it alone.'}
# The arm's DLLs go into the package; every one must then hash-equal the arm.
$armHashes=[ordered]@{}
foreach($dll in 'Instant.dll','Strategy02.dll','VrvPrepare.dll','mpinstant.dll','StratCTF.dll','deathmatch01.dll'){
    $src=Join-Path $native $dll;$dst=Join-Path $item "VRV/Missions/$dll"
    if(!(Test-Path -LiteralPath $src)){throw "Arm DLL missing: $src"}
    $want=(Get-FileHash -LiteralPath $src).Hash
    if(!(Test-Path -LiteralPath $dst) -or (Get-FileHash -LiteralPath $dst).Hash -ne $want){Copy-Item -LiteralPath $src -Destination $dst -Force}
    if((Get-FileHash -LiteralPath $dst).Hash -ne $want){throw "Could not install arm $dll"}
    $armHashes[$dll]=$want
}

# Environment of the game: only the switch under test differs between arms.
$env:VRV_PERF_CAPTURE=[string]$Seconds
if($Mode -eq 'Off'){$env:VRV_BZEA='0'}else{Remove-Item Env:VRV_BZEA -ErrorAction SilentlyContinue}
foreach($name in 'VRV_BZEA_LEDGER','VRV_SCENARIO','VRV_SIGNAL_DIR','VRV_HUNTEND_OURS','VRV_HUNTEND_THEIRS','BZEA_STORE_TEST',
    'BZEA_VISUAL','BZEA_CAMERA','BZEA_LOOP_MASK','VRV_WEAPON_FX_OFF'){Remove-Item "Env:$name" -ErrorAction SilentlyContinue}

Add-Type -AssemblyName System.Drawing
if(-not ('T1112Win' -as [type])){
Add-Type @"
using System;
using System.Runtime.InteropServices;
using System.Text;
public static class T1112Win {
    [StructLayout(LayoutKind.Sequential)] public struct RECT { public int Left, Top, Right, Bottom; }
    [StructLayout(LayoutKind.Sequential)] public struct POINT { public int X, Y; }
    [DllImport("user32.dll")] static extern IntPtr GetForegroundWindow();
    [DllImport("user32.dll")] static extern uint GetWindowThreadProcessId(IntPtr h, out uint pid);
    [DllImport("kernel32.dll")] static extern bool GetSystemTimes(out long idle,out long kernel,out long user);
    [DllImport("user32.dll")] static extern bool SetForegroundWindow(IntPtr h);
    [DllImport("user32.dll")] static extern bool BringWindowToTop(IntPtr h);
    [DllImport("user32.dll")] static extern bool AttachThreadInput(uint a,uint b,bool attach);
    [DllImport("kernel32.dll")] static extern uint GetCurrentThreadId();
    [DllImport("kernel32.dll")] public static extern uint SetThreadExecutionState(uint f);
    [DllImport("user32.dll")] public static extern bool GetClientRect(IntPtr h, out RECT r);
    [DllImport("user32.dll")] public static extern bool ClientToScreen(IntPtr h, ref POINT p);
    [DllImport("user32.dll", CharSet=CharSet.Unicode)] static extern int GetWindowTextW(IntPtr h, StringBuilder s, int max);
    [DllImport("user32.dll", CharSet=CharSet.Unicode)] static extern int GetWindowTextLengthW(IntPtr h);
    delegate bool EnumWindowsProc(IntPtr h, IntPtr l);
    [DllImport("user32.dll")] static extern bool EnumWindows(EnumWindowsProc cb, IntPtr l);
    [DllImport("user32.dll")] static extern bool IsWindowVisible(IntPtr h);
    [DllImport("user32.dll")] static extern bool PostMessageW(IntPtr h, uint msg, IntPtr w, IntPtr l);
    [DllImport("user32.dll", SetLastError=true)] public static extern bool LockSetForegroundWindow(uint code);
    public static IntPtr FindWindowForProcess(int id) {
        IntPtr found = IntPtr.Zero;
        EnumWindows((h, l) => {
            uint pid; GetWindowThreadProcessId(h, out pid);
            if((int)pid == id && IsWindowVisible(h)) { found = h; return false; }
            return true;
        }, IntPtr.Zero);
        return found;
    }
    public static bool CloseWindow(IntPtr h) {
        return h != IntPtr.Zero && PostMessageW(h, 0x0010, IntPtr.Zero, IntPtr.Zero);
    }
    public static string ForegroundInfo() {
        IntPtr h = GetForegroundWindow(); uint pid = 0;
        if(h != IntPtr.Zero) GetWindowThreadProcessId(h, out pid);
        int len = h != IntPtr.Zero ? GetWindowTextLengthW(h) : 0;
        var sb = new StringBuilder(len + 1);
        if(h != IntPtr.Zero) GetWindowTextW(h, sb, sb.Capacity);
        string name = "";
        try { name = System.Diagnostics.Process.GetProcessById((int)pid).ProcessName; } catch {}
        string title = sb.ToString().Replace("|", "/").Replace("\r", " ").Replace("\n", " ");
        return pid.ToString() + "|" + name + "|" + title;
    }
    // T-1094: an unfocused BZCC renders at about 9 FPS; join the foreground
    // thread's input queue to hand the game the foreground.
    public static bool Front(int id, IntPtr window) {
        if(window == IntPtr.Zero) return false;
        IntPtr fg = GetForegroundWindow();
        uint pid;
        uint fgThread = GetWindowThreadProcessId(fg, out pid);
        if(pid == id) return true;
        uint me = GetCurrentThreadId();
        bool attached = fgThread != 0 && fgThread != me && AttachThreadInput(me, fgThread, true);
        try { BringWindowToTop(window); return SetForegroundWindow(window); }
        finally { if(attached) AttachThreadInput(me, fgThread, false); }
    }
    // Toolhelp32 with TH32CS_SNAPMODULE|TH32CS_SNAPMODULE32 lists the 32-bit
    // modules of a WOW64 process from a 64-bit caller (Process.Modules does not).
    [StructLayout(LayoutKind.Sequential, CharSet=CharSet.Unicode)] public struct MODULEENTRY32W {
        public uint dwSize, th32ModuleID, th32ProcessID, GlblcntUsage, ProccntUsage;
        public IntPtr modBaseAddr; public uint modBaseSize; public IntPtr hModule;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst=256)] public string szModule;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst=260)] public string szExePath;
    }
    [DllImport("kernel32.dll", SetLastError=true)] static extern IntPtr CreateToolhelp32Snapshot(uint flags, uint pid);
    [DllImport("kernel32.dll", CharSet=CharSet.Unicode)] static extern bool Module32FirstW(IntPtr snap, ref MODULEENTRY32W e);
    [DllImport("kernel32.dll", CharSet=CharSet.Unicode)] static extern bool Module32NextW(IntPtr snap, ref MODULEENTRY32W e);
    [DllImport("kernel32.dll")] static extern bool CloseHandle(IntPtr h);
    public static string[] Modules(int id) {
        var list = new System.Collections.Generic.List<string>();
        IntPtr snap = CreateToolhelp32Snapshot(0x18, (uint)id);
        if(snap == IntPtr.Zero || snap == new IntPtr(-1)) return list.ToArray();
        try {
            var e = new MODULEENTRY32W(); e.dwSize = (uint)Marshal.SizeOf(typeof(MODULEENTRY32W));
            for(bool ok = Module32FirstW(snap, ref e); ok; ok = Module32NextW(snap, ref e)) list.Add(e.szExePath);
        } finally { CloseHandle(snap); }
        return list.ToArray();
    }
    public static string Read(int id) {
        uint pid;
        GetWindowThreadProcessId(GetForegroundWindow(),out pid);
        long i,k,u;
        if(!GetSystemTimes(out i,out k,out u)) throw new Exception("CPU time unavailable");
        return (pid==id ? "1," : "0,")+i+","+(k+u);
    }
}
"@
}
function Save-Shot([IntPtr]$window,[string]$path){
    $rect=New-Object T1112Win+RECT;$origin=New-Object T1112Win+POINT
    if(-not [T1112Win]::GetClientRect($window,[ref]$rect) -or -not [T1112Win]::ClientToScreen($window,[ref]$origin)){return}
    if($rect.Right -le $rect.Left -or $rect.Bottom -le $rect.Top){return}
    $bitmap=[Drawing.Bitmap]::new($rect.Right-$rect.Left,$rect.Bottom-$rect.Top)
    $graphics=[Drawing.Graphics]::FromImage($bitmap)
    # On an isolated desktop CopyFromScreen can fail; a missing screenshot
    # must never abort the measurement run.
    try{$graphics.CopyFromScreen($origin.X,$origin.Y,0,0,$bitmap.Size);$bitmap.Save($path)}
    catch{}
    finally{$graphics.Dispose();$bitmap.Dispose()}
}

$id=[guid]::NewGuid().ToString('N')
if(!$OutputRoot){$OutputRoot=Join-Path $repo ('build/performance/'+$(if($Sample){'profile'}else{'perf'}))}
$run=Join-Path $OutputRoot ('map-'+[IO.Path]::GetFileNameWithoutExtension($Map)+'-'+$Label+'-'+$Mode+'-'+(Get-Date -Format 'yyyyMMddTHHmmss')+'-'+$id.Substring(0,8))
New-Item -ItemType Directory -Path $run | Out-Null
$myGames=Join-Path ([Environment]::GetFolderPath('MyDocuments')) 'My Games/Battlezone Combat Commander'
$owner=Join-Path $myGames 'VRV'
$profileName='VRVProbe-T1112-'+$id.Substring(0,12)
$profile=Join-Path $myGames $profileName

# Settings only: caches, map runtime, logs, saves and stats stay behind.
& robocopy $owner $profile /E /R:1 /W:1 /NFL /NDL /NJH /NJS /XF 'VRV*.log' 'VRV.log.*' '*.parked-by-harness' /XD 'LodCache' 'MapRuntime' 'Runtime' 'PresentationCache' 'Killfeed' 'Announcer' 'logs' 'Saved' 'screenshots' 'GameStats' 'mpsave' | Out-Null
if($LASTEXITCODE -ge 8){throw "robocopy $LASTEXITCODE"}
$menu=Join-Path $profile 'addon/VRV Menu'
if(!(Test-Path "$menu/vrv_play_values.cfg") -or !(Test-Path "$menu/vrv_playnow_roll.cfg")){throw 'Owner menu files missing'}
[IO.File]::WriteAllText((Join-Path $profile 'addon/LocalPrefs.ini'),"[UserPrefs]`r`nPauseSPOnAlttab = false`r`nAudioWhenAltTabbed = false`r`n",[Text.Encoding]::ASCII)

function Get-PackagedDefault ([string]$Target) {
    $lists = @(Get-ChildItem -LiteralPath (Join-Path $item 'VRV') -Filter 'vrv_defaults.list' -File -Recurse)
    foreach ($list in $lists) {
        foreach ($line in Get-Content -LiteralPath $list.FullName) {
            $parts = $line.Split('|',2)
            if ($parts.Length -eq 2 -and $parts[1].Replace('\','/') -ieq $Target) {
                if ($parts[0] -notmatch '^vrv_defaults_\d+\.bin$') { throw "Invalid packaged default for $Target." }
                return Join-Path $list.DirectoryName $parts[0]
            }
        }
    }
    throw "Packaged default missing for $Target."
}
if ($LodOff) {
    $prefsPath = Join-Path $profile 'VRV-preferences.txt'
    $sourcePrefs = if (Test-Path -LiteralPath $prefsPath) { $prefsPath } else { Get-PackagedDefault 'VRV-preferences.txt' }
    $prefs = [IO.File]::ReadAllText($sourcePrefs)
    if ($prefs -notmatch '(?m)^vrv\.lod \d+\r?$') { throw "Packaged settings do not specify LOD: $sourcePrefs" }
    [IO.File]::WriteAllText($prefsPath, ($prefs -replace '(?m)^vrv\.lod \d+', 'vrv.lod 0'), [Text.Encoding]::ASCII)
}
if ($KillfeedOff) {
    $settingsPath = Join-Path $profile 'Killfeed/settings.txt'
    $sourceSettings = if (Test-Path -LiteralPath $settingsPath) { $settingsPath } else { Get-PackagedDefault 'Killfeed/settings.txt' }
    $settings = [IO.File]::ReadAllText($sourceSettings)
    if ($settings -notmatch '(?m)^enabled=[01]\r?$') { throw "Packaged settings do not specify the Killfeed master switch: $sourceSettings" }
    New-Item -ItemType Directory -Force -Path (Split-Path $settingsPath -Parent) | Out-Null
    [IO.File]::WriteAllText($settingsPath, ($settings -replace '(?m)^enabled=[01]', 'enabled=0'), [Text.Encoding]::ASCII)
}

# Every slot plays this map, our race against the computer's, the same setup
# in every arm (T-686 Run-Wireless values: standard bases, one computer, one ally).
$pool="# VRV writes this file: the map pool of each Play Presets slot (empty = every map).`r`n"
foreach($s in 1..10){$pool+="$s|$Map`r`n"}
[IO.File]::WriteAllText((Join-Path $menu 'vrv_play_pools.txt'),$pool,[Text.Encoding]::ASCII)
$values=[IO.File]::ReadAllText((Join-Path $menu 'vrv_play_values.cfg'))
foreach($pair in @(@('map',0),@('myrace',$MyRace),@('cpurace',$CpuRace),@('difficulty',1),@('cpuforce',3),@('myforce',3),@('bases',1),
    @('aip',2),@('cpus',1),@('allies',1),@('sniper',2),@('commander',2))){
    $values=[regex]::Replace($values,'Cmd\("vrv\.play\.(\d+)\.'+$pair[0]+' \d+"\);','Cmd("vrv.play.$1.'+$pair[0]+' '+$pair[1]+'");')
}
$values=[regex]::Replace($values,"vrv\.play\.lastmap '[^']*'","vrv.play.lastmap '$Map'")
[IO.File]::WriteAllText((Join-Path $menu 'vrv_play_values.cfg'),$values,[Text.Encoding]::ASCII)
$roll=[IO.File]::ReadAllText((Join-Path $menu 'vrv_playnow_roll.cfg'))
$roll=$roll -replace '\(seed [^)]*\)',"(T-1112: $Map)"
$roll=[regex]::Replace($roll,"vrv\.play\.lastmap '[^']*'","vrv.play.lastmap '$Map'")
$roll=[regex]::Replace($roll,"shell\.instant\.name '[^']*'","shell.instant.name '$Map'")
[IO.File]::WriteAllText((Join-Path $menu 'vrv_playnow_roll.cfg'),$roll,[Text.Encoding]::ASCII)

$cfg=[IO.File]::ReadAllText((Join-Path $item '3820486276.cfg')).Replace('AppendToMyDocs("VRV")','AppendToMyDocs("'+$profileName+'")')
foreach($part in @('VRV','Maps','Catalogue')){$cfg=$cfg.Replace('AddLocalWorkshopDirRecurse("'+$part+'")','AddDirRecurse("'+(Join-Path $item $part)+'")')}
if(!$cfg.Contains($profileName) -or $cfg.Contains('AddLocalWorkshopDirRecurse')){throw 'Profile or package isolation failed'}
$cfgName='VRV_T1112_'+$id+'.cfg';$cfgPath=Join-Path $gameDir $cfgName
[IO.File]::WriteAllText($cfgPath,$cfg,[Text.Encoding]::ASCII)

# Wave I P0-01/P0-03: scenario identity of the map before any run is spent.
# The BZN of the loaded geometry names the mission DLL the acceptance needs.
$workshopRoot=Join-Path (Split-Path (Split-Path $gameDir -Parent) -Parent) 'workshop/content/624970'
$mapInfo=Get-VrvMapIdentity -Map $Map -ItemDir $item -CfgPath $cfgPath -WorkshopRoot $workshopRoot -GameDir $gameDir -ProfileDir $profile
if(!$mapInfo.mapIdentity -or !$mapInfo.mapMissionDll){throw "Scenario identity for $Map is not unique: $($mapInfo.geometry.Count) geometry candidate(s)"}
$mapMissionDll=$mapInfo.mapMissionDll
$mapIdentity=$mapInfo.mapIdentity
# Wave III: immutable campaign, block, run and pair identities are recorded in
# the manifest before any measurement starts. Both arms of a pair receive the
# same baseline and candidate manifest objects and hashes.
if(!$CampaignId){$CampaignId='standalone-'+$id.Substring(0,8)}
if(!$BlockId){$BlockId='block-1'}
if(!$RunId){$RunId='run-'+$id.Substring(0,8)}
if(!$PairId){$PairId='pair-'+$id.Substring(0,8)}
if(!$ArmRole){$ArmRole='A'}
if(!$Workload){$workloadPrefix=if($DirectMap){'direct-map'}else{'playnow'};$Workload=$workloadPrefix+'-default-'+$Seconds+'s'}
if(!$LabelA){$LabelA=$Label}
if(!$LabelB){$LabelB=$Label}
if(!$ArmADir){$ArmADir=$native}
if(!$ArmBDir){$ArmBDir=$native}
if($Control -and $LabelA -eq $LabelB){$LabelA='AA1';$LabelB='AA2'}
$armManifestA=Get-VrvArmManifest -ArmDir $ArmADir -Label $LabelA
$armManifestB=Get-VrvArmManifest -ArmDir $ArmBDir -Label $LabelB
$armManifestShaA=Get-VrvManifestSha256 $armManifestA
$armManifestShaB=Get-VrvManifestSha256 $armManifestB
$ownManifest=if($ArmRole -eq 'A'){$armManifestA}else{$armManifestB}
foreach($dllName in $armHashes.Keys){
    if([string]$ownManifest.arm[$dllName] -ne [string]$armHashes[$dllName]){
        throw "Arm manifest for role $ArmRole does not match the installed arm DLL $dllName"
    }
}
$settingsHashes=[ordered]@{}
foreach($settingsName in 'UserPrefs','VRV-video.txt','VRV-prefs.txt'){
    $settingsPath=Join-Path $profile $settingsName
    $settingsHashes[$settingsName]=if(Test-Path -LiteralPath $settingsPath -PathType Leaf){Get-VrvFileSha256 $settingsPath}else{''}
}
$configObject=[ordered]@{mode=$Mode;seconds=$Seconds;myrace=$MyRace;cpurace=$CpuRace;
    requestedLodOff=[bool]$LodOff;requestedKillfeedOff=[bool]$KillfeedOff;directMap=[bool]$DirectMap;
    map=$Map;packageCfg=(Get-VrvFileSha256 (Join-Path $item '3820486276.cfg'));settings=$settingsHashes}
$configIdentity=Get-VrvTextSha256 ($configObject | ConvertTo-Json -Compress -Depth 6)
$scenarioObject=[ordered]@{map=$Map;mapSha=$mapIdentity.sha256;missionDll=$mapMissionDll;mode=$Mode;
    seconds=$Seconds;myrace=$MyRace;cpurace=$CpuRace;requestedLodOff=[bool]$LodOff;
    requestedKillfeedOff=[bool]$KillfeedOff;directMap=[bool]$DirectMap;workload=$Workload;seed=$Seed}
$scenarioIdentity=Get-VrvTextSha256 ($scenarioObject | ConvertTo-Json -Compress -Depth 4)
$measurementToolSha256=Get-VrvFileSha256 (Join-Path $PSScriptRoot 'Measure-Map-Perf.ps1')
$measurementToolVersion='vrv-map-probe-2.0+'+$measurementToolSha256.Substring(0,16).ToLowerInvariant()
[ordered]@{benchmarkType='map';label=$Label;map=$Map;mode=$Mode;seconds=$Seconds;myrace=$MyRace;cpurace=$CpuRace;profile=$profileName;bzea=$env:VRV_BZEA;meshbuild=$env:VRV_MESHBUILD;directMap=[bool]$DirectMap;
    requestedLodOff=[bool]$LodOff;requestedKillfeedOff=[bool]$KillfeedOff;
    cpu=(Get-CimInstance Win32_Processor|Select-Object -First 1 -ExpandProperty Name);gpu=(Get-CimInstance Win32_VideoController|Select-Object -ExpandProperty Name);
    package=(Get-FileHash "$item/VRV/Missions/vrv-build-manifest.json" -ErrorAction SilentlyContinue).Hash;
    instant=$armHashes['Instant.dll'];strategy=$armHashes['Strategy02.dll'];armDir=$native;arm=$armHashes;
    mapIdentity=$mapIdentity;mapMissionDll=$mapMissionDll;mapCandidates=@($mapInfo.candidates);
    campaignId=$CampaignId;blockId=$BlockId;blockOrdinal=$BlockOrdinal;runId=$RunId;pairId=$PairId;
    pairPosition=$PairPosition;armRole=$ArmRole;control=[bool]$Control;
    baselineManifest=$armManifestA;baselineManifestSha256=$armManifestShaA;
    candidateManifest=$armManifestB;candidateManifestSha256=$armManifestShaB;
    configIdentity=$configIdentity;scenarioIdentity=$scenarioIdentity;seed=$Seed;workload=$Workload;
    measurementToolVersion=$measurementToolVersion;measurementToolSha256=$measurementToolSha256} | ConvertTo-Json -Depth 8 | Set-Content "$run/manifest.json"
Write-Output "Probe: $run ($profileName)"

$game=$null;$createdAppId=$false;$started=Get-Date;$done=$false;$seen=@{};$shots=0;$nextFront=[DateTime]::MinValue;$armed=$null;$peeked=$false;$sampler=$null;$gameWindow=[IntPtr]::Zero;$forcedStop=$false
$enumerationComplete=$false;$clock=$null
$appId=Join-Path $gameDir 'steam_appid.txt';$appIdBytes=[Text.Encoding]::ASCII.GetBytes("624970`r`n")
try{
    if(Test-Path -LiteralPath $appId){
        if([IO.File]::ReadAllText($appId).Trim() -ne '624970'){throw 'Existing steam_appid.txt differs; preserved it.'}
    }else{
        $stream=[IO.File]::Open($appId,[IO.FileMode]::CreateNew,[IO.FileAccess]::Write,[IO.FileShare]::Read)
        try{$createdAppId=$true;$stream.Write($appIdBytes,0,$appIdBytes.Length)}finally{$stream.Dispose()}
    }
    if($DirectMap){
        $game=Start-Process -FilePath $exe -WorkingDirectory $gameDir -ArgumentList @($Map,'/nointro','/config',$cfgName) -PassThru
    } else {
        $game=Start-Process -FilePath $exe -WorkingDirectory $gameDir -ArgumentList @('/nointro','/config',$cfgName,'/fast') -PassThru
    }
    $armed=[DateTime]::UtcNow
    $clock=[Diagnostics.Stopwatch]::StartNew()
    Write-Output "Game PID $($game.Id)"
    $untilSec=300+$Seconds
    # SAIHANDOFF XV Wave IV: attribute external CPU load to processes. The
    # summary computes external CPU as system CPU minus the game process; this
    # CSV names the processes actually consuming the rest of the machine.
    $procBase=@{}
    $focusLostLogged=$false
    $fgLocked=$false
    $nextProc=[DateTime]::UtcNow.AddSeconds(5)
    try {
        foreach($proc in Get-Process -ErrorAction SilentlyContinue){
            try { $procBase[[int]$proc.Id]=[int64]$proc.TotalProcessorTime.Ticks } catch {}
        }
    } catch {}
    do{
        Start-Sleep -Milliseconds 500;$game.Refresh()
        [void][T1112Win]::SetThreadExecutionState([uint32]2147483651)
        if($game.HasExited){break}
        $fgInfo=[T1112Win]::ForegroundInfo()
        $fgPid=[uint32]($fgInfo.Split('|')[0])
        if($fgPid -eq [uint32]$game.Id -and !$fgLocked -and $gameWindow -ne [IntPtr]::Zero){
            try { if([T1112Win]::LockSetForegroundWindow(1)){ $fgLocked=$true; "$([DateTime]::UtcNow.Ticks)|lock|ok" | Add-Content "$run/focus-log.txt" } } catch {}
        }
        if($fgPid -ne [uint32]$game.Id -and !$focusLostLogged){
            $focusLostLogged=$true
            "$([DateTime]::UtcNow.Ticks)|lost|$fgInfo" | Add-Content "$run/focus-log.txt"
        } elseif($fgPid -eq [uint32]$game.Id -and $focusLostLogged){
            $focusLostLogged=$false
            "$([DateTime]::UtcNow.Ticks)|regained|$fgInfo" | Add-Content "$run/focus-log.txt"
        }
        if($gameWindow -eq [IntPtr]::Zero){
            $gameWindow=[T1112Win]::FindWindowForProcess($game.Id)
            if($gameWindow -eq [IntPtr]::Zero){$gameWindow=$game.MainWindowHandle}
        }
        if([DateTime]::UtcNow -ge $nextFront -and $gameWindow -ne [IntPtr]::Zero){
            $nextFront=[DateTime]::UtcNow.AddSeconds(1)
            if(([T1112Win]::Read($game.Id)).StartsWith('0,')){$null=[T1112Win]::Front($game.Id,$gameWindow);[DateTime]::UtcNow.Ticks | Add-Content "$run/front.csv"}
        }
        $allModules=@([T1112Win]::Modules($game.Id))
        if($allModules.Count -gt 0){$enumerationComplete=$true}
        foreach($path in @($allModules | Where-Object {$_ -like '*.dll' -and $_.StartsWith($item,[StringComparison]::OrdinalIgnoreCase)})){
            if($seen.ContainsKey($path)){continue}
            $leaf=Split-Path -Leaf $path
            $hash=(Get-FileHash -LiteralPath $path).Hash
            $name=@($armHashes.Keys | Where-Object {$_ -ieq $leaf})[0]
            if($name -and $armHashes[$name] -ne $hash){throw "Loaded $leaf is not the arm DLL"}
            $seen[$path]=$hash
            [pscustomobject]@{utc=[DateTime]::UtcNow.ToString('o');module=$leaf;hash=$hash;path=$path;source='toolhelp32'} | Export-Csv "$run/modules.csv" -Append -NoTypeInformation
        }
        if($armed){
            $stamp=[DateTime]::UtcNow.Ticks
            "$stamp,$([T1112Win]::Read($game.Id)),$($game.TotalProcessorTime.Ticks),$($game.WorkingSet64),$($game.PrivateMemorySize64),$($game.VirtualMemorySize64)" | Add-Content "$run/system.csv"
            $gpu=Get-CimInstance Win32_PerfFormattedData_GPUPerformanceCounters_GPUEngine -Filter "Name like 'pid_$($game.Id)_%engtype_3D'" -ErrorAction SilentlyContinue
            foreach($g in $gpu){"$stamp,$($g.Name),$($g.UtilizationPercentage)" | Add-Content "$run/gpu.csv"}
            if([DateTime]::UtcNow -ge $nextProc){
                $nextProc=[DateTime]::UtcNow.AddSeconds(5)
                try {
                    $rows=@()
                    $nowTicks=[DateTime]::UtcNow.Ticks
                    foreach($proc in @(Get-Process -ErrorAction SilentlyContinue)){
                        try { $ticks=[int64]$proc.TotalProcessorTime.Ticks } catch { continue }
                        $procId=[int]$proc.Id
                        $prev=0; if($procBase.ContainsKey($procId)){$prev=[int64]$procBase[$procId]}
                        $delta=$ticks-$prev
                        $procBase[$procId]=$ticks
                        if($delta -gt 0 -and $procId -ne $game.Id -and $procId -ne $PID){
                            $rows += [pscustomobject]@{stamp=$nowTicks;pid=$procId;name=$proc.ProcessName;cpu_ticks=$delta}
                        }
                    }
                    if($rows.Count){
                        $rows | Sort-Object cpu_ticks -Descending | Select-Object -First 8 | Export-Csv "$run/processes.csv" -Append -NoTypeInformation
                    }
                } catch {}
            }
            # Two pictures per run for a side-by-side look: mid capture and near its end.
            $age=$clock.Elapsed.TotalSeconds
            # Wave IX: the engine's threading mode and world count, read-only, once in the mission.
            if(!$peeked -and $age -ge 45){$peeked=$true;& python -I (Join-Path $PSScriptRoot 'Get-EngineGlobals.py') $game.Id 2>&1 | Set-Content "$run/engine.txt"}
            if($Sample -and !$sampler -and $age -ge 50){
                $loadedMission=@($seen.Keys | Where-Object {(Split-Path $_ -Leaf) -in 'Instant.dll','Strategy02.dll'})[0]
                # Symbols: the arm's copy of the same DLL, with its PDB beside it.
                $mission=if($loadedMission){Join-Path $native (@($armHashes.Keys | Where-Object {$_ -ieq (Split-Path -Leaf $loadedMission)})[0])}else{Join-Path $native 'Strategy02.dll'}
                $sampler=Start-Process -FilePath python -ArgumentList @('-I',$(if($Stacks){Join-Path $PSScriptRoot 'Sample-VrvThreadStacks.py'}else{Join-Path $PSScriptRoot 'Sample-VrvThread.py'}),$game.Id,"`"$mission`"",$Sample,'0.05') `
                    -RedirectStandardOutput "$run/samples.txt" -RedirectStandardError "$run/samples.err" -NoNewWindow -PassThru
            }
            if(($shots -eq 0 -and $age -ge 60+$Seconds/2) -or ($shots -eq 1 -and $age -ge 50+$Seconds)){
                $shots++;$shotWindow=if($gameWindow -ne [IntPtr]::Zero){$gameWindow}else{$game.MainWindowHandle};Save-Shot $shotWindow (Join-Path $run ("shot-$shots.png"))
            }
            # A capture written before the game's own mission (map preparation) does not count.
            # Accept it by size: a 120 s capture is about 250 KB; the mtime
            # window missed a finished CSV when the module was armed late.
            $done=$false
            foreach($capture in Get-ChildItem -LiteralPath $profile -Filter "VRV-performance-$($game.Id)-*.csv" -ErrorAction SilentlyContinue) {
                if($capture.Length -ge ([int64]$Seconds*1200)) {$done=$true}
            }
            if($done -and $sampler){$null=$sampler.WaitForExit(120000)}
            if($done){Start-Sleep -Seconds 2}
        }
    }while(!$done -and $clock.Elapsed.TotalSeconds -lt $untilSec)
}finally{
    if($fgLocked){ try { [void][T1112Win]::LockSetForegroundWindow(2) } catch {}; $fgLocked=$false }
    if($game){
        $game.Refresh()
        if(!$game.HasExited){
            $closeWindow=if($gameWindow -ne [IntPtr]::Zero){$gameWindow}else{[T1112Win]::FindWindowForProcess($game.Id)}
            if($closeWindow -ne [IntPtr]::Zero){$null=[T1112Win]::CloseWindow($closeWindow);$null=$game.WaitForExit(10000)}
            $game.Refresh()
            if(!$game.HasExited){$null=$game.CloseMainWindow();$null=$game.WaitForExit(3000)}
            $game.Refresh()
            if(!$game.HasExited){$forcedStop=$true;Stop-Process -InputObject $game -Force;$null=$game.WaitForExit(5000)}
        }
    }
    Start-Sleep -Seconds 2
    if(!(Get-Process battlezone2 -ErrorAction SilentlyContinue)){Remove-Item -LiteralPath $cfgPath -Force -ErrorAction SilentlyContinue}
    if($createdAppId -and !(Get-Process battlezone2 -ErrorAction SilentlyContinue) -and (Test-Path -LiteralPath $appId) -and
        [Convert]::ToBase64String([IO.File]::ReadAllBytes($appId)) -eq [Convert]::ToBase64String($appIdBytes)){Remove-Item -LiteralPath $appId -Force}
}
if($game){"exit=$($game.ExitCode)" | Set-Content "$run/exit.txt"}
if($forcedStop -and $done -and $game){
    [ordered]@{authorized=$true;kind='HARNESS_STOP';exitCode=[int]$game.ExitCode;
        reason='probe stopped the game after a complete capture (graceful close timed out)';
        timestamp=(Get-Date).ToUniversalTime().ToString('o');runId=$RunId;campaignId=$CampaignId} |
        ConvertTo-Json | Set-Content "$run/termination-receipt.json"
}
$vrvLog=Join-Path $profile 'VRV.log'
if(Test-Path -LiteralPath $vrvLog){Copy-Item -LiteralPath $vrvLog -Destination (Join-Path $run 'VRV.log')}
Get-ChildItem -LiteralPath $profile -Filter '*.log' -File | Where-Object Name -ne 'VRV.log' | Copy-Item -Destination $run
# The engine writes its own log (Battlezone[-Crashed] <time>.log) to the My Games
# root, not to the probe profile: keep the ones this run started.
Get-ChildItem -LiteralPath $myGames -Filter 'Battlezone*.log' -File | Where-Object { $_.CreationTime -ge $started.AddSeconds(-2) } | Copy-Item -Destination $run
Get-ChildItem -LiteralPath $profile -Filter 'VRV-performance-*.csv' | Copy-Item -Destination $run
Get-FileHash -LiteralPath "$profile/UserPrefs","$profile/VRV-video.txt","$profile/VRV-prefs.txt" -ErrorAction SilentlyContinue | Select-Object Hash,@{n='File';e={Split-Path $_.Path -Leaf}} | ConvertTo-Json | Set-Content "$run/settings.json"
# Owner rule 13.11.2026: probe profiles go once their logs are copied.
if((Split-Path $profile -Leaf) -like 'VRVProbe-T1112-*'){Remove-Item -LiteralPath $profile -Recurse -Force}
$expect=if($Mode -eq 'Off'){'requested=off by VRV_BZEA, engine=public 2.0.185 -> off ('}else{'requested=on by build default, engine=public 2.0.185 -> active ('}
if(!(Test-Path "$run/VRV.log") -or !(Select-String -Quiet -SimpleMatch $expect -LiteralPath "$run/VRV.log")){throw "Feature state not verified in $run"}
if($LodOff -and !(Select-String -Quiet -SimpleMatch "LOD models: off in the player's settings" -LiteralPath "$run/VRV.log")){throw "The mission did not confirm LOD off in $run"}
if($KillfeedOff -and !(Select-String -Quiet -SimpleMatch 'Killfeed settings: master=0' -LiteralPath "$run/VRV.log")){throw "The mission did not confirm Killfeed off in $run"}
if(!$done){
    $partialLog = if(Test-Path "$run/VRV.log"){[IO.File]::ReadAllText("$run/VRV.log")}else{''}
    if($partialLog -notmatch 'Performance capture: partial CSV'){
        [IO.File]::WriteAllText("$run/timeout.txt",'No complete capture before the probe deadline.')
    }
    throw "No complete capture in $run"
}
# A mission that ends early (the player killed) saves a partial CSV at exit; that run does not count.
if(Select-String -Quiet -SimpleMatch 'Performance capture: partial CSV' -LiteralPath "$run/VRV.log"){throw "Partial capture (mission ended early) in $run"}
# Scenario identity (P0-03): which map did the engine actually load? The
# native log names every BZN it loaded (vrv_prepare.bzn is the preparation
# mission); the engine's own 'Perf window' record names the mission's map.
$loadedMap=$null
foreach($nl in (Get-ChildItem -LiteralPath $run -Filter 'Battlezone*.log' -File -ErrorAction SilentlyContinue)){
    foreach($line in [IO.File]::ReadAllLines($nl.FullName)){
        if($line -match 'Loaded from file (.+\.bzn)\s*$'){
            $leaf=Split-Path -Leaf $Matches[1]
            if($leaf -ine 'vrv_prepare.bzn'){$loadedMap=$leaf}
        }
    }
}
if(!$loadedMap -and (Test-Path -LiteralPath "$run/VRV.log")){
    $vm=[regex]::Matches([IO.File]::ReadAllText("$run/VRV.log"),'Perf window:.*? map ([^\s,]+\.bzn), build ')
    if($vm.Count){$loadedMap=$vm[$vm.Count-1].Groups[1].Value}
}
# Loaded-DLL evidence: Toolhelp32 rows (live) and the provenance records the
# mission DLL wrote into this fresh profile's VRV.log (post hoc). P0-01: the
# complete acceptance decision requires the scenario mission DLL the map's BZN
# names at the arm's expected hash; an auxiliary module alone is rejected.
$prov=@(Read-VrvProvenanceRecords -LogPath "$run/VRV.log" -ProcessId $game.Id -FreshProfile $true -Session $profileName)
$toolhelpEntries=@($seen.GetEnumerator() | ForEach-Object {@{leaf=(Split-Path -Leaf $_.Key);sha256=$_.Value;pid=[long]$game.Id;session=$profileName}})
$captureComplete=[bool]$done
$decision=Get-MissionProvenanceDecision -MapDll $mapMissionDll -ArmHashes $armHashes -Toolhelp $toolhelpEntries -Provenance $prov `
    -MissionPid $(if($game){[long]$game.Id}else{0}) -FreshProfile $true -Completed $done -CaptureComplete $captureComplete `
    -EnumerationComplete $enumerationComplete -Session $profileName -ExpectedMap $Map -LoadedMap $loadedMap
if(!$decision.ok){throw "Mission provenance rejected ($($decision.code)): $($decision.detail) in $run"}
[ordered]@{toolhelp=@($seen.GetEnumerator() | ForEach-Object {@{path=$_.Key;sha256=$_.Value;pid=[long]$game.Id;session=$profileName}});provenance=$prov;
    decision=$decision;mapMissionDll=$mapMissionDll;mapIdentity=$mapIdentity;loadedMap=$loadedMap;session=$profileName;
    missionPid=$(if($game){[long]$game.Id}else{0})} | ConvertTo-Json -Depth 8 | Set-Content "$run/loaded.json"
[DateTime]::UtcNow.ToString('o') | Set-Content "$run/completed.txt"
Write-Output "Complete: $run"
