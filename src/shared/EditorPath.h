#pragma once
// ============================================================================
// VRV 3D PATH EDITOR: Presets, AI Readiness Checklist & 3D Visualizer Math
// Pure C++17 header: data-driven presets, AI scoring, and procedural geometry.
// ============================================================================

#include <algorithm>
#include <array>
#include <cmath>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace vrv { namespace editorpath {

enum PathCategory {
    CAT_SPAWN = 0,
    CAT_BOUNDARY = 1,
    CAT_ATTACK = 2,
    CAT_PATROL = 3,
    CAT_MINELAY = 4,
    CAT_DEFENSE = 5,
    CAT_STAGE = 6,
    CAT_OBJECTIVE = 7,
    CAT_CUSTOM = 8
};

struct PathPreset {
    const char* name;          // Engine path name ("Player_1", "attack1", etc.)
    const char* labelRu;       // Russian UI label
    const char* labelEn;       // English UI label
    PathCategory category;
    int defaultType;           // 0=OneWay, 1=RoundTrip, 2=Loop
    int minPoints;             // Minimum valid points
    int recommendedPoints;     // Recommended point count
    bool required1v1;          // Required for 1v1 AI readiness
    float rgba[4];             // Visual theme color (R, G, B, A)
    const char* helpRu;        // Detailed explanation (Russian)
    const char* helpEn;        // Detailed explanation (English)
};

inline PathPreset PresetVariant(PathPreset base, const char* name, const char* label) {
    base.name = name; base.labelEn = base.labelRu = label;
    base.required1v1 = false;
    return base;
}

inline PathPreset PresetVariant(PathPreset base, const char* name, const char* labelRu, const char* labelEn) {
    base.name = name; base.labelRu = labelRu; base.labelEn = labelEn;
    base.required1v1 = false;
    return base;
}

