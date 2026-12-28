#pragma once
#include <cstdint>
#include <utility>
#include <vector>
#include "genie/dat/DatFile.h"

class GraphicCopies
{
public:
    int16_t IconID = -1;
    std::pair<int16_t, int16_t> StandingGraphic = {-1, -1};
    int16_t DyingGraphic = -1;
    int16_t UndeadGraphic = -1;
    uint8_t DamageGraphicCount = 0;
    std::vector<genie::unit::RGE_Damage_Sprite_Info> DamageGraphics;

    int16_t ConstructionGraphicID = -1;
    int16_t SnowGraphicID = -1;
    int16_t DestructionGraphicID = -1;
    int16_t DestructionRubbleGraphicID = -1;
    int16_t ResearchingGraphic = -1;
    int16_t ResearchCompletedGraphic = -1;
    int16_t SpawningGraphic = -1;
    int16_t UpgradeGraphic = -1;
    int16_t HeroGlowGraphic = -1;
    int16_t IdleAttackGraphic = -1;
    int32_t GarrisonGraphic = -1;
    int32_t SpecialGraphic = -1;
    int16_t AttackGraphic = -1;
    int16_t AttackGraphic2 = -1;
    int16_t WalkingGraphic = -1;
    int16_t RunningGraphic = -1;

    GraphicCopies() {}
    ~GraphicCopies() {}
};

class AdvCopies // Used to copy units with various settings.
{
public:
    // AllCivs is used as follows
    // 0x01 = normal copy
    // 0x02 = special copy
    // 0x04 =
    // 0x08 = from AoE 1
    // 0x10 = damage graphics
    // 0x20 = attacks
    // 0x40 = armors
    // 0x80 = commands
    // 0x100 = drop sites
    // 0x200 = train locations
    int16_t AllCivs;
    std::vector<std::vector<bool>> UnitExists;
    std::vector<std::vector<genie::RGE_Master_Static_Object>> UnitCopies;
    std::vector<std::vector<GraphicCopies>> UnitGraphics;
    std::vector<short> UnitDamageGraphicExists;
    std::vector<std::vector<genie::unit::RGE_Damage_Sprite_Info>> UnitDamageGraphics;
    std::vector<short> UnitDropSiteExists;
    std::vector<std::vector<int16_t>> UnitDropSites;
    std::vector<short> UnitAttackExists;
    std::vector<std::vector<genie::unit::RGE_Armor_Weapon_Info>> UnitAttacks;
    std::vector<short> UnitArmorExists;
    std::vector<std::vector<genie::unit::RGE_Armor_Weapon_Info>> UnitArmors;
    std::vector<short> UnitCommandExists;
    std::vector<std::vector<genie::RGE_Task>> UnitCommands;
    std::vector<short> UnitTrainLocationExists;
    std::vector<std::vector<genie::unit::TrainLocation>> UnitTrainLocations;

    AdvCopies()
    {
        // Civs
        UnitCopies.resize(1);
        UnitGraphics.resize(1);
        UnitDamageGraphics.resize(1);
        UnitDropSites.resize(1);
        UnitAttacks.resize(1);
        UnitArmors.resize(1);
        UnitCommands.resize(1);
        UnitTrainLocations.resize(1);
        UnitGraphics[0].resize(1);
    }
    ~AdvCopies() {}
};

class Copies
{
public:
    Copies() {}
    ~Copies() {}

    std::vector<genie::Tech_Tree> Tech;
    std::vector<genie::RGE_Effect> Effect;
    std::vector<genie::RGE_Effect_Command> EffectCmd;
    std::vector<genie::TRIBE_Ages> TTAge;
    std::vector<long> TTAgeBuild;
    std::vector<long> TTAgeUnit;
    std::vector<long> TTAgeRes;
    std::vector<long> TTMode;
    std::vector<long> TTItem;
    std::vector<char> TTUnknown4;
    std::vector<char> TTUnknown5;
    std::vector<genie::TRIBE_Buildings> TTBuildCon;
    std::vector<long> TTBuildBuild;
    std::vector<long> TTBuildUnit;
    std::vector<long> TTBuildRes;
    std::vector<genie::TRIBE_Units> TTUnitCon;
    std::vector<long> TTUnitUnit;
    std::vector<genie::TRIBE_Technologies> TTResCon;
    std::vector<long> TTResBuild;
    std::vector<long> TTResUnit;
    std::vector<long> TTResRes;
    std::vector<genie::RGE_Master_Player> Civ;
    std::vector<float> Resource;
    AdvCopies Dat; // Advanced unit copying.
    std::vector<genie::RGE_Task_List> UnitHeader;
    std::vector<genie::UnitLine> UnitLine;
    std::vector<int16_t> UnitLineUnit;
    std::vector<genie::RGE_Sprite> Graphic;
    std::vector<uint32_t> GraphicPointer, TRptr1, TRptr2;
    std::vector<genie::RGE_Picture_List> GraphicDelta;
    std::vector<genie::RGE_Tile_Set> Terrain;
    std::vector<short> TerBorder;
    std::vector<genie::TerrainRestriction> TerrainRestriction;
    std::vector<float> TerrainRestrictionSubAccess;
    std::vector<genie::RGE_Extra_Terrain_Table> TerrainRestrictionSubGraphics;
    std::vector<genie::RGE_Sound> Sound;
    std::vector<genie::RGE_Sound_Info> SoundItem;
    std::vector<genie::RGE_Color_Table> PlayerColor;
    std::vector<genie::RGE_Border_Set> TerrainBorder;
    std::vector<std::vector<genie::RGE_TOB_Picts>> BorderBorder;
    std::vector<genie::RGE_TOB_Picts> FrameData;
    std::vector<genie::RGE_Map_Data_Entry> Map;
    std::vector<genie::RGE_Land_Data_Entry> MapLand;
    std::vector<genie::RGE_Terrain_Data_Entry> MapTerrain;
    std::vector<genie::RGE_Object_Data_Entry> MapUnit;
    std::vector<genie::RGE_Elevation_Data_Entry> MapElevation;
    std::vector<genie::ResearchLocation> ResearchLocations;
};