inline const PathPreset kPRESETS[] = {
    // 0: Player 1 Spawn
    {
        "Player_1",
        "База Игрока 1 (Player 1)",
        "Player 1 Base Spawn",
        CAT_SPAWN,
        0, 1, 1, true,
        { 0.15f, 0.95f, 0.30f, 0.92f }, // Crisp Green
        "Точка высадки игрока (Команда 1). Переработчик и стартовые силы спавнятся здесь. Ставьте на ровном плато с доступом к лому.",
        "Spawn position for Player 1 (Team 1). The Recycler and starting forces deploy here. Place on flat terrain near scrap pools."
    },
    // 1: Enemy 11 AI Base
    {
        "Enemy_11",
        "База Противника 11 (ИИ)",
        "Enemy 11 AI Base",
        CAT_SPAWN,
        0, 1, 1, true,
        { 1.00f, 0.22f, 0.22f, 0.92f }, // Crimson Red
        "Главная база ИИ-командира (Команда 11). Здесь строится вражеский Переработчик, казарма и завод. Обязательна для всех стратегий и дуэлей.",
        "Primary AI Commander base (Team 11). Enemy Recycler, barracks, and factory deploy here. Essential for 1v1 strategy duels."
    },
    // 2: Edge Path (Boundary Wall)
    {
        "edge_path",
        "Граница Карты (Стена Мира)",
        "World Border Wall",
        CAT_BOUNDARY,
        2, 3, 4, true,
        { 0.10f, 0.85f, 1.00f, 0.88f }, // Neon Cyan Wall
        "Замкнутый периметр карты (Closed Loop). Визуализируется как световая стена с затуханием снизу вверх. Ограничивает поле боя и путь ИИ.",
        "Closed boundary loop for the map. Rendered in 3D as an upward-fading energy wall. Keeps units and AI pathfinding inside bounds."
    },
    // 3: Attack 1
    {
        "attack1",
        "Штурм 1 (Главный Прорыв)",
        "Attack Route 1 (Main)",
        CAT_ATTACK,
        0, 2, 4, true,
        { 1.00f, 0.42f, 0.10f, 0.90f }, // Vibrant Orange
        "Основной путь наступления штурмовых групп ИИ от вражеской базы к игроку. Прокладывайте по широким каньонам и прямым траекториям.",
        "Primary attack corridor for AI strike waves heading towards player base. Lay through wide valleys and central corridors."
    },
    // 4: Attack 2
    {
        "attack2",
        "Штурм 2 (Левый Фланг)",
        "Attack Route 2 (Left Flank)",
        CAT_ATTACK,
        0, 2, 4, true,
        { 1.00f, 0.58f, 0.14f, 0.90f }, // Gold-Orange
        "Обходной маршрут слева. ИИ использует его для внезапных фланговых ударов и разрезания обороны игрока.",
        "Left flanking corridor. AI sends raiding craft here to bypass central defenses and strike player flank."
    },
    // 5: Attack 3
    {
        "attack3",
        "Штурм 3 (Правый Фланг)",
        "Attack Route 3 (Right Flank)",
        CAT_ATTACK,
        0, 2, 4, true,
        { 1.00f, 0.70f, 0.18f, 0.90f }, // Amber
        "Обходной маршрут справа. Позволяет ИИ атаковать с противоположного фланга и растягивать турели базы.",
        "Right flanking corridor. Allows AI to strike from the opposite side, forcing the player to defend multiple approaches."
    },
    // 6: 11Patrol 1
    {
        "11patrol1",
        "Патруль 1 (Разведка Периметра)",
        "AI Patrol Route 1",
        CAT_PATROL,
        2, 2, 4, true,
        { 1.00f, 0.95f, 0.20f, 0.90f }, // Yellow
        "Кольцевой маршрут патрулирования (Loop). Вражеские скауты регулярно патрулируют эти точки для обнаружения расширения игрока.",
        "Closed loop scout circuit. Enemy scouts patrol these waypoints searching for player outposts and harvest fields."
    },
    // 7: 11Patrol 2
    {
        "11patrol2",
        "Патруль 2 (Охрана Ресурсов)",
        "AI Patrol Route 2",
        CAT_PATROL,
        2, 2, 4, true,
        { 0.90f, 0.88f, 0.25f, 0.90f }, // Pale Yellow
        "Второй патрульный маршрут вокруг нейтральных биометаллов и перекрестков.",
        "Secondary scout patrol covering contested scrap basins and high ground."
    },
    // 8: 11MLay 1
    {
        "11mlay1",
        "Минное Поле 1 (Узкий Проход)",
        "AI Minefield 1 (Chokepoint)",
        CAT_MINELAY,
        0, 2, 4, true,
        { 1.00f, 0.20f, 0.85f, 0.90f }, // Magenta
        "Путь миноукладчика ИИ. Миноукладчик минирует этот проход, создавая смертельные минные поля против рашей игрока.",
        "AI Minelayer route. The minelayer deploys proximity mines along this corridor to block player vehicle rushes."
    },
    // 9: 11MLay 2
    {
        "11mlay2",
        "Минное Поле 2 (Фланговая Защита)",
        "AI Minefield 2 (Flank Defense)",
        CAT_MINELAY,
        0, 2, 4, true,
        { 0.88f, 0.18f, 0.75f, 0.90f }, // Deep Rose
        "Второй минный рубеж для защиты тылов или уязвимых подступов к фабрике ИИ.",
        "Secondary mine barrier protecting vulnerable approaches to the AI factory."
    },
    // 10: Hold 1
    {
        "hold1",
        "Оборона 1 (Защитный Редут)",
        "AI Hold Point 1",
        CAT_DEFENSE,
        0, 1, 1, true,
        { 0.20f, 0.65f, 1.00f, 0.90f }, // Electric Blue
        "Точка боевого дежурства защитных танков и турелей ИИ. Юниты охраняют эту позицию и встречают первых нападающих.",
        "Defensive holding station for AI turrets and guardian tanks protecting the perimeter."
    },
    // 11: Hold 2
    {
        "hold2",
        "Оборона 2 (Защита Экстракторов)",
        "AI Hold Point 2",
        CAT_DEFENSE,
        0, 1, 1, true,
        { 0.30f, 0.75f, 1.00f, 0.90f }, // Sky Blue
        "Вторая точка обороны периметра вокруг генераторов или близлежащих экстракторов.",
        "Second defense anchor station protecting power generators or nearby extractors."
    },
    // 12: Stage 1
    {
        "stage1",
        "Сбор Волны 1 (Rally Point)",
        "AI Staging Area 1",
        CAT_STAGE,
        0, 1, 1, false,
        { 1.00f, 0.78f, 0.10f, 0.90f }, // Gold
        "Точка сбора штурмового кулака. Танки и артиллерия ИИ собираются здесь перед началом координированного штурма.",
        "Assault staging rally point. Heavy tanks and artillery gather here before launching unified attack."
    },
    // 13: CaptureGoal 1
    {
        "capturegoal1",
        "Цель Захвата 1 (Ключевая Точка)",
        "Capture Goal 1",
        CAT_OBJECTIVE,
        0, 1, 1, false,
        { 0.78f, 0.32f, 1.00f, 0.90f }, // Deep Purple
        "Стратегический объект или богатый бассейн лома, за который ИИ активно борется и отправляет харвестеры.",
        "Strategic capture site or high-yield scrap basin prioritized by AI scavengers and combat patrols."
    },
    PresetVariant(kPRESETS[6], "11patrol3", "AI Patrol Route 3"),
    PresetVariant(kPRESETS[6], "11patrol4", "AI Patrol Route 4"),
    PresetVariant(kPRESETS[8], "11mlay3", "AI Minefield 3"),
    PresetVariant(kPRESETS[8], "11mlay4", "AI Minefield 4"),
    PresetVariant(kPRESETS[10], "hold3", "AI Hold Point 3"),
    PresetVariant(kPRESETS[10], "hold4", "AI Hold Point 4"),
    PresetVariant(kPRESETS[12], "stage2", "AI Staging Area 2"),
    PresetVariant(kPRESETS[12], "stage3", "AI Staging Area 3"),
    PresetVariant(kPRESETS[12], "stage4", "AI Staging Area 4"),
    PresetVariant(kPRESETS[13], "capturegoal2", "Capture Goal 2"),
    PresetVariant(kPRESETS[13], "capturegoal3", "Capture Goal 3"),
    PresetVariant(kPRESETS[13], "capturegoal4", "Capture Goal 4"),
    PresetVariant(kPRESETS[13], "capturegoal5", "Capture Goal 5"),
    // 14: AI Recycler Deploy Location
    {
        "baseLoc",
        "Развертывание ИИ (baseLoc)",
        "AI Recycler Deploy Pos (baseLoc)",
        CAT_SPAWN,
        0, 1, 1, false,
        { 0.95f, 0.35f, 0.20f, 0.90f }, // Coral
        "Точка и направление развертывания Переработчика ИИ (направление от центра карты). Опциональна для тактических карт.",
        "Optional deploy position and facing for the computer recycler (points away from map centre)."
    },
    // Player Spawns (2..15)
    PresetVariant(kPRESETS[0], "Player_2", "База Игрока 2 (Player 2)", "Player 2 Spawn"),
    PresetVariant(kPRESETS[0], "Player_3", "База Игрока 3 (Player 3)", "Player 3 Spawn"),
    PresetVariant(kPRESETS[0], "Player_4", "База Игрока 4 (Player 4)", "Player 4 Spawn"),
    PresetVariant(kPRESETS[0], "Player_5", "База Игрока 5 (Player 5)", "Player 5 Spawn"),
    PresetVariant(kPRESETS[0], "Player_6", "База Игрока 6 (Player 6)", "Player 6 Spawn"),
    PresetVariant(kPRESETS[0], "Player_7", "База Игрока 7 (Player 7)", "Player 7 Spawn"),
    PresetVariant(kPRESETS[0], "Player_8", "База Игрока 8 (Player 8)", "Player 8 Spawn"),
    PresetVariant(kPRESETS[0], "Player_9", "База Игрока 9 (Player 9)", "Player 9 Spawn"),
    PresetVariant(kPRESETS[0], "Player_10", "База Игрока 10 (Player 10)", "Player 10 Spawn"),
    PresetVariant(kPRESETS[0], "Player_11", "База Игрока 11 (Player 11)", "Player 11 Spawn"),
    PresetVariant(kPRESETS[0], "Player_12", "База Игрока 12 (Player 12)", "Player 12 Spawn"),
    PresetVariant(kPRESETS[0], "Player_13", "База Игрока 13 (Player 13)", "Player 13 Spawn"),
    PresetVariant(kPRESETS[0], "Player_14", "База Игрока 14 (Player 14)", "Player 14 Spawn"),
    PresetVariant(kPRESETS[0], "Player_15", "База Игрока 15 (Player 15)", "Player 15 Spawn"),
    // Additional Enemy AI Spawns (6..10, 12..15)
    PresetVariant(kPRESETS[1], "Enemy_6", "База Противника 6 (Enemy 6)", "Enemy 6 AI Base"),
    PresetVariant(kPRESETS[1], "Enemy_7", "База Противника 7 (Enemy 7)", "Enemy 7 AI Base"),
    PresetVariant(kPRESETS[1], "Enemy_8", "База Противника 8 (Enemy 8)", "Enemy 8 AI Base"),
    PresetVariant(kPRESETS[1], "Enemy_9", "База Противника 9 (Enemy 9)", "Enemy 9 AI Base"),
    PresetVariant(kPRESETS[1], "Enemy_10", "База Противника 10 (Enemy 10)", "Enemy 10 AI Base"),
    PresetVariant(kPRESETS[1], "Enemy_12", "База Противника 12 (Enemy 12)", "Enemy 12 AI Base"),
    PresetVariant(kPRESETS[1], "Enemy_13", "База Противника 13 (Enemy 13)", "Enemy 13 AI Base"),
    PresetVariant(kPRESETS[1], "Enemy_14", "База Противника 14 (Enemy 14)", "Enemy 14 AI Base"),
    PresetVariant(kPRESETS[1], "Enemy_15", "База Противника 15 (Enemy 15)", "Enemy 15 AI Base"),
    // Additional Attack Routes (4..8)
    PresetVariant(kPRESETS[3], "attack4", "Штурм 4 (Обходной Маршрут)", "Attack Route 4"),
    PresetVariant(kPRESETS[3], "attack5", "Штурм 5 (Обходной Маршрут)", "Attack Route 5"),
    PresetVariant(kPRESETS[3], "attack6", "Штурм 6 (Штурмовой Коридор)", "Attack Route 6"),
    PresetVariant(kPRESETS[3], "attack7", "Штурм 7 (Штурмовой Коридор)", "Attack Route 7"),
    PresetVariant(kPRESETS[3], "attack8", "Штурм 8 (Штурмовой Коридор)", "Attack Route 8"),
    // Additional Patrol Routes (11patrol5..8)
    PresetVariant(kPRESETS[6], "11patrol5", "Патруль 5 (Разведка)", "AI Patrol Route 5"),
    PresetVariant(kPRESETS[6], "11patrol6", "Патруль 6 (Разведка)", "AI Patrol Route 6"),
    PresetVariant(kPRESETS[6], "11patrol7", "Патруль 7 (Разведка)", "AI Patrol Route 7"),
    PresetVariant(kPRESETS[6], "11patrol8", "Патруль 8 (Разведка)", "AI Patrol Route 8"),
    // Multi-Team Patrol Routes (12..15)
    PresetVariant(kPRESETS[6], "12patrol1", "Команда 12 Патруль 1", "Team 12 Patrol Route 1"),
    PresetVariant(kPRESETS[6], "12patrol2", "Команда 12 Патруль 2", "Team 12 Patrol Route 2"),
    PresetVariant(kPRESETS[6], "12patrol3", "Команда 12 Патруль 3", "Team 12 Patrol Route 3"),
    PresetVariant(kPRESETS[6], "12patrol4", "Команда 12 Патруль 4", "Team 12 Patrol Route 4"),
    PresetVariant(kPRESETS[6], "13patrol1", "Команда 13 Патруль 1", "Team 13 Patrol Route 1"),
    PresetVariant(kPRESETS[6], "13patrol2", "Команда 13 Патруль 2", "Team 13 Patrol Route 2"),
    PresetVariant(kPRESETS[6], "13patrol3", "Команда 13 Патруль 3", "Team 13 Patrol Route 3"),
    PresetVariant(kPRESETS[6], "13patrol4", "Команда 13 Патруль 4", "Team 13 Patrol Route 4"),
    PresetVariant(kPRESETS[6], "14patrol1", "Команда 14 Патруль 1", "Team 14 Patrol Route 1"),
    PresetVariant(kPRESETS[6], "14patrol2", "Команда 14 Патруль 2", "Team 14 Patrol Route 2"),
    PresetVariant(kPRESETS[6], "14patrol3", "Команда 14 Патруль 3", "Team 14 Patrol Route 3"),
    PresetVariant(kPRESETS[6], "14patrol4", "Команда 14 Патруль 4", "Team 14 Patrol Route 4"),
    PresetVariant(kPRESETS[6], "15patrol1", "Команда 15 Патруль 1", "Team 15 Patrol Route 1"),
    PresetVariant(kPRESETS[6], "15patrol2", "Команда 15 Патруль 2", "Team 15 Patrol Route 2"),
    PresetVariant(kPRESETS[6], "15patrol3", "Команда 15 Патруль 3", "Team 15 Patrol Route 3"),
    PresetVariant(kPRESETS[6], "15patrol4", "Команда 15 Патруль 4", "Team 15 Patrol Route 4"),
    // Additional Minefield Routes (11mlay5..8)
    PresetVariant(kPRESETS[8], "11mlay5", "Минное Поле 5", "AI Minefield 5"),
    PresetVariant(kPRESETS[8], "11mlay6", "Минное Поле 6", "AI Minefield 6"),
    PresetVariant(kPRESETS[8], "11mlay7", "Минное Поле 7", "AI Minefield 7"),
    PresetVariant(kPRESETS[8], "11mlay8", "Минное Поле 8", "AI Minefield 8"),
    // Multi-Team Minefields (12..15)
    PresetVariant(kPRESETS[8], "12mlay1", "Команда 12 Минное Поле 1", "Team 12 Minefield 1"),
    PresetVariant(kPRESETS[8], "12mlay2", "Команда 12 Минное Поле 2", "Team 12 Minefield 2"),
    PresetVariant(kPRESETS[8], "12mlay3", "Команда 12 Минное Поле 3", "Team 12 Minefield 3"),
    PresetVariant(kPRESETS[8], "12mlay4", "Команда 12 Минное Поле 4", "Team 12 Minefield 4"),
    PresetVariant(kPRESETS[8], "13mlay1", "Команда 13 Минное Поле 1", "Team 13 Minefield 1"),
    PresetVariant(kPRESETS[8], "13mlay2", "Команда 13 Минное Поле 2", "Team 13 Minefield 2"),
    PresetVariant(kPRESETS[8], "13mlay3", "Команда 13 Минное Поле 3", "Team 13 Minefield 3"),
    PresetVariant(kPRESETS[8], "13mlay4", "Команда 13 Минное Поле 4", "Team 13 Minefield 4"),
    PresetVariant(kPRESETS[8], "14mlay1", "Команда 14 Минное Поле 1", "Team 14 Minefield 1"),
    PresetVariant(kPRESETS[8], "14mlay2", "Команда 14 Минное Поле 2", "Team 14 Minefield 2"),
    PresetVariant(kPRESETS[8], "14mlay3", "Команда 14 Минное Поле 3", "Team 14 Minefield 3"),
    PresetVariant(kPRESETS[8], "14mlay4", "Команда 14 Минное Поле 4", "Team 14 Minefield 4"),
    PresetVariant(kPRESETS[8], "15mlay1", "Команда 15 Минное Поле 1", "Team 15 Minefield 1"),
    PresetVariant(kPRESETS[8], "15mlay2", "Команда 15 Минное Поле 2", "Team 15 Minefield 2"),
    PresetVariant(kPRESETS[8], "15mlay3", "Команда 15 Минное Поле 3", "Team 15 Minefield 3"),
    PresetVariant(kPRESETS[8], "15mlay4", "Команда 15 Минное Поле 4", "Team 15 Minefield 4"),
    // Additional Hold Points (5..8)
    PresetVariant(kPRESETS[10], "hold5", "Оборона 5 (Фланг)", "AI Hold Point 5"),
    PresetVariant(kPRESETS[10], "hold6", "Оборона 6 (Фланг)", "AI Hold Point 6"),
    PresetVariant(kPRESETS[10], "hold7", "Оборона 7 (Резерв)", "AI Hold Point 7"),
    PresetVariant(kPRESETS[10], "hold8", "Оборона 8 (Резерв)", "AI Hold Point 8"),
    // Staging Areas (5..32)
    PresetVariant(kPRESETS[12], "stage5", "Сбор Волны 5", "AI Staging Area 5"),
    PresetVariant(kPRESETS[12], "stage6", "Сбор Волны 6", "AI Staging Area 6"),
    PresetVariant(kPRESETS[12], "stage7", "Сбор Волны 7", "AI Staging Area 7"),
    PresetVariant(kPRESETS[12], "stage8", "Сбор Волны 8", "AI Staging Area 8"),
    PresetVariant(kPRESETS[12], "stage9", "Сбор Волны 9", "AI Staging Area 9"),
    PresetVariant(kPRESETS[12], "stage10", "Сбор Волны 10", "AI Staging Area 10"),
    PresetVariant(kPRESETS[12], "stage11", "Сбор Волны 11", "AI Staging Area 11"),
    PresetVariant(kPRESETS[12], "stage12", "Сбор Волны 12", "AI Staging Area 12"),
    PresetVariant(kPRESETS[12], "stage13", "Сбор Волны 13", "AI Staging Area 13"),
    PresetVariant(kPRESETS[12], "stage14", "Сбор Волны 14", "AI Staging Area 14"),
    PresetVariant(kPRESETS[12], "stage15", "Сбор Волны 15", "AI Staging Area 15"),
    PresetVariant(kPRESETS[12], "stage16", "Сбор Волны 16", "AI Staging Area 16"),
    PresetVariant(kPRESETS[12], "stage17", "Сбор Волны 17", "AI Staging Area 17"),
    PresetVariant(kPRESETS[12], "stage18", "Сбор Волны 18", "AI Staging Area 18"),
    PresetVariant(kPRESETS[12], "stage19", "Сбор Волны 19", "AI Staging Area 19"),
    PresetVariant(kPRESETS[12], "stage20", "Сбор Волны 20", "AI Staging Area 20"),
    PresetVariant(kPRESETS[12], "stage21", "Сбор Волны 21", "AI Staging Area 21"),
    PresetVariant(kPRESETS[12], "stage22", "Сбор Волны 22", "AI Staging Area 22"),
    PresetVariant(kPRESETS[12], "stage23", "Сбор Волны 23", "AI Staging Area 23"),
    PresetVariant(kPRESETS[12], "stage24", "Сбор Волны 24", "AI Staging Area 24"),
    PresetVariant(kPRESETS[12], "stage25", "Сбор Волны 25", "AI Staging Area 25"),
    PresetVariant(kPRESETS[12], "stage26", "Сбор Волны 26", "AI Staging Area 26"),
    PresetVariant(kPRESETS[12], "stage27", "Сбор Волны 27", "AI Staging Area 27"),
    PresetVariant(kPRESETS[12], "stage28", "Сбор Волны 28", "AI Staging Area 28"),
    PresetVariant(kPRESETS[12], "stage29", "Сбор Волны 29", "AI Staging Area 29"),
    PresetVariant(kPRESETS[12], "stage30", "Сбор Волны 30", "AI Staging Area 30"),
    PresetVariant(kPRESETS[12], "stage31", "Сбор Волны 31", "AI Staging Area 31"),
    PresetVariant(kPRESETS[12], "stage32", "Сбор Волны 32", "AI Staging Area 32"),
    // Additional Capture Goals (6..16)
    PresetVariant(kPRESETS[13], "capturegoal6", "Цель Захвата 6", "Capture Goal 6"),
    PresetVariant(kPRESETS[13], "capturegoal7", "Цель Захвата 7", "Capture Goal 7"),
    PresetVariant(kPRESETS[13], "capturegoal8", "Цель Захвата 8", "Capture Goal 8"),
    PresetVariant(kPRESETS[13], "capturegoal9", "Цель Захвата 9", "Capture Goal 9"),
    PresetVariant(kPRESETS[13], "capturegoal10", "Цель Захвата 10", "Capture Goal 10"),
    PresetVariant(kPRESETS[13], "capturegoal11", "Цель Захвата 11", "Capture Goal 11"),
    PresetVariant(kPRESETS[13], "capturegoal12", "Цель Захвата 12", "Capture Goal 12"),
    PresetVariant(kPRESETS[13], "capturegoal13", "Цель Захвата 13", "Capture Goal 13"),
    PresetVariant(kPRESETS[13], "capturegoal14", "Цель Захвата 14", "Capture Goal 14"),
    PresetVariant(kPRESETS[13], "capturegoal15", "Цель Захвата 15", "Capture Goal 15"),
    PresetVariant(kPRESETS[13], "capturegoal16", "Цель Захвата 16", "Capture Goal 16")
};

inline constexpr int kPRESET_COUNT = static_cast<int>(sizeof(kPRESETS) / sizeof(kPRESETS[0]));

// First camera-ray/terrain intersection. A flat plane under the camera gives
// the wrong placement on slopes. Bound the sampling cost and refine a hit.
template<class Height>
bool GroundAim(float x, float y, float z, float dx, float dy, float dz,
               Height height, float& hitX, float& hitZ) {
    const float length = std::sqrt(dx * dx + dy * dy + dz * dz);
    if (!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z) ||
        !std::isfinite(length) || length < 0.001f) return false;
    dx /= length; dy /= length; dz /= length;
    const float start = height(x, z);
    if (!std::isfinite(start) || y <= start) return false;
    float previous = 0;
    for (float t = 16; t <= 4096; t += 16) {
        const float ground = height(x + dx * t, z + dz * t);
        if (!std::isfinite(ground)) return false;
        if (y + dy * t <= ground) {
            float low = previous, high = t;
            for (int i = 0; i < 12; ++i) {
                const float mid = (low + high) * 0.5f;
                const float h = height(x + dx * mid, z + dz * mid);
                if (!std::isfinite(h)) return false;
                if (y + dy * mid <= h) high = mid; else low = mid;
            }
            hitX = x + dx * high; hitZ = z + dz * high;
            return true;
        }
        previous = t;
    }
    return false;
}

// Looks up preset definition by path name (case-insensitive)
inline const PathPreset* FindPreset(const char* name) {
    if (!name || !*name) return nullptr;
    for (int i = 0; i < kPRESET_COUNT; ++i) {
        if (_stricmp(name, kPRESETS[i].name) == 0) return &kPRESETS[i];
    }
    return nullptr;
}

// Determines appropriate color for any path name
inline void GetPathColor(const char* name, float rgba[4]) {
    const PathPreset* p = FindPreset(name);
    if (p) {
        rgba[0] = p->rgba[0]; rgba[1] = p->rgba[1]; rgba[2] = p->rgba[2]; rgba[3] = p->rgba[3];
        return;
    }
    // Heuristic prefix matching
    if (!name || !*name) {
        rgba[0] = 0.8f; rgba[1] = 0.8f; rgba[2] = 0.8f; rgba[3] = 0.8f;
        return;
    }
    std::string s(name);
    for (auto &c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if (s.find("player") != std::string::npos || s.find("p1") != std::string::npos) {
        rgba[0] = 0.15f; rgba[1] = 0.95f; rgba[2] = 0.30f; rgba[3] = 0.90f; // Green
    } else if (s.find("edge") != std::string::npos || s.find("border") != std::string::npos) {
        rgba[0] = 0.10f; rgba[1] = 0.85f; rgba[2] = 1.00f; rgba[3] = 0.88f; // Cyan
    } else if (s.find("attack") != std::string::npos) {
        rgba[0] = 1.00f; rgba[1] = 0.45f; rgba[2] = 0.10f; rgba[3] = 0.90f; // Orange
    } else if (s.find("patrol") != std::string::npos) {
        rgba[0] = 1.00f; rgba[1] = 0.95f; rgba[2] = 0.20f; rgba[3] = 0.90f; // Yellow
    } else if (s.find("mlay") != std::string::npos || s.find("mine") != std::string::npos) {
        rgba[0] = 1.00f; rgba[1] = 0.20f; rgba[2] = 0.85f; rgba[3] = 0.90f; // Magenta
    } else if (s.find("enemy") != std::string::npos || s.find("baseloc") != std::string::npos || s.find("11") != std::string::npos) {
        rgba[0] = 1.00f; rgba[1] = 0.22f; rgba[2] = 0.22f; rgba[3] = 0.90f; // Red
    } else if (s.find("hold") != std::string::npos) {
        rgba[0] = 0.20f; rgba[1] = 0.65f; rgba[2] = 1.00f; rgba[3] = 0.90f; // Blue
    } else if (s.find("stage") != std::string::npos) {
        rgba[0] = 1.00f; rgba[1] = 0.78f; rgba[2] = 0.10f; rgba[3] = 0.90f; // Gold
    } else if (s.find("capture") != std::string::npos || s.find("goal") != std::string::npos) {
        rgba[0] = 0.78f; rgba[1] = 0.32f; rgba[2] = 1.00f; rgba[3] = 0.90f; // Purple
    } else {
        rgba[0] = 0.85f; rgba[1] = 0.88f; rgba[2] = 0.95f; rgba[3] = 0.85f; // Ice White
    }
}

// Map Path Snapshot for Checklist Evaluation
struct PathEntry {
    std::string name;
    int pointCount = 0;
    int pathType = 0; // 0=OneWay, 1=RoundTrip, 2=Loop
};

struct SavedPath {
    std::string name;
    int type = 0;
    std::vector<float> points;
    bool operator==(const SavedPath& other) const {
        return name == other.name && type == other.type && points == other.points;
    }
};
using PathState = std::vector<SavedPath>;

// Whole edit transactions, including Auto-Setup and deletion. Memory and depth
// are bounded; the oldest edit is retired first. Failed restores stay undoable.
class UndoHistory {
    std::vector<PathState> entries;
    size_t bytes = 0;
    static size_t Size(const PathState& state) {
        size_t result = 0;
        for (const auto& p : state) result += sizeof(SavedPath) + p.name.size() + p.points.size() * sizeof(float);
        return result;
    }
public:
    static constexpr size_t kBytes = 32 * 1024 * 1024;
    static constexpr size_t kDepth = 32;
    void Clear() { entries.clear(); bytes = 0; }
    size_t Count() const { return entries.size(); }
    bool Push(const PathState& state) {
        const size_t size = Size(state);
        if (size > kBytes) return false;
        while (!entries.empty() && (entries.size() >= kDepth || bytes + size > kBytes)) {
            bytes -= Size(entries.front()); entries.erase(entries.begin());
        }
        entries.push_back(state); bytes += size; return true;
    }
    template<class Restore> bool Undo(Restore restore) {
        if (entries.empty() || !restore(entries.back())) return false;
        bytes -= Size(entries.back()); entries.pop_back(); return true;
    }
};

inline std::array<std::string, 8> GuideLines(const char* text) {
    std::array<std::string, 8> lines{};
    std::string rest = text ? text : "";
    for (auto& line : lines) {
        if (rest.size() <= 50) { line = rest; break; }
        size_t n = rest.rfind(' ', 50);
        if (n == std::string::npos) n = 50;
        line = rest.substr(0, n);
        rest.erase(0, n);
        while (!rest.empty() && rest.front() == ' ') rest.erase(0, 1);
    }
    return lines;
}

struct AiChecklist {
    int score = 0;              // 0..100%
    bool hasPlayer1 = false;
    bool hasEnemy11 = false;
    bool hasEdgePath = false;   // edge_path present and >= 3 points
    int attackCount = 0;        // Count of attack1..3
    int patrolCount = 0;        // Count of 11patrol1..4
    int mlayCount = 0;          // Count of 11mlay1..4
    int holdCount = 0;          // Count of hold1..4
    int stageCount = 0;         // Count of stage1..4
    int captureCount = 0;       // Count of capturegoal1..5
    int totalPaths = 0;
};

inline AiChecklist EvaluateChecklist(const std::vector<PathEntry>& paths) {
    AiChecklist res{};
    res.totalPaths = static_cast<int>(paths.size());

    std::vector<std::string> seen;
    for (const auto& p : paths) {
        if (p.pointCount <= 0) continue;
        const char* name = p.name.c_str();
        if (std::any_of(seen.begin(), seen.end(), [&](const std::string& s) { return _stricmp(s.c_str(), name) == 0; })) continue;
        seen.push_back(p.name);
        const auto numbered = [name](const char* prefix, int maximum) {
            const size_t n = std::strlen(prefix);
            if (_strnicmp(name, prefix, n) != 0) return false;
            char* end = nullptr;
            const long val = std::strtol(name + n, &end, 10);
            return end != (name + n) && *end == '\0' && val >= 1 && val <= maximum;
        };
        if (_stricmp(name, "Player_1") == 0) {
            res.hasPlayer1 = true;
        } else if (_stricmp(name, "Enemy_11") == 0) {
            res.hasEnemy11 = true;
        } else if (_stricmp(name, "edge_path") == 0) {
            if (p.pointCount >= 3 && p.pathType == 2) res.hasEdgePath = true;
        } else if (numbered("attack", 8)) {
            if (p.pointCount >= 2) res.attackCount++;
        } else if (numbered("11patrol", 8)) {
            if (p.pointCount >= 2) res.patrolCount++;
        } else if (numbered("11mlay", 8)) {
            if (p.pointCount >= 2) res.mlayCount++;
        } else if (numbered("hold", 8)) {
            res.holdCount++;
        } else if (numbered("stage", 32)) {
            res.stageCount++;
        } else if (numbered("capturegoal", 16)) {
            res.captureCount++;
        }
    }

    // Scoring weights for a complete 1v1 duel map:
    // Player 1 Base:   20 pts
    // Enemy 11 Base:   20 pts
    // Edge Path Wall:  20 pts
    // Attack Corridors (up to 3): 15 pts (5 each)
    // Patrol Routes (up to 2):    10 pts (5 each)
    // Minefield Routes (up to 2):  5 pts total (integer floor)
    // Hold Defenses (up to 2):    10 pts (5 each)
    int pts = 0;
    if (res.hasPlayer1) pts += 20;
    if (res.hasEnemy11) pts += 20;
    if (res.hasEdgePath) pts += 20;
    pts += std::min(res.attackCount, 3) * 5;
    pts += std::min(res.patrolCount, 2) * 5;
    pts += std::min(res.mlayCount, 2) * 5 / 2;
    pts += std::min(res.holdCount, 2) * 5;
    if (pts > 100) pts = 100;
    res.score = pts;
    return res;
}

// ----------------------------------------------------------------------------
// Procedural 3D Mesh Generation for Overlays (Terrain Ribbons, Walls, Markers)
// ----------------------------------------------------------------------------

struct OverlayVertex {
    float x, y, z;
    float r, g, b, a;
    float u, v;
};
static_assert(sizeof(OverlayVertex) == 36, "36-byte DirectX vertex layout");

template<size_t MaxV = 512, size_t MaxI = 1024>
struct DynamicMesh {
    std::array<OverlayVertex, MaxV> vertices{};
    std::array<std::uint16_t, MaxI> indices{};
    int vertexCount = 0;
    int indexCount = 0;

    void Clear() { vertexCount = indexCount = 0; }
    bool CanFit(int v, int i) const {
        static_assert(MaxV <= 65536, "16-bit mesh indices");
        return v >= 0 && i >= 0 && vertexCount >= 0 && indexCount >= 0 &&
            vertexCount <= static_cast<int>(MaxV) - v && indexCount <= static_cast<int>(MaxI) - i;
    }
};

// Builds vertical boundary wall along edge_path segments with bottom-up alpha fade
template<class HeightFn, size_t MV, size_t MI>
inline bool BuildBoundaryWallSegment(float x0, float z0, float x1, float z1,
                                     float wallHeight, const float bottomRgba[4], const float topRgba[4],
                                     float u, float v, HeightFn getHeight, DynamicMesh<MV, MI>& mesh) {
    if (!mesh.CanFit(4, 12)) return false;
    if (!std::isfinite(x0) || !std::isfinite(z0) || !std::isfinite(x1) || !std::isfinite(z1) ||
        !std::isfinite(wallHeight) || wallHeight <= 0.15f) return false;
    const float y0 = getHeight(x0, z0);
    const float y1 = getHeight(x1, z1);
    if (!std::isfinite(y0) || !std::isfinite(y1)) return false;

    if (!std::isfinite(y0 + wallHeight) || !std::isfinite(y1 + wallHeight)) return false;
    const int base = mesh.vertexCount;
    // 0: bottom-left
    mesh.vertices[mesh.vertexCount++] = { x0, y0 + 0.15f, z0, bottomRgba[0], bottomRgba[1], bottomRgba[2], bottomRgba[3], u, v };
    // 1: bottom-right
    mesh.vertices[mesh.vertexCount++] = { x1, y1 + 0.15f, z1, bottomRgba[0], bottomRgba[1], bottomRgba[2], bottomRgba[3], u, v };
    // 2: top-right
    mesh.vertices[mesh.vertexCount++] = { x1, y1 + wallHeight, z1, topRgba[0], topRgba[1], topRgba[2], topRgba[3], u, v };
    // 3: top-left
    mesh.vertices[mesh.vertexCount++] = { x0, y0 + wallHeight, z0, topRgba[0], topRgba[1], topRgba[2], topRgba[3], u, v };

    // Front face
    mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 0);
    mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 1);
    mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 2);
    mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 0);
    mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 2);
    mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 3);

    // Back face (so wall is visible from both sides)
    mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 2);
    mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 1);
    mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 0);
    mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 3);
    mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 2);
    mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 0);
    return true;
}

// Builds terrain-draped ground quad (used for connecting ribbons and ground glow)
template<class HeightFn, size_t MV, size_t MI>
inline bool BuildTerrainQuad(float x0, float z0, float x1, float z1,
                             float x2, float z2, float x3, float z3,
                             const float rgba[4], float u, float v,
                             HeightFn getHeight, DynamicMesh<MV, MI>& mesh) {
    if (!mesh.CanFit(4, 6)) return false;
    const float xs[4] = { x0, x1, x2, x3 };
    const float zs[4] = { z0, z1, z2, z3 };
    float ys[4] = {};
    for (int i = 0; i < 4; ++i) {
        if (!std::isfinite(xs[i]) || !std::isfinite(zs[i])) return false;
        ys[i] = getHeight(xs[i], zs[i]) + 0.25f;
        if (!std::isfinite(ys[i])) return false;
    }
    const int base = mesh.vertexCount;
    for (int i = 0; i < 4; ++i) {
        mesh.vertices[mesh.vertexCount++] = { xs[i], ys[i], zs[i], rgba[0], rgba[1], rgba[2], rgba[3], u, v };
    }
    const int tris[6] = { 0, 1, 2, 0, 2, 3 };
    for (int idx : tris) mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + idx);
    return true;
}

// Builds diamond ground marker at waypoint position
template<class HeightFn, size_t MV, size_t MI>
inline bool BuildDiamondMarker(float cx, float cz, float radius, const float rgba[4],
                               float u, float v, HeightFn getHeight, DynamicMesh<MV, MI>& mesh) {
    if (!std::isfinite(radius) || radius <= 0) return false;
    return BuildTerrainQuad(cx,          cz + radius,
                            cx + radius, cz,
                            cx,          cz - radius,
                            cx - radius, cz,
                            rgba, u, v, getHeight, mesh);
}

// Builds vertical holographic beacon pillar for spawn/base waypoints
template<class HeightFn, size_t MV, size_t MI>
inline bool BuildBeaconPillar(float cx, float cz, float radius, float pillarHeight,
                              const float bottomRgba[4], const float topRgba[4],
                              float u, float v, HeightFn getHeight, DynamicMesh<MV, MI>& mesh) {
    if (!mesh.CanFit(8, 24) || !std::isfinite(radius) || radius <= 0) return false;
    const int vertices = mesh.vertexCount, indices = mesh.indexCount;
    // Cross-quad vertical pillar (two intersecting quads)
    bool ok = BuildBoundaryWallSegment(cx - radius, cz, cx + radius, cz, pillarHeight, bottomRgba, topRgba, u, v, getHeight, mesh);
    ok = ok && BuildBoundaryWallSegment(cx, cz - radius, cx, cz + radius, pillarHeight, bottomRgba, topRgba, u, v, getHeight, mesh);
    if (!ok) { mesh.vertexCount = vertices; mesh.indexCount = indices; }
    return ok;
}

// 5x7 cell digit representations for sequence numbers (0..9)
inline constexpr unsigned char kDIGITS[10][7] = {
    {14,17,19,21,25,17,14}, // 0
    {4,12,4,4,4,4,14},       // 1
    {14,17,1,2,4,8,31},      // 2
    {30,1,1,14,1,1,30},      // 3
    {2,6,10,18,31,2,2},      // 4
    {31,16,16,30,1,1,30},    // 5
    {14,16,16,30,17,17,14},  // 6
    {31,1,2,4,8,8,8},        // 7
    {14,17,17,14,17,17,14},  // 8
    {14,17,17,15,1,1,14}     // 9
};

// Builds billboard floating digit mesh for sequence numbers over waypoints
template<size_t MV, size_t MI>
inline bool BuildFloatingDigit(int digit, float cx, float groundY, float cz,
                               float camX, float camZ, float scale,
                               const float rgba[4], float u, float v,
                               DynamicMesh<MV, MI>& mesh) {
    if (digit < 0 || digit > 9) return false;
    if (!std::isfinite(cx) || !std::isfinite(cz) || !std::isfinite(groundY) ||
        !std::isfinite(scale) || scale <= 0) return false;
    int cells = 0;
    for (int row = 0; row < 7; ++row) for (int col = 0; col < 5; ++col)
        if (kDIGITS[digit][row] & (1u << col)) ++cells;
    if (!mesh.CanFit(cells * 4, cells * 6)) return false;
    float fx = cx - camX, fz = cz - camZ;
    const float len = std::sqrt(fx * fx + fz * fz);
    if (!std::isfinite(len)) return false;
    if (len > 0.001f) { fx /= len; fz /= len; } else { fx = 0.0f; fz = 1.0f; }
    const float rx = fz, rz = -fx; // camera right vector
    const float cell = scale * 0.20f;
    const float baseHeight = groundY + 3.2f;

    for (int row = 0; row < 7; ++row) {
        for (int col = 0; col < 5; ++col) {
            if (!(kDIGITS[digit][row] & (1u << (4 - col)))) continue;
            if (!mesh.CanFit(4, 6)) return false;
            const int base = mesh.vertexCount;
            const float right0 = (col - 2.5f) * cell;
            const float right1 = (col - 1.5f) * cell;
            const float up0 = (3.5f - row) * cell;
            const float up1 = (2.5f - row) * cell;

            // 4 billboard vertices facing camera
            mesh.vertices[mesh.vertexCount++] = { cx + right0 * rx, baseHeight + up0, cz + right0 * rz, rgba[0], rgba[1], rgba[2], rgba[3], u, v };
            mesh.vertices[mesh.vertexCount++] = { cx + right1 * rx, baseHeight + up0, cz + right1 * rz, rgba[0], rgba[1], rgba[2], rgba[3], u, v };
            mesh.vertices[mesh.vertexCount++] = { cx + right1 * rx, baseHeight + up1, cz + right1 * rz, rgba[0], rgba[1], rgba[2], rgba[3], u, v };
            mesh.vertices[mesh.vertexCount++] = { cx + right0 * rx, baseHeight + up1, cz + right0 * rz, rgba[0], rgba[1], rgba[2], rgba[3], u, v };

            mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 0);
            mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 1);
            mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 2);
            mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 0);
            mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 2);
            mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 3);
        }
    }
    return true;
}

} } // namespace vrv::editorpath
