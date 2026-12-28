#include "Common.h"
#include "../AGE_Frame.h"
#include "genie/resource/Color.h"

std::vector<std::function<std::string(genie::RGE_Master_Static_Object *)>> UnitFilterFunctions;
bool UseDynamicUnitName;

std::string AGE_Frame::GetUnitName(int index, short civ, bool filter) const
{
    if (dataset->master_players[civ].UnitPointers[index] == 0)
    {
        return "NULL" /* Nonexistent */;
    }
    std::string name;
    if (filter)
    {
        for (auto &f : UnitFilterFunctions)
        {
            name += f(&dataset->master_players[civ].master_objects[index]) + ", ";
        }
    }
    if (UseDynamicUnitName)
    {
        auto ConvertStringID = [&](int32_t id)
        {
            if (GenieVersion >= genie::GV_SWGB)
            {
                int civ_index = civ > 0 ? civ - 1 : 0;
                if (dataset->master_players[civ].master_objects[index].object_group == 58) //Workers
                {
                    int offset = 100000;
                    int items = 6;

                    if (civ_index >= 6)
                    {
                        offset = swgbOffsets.worker;
                        items = dataset->master_players.size() - 1 - 6;
                        civ_index -= 6;
                    }
                    return (offset + civ_index + items * (id - 5001)) & 0xFFFF;
                }
                else if (index == 931) //Cargo Trader
                {
                    return (swgbOffsets.cargo_trader + civ_index) & 0xFFFF;
                }
                else if (index == 434) //Commander
                {
                    return (swgbOffsets.commander + civ_index) & 0xFFFF;
                }
                else if (index == 104) //Temple
                {
                    return (swgbOffsets.temple + civ_index) & 0xFFFF;
                }
                else
                {
                    return id;
                }
            }
            else
            {
                return id;
            }
        };

        std::string DynamicName =
            GetLocalizedString(ConvertStringID(dataset->master_players[civ].master_objects[index].string_id), 64);
        if (!DynamicName.empty())
        {
            return name + DynamicName;
        }
    }
    if (!dataset->master_players[civ].master_objects[index].name.empty())
    {
        return name + dataset->master_players[civ].master_objects[index].name;
    }
    return name + "NULL" /* New Unit */;
}

#define UF30 unit_ptr->master_type < 30 || unit_ptr->master_type > 80 ? "NA":
#define UF40 unit_ptr->master_type < 40 || unit_ptr->master_type > 80 ? "NA":
#define UF50 unit_ptr->master_type < 50 || unit_ptr->master_type > 80 ? "NA":
#define UF60 unit_ptr->master_type != 60 ? "NA":
#define UF70 unit_ptr->master_type != 70 && unit_ptr->master_type != 80 ? "NA":
#define UF80 unit_ptr->master_type != 80 ? "NA":

void AGE_Frame::PrepUnitSearch()
{
    UseDynamicUnitName = true;
    UnitFilterFunctions.clear();
    for (size_t loop = 0; loop < 2; ++loop)
    {
        int selection = Units_SearchFilters[loop]->GetSelection();
        if (selection < 1)
        {
            continue;
        }
        wxString label = unit_filters[selection];

        if (label.compare("Master Type") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "T " + FormatInt(unit_ptr->master_type);
            });
        }
        else if (label.compare("ID") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "I1 " + FormatInt(unit_ptr->id);
            });
        }
        else if (label.compare("String ID") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "LN " + FormatInt(unit_ptr->string_id);
            });
        }
        else if (label.compare("String ID 2") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "LC " + FormatInt(unit_ptr->string_id2);
            });
        }
        else if (label.compare("Object Group") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "C " + FormatInt(unit_ptr->object_group);
            });
        }
        else if (label.compare("Sprite") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return std::format("SG {} {}", FormatInt(unit_ptr->sprite.first),
                    FormatInt(unit_ptr->sprite.second));
            });
        }
        else if (label.compare("Death / Undead Sprite") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return std::format("DG {} {}", FormatInt(unit_ptr->death_sprite), FormatInt(unit_ptr->undead_sprite));
            });
        }
        else if (label.compare("Undead Flag") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "DM " + FormatInt(unit_ptr->undead_flag);
            });
        }
        else if (label.compare("Hit Points") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "HP " + FormatInt(unit_ptr->hp);
            });
        }
        else if (label.compare("Line of Sight") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "LS " + FormatFloat(unit_ptr->los);
            });
        }
        else if (label.compare("Obj Max") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "GC " + FormatInt(unit_ptr->obj_max);
            });
        }
        else if (label.compare("Radius XY") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return std::format(
                    "SR {} {}", FormatFloat(unit_ptr->radius.x), FormatFloat(unit_ptr->radius.y));
            });
        }
        else if (label.compare("Radius Z") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "B1 " + FormatFloat(unit_ptr->radius.z);
            });
        }
        else if (label.compare("Created Sound") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "TS " + FormatInt(unit_ptr->created_sound);
            });
        }
        else if (label.compare("Damage Sound") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "VS " + FormatInt(unit_ptr->damage_sound);
            });
        }
        else if (label.compare("Death Spawn Obj ID") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "DU " + FormatInt(unit_ptr->death_spawn_obj_id);
            });
        }
        else if (label.compare("Blood Unit") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "BU " + FormatInt(unit_ptr->BloodUnitID);
            });
        }
        else if (label.compare("Sort Number") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "PM " + FormatInt(unit_ptr->sort_number);
            });
        }
        else if (label.compare("Can be Built on") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "AM " + FormatInt(unit_ptr->can_be_built_on);
            });
        }
        else if (label.compare("Button Pict") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "I " + FormatInt(unit_ptr->button_pict);
            });
        }
        else if (label.compare("Hide in Scenario Editor") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "HE " + FormatInt(unit_ptr->hide_in_scenario_editor);
            });
        }
        else if (label.compare("Portrait Pict") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "U1 " + FormatInt(unit_ptr->portrait_pict);
            });
        }
        else if (label.compare("Available") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "E " + FormatInt(unit_ptr->available);
            });
        }
        else if (label.compare("Disabled") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "D " + FormatInt(unit_ptr->disabled);
            });
        }
        else if (label.compare("Tile Req 1 / 2") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return std::format("PBT {} PBT {}", FormatInt(unit_ptr->tile_req.first),
                    FormatInt(unit_ptr->tile_req.second));
            });
        }
        else if (label.compare("Center Tile Req 1 / 2") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return std::format("PT {} PT {}", FormatInt(unit_ptr->center_tile_req.first),
                    FormatInt(unit_ptr->center_tile_req.second));
            });
        }
        else if (label.compare("Construction Radius XY") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return std::format("ER {} {}", FormatFloat(unit_ptr->construction_radius.first),
                    FormatFloat(unit_ptr->construction_radius.second));
            });
        }
        else if (label.compare("Elevation Flag") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "HM " + FormatInt(unit_ptr->elevation_flag);
            });
        }
        else if (label.compare("Fog Flag") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "VF " + FormatInt(unit_ptr->fog_flag);
            });
        }
        else if (label.compare("Terrain") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "TR " + FormatInt(unit_ptr->terrain);
            });
        }
        else if (label.compare("Movement Type") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "FM " + FormatInt(unit_ptr->movement_type);
            });
        }
        else if (label.compare("Attribute Max Amount") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "RC " + FormatInt(unit_ptr->attribute_max_amount);
            });
        }
        else if (label.compare("Attribute Rot") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "RD " + FormatFloat(unit_ptr->attribute_rot);
            });
        }
        else if (label.compare("Area Effect Object Level") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "BA " + FormatInt(unit_ptr->area_effect_object_level);
            });
        }
        else if (label.compare("Combat Level") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "U2 " + FormatInt(unit_ptr->combat_level);
            });
        }
        else if (label.compare("Select Level") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "IM " + FormatInt(unit_ptr->select_level);
            });
        }
        else if (label.compare("Map Draw Level") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "MM " + FormatInt(unit_ptr->map_draw_level);
            });
        }
        else if (label.compare("Unit Level") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "CA " + FormatInt(unit_ptr->unit_level);
            });
        }
        else if (label.compare("Multiple Attribute Mod") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "U3A " + FormatFloat(unit_ptr->multiple_attribute_mod);
            });
        }
        else if (label.compare("Map Color") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "MC " + FormatInt(unit_ptr->map_color);
            });
        }
        else if (label.compare("Help String ID") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "LH " + FormatInt(unit_ptr->help_string_id);
            });
        }
        else if (label.compare("Help Page ID") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "LT " + FormatInt(unit_ptr->help_page_id);
            });
        }
        else if (label.compare("Hotkey ID") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                std::string name = "";
                for (size_t i = 0; i < unit_ptr->Tribe_Combat.TrainLocations.size(); i++)
                {
                    name += std::format("HK{} ", FormatInt(unit_ptr->Tribe_Combat.TrainLocations[i].hotkey_id));
                }
                return UF70 name;
            });
        }
        else if (label.compare("Recyclable") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "US " + FormatInt(unit_ptr->recyclable);
            });
        }
        else if (label.compare("Track as Resource") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "IG " + FormatInt(unit_ptr->track_as_resource);
            });
        }
        else if (label.compare("Create Doppleganger on Death") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "DD " + FormatInt(unit_ptr->create_doppleganger_on_death);
            });
        }
        else if (label.compare("Resource Group") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "GG " + FormatInt(unit_ptr->resource_group);
            });
        }
        else if (label.compare("Occlusion Flag") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "OM " + FormatInt(unit_ptr->occlusion_flag);
            });
        }
        else if (label.compare("Obstruction Type") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "OT " + FormatInt(unit_ptr->obstruction_type);
            });
        }
        else if (label.compare("Obstruction Class") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "OC " + FormatInt(unit_ptr->obstruction_class);
            });
        }
        else if (label.compare("Object Flags") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "A " + FormatInt(unit_ptr->object_flags);
            });
        }
        else if (label.compare("Civilization") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "Civ " + FormatInt(unit_ptr->Civilization);
            });
        }
        else if (label.compare("Nothing") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "No " + FormatInt(unit_ptr->Nothing);
            });
        }
        else if (label.compare("Draw Flag") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "SE " + FormatInt(unit_ptr->draw_flag);
            });
        }
        else if (label.compare("Draw Color") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "EC " + FormatInt(unit_ptr->draw_color);
            });
        }
        else if (label.compare("Outline Radius XY") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return std::format(
                    "OS {} {}", FormatFloat(unit_ptr->outline_radius.x), FormatFloat(unit_ptr->outline_radius.y));
            });
        }
        else if (label.compare("Outline Radius Z") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "B2 " + FormatFloat(unit_ptr->outline_radius.z);
            });
        }
        else if (label.compare("Attributes Held") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                std::string name = "";
                for (size_t i = 0; i < unit_ptr->attribute_held.size(); ++i)
                {
                    name += std::format("RSD {} {} {} ", FormatInt(unit_ptr->attribute_held[i].type),
                        FormatFloat(unit_ptr->attribute_held[i].amount),
                        FormatInt(unit_ptr->attribute_held[i].flag));
                }
                return name;
            });
        }
        else if (label.compare("Damage Sprite Count") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "DC " + FormatInt(unit_ptr->damage_sprites.size());
            });
        }
        else if (label.compare("Damage Sprites") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                std::string name = "";
                for (size_t i = 0; i < unit_ptr->damage_sprites.size(); ++i)
                {
                    name += std::format("DGD {} {} {} ", FormatInt(unit_ptr->damage_sprites[i].sprite),
                        FormatInt(unit_ptr->damage_sprites[i].damage_percent),
                        FormatInt(unit_ptr->damage_sprites[i].flag));
                }
                return name.empty() ? "No DGD" : name;
            });
        }
        else if (label.compare("Selected Sound") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "SS " + FormatInt(unit_ptr->selected_sound);
            });
        }
        else if (label.compare("Death Sound") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "DS " + FormatInt(unit_ptr->death_sound);
            });
        }
        else if (label.compare("Attack Reaction") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "AtM " + FormatInt(unit_ptr->attack_reaction);
            });
        }
        else if (label.compare("Convert Terrain") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "EM " + FormatInt(unit_ptr->convert_terrain_flag);
            });
        }
        else if (label.compare("Name") == 0)
        {
            UseDynamicUnitName = false;
            continue;
        }
        else if (label.compare("Internal Name 2") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return unit_ptr->Name2;
            });
        }
        else if (label.compare("Unitline") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "UL " + FormatInt(unit_ptr->Unitline);
            });
        }
        else if (label.compare("Min Tech Level") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "MT " + FormatInt(unit_ptr->MinTechLevel);
            });
        }
        else if (label.compare("Copy ID") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "I2 " + FormatInt(unit_ptr->copy_id);
            });
        }
        else if (label.compare("Base ID") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "I3 " + FormatInt(unit_ptr->base_id);
            });
        }
        else if (label.compare("Speed") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "S " + FormatFloat(unit_ptr->speed);
            });
        }
        else if (label.compare("Tracking ID") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "TI " + FormatInt(unit_ptr->TelemetryID);
            });
        }
        else if (label.compare("Train Wwise Sound") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "TW " + FormatInt(unit_ptr->WwiseTrainSoundID);
            });
        }
        else if (label.compare("Damage Wwise Sound") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "VW " + FormatInt(unit_ptr->WwiseDamageSoundID);
            });
        }
        else if (label.compare("Selection Wwise Sound") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "SW " + FormatInt(unit_ptr->WwiseSelectionSoundID);
            });
        }
        else if (label.compare("Dying Wwise Sound") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return "DW " + FormatInt(unit_ptr->WwiseDyingSoundID);
            });
        }

        else if (label.compare("Move / Run Sprite") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF30 std::format("WG {} {}", FormatInt(unit_ptr->Moving.move_sprite),
                    FormatInt(unit_ptr->Moving.run_sprite));
            });
        }
        else if (label.compare("Turn Speed") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF30 "RS " + FormatFloat(unit_ptr->Moving.turn_speed);
            });
        }
        else if (label.compare("Size Class") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF30 "U11 " + FormatInt(unit_ptr->Moving.size_class);
            });
        }
        else if (label.compare("Obj Trail ID") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF30 "TU " + FormatInt(unit_ptr->Moving.obj_trail_id);
            });
        }
        else if (label.compare("Obj Trail Options") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF30 "UU " + FormatInt(unit_ptr->Moving.obj_trail_options);
            });
        }
        else if (label.compare("Obj Trail Spacing") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF30 "UD " + FormatFloat(unit_ptr->Moving.obj_trail_spacing);
            });
        }
        else if (label.compare("Move Algorithm") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF30 "U16 " + FormatInt(unit_ptr->Moving.move_algorithem);
            });
        }
        else if (label.compare("Rotation Angles") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF30 std::format("r{} s{} m{} t{} y{}", FormatFloat(unit_ptr->Moving.mTurnRadius),
                    FormatFloat(unit_ptr->Moving.mTurnRadiusSpeed),
                    FormatFloat(unit_ptr->Moving.mMaximumYawPerSecondMoving),
                    FormatFloat(unit_ptr->Moving.mStationaryYawRevolutionTime),
                    FormatFloat(unit_ptr->Moving.mMaximumYawPerSecondStationary));
            });
        }
        else if (label.compare("Min Collision Size Multiplier") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF30 "MK " + FormatFloat(unit_ptr->Moving.MinCollisionSizeMultiplier);
            });
        }

        else if (label.compare("Default Task") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF40 "SC " + FormatInt(unit_ptr->Action.default_task);
            });
        }
        else if (label.compare("Search Radius") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF40 "SR " + FormatFloat(unit_ptr->Action.search_radius);
            });
        }
        else if (label.compare("Work Rate") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF40 "WR " + FormatFloat(unit_ptr->Action.work_rate);
            });
        }
        else if (label.compare("Drop Site Count") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF40 "DSC " + FormatInt(unit_ptr->Action.drop_site.size());
            });
        }
        else if (label.compare("Drop Sites") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                std::string name = "";
                for (size_t i = 0; i < unit_ptr->Action.drop_site.size(); ++i)
                {
                    name += std::format("DS{} ", FormatInt(unit_ptr->Action.drop_site[i]));
                }
                return UF40 name;
            });
        }
        else if (label.compare("Task by Group") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF40 "VM " + FormatInt(unit_ptr->Action.task_by_group);
            });
        }
        else if (label.compare("Command Sound") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF40 "AS " + FormatInt(unit_ptr->Action.command_sound);
            });
        }
        else if (label.compare("Move Sound") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF40 "MS " + FormatInt(unit_ptr->Action.move_sound);
            });
        }
        else if (label.compare("Run Pattern") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF40 "AM " + FormatInt(unit_ptr->Action.run_pattern);
            });
        }
        else if (label.compare("Task Count") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF40 "CC " + FormatInt(unit_ptr->Action.tasks.size());
            });
        }
        else if (label.compare("Tasks") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                std::string name = "";
                for (size_t i = 0; i < unit_ptr->Action.tasks.size(); ++i)
                {
                    name += std::format("TD {} ", FormatInt(unit_ptr->Action.tasks[i].action_type));
                }
                return UF40 name.empty() ? "No TD" : name;
            });
        }
        else if (label.compare("Attack Wave Works Sound") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF40 "AW " + FormatInt(unit_ptr->Action.WwiseAttackSoundID);
            });
        }
        else if (label.compare("Move Wave Works Sound") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF40 "MW " + FormatInt(unit_ptr->Action.WwiseMoveSoundID);
            });
        }

        if (label.compare("Base Armor") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "DA " + FormatInt(unit_ptr->Combat.base_armor);
            });
        }
        else if (label.compare("Weapon Num") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "AtC " + FormatInt(unit_ptr->Combat.weapon.size());
            });
        }
        else if (label.compare("Weapons") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                std::string name = "";
                for (size_t i = 0; i < unit_ptr->Combat.weapon.size(); ++i)
                {
                    name += std::format("C{} ", FormatInt(unit_ptr->Combat.weapon[i].type));
                }
                return UF50 name.empty() ? "No WpC" : name;
            });
        }
        else if (label.compare("Armor Num") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "ArC " + FormatInt(unit_ptr->Combat.armor.size());
            });
        }
        else if (label.compare("Armors") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                std::string name = "";
                for (size_t i = 0; i < unit_ptr->Combat.armor.size(); ++i)
                {
                    name += std::format("C{} ", FormatInt(unit_ptr->Combat.armor[i].type));
                }
                return UF50 name.empty() ? "No ArC" : name;
            });
        }
        else if (label.compare("Defense Terrain Bonus") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "TR " + FormatInt(unit_ptr->Combat.defense_terrain_bonus);
            });
        }
        else if (label.compare("Weapon Range") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "MaxR " + FormatFloat(unit_ptr->Combat.weapon_range);
            });
        }
        else if (label.compare("Area Effect Range") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "BW " + FormatFloat(unit_ptr->Combat.area_effect_range);
            });
        }
        else if (label.compare("Speed of Attack") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "RT " + FormatFloat(unit_ptr->Combat.speed_of_attack);
            });
        }
        else if (label.compare("Missile ID") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "PU " + FormatInt(unit_ptr->Combat.missile_id);
            });
        }
        else if (label.compare("Base Hit Chance") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "AP " + FormatInt(unit_ptr->Combat.base_hit_chance);
            });
        }
        else if (label.compare("Break off Combat") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "TM " + FormatInt(unit_ptr->Combat.break_off_combat);
            });
        }
        else if (label.compare("Fire Missile at Frame") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "D " + FormatInt(unit_ptr->Combat.fire_missile_at_frame);
            });
        }
        else if (label.compare("Weapon Offset") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 std::format("x{} y{} z{}", FormatFloat(unit_ptr->Combat.weapon_offset[0]),
                    FormatFloat(unit_ptr->Combat.weapon_offset[1]),
                    FormatFloat(unit_ptr->Combat.weapon_offset[2]));
            });
        }
        else if (label.compare("Area Effect Level") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "BL " + FormatInt(unit_ptr->Combat.area_effect_level);
            });
        }
        else if (label.compare("Blast Damage") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "BLD " + FormatFloat(unit_ptr->Combat.BlastDamage);
            });
        }
        else if (label.compare("Friendly Fire") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "FF " + FormatFloat(unit_ptr->Combat.FriendlyFireDamage);
            });
        }
        else if (label.compare("Dmg Reflection") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "DR " + FormatFloat(unit_ptr->Combat.DamageReflection);
            });
        }
        else if (label.compare("Interrupt Frame") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "IFr " + FormatInt(unit_ptr->Combat.InterruptFrame);
            });
        }
        else if (label.compare("Minimum Weapon Range") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "MinR " + FormatFloat(unit_ptr->Combat.minimum_weapon_range);
            });
        }
        else if (label.compare("Missed Missile Spread") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "AE " + FormatFloat(unit_ptr->Combat.missed_missile_spread);
            });
        }
        else if (label.compare("Fight Sprite") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "AG " + FormatInt(unit_ptr->Combat.fight_sprite);
            });
        }
        else if (label.compare("Fight Sprite 2") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "AG " + FormatInt(unit_ptr->Combat.AttackGraphic2);
            });
        }
        else if (label.compare("Orig. Armor") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "DM " + FormatInt(unit_ptr->Combat.orig_armor);
            });
        }
        else if (label.compare("Orig. Weapon") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "DP " + FormatInt(unit_ptr->Combat.orig_weapon);
            });
        }
        else if (label.compare("Orig. Weapon Range") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "DR " + FormatFloat(unit_ptr->Combat.orig_weapon_range);
            });
        }
        else if (label.compare("Orig. Speed of Attack") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "DT " + FormatFloat(unit_ptr->Combat.orig_speed_of_attack);
            });
        }
        else if (label.compare("Bonus Damage Resistance") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF50 "BR " + FormatFloat(unit_ptr->Combat.BonusDamageResistance);
            });
        }

        else if (label.compare("Missile Type") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF60 "SM " + FormatInt(unit_ptr->Missile.missile_type);
            });
        }
        else if (label.compare("Targeting Type") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF60 "CM " + FormatInt(unit_ptr->Missile.targetting_type);
            });
        }
        else if (label.compare("Missile Hit Info") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF60 "DA " + FormatInt(unit_ptr->Missile.missile_hit_info);
            });
        }
        else if (label.compare("Missile Die Info") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF60 "PM " + FormatInt(unit_ptr->Missile.missile_die_info);
            });
        }
        else if (label.compare("Area Effect Specials") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF60 "U24 " + FormatInt(unit_ptr->Missile.area_effect_specials);
            });
        }
        else if (label.compare("Ballistics Ratio") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF60 "PA " + FormatFloat(unit_ptr->Missile.ballistics_ratio);
            });
        }

        else if (label.compare("Build Inventory") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                std::string name = "";
                for (size_t i = 0; i < unit_ptr->Tribe_Combat.build_inventory.size(); ++i)
                {
                    name += std::format("RCD {} {} {} ", FormatInt(unit_ptr->Tribe_Combat.build_inventory[i].type),
                        FormatInt(unit_ptr->Tribe_Combat.build_inventory[i].amount),
                        FormatInt(unit_ptr->Tribe_Combat.build_inventory[i].flag));
                }
                return UF70 name;
            });
        }
        else if (label.compare("Build Pts Required") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                std::string name = "";
                for (size_t i = 0; i < unit_ptr->Tribe_Combat.TrainLocations.size(); i++)
                {
                    name += std::format("TT{} ", FormatInt(unit_ptr->Tribe_Combat.TrainLocations[i].QueueTime));
                }
                return UF70 name;
            });
        }
        else if (label.compare("ID of Building Obj") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                std::string name = "";
                for (size_t i = 0; i < unit_ptr->Tribe_Combat.TrainLocations.size(); i++)
                {
                    name += std::format("TL{} ", FormatInt(unit_ptr->Tribe_Combat.TrainLocations[i].LocationID));
                }
                return UF70 name;
            });
        }
        else if (label.compare("Button Location") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                std::string name = "";
                for (size_t i = 0; i < unit_ptr->Tribe_Combat.TrainLocations.size(); i++)
                {
                    name += std::format("TB{} ", FormatInt(unit_ptr->Tribe_Combat.TrainLocations[i].button_location));
                }
                return UF70 name;
            });
        }
        else if (label.compare("Rear Attack Modifier") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "RAM " + FormatFloat(unit_ptr->Tribe_Combat.rear_attack_modifier);
            });
        }
        else if (label.compare("Flank Attack Modifier") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "FAM " + FormatFloat(unit_ptr->Tribe_Combat.flank_attack_modifier);
            });
        }
        else if (label.compare("Tribe Unit Type") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "U28 " + FormatInt(unit_ptr->Tribe_Combat.tribe_unit_type);
            });
        }
        else if (label.compare("Hero Flag") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "HM " + FormatInt(unit_ptr->Tribe_Combat.hero_flag);
            });
        }
        else if (label.compare("Garrison Sprite") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "GG " + FormatInt(unit_ptr->Tribe_Combat.garrison_sprite);
            });
        }
        else if (label.compare("Volley Fire Amount") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "TP " + FormatFloat(unit_ptr->Tribe_Combat.volley_fire_amount);
            });
        }
        else if (label.compare("Max Attacks in Volley") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "MTP " + FormatInt(unit_ptr->Tribe_Combat.max_attacks_in_volley);
            });
        }
        else if (label.compare("Volley Spread") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 std::format("x{} y{} z{}", FormatFloat(unit_ptr->Tribe_Combat.volley_spread[0]),
                    FormatFloat(unit_ptr->Tribe_Combat.volley_spread[1]),
                    FormatFloat(unit_ptr->Tribe_Combat.volley_spread[2]));
            });
        }
        else if (label.compare("Volley Missile ID") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "AP " + FormatInt(unit_ptr->Tribe_Combat.volley_missile_id);
            });
        }
        else if (label.compare("Charge Projectile Unit") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "CPU " + FormatInt(unit_ptr->Tribe_Combat.ChargeProjectileUnit);
            });
        }
        else if (label.compare("Attack Priority") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "AtP " + FormatInt(unit_ptr->Tribe_Combat.AttackPriority);
            });
        }
        else if (label.compare("Invulnerability Level") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "IL " + FormatFloat(unit_ptr->Tribe_Combat.InvulnerabilityLevel);
            });
        }
        else if (label.compare("Special Attack Sprite") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "CG " + FormatInt(unit_ptr->Tribe_Combat.special_attack_sprite_id);
            });
        }
        else if (label.compare("Special Attack Flag") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "CM " + FormatInt(unit_ptr->Tribe_Combat.special_attack_flag);
            });
        }
        else if (label.compare("Button Icon") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "BTIID " + FormatInt(unit_ptr->Tribe_Combat.ButtonIconID);
            });
        }
        else if (label.compare("Short Tooltip") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "BTSTID " + FormatInt(unit_ptr->Tribe_Combat.ButtonShortTooltipID);
            });
        }
        else if (label.compare("Long Tooltip") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "BTETID " + FormatInt(unit_ptr->Tribe_Combat.ButtonExtendedTooltipID);
            });
        }
        else if (label.compare("Hotkey Action") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "BTHKA " + FormatInt(unit_ptr->Tribe_Combat.ButtonHotkeyAction);
            });
        }
        else if (label.compare("Orig. Pierce Armor") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "DP " + FormatInt(unit_ptr->Tribe_Combat.orig_pierce_armor);
            });
        }
        else if (label.compare("Spawning Sprite") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "SpG " + FormatInt(unit_ptr->Tribe_Combat.SpawningGraphic);
            });
        }
        else if (label.compare("Upgrade Sprite") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "UpG " + FormatInt(unit_ptr->Tribe_Combat.UpgradeGraphic);
            });
        }
        else if (label.compare("Max Charge") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "TC " + FormatFloat(unit_ptr->Tribe_Combat.MaxCharge);
            });
        }
        else if (label.compare("Recharge Rate") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "RR " + FormatFloat(unit_ptr->Tribe_Combat.RechargeRate);
            });
        }
        else if (label.compare("Charge Event") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "CE " + FormatInt(unit_ptr->Tribe_Combat.ChargeEvent);
            });
        }
        else if (label.compare("Charge Type") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "CT " + FormatInt(unit_ptr->Tribe_Combat.ChargeType);
            });
        }
        else if (label.compare("Charge Target") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "CTRG " + FormatInt(unit_ptr->Tribe_Combat.ChargeTarget);
            });
        }
        else if (label.compare("Hero Glow Sprite") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "HGG " + FormatInt(unit_ptr->Tribe_Combat.HeroGlowGraphic);
            });
        }
        else if (label.compare("Idle Attack Sprite") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "IAG " + FormatInt(unit_ptr->Tribe_Combat.IdleAttackGraphic);
            });
        }
        else if (label.compare("Min Conversion Time Mod") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "MinCT " + FormatFloat(unit_ptr->Tribe_Combat.MinConversionTimeMod);
            });
        }
        else if (label.compare("Max Conversion Time Mod") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "MaxCT " + FormatFloat(unit_ptr->Tribe_Combat.MaxConversionTimeMod);
            });
        }
        else if (label.compare("Garrison Firepower") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "GF " + FormatFloat(unit_ptr->Combat.GarrisonFirepower);
            });
        }
        else if (label.compare("Conversion Chance Mod") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF70 "CCM " + FormatFloat(unit_ptr->Tribe_Combat.ConversionChanceMod);
            });
        }

        else if (label.compare("Construction Sprite") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF80 "CG " + FormatInt(unit_ptr->Tribe_Building.construction_sprite);
            });
        }
        else if (label.compare("Snow Sprite") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF80 "SG " + FormatInt(unit_ptr->Tribe_Building.snow_sprite);
            });
        }
        else if (label.compare("Building Connect Flag") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF80 "AM " + FormatInt(unit_ptr->Tribe_Building.building_connect_flag);
            });
        }
        else if (label.compare("Building Facet") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF80 "GA " + FormatInt(unit_ptr->Tribe_Building.building_facet);
            });
        }
        else if (label.compare("Build and Go Away") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF80 "DB " + FormatInt(unit_ptr->Tribe_Building.build_and_go_away);
            });
        }
        else if (label.compare("On Build Make Obj") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF80 "SU " + FormatInt(unit_ptr->Tribe_Building.on_build_make_obj);
            });
        }
        else if (label.compare("On Build Make Tile") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF80 "FT " + FormatInt(unit_ptr->Tribe_Building.on_build_make_tile);
            });
        }
        else if (label.compare("On Build Make Overlay") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF80 "OT " + FormatInt(unit_ptr->Tribe_Building.on_build_make_overlay);
            });
        }
        else if (label.compare("On Build Make Tech") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF80 "R " + FormatInt(unit_ptr->Tribe_Building.on_build_make_tech);
            });
        }
        else if (label.compare("Can Burn") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF80 "U33 " + FormatInt(unit_ptr->Tribe_Building.can_burn);
            });
        }
        else if (label.compare("Linked IDs") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                std::string name = "";
                for (size_t i = 0; i < unit_ptr->Tribe_Building.Annexes.size(); ++i)
                {
                    name += std::format("AU {} ", FormatInt(unit_ptr->Tribe_Building.Annexes[i].linked_id));
                }
                return UF80 name;
            });
        }
        else if (label.compare("Construction ID") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF80 "HU " + FormatInt(unit_ptr->Tribe_Building.construction_id);
            });
        }
        else if (label.compare("Open Close ID") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF80 "TU " + FormatInt(unit_ptr->Tribe_Building.open_close_id);
            });
        }
        else if (label.compare("Open Close Sound") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF80 "US " + FormatInt(unit_ptr->Tribe_Building.open_close_sound);
            });
        }
        else if (label.compare("Construction Sound") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF80 "CS " + FormatInt(unit_ptr->Tribe_Building.construction_sound);
            });
        }
        else if (label.compare("Garrison Units") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF80 "GT " + FormatInt(unit_ptr->Tribe_Building.garrison_units);
            });
        }
        else if (label.compare("Garrison Heal Rate") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF80 "GH " + FormatFloat(unit_ptr->Tribe_Building.garrison_heal_rate);
            });
        }
        else if (label.compare("Garrison Repair Rate") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF80 "U35 " + FormatFloat(unit_ptr->Tribe_Building.garrison_repair_rate);
            });
        }
        else if (label.compare("Salvage ID") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF80 "PU " + FormatInt(unit_ptr->Tribe_Building.salvage_id);
            });
        }
        else if (label.compare("Pillage Attr") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                std::string name = "";
                for (size_t i = 0; i < unit_ptr->Tribe_Building.pillage_attr.size(); ++i)
                {
                    name += std::format("LTD {} ", FormatInt(unit_ptr->Tribe_Building.pillage_attr[i]));
                }
                return UF80 name;
            });
        }
        else if (label.compare("Transform Wave Works Sound") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF80 "UW " + FormatInt(unit_ptr->Tribe_Building.WwiseTransformSoundID);
            });
        }
        else if (label.compare("Construction Wave Works Sound") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF80 "CW " + FormatInt(unit_ptr->Tribe_Building.WwiseConstructionSoundID);
            });
        }
        else if (label.compare("Foundation Destruction Sprite") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF80 "FG " + FormatInt(unit_ptr->Tribe_Building.DestructionGraphicID);
            });
        }
        else if (label.compare("Foundation Rubble Sprite") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF80 "RG " + FormatInt(unit_ptr->Tribe_Building.DestructionRubbleGraphicID);
            });
        }
        else if (label.compare("Researching Sprite") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF80 "RPG " + FormatInt(unit_ptr->Tribe_Building.ResearchingGraphic);
            });
        }
        else if (label.compare("Research Completed Sprite") == 0)
        {
            UnitFilterFunctions.push_back([this](genie::RGE_Master_Static_Object *unit_ptr)
            {
                return UF80 "RCG " + FormatInt(unit_ptr->Tribe_Building.ResearchCompletedGraphic);
            });
        }
    }
}

void AGE_Frame::OnUnitsSearch(wxCommandEvent &)
{
    short Selection = Units_Civs_List->GetSelection();
    if (Selection == wxNOT_FOUND)
    {
        return;
    }

    How2List = ListMode::SEARCH;
    ListUnits(Selection, false);
}

void AGE_Frame::ListUnits(short civ, bool all)
{
    InitUnits(civ, all);
    wxCommandEvent e;
    OnUnitSelect(e);
}

void AGE_Frame::InitUnits(short civ, bool all)
{
    InitSearch(Units_Search, Units_Search_R);
    SearchAnd = Units_UseAnd[0]->GetValue();
    ExcludeAnd = Units_UseAnd[1]->GetValue();
    PrepUnitSearch();

    Units_Civs_List->SetSelection(civ);

    Units_ListV->Sweep();
    if (all)
    {
        unit_names.Clear();
        unit_names.Alloc(1 + dataset->master_players.front().master_objects.size());
        unit_names.Add("-1 - None");
    }

    short matcher = genie::UT_Tribe_Tree;
    switch (Units_FilterSelector->GetSelection())
    {
        case 0: matcher = genie::UT_Doppleganger; break;
        case 1: matcher = genie::UT_Moving; break;
        case 2: matcher = genie::UT_Action; break;
        case 3: matcher = genie::UT_Combat; break;
        case 4: matcher = genie::UT_Missile; break;
        case 5: matcher = genie::UT_Tribe_Combat; break;
        case 6: matcher = genie::UT_Tribe_Building; break;
    }

    for (size_t loop = 0; loop < dataset->master_players[civ].master_objects.size(); ++loop)
    {
        if (all)
        {
            short cult = 0;
            std::string name = GetUnitName(loop, 0);
            while ("NULL" /* Nonexistent */ == name && ++cult < dataset->master_players.size() && loop < dataset->master_players[cult].master_objects.size())
            {
                name = GetUnitName(loop, cult);
            }
            unit_names.Add(std::format("{} - {}", FormatInt(loop), name));
        }

        if (matcher > genie::UT_Doppleganger)
        {
            if (matcher == genie::UT_Missile && dataset->master_players[civ].master_objects[loop].master_type != genie::UT_Missile)
            {
                continue;
            }

            if (dataset->master_players[civ].master_objects[loop].master_type < matcher)
            {
                continue;
            }

            if (dataset->master_players[civ].master_objects[loop].master_type == genie::UT_Tribe_Tree_Old)
            {
                continue;
            }
        }
        std::string name = std::format("{} - {}", FormatInt(loop), GetUnitName(loop, civ, true));
        if (SearchMatches(name))
        {
            Units_ListV->names.Add(name);
            Units_ListV->indexes.push_back(loop);
        }
    }

    RefreshList(Units_ListV, &UnitIDs);
    if (all)
    {
        for (AGEComboBox *list : UnitComboBoxList)
        {
            list->Flash();
        }

        if (GenieVersion >= genie::GV_AoKA)
        {
            TechTrees_Ages_Items.ItemCombo->Flash();
            TechTrees_Buildings_Items.ItemCombo->Flash();
            TechTrees_Units_Items.ItemCombo->Flash();
            TechTrees_Researches_Items.ItemCombo->Flash();
        }
    }

    SearchAnd = ExcludeAnd = false;
}

void AGE_Frame::OnChooseGraphic(wxCommandEvent &)
{
    if (UnitIDs.size() && dataset && UnitCivID < dataset->master_players.size() &&
        UnitIDs.front() < dataset->master_players[UnitCivID].master_objects.size())
    {
        museum.datID = loadChosenGraphic(UnitIDs.front());
        museum.reload();
        if (slp_window)
        {
            slp_view->Refresh();
        }
    }
}

void AGE_Frame::OnUnitSelect(wxCommandEvent &event)
{
    size_t selections = Units_ListV->GetSelectedCount();

    wxBusyCursor WaitCursor;
    getSelectedItems(selections, Units_ListV, UnitIDs);
    UnitCivID = Units_Civs_List->GetSelection();

    // Auto-copy stuff
    SelectedCivs.resize(1);
    SelectedCivs.front() = UnitCivID;
    if (AutoCopy)
    {
        for (short civ = 0; civ < dataset->master_players.size(); ++civ)
        {
            // Counts all selected civs and always the one being edited.
            if (Units_CivBoxes[civ]->IsChecked() && civ != UnitCivID)
            {
                SelectedCivs.push_back(civ);
            }
        }
    }

    for (AGETextCtrl *box : uiGroupUnit)
    {
        box->clear();
    }
    Units_ID1->clear();
    Units_CopyID->clear();
    Units_BaseID->clear();

    short unitType = -1;
    genie::RGE_Master_Static_Object *UnitPointer = 0;
    for (size_t sel = selections; sel-- > 0;)
    {
        unitType = -1;
        // This makes auto-copy automatic.
        for (short vecCiv = SelectedCivs.size(); vecCiv-- > 0;)
        {
            if (dataset->master_players[SelectedCivs[vecCiv]].master_objects.size() <= UnitIDs[sel] ||
                dataset->master_players[SelectedCivs[vecCiv]].UnitPointers[UnitIDs[sel]] == 0)
            {
                continue;
            }
            UnitCivID = SelectedCivs[vecCiv];
            UnitPointer = &dataset->master_players[UnitCivID].master_objects[UnitIDs[sel]];
            unitType = (short)UnitPointer->master_type;
            // Assing data to editing boxes
            switch (unitType)
            {
                case 80:
                {
                    if (CopyGraphics || vecCiv == 0)
                    {
                        Units_ConstructionGraphicID->prepend(&UnitPointer->Tribe_Building.construction_sprite);
                    }
                    Units_AdjacentMode->prepend(&UnitPointer->Tribe_Building.building_connect_flag);
                    Units_IconAngle->prepend(&UnitPointer->Tribe_Building.building_facet);
                    Units_DisappearsWhenBuilt->prepend(&UnitPointer->Tribe_Building.build_and_go_away);
                    Units_StackUnitID->prepend(&UnitPointer->Tribe_Building.on_build_make_obj);
                    Units_TerrainID->prepend(&UnitPointer->Tribe_Building.on_build_make_tile);
                    Units_OldOverlayID->prepend(&UnitPointer->Tribe_Building.on_build_make_overlay);
                    Units_ResearchID->prepend(&UnitPointer->Tribe_Building.on_build_make_tech);
                    Units_ConstructionSound->prepend(&UnitPointer->Tribe_Building.construction_sound);
                    if (GenieVersion >= genie::GV_AoKE3)
                    {
                        Units_CanBurn->prepend(&UnitPointer->Tribe_Building.can_burn);
                        for (size_t loop = 0; loop < 4; ++loop)
                        {
                            Units_AnnexUnit[loop]->prepend(&UnitPointer->Tribe_Building.Annexes[loop].linked_id);
                            Units_AnnexUnitMisplacement[loop][0]->prepend(
                                &UnitPointer->Tribe_Building.Annexes[loop].Misplacement.first);
                            Units_AnnexUnitMisplacement[loop][1]->prepend(
                                &UnitPointer->Tribe_Building.Annexes[loop].Misplacement.second);
                        }
                        Units_TransformUnit->prepend(&UnitPointer->Tribe_Building.open_close_id);
                        Units_TransformSound->prepend(&UnitPointer->Tribe_Building.open_close_sound);
                        Units_GarrisonType->prepend(&UnitPointer->Tribe_Building.garrison_units);
                        Units_GarrisonHealRate->prepend(&UnitPointer->Tribe_Building.garrison_heal_rate);
                        Units_GarrisonRepairRate->prepend(&UnitPointer->Tribe_Building.garrison_repair_rate);
                        Units_PileUnit->prepend(&UnitPointer->Tribe_Building.salvage_id);
                        for (size_t loop = 0; loop < Units_LootSwitch.size(); ++loop)
                        {
                            Units_LootSwitch[loop]->prepend(&UnitPointer->Tribe_Building.pillage_attr[loop]);
                        }
                        if (GenieVersion >= genie::GV_AoKA)
                        {
                            Units_HeadUnit->prepend(&UnitPointer->Tribe_Building.construction_id);
                            if (GenieVersion >= genie::GV_TC)
                            {
                                if (CopyGraphics || vecCiv == 0)
                                {
                                    Units_SnowGraphicID->prepend(&UnitPointer->Tribe_Building.snow_sprite);
                                }
                                if (GenieVersion >= genie::GV_C2 && GenieVersion <= genie::GV_LatestDE2)
                                {
                                    if (CopyGraphics || vecCiv == 0)
                                    {
                                        Units_DestructionGraphicID->prepend(
                                            &UnitPointer->Tribe_Building.DestructionGraphicID);
                                        Units_DestructionRubbleGraphicID->prepend(
                                            &UnitPointer->Tribe_Building.DestructionRubbleGraphicID);
                                        Units_ResearchingGraphic->prepend(&UnitPointer->Tribe_Building.ResearchingGraphic);
                                        Units_ResearchCompletedGraphic->prepend(
                                            &UnitPointer->Tribe_Building.ResearchCompletedGraphic);
                                    }
                                    Units_WwiseTransformSound->prepend(&UnitPointer->Tribe_Building.WwiseTransformSoundID);
                                    Units_WwiseConstructionSound->prepend(
                                        &UnitPointer->Tribe_Building.WwiseConstructionSoundID);
                                }
                            }
                        }
                    }
                }
                case 70:
                {
                    for (size_t loop = 0; loop < 3; ++loop)
                    {
                        Units_CostType[loop]->prepend(&UnitPointer->Tribe_Combat.build_inventory[loop].type);
                        Units_CostAmount[loop]->prepend(&UnitPointer->Tribe_Combat.build_inventory[loop].amount);
                        Units_CostUsed[loop]->prepend(&UnitPointer->Tribe_Combat.build_inventory[loop].flag);
                    }
                    Units_DisplayedPierceArmour->prepend(&UnitPointer->Tribe_Combat.orig_pierce_armor);
                    if (GenieVersion >= genie::GV_AoKE3)
                    {
                        Units_RearAttackModifier->prepend(&UnitPointer->Tribe_Combat.rear_attack_modifier);
                        Units_FlankAttackModifier->prepend(&UnitPointer->Tribe_Combat.flank_attack_modifier);
                        Units_CreatableType->prepend(&UnitPointer->Tribe_Combat.tribe_unit_type);
                        Units_MissileCount->prepend(&UnitPointer->Tribe_Combat.volley_fire_amount);
                        Units_MissileDuplicationCount->prepend(&UnitPointer->Tribe_Combat.max_attacks_in_volley);
                        for (size_t loop = 0; loop < 3; ++loop)
                        {
                            Units_AttackMissileDuplicationSpawning[loop]->prepend(
                                &UnitPointer->Tribe_Combat.volley_spread[loop]);
                        }
                        Units_AttackMissileDuplicationUnit->prepend(&UnitPointer->Tribe_Combat.volley_missile_id);
                        if (CopyGraphics || vecCiv == 0)
                        {
                            Units_ChargingGraphic->prepend(&UnitPointer->Tribe_Combat.special_attack_sprite_id);
                        }
                        Units_ChargingMode->prepend(&UnitPointer->Tribe_Combat.special_attack_flag);
                        if (GenieVersion >= genie::GV_AoKB)
                        {
                            Units_HeroMode->prepend(&UnitPointer->Tribe_Combat.hero_flag);
                            if (CopyGraphics || vecCiv == 0)
                            {
                                Units_GarrisonGraphic->prepend(&UnitPointer->Tribe_Combat.garrison_sprite);
                                if (GenieVersion >= genie::GV_C2 && GenieVersion <= genie::GV_LatestDE2)
                                {
                                    Units_SpawningGraphic->prepend(&UnitPointer->Tribe_Combat.SpawningGraphic);
                                    Units_UpgradeGraphic->prepend(&UnitPointer->Tribe_Combat.UpgradeGraphic);
                                    Units_HeroGlowGraphic->prepend(&UnitPointer->Tribe_Combat.HeroGlowGraphic);
                                    Units_IdleAttackGraphic->prepend(&UnitPointer->Tribe_Combat.IdleAttackGraphic);
                                }
                            }
                            if (GenieVersion >= genie::GV_C2 && GenieVersion <= genie::GV_LatestDE2)
                            {
                                Units_MaxCharge->prepend(&UnitPointer->Tribe_Combat.MaxCharge);
                                Units_RechargeRate->prepend(&UnitPointer->Tribe_Combat.RechargeRate);
                                Units_ChargeEvent->prepend(&UnitPointer->Tribe_Combat.ChargeEvent);
                                Units_ChargeType->prepend(&UnitPointer->Tribe_Combat.ChargeType);
                                Units_ChargeTarget->prepend(&UnitPointer->Tribe_Combat.ChargeTarget);
                                Units_ChargeProjectileUnit->prepend(&UnitPointer->Tribe_Combat.ChargeProjectileUnit);
                                Units_AttackPriority->prepend(&UnitPointer->Tribe_Combat.AttackPriority);
                                Units_InvulnerabilityLevel->prepend(&UnitPointer->Tribe_Combat.InvulnerabilityLevel);
                                Units_ButtonIconID->prepend(&UnitPointer->Tribe_Combat.ButtonIconID);
                                Units_ButtonShortTooltipID->prepend(&UnitPointer->Tribe_Combat.ButtonShortTooltipID);
                                Units_ButtonExtendedTooltipID->prepend(&UnitPointer->Tribe_Combat.ButtonExtendedTooltipID);
                                Units_ButtonHotkeyAction->prepend(&UnitPointer->Tribe_Combat.ButtonHotkeyAction);
                                Units_MinConversionTimeMod->prepend(&UnitPointer->Tribe_Combat.MinConversionTimeMod);
                                Units_MaxConversionTimeMod->prepend(&UnitPointer->Tribe_Combat.MaxConversionTimeMod);
                                Units_ConversionChanceMod->prepend(&UnitPointer->Tribe_Combat.ConversionChanceMod);
                            }
                        }
                    }
                }
                case 60:
                case 50:
                {
                    Units_BaseArmor->prepend(&UnitPointer->Combat.base_armor);
                    Units_DefenseTerrainBonus->prepend(&UnitPointer->Combat.defense_terrain_bonus);
                    Units_MaxRange->prepend(&UnitPointer->Combat.weapon_range);
                    Units_BlastWidth->prepend(&UnitPointer->Combat.area_effect_range);
                    Units_ReloadTime->prepend(&UnitPointer->Combat.speed_of_attack);
                    Units_ProjectileUnitID->prepend(&UnitPointer->Combat.missile_id);
                    Units_AccuracyPercent->prepend(&UnitPointer->Combat.base_hit_chance);
                    Units_TowerMode->prepend(&UnitPointer->Combat.break_off_combat);
                    Units_Delay->prepend(&UnitPointer->Combat.fire_missile_at_frame);
                    for (size_t loop = 0; loop < 3; ++loop)
                    {
                        Units_GraphicDisplacement[loop]->prepend(&UnitPointer->Combat.weapon_offset[loop]);
                    }
                    Units_BlastAttackLevel->prepend(&UnitPointer->Combat.area_effect_level);
                    Units_MinRange->prepend(&UnitPointer->Combat.minimum_weapon_range);
                    if (CopyGraphics || vecCiv == 0)
                    {
                        Units_AttackGraphic->prepend(&UnitPointer->Combat.fight_sprite);
                    }
                    Units_DisplayedMeleeArmour->prepend(&UnitPointer->Combat.orig_armor);
                    Units_DisplayedAttack->prepend(&UnitPointer->Combat.orig_weapon);
                    Units_DisplayedRange->prepend(&UnitPointer->Combat.orig_weapon_range);
                    Units_DisplayedReloadTime->prepend(&UnitPointer->Combat.orig_speed_of_attack);
                    if (GenieVersion >= genie::GV_AoKB)
                    {
                        Units_AccuracyDispersion->prepend(&UnitPointer->Combat.missed_missile_spread);
                        if (GenieVersion >= genie::GV_C2 && GenieVersion <= genie::GV_LatestDE2)
                        {
                            Units_BonusDamageResistance->prepend(&UnitPointer->Combat.BonusDamageResistance);
                            Units_BlastDamage->prepend(&UnitPointer->Combat.BlastDamage);
                            Units_FriendlyFireDamage->prepend(&UnitPointer->Combat.FriendlyFireDamage);
                            Units_DamageReflection->prepend(&UnitPointer->Combat.DamageReflection);
                            Units_InterruptFrame->prepend(&UnitPointer->Combat.InterruptFrame);
                            Units_GarrisonFirepower->prepend(&UnitPointer->Combat.GarrisonFirepower);
                            Units_AttackGraphic2->prepend(&UnitPointer->Combat.AttackGraphic2);
                        }
                    }
                }
                case 40:
                {
                    Units_DefaultTaskID->prepend(&UnitPointer->Action.default_task);
                    Units_SearchRadius->prepend(&UnitPointer->Action.search_radius);
                    Units_WorkRate->prepend(&UnitPointer->Action.work_rate);
                    Units_TaskSwapGroup->prepend(&UnitPointer->Action.task_by_group);
                    Units_AttackSound->prepend(&UnitPointer->Action.command_sound);
                    Units_MoveSound->prepend(&UnitPointer->Action.move_sound);
                    Units_RunPattern->prepend(&UnitPointer->Action.run_pattern);
                    if (GenieVersion >= genie::GV_C2 && GenieVersion <= genie::GV_LatestDE2)
                    {
                        Units_WwiseAttackSound->prepend(&UnitPointer->Action.WwiseAttackSoundID);
                        Units_WwiseMoveSound->prepend(&UnitPointer->Action.WwiseMoveSoundID);
                    }
                }
                case 30:
                {
                    if (CopyGraphics || vecCiv == 0)
                    {
                        Units_WalkingGraphic[0]->prepend(&UnitPointer->Moving.move_sprite);
                        Units_WalkingGraphic[1]->prepend(&UnitPointer->Moving.run_sprite);
                    }
                    Units_RotationSpeed->prepend(&UnitPointer->Moving.turn_speed);
                    Units_SizeClass->prepend(&UnitPointer->Moving.size_class);
                    Units_TrackingUnit->prepend(&UnitPointer->Moving.obj_trail_id);
                    Units_TrackingUnitMode->prepend(&UnitPointer->Moving.obj_trail_options);
                    Units_TrackingUnitDensity->prepend(&UnitPointer->Moving.obj_trail_spacing);
                    Units_MoveAlgorithm->prepend(&UnitPointer->Moving.move_algorithem);
                    if (GenieVersion >= genie::GV_AoKB)
                    {
                        Units_RotationAngles[0]->prepend(&UnitPointer->Moving.mTurnRadius);
                        Units_RotationAngles[1]->prepend(&UnitPointer->Moving.mTurnRadiusSpeed);
                        Units_RotationAngles[2]->prepend(&UnitPointer->Moving.mMaximumYawPerSecondMoving);
                        Units_RotationAngles[3]->prepend(&UnitPointer->Moving.mStationaryYawRevolutionTime);
                        Units_RotationAngles[4]->prepend(&UnitPointer->Moving.mMaximumYawPerSecondStationary);
                        if (GenieVersion >= genie::GV_C2 && GenieVersion <= genie::GV_LatestDE2)
                        {
                            Units_MinCollisionSizeMultiplier->prepend(
                                &UnitPointer->Moving.MinCollisionSizeMultiplier);
                        }
                    }
                }
                case 25:
                case 20:
                {
                    Units_Speed->prepend(&UnitPointer->speed);
                }
                case 90:
                case 15:
                case 10:
                {
                    Units_Type->prepend(&UnitPointer->master_type);
                    Units_ID1->prepend(&UnitPointer->id);
                    Units_LanguageDLLName->prepend(&UnitPointer->string_id);
                    Units_LanguageDLLCreation->prepend(&UnitPointer->string_id2);
                    Units_Class->prepend(&UnitPointer->object_group);
                    if (CopyGraphics || vecCiv == 0)
                    {
                        Units_StandingGraphic[0]->prepend(&UnitPointer->sprite.first);
                        Units_DyingGraphic[0]->prepend(&UnitPointer->death_sprite);
                        Units_DyingGraphic[1]->prepend(&UnitPointer->undead_sprite);
                        Units_IconID->prepend(&UnitPointer->button_pict);
                        Units_Portrait->prepend(&UnitPointer->portrait_pict);
                    }
                    Units_UndeadMode->prepend(&UnitPointer->undead_flag);
                    Units_HitPoints->prepend(&UnitPointer->hp);
                    Units_LineOfSight->prepend(&UnitPointer->los);
                    Units_GarrisonCapacity->prepend(&UnitPointer->obj_max);
                    Units_SizeRadius[0]->prepend(&UnitPointer->radius.x);
                    Units_SizeRadius[1]->prepend(&UnitPointer->radius.y);
                    Units_SizeRadius[2]->prepend(&UnitPointer->radius.z);
                    Units_TrainSound->prepend(&UnitPointer->created_sound);
                    Units_DeadUnitID->prepend(&UnitPointer->death_spawn_obj_id);
                    Units_SortNumber->prepend(&UnitPointer->sort_number);
                    Units_CanBeBuiltOn->prepend(&UnitPointer->can_be_built_on);
                    Units_HideInEditor->prepend(&UnitPointer->hide_in_scenario_editor);
                    Units_PlacementSideTerrain[0]->prepend(&UnitPointer->tile_req.first);
                    Units_PlacementSideTerrain[1]->prepend(&UnitPointer->tile_req.second);
                    Units_PlacementTerrain[0]->prepend(&UnitPointer->center_tile_req.first);
                    Units_PlacementTerrain[1]->prepend(&UnitPointer->center_tile_req.second);
                    Units_ClearanceSize[0]->prepend(&UnitPointer->construction_radius.first);
                    Units_ClearanceSize[1]->prepend(&UnitPointer->construction_radius.second);
                    Units_HillMode->prepend(&UnitPointer->elevation_flag);
                    Units_FogVisibility->prepend(&UnitPointer->fog_flag);
                    Units_TerrainRestriction->prepend(&UnitPointer->terrain);
                    Units_FlyMode->prepend(&UnitPointer->movement_type);
                    Units_ResourceCapacity->prepend(&UnitPointer->attribute_max_amount);
                    Units_ResourceDecay->prepend(&UnitPointer->attribute_rot);
                    Units_BlastDefenseLevel->prepend(&UnitPointer->area_effect_object_level);
                    Units_CombatLevel->prepend(&UnitPointer->combat_level);
                    Units_InteractionMode->prepend(&UnitPointer->select_level);
                    Units_MinimapMode->prepend(&UnitPointer->map_draw_level);
                    Units_SelectionEffect->prepend(&UnitPointer->draw_flag);
                    Units_EditorSelectionColour->prepend(&UnitPointer->draw_color);
                    Units_Enabled->prepend(&UnitPointer->available);
                    Units_InterfaceKind->prepend(&UnitPointer->unit_level);
                    Units_MultipleAttributeMode->prepend(&UnitPointer->multiple_attribute_mod);
                    Units_MinimapColor->prepend(&UnitPointer->map_color);
                    Units_LanguageDLLHelp->prepend(&UnitPointer->help_string_id);
                    Units_LanguageDLLHotKeyText->prepend(&UnitPointer->help_page_id);
                    Units_Recyclable->prepend(&UnitPointer->recyclable);
                    Units_TrackAsResource->prepend(&UnitPointer->track_as_resource);
                    Units_CreateDoppelgangerOnDeath->prepend(&UnitPointer->create_doppleganger_on_death);
                    Units_ResourceGroup->prepend(&UnitPointer->resource_group);
                    Units_SelectionRadius[0]->prepend(&UnitPointer->outline_radius.x);
                    Units_SelectionRadius[1]->prepend(&UnitPointer->outline_radius.y);
                    Units_SelectionRadius[2]->prepend(&UnitPointer->outline_radius.z);
                    Units_SelectionSound->prepend(&UnitPointer->selected_sound);
                    Units_DyingSound->prepend(&UnitPointer->death_sound);
                    Units_AttackReaction->prepend(&UnitPointer->attack_reaction);
                    Units_ConvertTerrain->prepend(&UnitPointer->convert_terrain_flag);
                    Units_Name->prepend(&UnitPointer->name);
                    Units_CopyID->prepend(&UnitPointer->copy_id);
                    for (size_t loop = 0; loop < 3; ++loop)
                    {
                        ResourceStorage_Type[loop]->prepend(&UnitPointer->attribute_held[loop].type);
                        ResourceStorage_Amount[loop]->prepend(&UnitPointer->attribute_held[loop].amount);
                        ResourceStorage_Mode[loop]->prepend(&UnitPointer->attribute_held[loop].flag);
                    }
                    if (GenieVersion >= genie::GV_AoKE3)
                    {
                        Units_DamageSound->prepend(&UnitPointer->damage_sound);
                        Units_OcclusionMode->prepend(&UnitPointer->occlusion_flag);
                        if (GenieVersion >= genie::GV_AoKA)
                        {
                            Units_BaseID->prepend(&UnitPointer->base_id);
                            if (GenieVersion >= genie::GV_AoKB)
                            {
                                if (CopyGraphics || vecCiv == 0)
                                {
                                    Units_StandingGraphic[1]->prepend(&UnitPointer->sprite.second);
                                }
                                if (GenieVersion >= genie::GV_AoK)
                                {
                                    Units_Disabled->prepend(&UnitPointer->disabled);
                                    if (GenieVersion >= genie::GV_TC)
                                    {
                                        Units_Trait->prepend(&UnitPointer->object_flags);
                                        Units_Civ->prepend(&UnitPointer->Civilization);
                                        Units_Nothing->prepend(&UnitPointer->Nothing);
                                        if (GenieVersion >= genie::GV_C2 && GenieVersion <= genie::GV_LatestDE2)
                                        {
                                            Units_WwiseTrainSound->prepend(&UnitPointer->WwiseTrainSoundID);
                                            Units_WwiseDamageSound->prepend(&UnitPointer->WwiseDamageSoundID);
                                            Units_WwiseSelectionSound->prepend(&UnitPointer->WwiseSelectionSoundID);
                                            Units_WwiseDyingSound->prepend(&UnitPointer->WwiseDyingSoundID);
                                            Units_BloodUnitID->prepend(&UnitPointer->BloodUnitID);
                                        }
                                        else if (GenieVersion >= genie::GV_SWGB)
                                        {
                                            Units_Name2->prepend(&UnitPointer->Name2);
                                            Units_Unitline->prepend(&UnitPointer->Unitline);
                                            Units_MinTechLevel->prepend(&UnitPointer->MinTechLevel);
                                        }
                                    }
                                }
                            }
                        OBSTRUCTIONS:
                            Units_ObstructionType->prepend(&UnitPointer->obstruction_type);
                            Units_ObstructionClass->prepend(&UnitPointer->obstruction_class);
                        }
                    }
                    else if (GenieVersion >= genie::GV_Tapsa && GenieVersion <= genie::GV_LatestTap)
                    {
                        Units_BloodUnitID->prepend(&UnitPointer->BloodUnitID);
                        Units_TelemetryID->prepend(&UnitPointer->TelemetryID);
                        goto OBSTRUCTIONS;
                    }
                }
            }
            if (unitType == 60)
            {
                Units_ProjectileType->prepend(&UnitPointer->Missile.missile_type);
                Units_SmartMode->prepend(&UnitPointer->Missile.targetting_type);
                Units_HitMode->prepend(&UnitPointer->Missile.missile_hit_info);
                Units_VanishMode->prepend(&UnitPointer->Missile.missile_die_info);
                Units_AreaEffectSpecials->prepend(&UnitPointer->Missile.area_effect_specials);
                Units_ProjectileArc->prepend(&UnitPointer->Missile.ballistics_ratio);
            }
        }
    }
    SetStatusText(std::format("Civilization: {}    Selections: {}    Selected unit: {}", UnitCivID, selections,
                      selections > 0 ? UnitIDs.front() : -1),
        0);

    bool showUnitData = -1 != unitType;
    switch (unitType)
    {
        case 10: Units_Type_ComboBox->SetSelection(1); break;
        case 15: Units_Type_ComboBox->SetSelection(2); break;
        case 20: Units_Type_ComboBox->SetSelection(3); break;
        case 25: Units_Type_ComboBox->SetSelection(4); break;
        case 30: Units_Type_ComboBox->SetSelection(5); break;
        case 40: Units_Type_ComboBox->SetSelection(6); break;
        case 50: Units_Type_ComboBox->SetSelection(7); break;
        case 60: Units_Type_ComboBox->SetSelection(8); break;
        case 70: Units_Type_ComboBox->SetSelection(9); break;
        case 80: Units_Type_ComboBox->SetSelection(10); break;
        case 90: Units_Type_ComboBox->SetSelection(11); break;
        default: Units_Type_ComboBox->SetSelection(0);
    }
    Units_DLL_LanguageName->index = Units_DLL_LanguageHelp->index = 5000;
    Units_DLL_LanguageCreation->index = Units_DLL_LanguageHKText->index = 6000;
    Units_DLL_HotKey4->index = 16000;
    if (UnitPointer)
    {
        if (70 >= unitType)
        {
            if (GenieVersion >= genie::GV_C2 && GenieVersion <= genie::GV_LatestDE2)
            {
                Units_ChargeTarget_CheckBox[0]->SetValue(UnitPointer->Tribe_Combat.ChargeTarget & 0x01);
                Units_ChargeTarget_CheckBox[1]->SetValue(UnitPointer->Tribe_Combat.ChargeTarget & 0x02);
                Units_ChargeTarget_CheckBox[2]->SetValue(UnitPointer->Tribe_Combat.ChargeTarget & 0x04);
                Units_ChargeTarget_CheckBox[3]->SetValue(UnitPointer->Tribe_Combat.ChargeTarget & 0x08);
                Units_ChargeTarget_CheckBox[4]->SetValue(UnitPointer->Tribe_Combat.ChargeTarget & 0x10);
                Units_ChargeTarget_CheckBox[5]->SetValue(UnitPointer->Tribe_Combat.ChargeTarget & 0x20);
                Units_ChargeTarget_CheckBox[6]->SetValue(UnitPointer->Tribe_Combat.ChargeTarget & 0x40);
                Units_ChargeTarget_CheckBox[7]->SetValue(UnitPointer->Tribe_Combat.ChargeTarget & 0x80);
                Units_ChargeTarget_CheckBox[8]->SetValue(UnitPointer->Tribe_Combat.ChargeTarget & 0x100);
            }
            if (80 == unitType)
            {
                if (GenieVersion >= genie::GV_AoKA)
                {
                    Units_GarrisonType_CheckBox[0]->SetValue(UnitPointer->Tribe_Building.garrison_units & 0x01);
                    Units_GarrisonType_CheckBox[1]->SetValue(UnitPointer->Tribe_Building.garrison_units & 0x02);
                    Units_GarrisonType_CheckBox[2]->SetValue(UnitPointer->Tribe_Building.garrison_units & 0x04);
                    Units_GarrisonType_CheckBox[3]->SetValue(UnitPointer->Tribe_Building.garrison_units & 0x08);
                    Units_GarrisonType_CheckBox[4]->SetValue(UnitPointer->Tribe_Building.garrison_units & 0x10);
                    Units_GarrisonType_CheckBox[5]->SetValue(UnitPointer->Tribe_Building.garrison_units & 0x20);
                    Units_GarrisonType_CheckBox[6]->SetValue(UnitPointer->Tribe_Building.garrison_units & 0x40);
                    Units_GarrisonType_CheckBox[7]->SetValue(UnitPointer->Tribe_Building.garrison_units & 0x80);
                }
            }
        }
        Units_DLL_LanguageName->index = UnitPointer->string_id;
        Units_DLL_LanguageCreation->index = UnitPointer->string_id2;
        if (GenieVersion >= genie::GV_AoKA)
        {
            Units_DLL_LanguageHelp->index = UnitPointer->help_string_id - 79000;
            Units_DLL_LanguageHKText->index = UnitPointer->help_page_id - 140000;
            if (GenieVersion >= genie::GV_TC)
            {
                Units_Trait_CheckBox[0]->SetValue(UnitPointer->object_flags & 0x01);
                Units_Trait_CheckBox[1]->SetValue(UnitPointer->object_flags & 0x02);
                Units_Trait_CheckBox[2]->SetValue(UnitPointer->object_flags & 0x04);
                Units_Trait_CheckBox[3]->SetValue(UnitPointer->object_flags & 0x08);
                Units_Trait_CheckBox[4]->SetValue(UnitPointer->object_flags & 0x10);
                Units_Trait_CheckBox[5]->SetValue(UnitPointer->object_flags & 0x20);
                Units_Trait_CheckBox[6]->SetValue(UnitPointer->object_flags & 0x40);
                Units_Trait_CheckBox[7]->SetValue(UnitPointer->object_flags & 0x80);
            }
        }
        else
        {
            Units_DLL_LanguageHelp->index = (uint16_t)UnitPointer->help_string_id;
            Units_DLL_LanguageHKText->index = (uint16_t)UnitPointer->help_page_id;
        }
        Units_DLL_HotKey4->index = UnitPointer->Tribe_Combat.TrainLocations.front().hotkey_id;
        if (GenieVersion >= genie::GV_AoKB)
        {
            std::string newLabel = " ( ";
            constexpr float RadToDeg = 57.2957802f;

            auto AppendAngle = [&](int degrees)
            {
                newLabel += (degrees == 0x80000000) ? "max° " : std::format("{}° ", degrees);
            };

            AppendAngle(static_cast<int>(UnitPointer->Moving.mTurnRadius * RadToDeg));
            AppendAngle(static_cast<int>(UnitPointer->Moving.mTurnRadiusSpeed * RadToDeg));
            AppendAngle(static_cast<int>(UnitPointer->Moving.mMaximumYawPerSecondMoving * RadToDeg));
            AppendAngle(static_cast<int>(UnitPointer->Moving.mStationaryYawRevolutionTime * RadToDeg));
            AppendAngle(static_cast<int>(UnitPointer->Moving.mMaximumYawPerSecondStationary * RadToDeg));

            Units_RotationAngles_Text->SetLabel(Units_RotationAngles_Label + newLabel + ")");
        }
        visibleUnitCiv->SetLabel(dataset->master_players[UnitCivID].name);
        if (!palettes.empty() && !palettes.front().empty())
        {
            genie::Color minimap = palettes.front()[(uint8_t)UnitPointer->map_color];
            genie::Color editorSel = palettes.front()[(uint8_t)UnitPointer->draw_color];
            setForeAndBackColors(Units_MinimapColor, wxColour(minimap.r, minimap.g, minimap.b));
            setForeAndBackColors(Units_EditorSelectionColour, wxColour(editorSel.r, editorSel.g, editorSel.b));
        }
        if (UnitPointer->master_type == 80 &&
            (GenieVersion < genie::GV_SWGB ? UnitPointer->object_group != 51 && UnitPointer->object_group != 54
                                           : UnitPointer->object_group != 34 && UnitPointer->object_group != 36))
        {
            int set0 = 50704;
            if (GenieVersion >= genie::GV_CC)
            {
                set0 = swgbOffsets.icon_bldg;
            }
            iconSLP.slpID = set0 + dataset->master_players[UnitCivID].culture;
        }
        else if (GenieVersion >= genie::GV_CC)
        {
            iconSLP.slpID = swgbOffsets.icon_unit + dataset->master_players[UnitCivID].culture;
        }
        else if (GenieVersion == genie::GV_SWGB)
        {
            iconSLP.slpID = 50733 + dataset->master_players[UnitCivID].culture;
        }
        else
        {
            iconSLP.slpID = 50730;
        }
        iconSLP.frameID = UnitPointer->button_pict + UnitPointer->Tribe_Building.building_facet; // frame
        museum.datID = loadChosenGraphic(UnitIDs.front());
        museum.reload();
    }
    else
    {
        visibleUnitCiv->SetLabel("None");
        iconSLP.slpID = museum.datID = -1;
    }
    Units_DLL_LanguageName->ChangeValue(GetLocalizedString(Units_DLL_LanguageName->index, 64));
    Units_DLL_LanguageCreation->ChangeValue(GetLocalizedString(Units_DLL_LanguageCreation->index, 64));
    Units_DLL_LanguageHelp->ChangeValue(GetLocalizedString(Units_DLL_LanguageHelp->index, 512));
    Units_LanguageDLLConverter[0]->ChangeValue(std::to_string(Units_DLL_LanguageHelp->index));
    Units_DLL_LanguageHKText->ChangeValue(GetLocalizedString(Units_DLL_LanguageHKText->index, 64));
    Units_LanguageDLLConverter[1]->ChangeValue(std::to_string(Units_DLL_LanguageHKText->index));
    Units_DLL_HotKey4->ChangeValue(GetLocalizedString(Units_DLL_HotKey4->index, 16));

    Units_Type_ComboBox->Enable(showUnitData);
    Units_DLL_LanguageName->Enable(showUnitData);
    Units_DLL_LanguageCreation->Enable(showUnitData);
    Units_DLL_LanguageHelp->Enable(showUnitData);
    Units_DLL_LanguageHKText->Enable(showUnitData);
    Units_DLL_HotKey4->Enable(showUnitData);
    Units_LanguageDLLConverter[0]->Enable(showUnitData);
    Units_LanguageDLLConverter[1]->Enable(showUnitData);

    if (selections > 0)
    {
        // Don't count disabled units anymore.
        for (size_t loop = SelectedCivs.size(); loop-- > 0;)
        {
            if (dataset->master_players[SelectedCivs[loop]].master_objects.size() <= UnitIDs.front() ||
                dataset->master_players[SelectedCivs[loop]].UnitPointers[UnitIDs.front()] == 0)
            {
                SelectedCivs.erase(SelectedCivs.begin() + loop);
            }
        }
    }
    else
    {
        SelectedCivs.clear();
    }

    ListUnitDamageGraphics();
    ListUnitAttacks();
    ListUnitArmors();

    // AoK, TC, SWGB or CC
    if (selections > 0 && GenieVersion >= genie::GV_AoK &&
        (GenieVersion < genie::GV_C15 || GenieVersion > genie::GV_LatestDE2))
    {
        genie::RGE_Task_List *UnitHeadPointer;
        for (size_t sel = selections; sel-- > 0;)
        {
            UnitHeadPointer = &dataset->tasks[UnitIDs[sel]];

            Units_Exists->prepend(&UnitHeadPointer->Exists);
        }

        Units_UnitHeads_Name->SetLabel(std::format(" {} - {}", UnitIDs.front(), GetUnitName(UnitIDs.front(), 0)));
    }
    else // AoE or RoR
    {
        Units_UnitHeads_Name->SetLabel("");
    }
    ListUnitCommands();
    ListUnitDropSites();
    ListUnitTrainLocations();

    setbearing = 1u;
    for (AGETextCtrl *box : uiGroupUnit)
    {
        box->update();
    }
    Units_ID1->refill();
    Units_CopyID->refill();
    Units_BaseID->refill();
    //  Refresh(); // Too much lag.
    Units_IconID_SLP->Refresh();
    if (slp_window)
    {
        slp_view->Refresh();
    }
}

void AGE_Frame::OnDrawIconSLP(wxPaintEvent &event)
{
    wxBufferedPaintDC dc(Units_IconID_SLP);
    dc.Clear();
    if (iconSLP.slpID == -1)
    {
        dc.DrawLabel("No unit", wxNullBitmap, wxRect(0, 0, 100, 40));
        return;
    }

    if (iconSLP.frameID == -1)
    {
        dc.DrawLabel("No pict", wxNullBitmap, wxRect(0, 0, 100, 40));
        return;
    }

    if (UseDRS && LoadSLP(&iconSLP))
    {
        FrameToBitmap(&iconSLP);
    }

    if (iconSLP.bitmap.IsOk())
    {
        dc.DrawBitmap(iconSLP.bitmap, 0, 0, true);
    }
    else
    {
        dc.DrawLabel("!SLP/frame " + FormatInt(iconSLP.slpID), wxNullBitmap, wxRect(0, 0, 100, 40));
    }
}

int AGE_Frame::loadChosenGraphic(unsigned int unitID)
{
    genie::RGE_Master_Static_Object *unit = &dataset->master_players[UnitCivID].master_objects[unitID];
    if (slp_unit_actions->GetSelection() && CommandIDs.size())
    {
        genie::RGE_Task *action = 0;
        if (GenieVersion >= genie::GV_AoK && (GenieVersion < genie::GV_C15 || GenieVersion > genie::GV_LatestDE2))
        {
            if (CommandIDs.front() < dataset->tasks[unitID].list.size())
            {
                action = &dataset->tasks[unitID].list[CommandIDs.front()];
            }
        }
        else
        {
            if (CommandIDs.front() < unit->Action.tasks.size())
            {
                action = &unit->Action.tasks[CommandIDs.front()];
            }
        }

        if (!action)
        {
            goto CHOOSE_NORMAL;
        }
        int graphicID;
        switch (slp_unit_actions->GetSelection())
        {
            case 1:  graphicID = action->move_sprite; break;
            case 2:  graphicID = action->work_sprite; break;
            case 3:  graphicID = action->work_sprite2; break;
            case 4:  graphicID = action->carry_sprite; break;
            default: goto CHOOSE_NORMAL;
        }

        if (graphicID != -1 && GenieVersion >= genie::GV_SWGB && unit->object_group == 58)
        {
            graphicID += dataset->master_players[UnitCivID].culture;
        }
        return graphicID;
    }
CHOOSE_NORMAL:
    switch (slp_radio->GetSelection())
    {
        case 0:  return unit->sprite.first;
        case 1:  return unit->sprite.second;
        case 2:  return unit->death_sprite;
        case 3:  return unit->undead_sprite;
        case 4:  return unit->Moving.move_sprite;
        case 5:  return unit->Moving.run_sprite;
        case 6:  return unit->Tribe_Building.construction_sprite;
        case 7:  return unit->Combat.fight_sprite;
        default: return -1;
    }
}

void AGE_Frame::AddAnnexAndStackGraphics(unsigned int unitID, int offsetX, int offsetY, int apply)
{
    if (unitID >= dataset->master_players[UnitCivID].master_objects.size())
    {
        return;
    }
    unsigned unitGraphic = static_cast<unsigned>(-1);
    switch (apply)
    {
        case 0: unitGraphic = loadChosenGraphic(unitID); break;
        case 1:
            if (DamageGraphicIDs.size() &&
                DamageGraphicIDs.front() < dataset->master_players[UnitCivID].master_objects[unitID].damage_sprites.size())
            {
                unitGraphic = dataset->master_players[UnitCivID].master_objects[unitID].damage_sprites[DamageGraphicIDs.front()].sprite;
                if (dataset->master_players[UnitCivID].master_objects[unitID].damage_sprites[DamageGraphicIDs.front()].flag == 2)
                {
                    museum.deltas.clear();
                }
                break;
            }
            else
            {
                return;
            }
        case 2: unitGraphic = dataset->master_players[UnitCivID].master_objects[unitID].Tribe_Building.snow_sprite; break;
        case 3: unitGraphic = dataset->master_players[UnitCivID].master_objects[unitID].Tribe_Combat.garrison_sprite; break;
    }

    if (unitGraphic >= dataset->sprites.size())
    {
        return;
    }
    AGE_SLP baseSLP;
    bool has_base = initArt(baseSLP, unitGraphic);
    if (has_base)
    {
        museum.angles = std::max(museum.angles, baseSLP.angles);
    }

    if (dataset->sprites[unitGraphic].draw_list.size())
    {
        for (genie::RGE_Picture_List const &delta : dataset->sprites[unitGraphic].draw_list)
        {
            AGE_SLP art;
            if (delta.picture_num < dataset->sprites.size())
            {
                if (initArt(art, delta.picture_num))
                {
                    museum.angles = std::max(museum.angles, art.angles);
                }
                else
                {
                    continue;
                }
            }
            else if (has_base)
            {
                initArt(art, unitGraphic);
            }
            else
            {
                continue;
            }
            art.xdelta = delta.offset_x + offsetX;
            art.ydelta = delta.offset_y + offsetY;
            SetDisplayBearings(art, delta);
            museum.deltas.emplace(std::move(std::make_pair(offsetY, std::move(art))));
        }
    }
    else if (has_base)
    {
        baseSLP.xdelta = offsetX;
        baseSLP.ydelta = offsetY;
        museum.deltas.emplace(std::move(std::make_pair(offsetY, std::move(baseSLP))));
    }
}

void AGE_Frame::CalcAnnexCoords(const genie::unit::BuildingAnnex *annex)
{
    float offsetX = dataset->map.tile_half_width * (annex->Misplacement.first + annex->Misplacement.second);
    float offsetY = dataset->map.tile_half_height * (-annex->Misplacement.first + annex->Misplacement.second);
    AddAnnexAndStackGraphics(annex->linked_id, offsetX, offsetY);
}

void AGE_Frame::OnAutoCopy(wxCommandEvent &event)
{
    if (event.GetId() == Units_AutoCopy->GetId())
    {
        AutoCopy = event.IsChecked();
        Units_CopyTo->Enable(!AutoCopy);
    }
    else if (event.GetId() == Units_CopyGraphics->GetId())
    {
        CopyGraphics = event.IsChecked();
    }
    else if (event.GetId() == Units_SelectAll->GetId())
    {
        for (size_t loop = 0; loop < dataset->master_players.size(); ++loop)
        {
            Units_CivBoxes[loop]->SetValue(true);
        }
    }
    else if (event.GetId() == Units_SelectClear->GetId())
    {
        for (size_t loop = 0; loop < dataset->master_players.size(); ++loop)
        {
            Units_CivBoxes[loop]->SetValue(false);
        }
    }
    else if (event.GetId() == Units_GraphicSet->GetId())
    {
        short Selection = Units_GraphicSet->GetSelection();
        for (size_t loop = 0; loop < dataset->master_players.size(); ++loop)
        {
            if ((short)dataset->master_players[loop].culture == Selection)
            {
                Units_CivBoxes[loop]->SetValue(true);
            }
            else
            {
                Units_CivBoxes[loop]->SetValue(false);
            }
        }
    }
    if (dataset)
    {
        // This ensures that proper data pointers are assigned to editing boxes.
        wxCommandEvent e;
        OnUnitSelect(e);
    }
}

void AGE_Frame::UnitsGraphicsCopy(GraphicCopies &store, short civ, short unit)
{
    store.IconID = dataset->master_players[civ].master_objects[unit].button_pict; // This probably shouldn't be here.
    store.StandingGraphic = dataset->master_players[civ].master_objects[unit].sprite;
    store.DyingGraphic = dataset->master_players[civ].master_objects[unit].death_sprite;
    store.UndeadGraphic = dataset->master_players[civ].master_objects[unit].undead_sprite;
    store.DamageGraphics = dataset->master_players[civ].master_objects[unit].damage_sprites;
    switch ((short)dataset->master_players[civ].master_objects[unit].master_type)
    {
        case 80:
            store.ConstructionGraphicID = dataset->master_players[civ].master_objects[unit].Tribe_Building.construction_sprite;
            store.SnowGraphicID = dataset->master_players[civ].master_objects[unit].Tribe_Building.snow_sprite;
            store.DestructionGraphicID = dataset->master_players[civ].master_objects[unit].Tribe_Building.DestructionGraphicID;
            store.DestructionRubbleGraphicID = dataset->master_players[civ].master_objects[unit].Tribe_Building.DestructionRubbleGraphicID;
            store.ResearchingGraphic = dataset->master_players[civ].master_objects[unit].Tribe_Building.ResearchingGraphic;
            store.ResearchCompletedGraphic = dataset->master_players[civ].master_objects[unit].Tribe_Building.ResearchCompletedGraphic;
        case 70:
            store.GarrisonGraphic = dataset->master_players[civ].master_objects[unit].Tribe_Combat.garrison_sprite;
            store.SpecialGraphic = dataset->master_players[civ].master_objects[unit].Tribe_Combat.special_attack_sprite_id;
            store.SpawningGraphic = dataset->master_players[civ].master_objects[unit].Tribe_Combat.SpawningGraphic;
            store.UpgradeGraphic = dataset->master_players[civ].master_objects[unit].Tribe_Combat.UpgradeGraphic;
            store.HeroGlowGraphic = dataset->master_players[civ].master_objects[unit].Tribe_Combat.HeroGlowGraphic;
            store.IdleAttackGraphic = dataset->master_players[civ].master_objects[unit].Tribe_Combat.IdleAttackGraphic;
        case 60:
        case 50:
            store.AttackGraphic = dataset->master_players[civ].master_objects[unit].Combat.fight_sprite;
            store.AttackGraphic2 = dataset->master_players[civ].master_objects[unit].Combat.AttackGraphic2;
        case 40:
        case 30:
            store.WalkingGraphic = dataset->master_players[civ].master_objects[unit].Moving.move_sprite;
            store.RunningGraphic = dataset->master_players[civ].master_objects[unit].Moving.run_sprite;
    }
}

short AGE_Frame::CorrectID(bool OneOnOne, size_t loop)
{
    return OneOnOne ? UnitIDs[loop] : UnitIDs.front() + loop;
}

void AGE_Frame::PasteUnits(bool OneOnOne)
{
    // The civ amount of copy data must be set on copying!
    // Otherwise having more than one window open with different civ count creates problems!
    short CivCount = dataset->master_players.size();
    short FillingCiv = (copies.Dat.UnitExists.size() > 1) ? 1 : 0;
    copies.Dat.UnitExists.resize(CivCount, copies.Dat.UnitExists[FillingCiv]);
    if (copies.Dat.AllCivs & 0x01) // Paste from all civs to all civs.
    {
        copies.Dat.UnitCopies.resize(CivCount, copies.Dat.UnitCopies[FillingCiv]);
        for (short civ = 0; civ < CivCount; ++civ)
        {
            for (size_t loop = 0; loop < copies.Dat.UnitCopies.front().size(); ++loop) // selections
            {
                copies.Dat.UnitCopies[civ][loop].setGameVersion(GenieVersion);
                dataset->master_players[civ].master_objects[CorrectID(OneOnOne, loop)] = copies.Dat.UnitCopies[civ][loop];
            }
        }
    }
    else
    {
        if (AutoCopy) // Paste from one civ to selected civs.
        {
            copies.Dat.UnitGraphics.resize(CivCount, copies.Dat.UnitGraphics[FillingCiv]);
            for (short civ = 0; civ < CivCount; ++civ)
            {
                if (Units_CivBoxes[civ]->IsChecked())
                {
                    for (size_t loop = 0; loop < copies.Dat.UnitCopies.front().size(); ++loop)
                    {
                        copies.Dat.UnitCopies.front()[loop].setGameVersion(GenieVersion);
                        dataset->master_players[civ].master_objects[CorrectID(OneOnOne, loop)] = copies.Dat.UnitCopies.front()[loop];
                        if (!CopyGraphics)
                        { // Let's paste graphics separately.
                            UnitsGraphicsPaste(copies.Dat.UnitGraphics[civ][loop], civ, CorrectID(OneOnOne, loop));
                        }
                    }
                }
            }
        }
        else // Paste from one civ to another civ.
        {
            for (size_t loop = 0; loop < copies.Dat.UnitCopies.front().size(); ++loop)
            {
                copies.Dat.UnitCopies.front()[loop].setGameVersion(GenieVersion);
                dataset->master_players[UnitCivID].master_objects[CorrectID(OneOnOne, loop)] = copies.Dat.UnitCopies.front()[loop];
            }
        }
    }

    if (copies.Dat.AllCivs & 0x08) // Paste from AoE to AoK+
    {
        // Paste commands properly
        if (GenieVersion >= genie::GV_AoK && (GenieVersion < genie::GV_C15 || GenieVersion > genie::GV_LatestDE2))
        {
            if (copies.Dat.AllCivs & 0x01)
            {
                for (size_t loop = 0; loop < copies.Dat.UnitCopies.front().size(); ++loop)
                {
                    for (short civ = 0; civ < copies.Dat.UnitCopies.size(); ++civ)
                    {
                        if (copies.Dat.UnitExists[civ][loop] != 0)
                        {
                            dataset->tasks[CorrectID(OneOnOne, loop)].Exists = 1;
                            dataset->tasks[CorrectID(OneOnOne, loop)].list =
                                copies.Dat.UnitCopies[civ][loop].Action.tasks;
                            break;
                        }
                    }
                }
            }
            else
            {
                wxMessageBox("Please select All civs from the bottom!", "Ouch!");
            }
        }
    }
    else if (GenieVersion < genie::GV_AoK ||
        GenieVersion >= genie::GV_C15 && GenieVersion <= genie::GV_LatestDE2) // Paste from AoK+ to AoE
    {
        for (size_t loop = 0; loop < copies.UnitHeader.size(); ++loop)
        {
            for (short civ = 0; civ < dataset->master_players.size(); ++civ)
            {
                if (dataset->master_players[civ].UnitPointers[CorrectID(OneOnOne, loop)] != 0)
                {
                    dataset->master_players[civ].master_objects[CorrectID(OneOnOne, loop)].Action.tasks =
                        copies.UnitHeader[loop].list;
                }
            }
        }
    }
}

void AGE_Frame::UnitsGraphicsPaste(GraphicCopies &store, short civ, short unit)
{
    dataset->master_players[civ].master_objects[unit].button_pict = store.IconID;
    dataset->master_players[civ].master_objects[unit].sprite = store.StandingGraphic;
    dataset->master_players[civ].master_objects[unit].death_sprite = store.DyingGraphic;
    dataset->master_players[civ].master_objects[unit].undead_sprite = store.UndeadGraphic;
    dataset->master_players[civ].master_objects[unit].damage_sprites = store.DamageGraphics;
    switch ((short)dataset->master_players[civ].master_objects[unit].master_type)
    {
        case 80:
            dataset->master_players[civ].master_objects[unit].Tribe_Building.construction_sprite = store.ConstructionGraphicID;
            dataset->master_players[civ].master_objects[unit].Tribe_Building.snow_sprite = store.SnowGraphicID;
            dataset->master_players[civ].master_objects[unit].Tribe_Building.DestructionGraphicID = store.DestructionGraphicID;
            dataset->master_players[civ].master_objects[unit].Tribe_Building.DestructionRubbleGraphicID = store.DestructionRubbleGraphicID;
            dataset->master_players[civ].master_objects[unit].Tribe_Building.ResearchingGraphic = store.ResearchingGraphic;
            dataset->master_players[civ].master_objects[unit].Tribe_Building.ResearchCompletedGraphic = store.ResearchCompletedGraphic;
        case 70:
            dataset->master_players[civ].master_objects[unit].Tribe_Combat.garrison_sprite = store.GarrisonGraphic;
            dataset->master_players[civ].master_objects[unit].Tribe_Combat.special_attack_sprite_id = store.SpecialGraphic;
            dataset->master_players[civ].master_objects[unit].Tribe_Combat.SpawningGraphic = store.SpawningGraphic;
            dataset->master_players[civ].master_objects[unit].Tribe_Combat.UpgradeGraphic = store.UpgradeGraphic;
            dataset->master_players[civ].master_objects[unit].Tribe_Combat.HeroGlowGraphic = store.HeroGlowGraphic;
            dataset->master_players[civ].master_objects[unit].Tribe_Combat.IdleAttackGraphic = store.IdleAttackGraphic;
        case 60:
        case 50:
            dataset->master_players[civ].master_objects[unit].Combat.fight_sprite = store.AttackGraphic;
            dataset->master_players[civ].master_objects[unit].Combat.AttackGraphic2 = store.AttackGraphic2;
        case 40:
        case 30:
            dataset->master_players[civ].master_objects[unit].Moving.move_sprite = store.WalkingGraphic;
            dataset->master_players[civ].master_objects[unit].Moving.run_sprite = store.RunningGraphic;
    }
}

//  SubVectors

std::string AGE_Frame::GetUnitDamageGraphicName(int index) const
{
    return std::format("{} % - ID: {}",
        dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].damage_sprites[index].damage_percent,
        dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].damage_sprites[index].sprite);
}

void AGE_Frame::OnUnitDamageGraphicsSearch(wxCommandEvent &event)
{
    How2List = ListMode::SEARCH;
    ListUnitDamageGraphics();
}

void AGE_Frame::ListUnitDamageGraphics()
{
    InitSearch(Units_DamageGraphics_Search, Units_DamageGraphics_Search_R);

    Units_DamageGraphics_ListV->Sweep();

    if (Units_ListV->GetSelectedCount() && dataset->master_players[UnitCivID].UnitPointers[UnitIDs.front()] != 0)
    {
        Units_DamageGraphics_Add->Enable(true);
        for (size_t loop = 0; loop < dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].damage_sprites.size(); ++loop)
        {
            std::string Name = std::format("{} - {}", FormatInt(loop), GetUnitDamageGraphicName(loop));
            if (SearchMatches(Name))
            {
                Units_DamageGraphics_ListV->names.Add(Name);
                Units_DamageGraphics_ListV->indexes.push_back(loop);
            }
        }
    }
    else
    {
        Units_DamageGraphics_Add->Enable(false);
    }
    RefreshList(Units_DamageGraphics_ListV, &DamageGraphicIDs);

    wxCommandEvent e;
    OnUnitDamageGraphicSelect(e);
}

void AGE_Frame::OnUnitDamageGraphicSelect(wxCommandEvent &event)
{
    size_t selections = Units_DamageGraphics_ListV->GetSelectedCount();
    wxBusyCursor WaitCursor;
    for (AGETextCtrl *box : uiGroupUnitDmgGraphic)
    {
        box->clear();
    }

    if (selections > 0)
    {
        getSelectedItems(selections, Units_DamageGraphics_ListV, DamageGraphicIDs);
        // This and attacks/armors/commands need a lot of thinking.

        bool showWarning = false;
        wxString warning = "Damage sprite count of civs\n";
        genie::unit::RGE_Damage_Sprite_Info *DamageGraphicPointer;
        for (size_t sel = selections; sel-- > 0;)
        {
            for (short vecCiv = CopyGraphics ? SelectedCivs.size() : 1; vecCiv-- > 0;)
            {
                if (sel == 0 &&
                    dataset->master_players[SelectedCivs[vecCiv]].master_objects[UnitIDs.front()].damage_sprites.size() !=
                        dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].damage_sprites.size())
                {
                    warning.Append(std::format("{} ", SelectedCivs[vecCiv]));
                    showWarning = true;
                }
                DamageGraphicPointer =
                    &dataset->master_players[SelectedCivs[vecCiv]].master_objects[UnitIDs.front()].damage_sprites[DamageGraphicIDs[sel]];

                DamageGraphics_GraphicID->prepend(&DamageGraphicPointer->sprite);
                DamageGraphics_DamagePercent->prepend(&DamageGraphicPointer->damage_percent);
                DamageGraphics_ApplyMode->prepend(&DamageGraphicPointer->flag);
            }
        }

        if (showWarning)
        {
            warning.Append(std::format("\ndiffers from civ {}", UnitCivID));
            wxMessageBox(warning);
        }
    }

    for (AGETextCtrl *box : uiGroupUnitDmgGraphic)
    {
        box->update();
    }

    if (slp_dmg_unit->GetValue())
    {
        wxCommandEvent E;
        OnChooseGraphic(E);
    }
}

void AGE_Frame::OnUnitDamageGraphicsAdd(wxCommandEvent &event)
{
    if (!Units_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    genie::unit::RGE_Damage_Sprite_Info Temp;
    Temp.setGameVersion(GenieVersion);
    for (size_t loop = 0; loop < dataset->master_players.size(); ++loop)
    {
        if (dataset->master_players[loop].UnitPointers[UnitIDs.front()] != 0)
        {
            dataset->master_players[loop].master_objects[UnitIDs.front()].damage_sprites.push_back(Temp);
        }
    }
    How2List = ListMode::ADD;
    ListUnitDamageGraphics();
}

void AGE_Frame::OnUnitDamageGraphicsInsert(wxCommandEvent &event)
{
    if (!Units_DamageGraphics_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    genie::unit::RGE_Damage_Sprite_Info Temp;
    Temp.setGameVersion(GenieVersion);
    for (size_t loop = 0; loop < dataset->master_players.size(); ++loop)
    {
        if (dataset->master_players[loop].UnitPointers[UnitIDs.front()] != 0)
        {
            dataset->master_players[loop].master_objects[UnitIDs.front()].damage_sprites.insert(
                dataset->master_players[loop].master_objects[UnitIDs.front()].damage_sprites.begin() + DamageGraphicIDs.front(), Temp);
        }
    }
    How2List = ListMode::INSNEW;
    ListUnitDamageGraphics();
}

void AGE_Frame::OnUnitDamageGraphicsDelete(wxCommandEvent &event)
{
    size_t selections = Units_DamageGraphics_ListV->GetSelectedCount();
    if (!selections)
    {
        return;
    }

    wxBusyCursor WaitCursor;
    for (short civ = 0; civ < dataset->master_players.size(); ++civ)
    {
        if (dataset->master_players[civ].UnitPointers[UnitIDs.front()] != 0)
        {
            if (dataset->master_players[civ].master_objects[UnitIDs.front()].damage_sprites.size())
            {
                DeleteFromList(dataset->master_players[civ].master_objects[UnitIDs.front()].damage_sprites, DamageGraphicIDs);
            }
        }
    }
    ListUnitDamageGraphics();
}

void AGE_Frame::OnUnitDamageGraphicsCopy(wxCommandEvent &event)
{
    if (!Units_DamageGraphics_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    if (Units_SpecialCopy_Civs->GetValue())
    {
        copies.Dat.AllCivs |= 0x10;
    }
    else
    {
        copies.Dat.AllCivs &= ~0x10;
    }

    if (copies.Dat.AllCivs & 0x10)
    {
        short CivCount = dataset->master_players.size();
        copies.Dat.UnitDamageGraphicExists.resize(CivCount);
        copies.Dat.UnitDamageGraphics.resize(CivCount);
        for (short civ = 0, copy = 0; civ < dataset->master_players.size(); ++civ)
        {
            if (dataset->master_players[civ].UnitPointers[UnitIDs.front()] == 0)
            {
                // Graphic set info not usefull.
                copies.Dat.UnitDamageGraphicExists[civ] = 255;
                CivCount--;
            }
            else
            {
                // Save info of graphic set to intelligently fill possible gaps when pasting.
                copies.Dat.UnitDamageGraphicExists[civ] = 256 + dataset->master_players[civ].culture;
                // Only copy damage graphics from civs which have this unit enabled.
                CopyFromList(dataset->master_players[civ].master_objects[UnitIDs.front()].damage_sprites, DamageGraphicIDs,
                    copies.Dat.UnitDamageGraphics[copy]);
                copy++;
            }
        }
        copies.Dat.UnitDamageGraphics.resize(CivCount);
    }
    else
    {
        CopyFromList(dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].damage_sprites, DamageGraphicIDs,
            copies.Dat.UnitDamageGraphics.front());
    }
    Units_DamageGraphics_ListV->SetFocus();
}

void AGE_Frame::OnUnitDamageGraphicsPaste(wxCommandEvent &event)
{
    if (!Units_DamageGraphics_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    if (copies.Dat.AllCivs & 0x10)
    {
        for (size_t civ = 0, copy = 0; civ < dataset->master_players.size(); ++civ)
        {
            if (dataset->master_players[civ].UnitPointers[UnitIDs.front()] == 0)
            {
                // Consume copies.
                if (copies.Dat.UnitDamageGraphicExists[civ] > 255)
                {
                    ++copy;
                }
                continue;
            }
            // If the target unit exists then choose from following.
            if (copies.Dat.UnitDamageGraphicExists[civ] > 255 && copy < copies.Dat.UnitDamageGraphics.size())
            {
                PasteToList(dataset->master_players[civ].master_objects[UnitIDs.front()].damage_sprites, DamageGraphicIDs,
                    copies.Dat.UnitDamageGraphics[copy]);
                ++copy;
            }
            else
            {
                PasteToList(dataset->master_players[civ].master_objects[UnitIDs.front()].damage_sprites, DamageGraphicIDs,
                    copies.Dat.UnitDamageGraphics.front());
            }
        }
    }
    else
    {
        PasteToList(dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].damage_sprites, DamageGraphicIDs,
            copies.Dat.UnitDamageGraphics.front());
    }
    ListUnitDamageGraphics();
}

void AGE_Frame::OnUnitDamageGraphicsPasteInsert(wxCommandEvent &event)
{
    if (!Units_DamageGraphics_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    genie::unit::RGE_Damage_Sprite_Info Temp;
    if (copies.Dat.AllCivs & 0x10)
    {
        for (short civ = 0, copy = 0; civ < dataset->master_players.size(); ++civ)
        {
            if (dataset->master_players[civ].UnitPointers[UnitIDs.front()] == 0)
            {
                // Consume copies.
                if (copies.Dat.UnitDamageGraphicExists[civ] > 255)
                {
                    ++copy;
                }
                continue;
            }
            // If the target unit exists then choose from following.
            if (copies.Dat.UnitDamageGraphicExists[civ] > 255 && copy < copies.Dat.UnitDamageGraphics.size())
            {
                PasteInsertToList(dataset->master_players[civ].master_objects[UnitIDs.front()].damage_sprites, DamageGraphicIDs.front(),
                    copies.Dat.UnitDamageGraphics[copy]);
                copy++;
            }
            else
            {
                PasteInsertToList(dataset->master_players[civ].master_objects[UnitIDs.front()].damage_sprites, DamageGraphicIDs.front(),
                    copies.Dat.UnitDamageGraphics.front());
            }
        }
    }
    else
    {
        PasteInsertToList(dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].damage_sprites, DamageGraphicIDs.front(),
            copies.Dat.UnitDamageGraphics.front());
    }
    ListUnitDamageGraphics();
}

void AGE_Frame::OnUnitDamageGraphicsCopyToUnits(wxCommandEvent &event)
{
    for (short civ = 0; civ < dataset->master_players.size(); ++civ)
    {
        for (size_t loop = 1; loop < UnitIDs.size(); ++loop)
        {
            dataset->master_players[civ].master_objects[UnitIDs[loop]].damage_sprites =
                dataset->master_players[civ].master_objects[UnitIDs.front()].damage_sprites;
        }
    }
}

void AGE_Frame::OnUnitDropSitesSearch(wxCommandEvent &event)
{
    How2List = ListMode::SEARCH;
    ListUnitDropSites();
}

void AGE_Frame::ListUnitDropSites()
{
    InitSearch(Units_DropSites_Search, Units_DropSites_Search_R);

    Units_DropSites_ListV->Sweep();

    if (Units_ListV->GetSelectedCount() && dataset->master_players[UnitCivID].UnitPointers[UnitIDs.front()] != 0 &&
        dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].master_type >= 40 &&
        dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].master_type <= 80)
    {
        Units_DropSites_Add->Enable(true);
        for (size_t loop = 0; loop < dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Action.drop_site.size(); ++loop)
        {
            std::string Name = std::format("{} - {}", FormatInt(loop),
                GetUnitLineUnitName(dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Action.drop_site[loop]));
            if (SearchMatches(Name))
            {
                Units_DropSites_ListV->names.Add(Name);
                Units_DropSites_ListV->indexes.push_back(loop);
            }
        }
    }
    else
    {
        Units_DropSites_Add->Enable(false);
    }
    RefreshList(Units_DropSites_ListV, &DropSiteIDs);

    wxCommandEvent e;
    OnUnitDropSiteSelect(e);
}

void AGE_Frame::OnUnitDropSiteSelect(wxCommandEvent &event)
{
    size_t selections = Units_DropSites_ListV->GetSelectedCount();
    wxBusyCursor WaitCursor;
    DropSites_UnitID->clear();
    if (selections > 0)
    {
        getSelectedItems(selections, Units_DropSites_ListV, DropSiteIDs);

        bool showWarning = false;
        wxString warning = "Drop site count of civs\n";
        short *DropSitePointer;
        for (size_t sel = selections; sel-- > 0;)
        {
            for (short vecCiv = SelectedCivs.size(); vecCiv-- > 0;)
            {
                if (sel == 0 &&
                    dataset->master_players[SelectedCivs[vecCiv]].master_objects[UnitIDs.front()].Action.drop_site.size() !=
                        dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Action.drop_site.size())
                {
                    warning.Append(std::format("{} ", SelectedCivs[vecCiv]));
                    showWarning = true;
                }
                DropSitePointer =
                    &dataset->master_players[SelectedCivs[vecCiv]].master_objects[UnitIDs.front()].Action.drop_site[DropSiteIDs[sel]];
                DropSites_UnitID->prepend(DropSitePointer);
            }
        }

        if (showWarning)
        {
            warning.Append(std::format("\ndiffers from civ {}", UnitCivID));
            wxMessageBox(warning);
        }
    }
    DropSites_UnitID->update();
}

std::string AGE_Frame::GetUnitTrainLocationName(int index) const
{
    return std::format("Unit: {} - Time: {} - Button: {} - Hotkey: {}",
        dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Tribe_Combat.TrainLocations[index].LocationID,
        dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Tribe_Combat.TrainLocations[index].QueueTime,
        dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Tribe_Combat.TrainLocations[index].button_location,
        dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Tribe_Combat.TrainLocations[index].hotkey_id);
}

void AGE_Frame::OnUnitTrainLocationsSearch(wxCommandEvent &event)
{
    How2List = ListMode::SEARCH;
    ListUnitTrainLocations();
}

void AGE_Frame::ListUnitTrainLocations()
{
    InitSearch(Units_TrainLocations_Search, Units_TrainLocations_Search_R);

    Units_TrainLocations_ListV->Sweep();

    if (Units_ListV->GetSelectedCount() && dataset->master_players[UnitCivID].UnitPointers[UnitIDs.front()] != 0 &&
        dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].master_type >= 70 &&
        dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].master_type <= 80)
    {
        Units_TrainLocations_Add->Enable(true);
        for (size_t loop = 0; loop < dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Tribe_Combat.TrainLocations.size();
            ++loop)
        {
            std::string Name = std::format("{} - {}", FormatInt(loop), GetUnitTrainLocationName(loop));
            if (SearchMatches(Name))
            {
                Units_TrainLocations_ListV->names.Add(Name);
                Units_TrainLocations_ListV->indexes.push_back(loop);
            }
        }
    }
    else
    {
        Units_TrainLocations_Add->Enable(false);
    }
    RefreshList(Units_TrainLocations_ListV, &TrainLocationIDs);

    wxCommandEvent e;
    OnUnitTrainLocationSelect(e);
}

void AGE_Frame::OnUnitTrainLocationSelect(wxCommandEvent &event)
{
    size_t selections = Units_TrainLocations_ListV->GetSelectedCount();
    wxBusyCursor WaitCursor;

    TrainLocations_UnitID->clear();
    TrainLocations_TrainTime->clear();
    TrainLocations_ButtonID->clear();
    TrainLocations_HotkeyID->clear();

    if (selections > 0)
    {
        getSelectedItems(selections, Units_TrainLocations_ListV, TrainLocationIDs);

        bool showWarning = false;
        wxString warning = "Train Location count of civs\n";
        genie::unit::TrainLocation *TrainLocationPointer;
        for (size_t sel = selections; sel-- > 0;)
        {
            for (short vecCiv = SelectedCivs.size(); vecCiv-- > 0;)
            {
                if (sel == 0 &&
                    dataset->master_players[SelectedCivs[vecCiv]].master_objects[UnitIDs.front()].Tribe_Combat.TrainLocations.size() !=
                        dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Tribe_Combat.TrainLocations.size())
                {
                    warning.Append(std::format("{} ", SelectedCivs[vecCiv]));
                    showWarning = true;
                }
                TrainLocationPointer = &dataset->master_players[SelectedCivs[vecCiv]]
                                            .master_objects[UnitIDs.front()]
                                            .Tribe_Combat.TrainLocations[TrainLocationIDs[sel]];

                TrainLocations_UnitID->prepend(&TrainLocationPointer->LocationID);
                TrainLocations_TrainTime->prepend(&TrainLocationPointer->QueueTime);
                TrainLocations_ButtonID->prepend(&TrainLocationPointer->button_location);
                TrainLocations_HotkeyID->prepend(&TrainLocationPointer->hotkey_id);
            }
        }

        if (showWarning)
        {
            warning.Append(std::format("\ndiffers from civ {}", UnitCivID));
            wxMessageBox(warning);
        }
    }
    TrainLocations_UnitID->update();
    TrainLocations_TrainTime->update();
    TrainLocations_ButtonID->update();
    TrainLocations_HotkeyID->update();
}

void AGE_Frame::OnUnitTrainLocationsAdd(wxCommandEvent &event)
{
    if (!Units_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    genie::unit::TrainLocation Temp;
    Temp.setGameVersion(GenieVersion);
    for (size_t loop = 0; loop < dataset->master_players.size(); ++loop)
    {
        if (dataset->master_players[loop].UnitPointers[UnitIDs.front()] != 0)
        {
            dataset->master_players[loop].master_objects[UnitIDs.front()].Tribe_Combat.TrainLocations.push_back(Temp);
        }
    }
    How2List = ListMode::ADD;
    ListUnitTrainLocations();
}

void AGE_Frame::OnUnitTrainLocationsInsert(wxCommandEvent &event)
{
    if (!Units_TrainLocations_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    genie::unit::TrainLocation Temp;
    Temp.setGameVersion(GenieVersion);
    for (size_t loop = 0; loop < dataset->master_players.size(); ++loop)
    {
        if (dataset->master_players[loop].UnitPointers[UnitIDs.front()] != 0)
        {
            dataset->master_players[loop].master_objects[UnitIDs.front()].Tribe_Combat.TrainLocations.insert(
                dataset->master_players[loop].master_objects[UnitIDs.front()].Tribe_Combat.TrainLocations.begin() + TrainLocationIDs.front(),
                Temp);
        }
    }
    How2List = ListMode::INSNEW;
    ListUnitTrainLocations();
}

void AGE_Frame::OnUnitTrainLocationsDelete(wxCommandEvent &event)
{
    size_t selections = Units_TrainLocations_ListV->GetSelectedCount();
    if (!selections)
    {
        return;
    }

    wxBusyCursor WaitCursor;
    for (short civ = 0; civ < dataset->master_players.size(); ++civ)
    {
        if (dataset->master_players[civ].UnitPointers[UnitIDs.front()] != 0)
        {
            if (dataset->master_players[civ].master_objects[UnitIDs.front()].Tribe_Combat.TrainLocations.size())
            {
                DeleteFromList(dataset->master_players[civ].master_objects[UnitIDs.front()].Tribe_Combat.TrainLocations, TrainLocationIDs);
            }
        }
    }
    ListUnitTrainLocations();
}

void AGE_Frame::OnUnitTrainLocationsCopy(wxCommandEvent &event)
{
    if (!Units_TrainLocations_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    if (Units_SpecialCopy_Civs->GetValue())
    {
        copies.Dat.AllCivs |= 0x200;
    }
    else
    {
        copies.Dat.AllCivs &= ~0x200;
    }

    if (copies.Dat.AllCivs & 0x200)
    {
        short CivCount = dataset->master_players.size();
        copies.Dat.UnitTrainLocationExists.resize(CivCount);
        copies.Dat.UnitTrainLocations.resize(CivCount);
        for (short civ = 0, copy = 0; civ < dataset->master_players.size(); ++civ)
        {
            if (dataset->master_players[civ].UnitPointers[UnitIDs.front()] == 0)
            {
                // Graphic set info not usefull.
                copies.Dat.UnitTrainLocationExists[civ] = 255;
                CivCount--;
            }
            else
            {
                // Save info of graphic set to intelligently fill possible gaps when pasting.
                copies.Dat.UnitTrainLocationExists[civ] = 256 + dataset->master_players[civ].culture;
                // Only copy train locations from civs which have this unit enabled.
                CopyFromList(dataset->master_players[civ].master_objects[UnitIDs.front()].Tribe_Combat.TrainLocations, TrainLocationIDs,
                    copies.Dat.UnitTrainLocations[copy]);
                copy++;
            }
        }
        copies.Dat.UnitTrainLocations.resize(CivCount);
    }
    else
    {
        CopyFromList(dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Tribe_Combat.TrainLocations, TrainLocationIDs,
            copies.Dat.UnitTrainLocations.front());
    }
    Units_TrainLocations_ListV->SetFocus();
}

void AGE_Frame::OnUnitTrainLocationsPaste(wxCommandEvent &event)
{
    if (!Units_TrainLocations_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    if (copies.Dat.AllCivs & 0x200)
    {
        for (size_t civ = 0, copy = 0; civ < dataset->master_players.size(); ++civ)
        {
            if (dataset->master_players[civ].UnitPointers[UnitIDs.front()] == 0)
            {
                // Consume copies.
                if (copies.Dat.UnitTrainLocationExists[civ] > 255)
                {
                    ++copy;
                }
                continue;
            }
            // If the target unit exists then choose from following.
            if (copies.Dat.UnitTrainLocationExists[civ] > 255 && copy < copies.Dat.UnitTrainLocations.size())
            {
                PasteToList(dataset->master_players[civ].master_objects[UnitIDs.front()].Tribe_Combat.TrainLocations, TrainLocationIDs,
                    copies.Dat.UnitTrainLocations[copy]);
                ++copy;
            }
            else
            {
                PasteToList(dataset->master_players[civ].master_objects[UnitIDs.front()].Tribe_Combat.TrainLocations, TrainLocationIDs,
                    copies.Dat.UnitTrainLocations.front());
            }
        }
    }
    else
    {
        PasteToList(dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Tribe_Combat.TrainLocations, TrainLocationIDs,
            copies.Dat.UnitTrainLocations.front());
    }
    ListUnitTrainLocations();
}

void AGE_Frame::OnUnitTrainLocationsPasteInsert(wxCommandEvent &event)
{
    if (!Units_TrainLocations_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    if (copies.Dat.AllCivs & 0x200)
    {
        for (short civ = 0, copy = 0; civ < dataset->master_players.size(); ++civ)
        {
            if (dataset->master_players[civ].UnitPointers[UnitIDs.front()] == 0)
            {
                // Consume copies.
                if (copies.Dat.UnitTrainLocationExists[civ] > 255)
                {
                    ++copy;
                }
                continue;
            }
            // If the target unit exists then choose from following.
            if (copies.Dat.UnitTrainLocationExists[civ] > 255 && copy < copies.Dat.UnitTrainLocations.size())
            {
                PasteInsertToList(dataset->master_players[civ].master_objects[UnitIDs.front()].Tribe_Combat.TrainLocations,
                    TrainLocationIDs.front(), copies.Dat.UnitTrainLocations[copy]);
                copy++;
            }
            else
            {
                PasteInsertToList(dataset->master_players[civ].master_objects[UnitIDs.front()].Tribe_Combat.TrainLocations,
                    TrainLocationIDs.front(), copies.Dat.UnitTrainLocations.front());
            }
        }
    }
    else
    {
        PasteInsertToList(dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Tribe_Combat.TrainLocations,
            TrainLocationIDs.front(), copies.Dat.UnitTrainLocations.front());
    }
    ListUnitTrainLocations();
}

void AGE_Frame::OnUnitTrainLocationsCopyToUnits(wxCommandEvent &event)
{
    for (short civ = 0; civ < dataset->master_players.size(); ++civ)
    {
        for (size_t loop = 1; loop < UnitIDs.size(); ++loop)
        {
            dataset->master_players[civ].master_objects[UnitIDs[loop]].Tribe_Combat.TrainLocations =
                dataset->master_players[civ].master_objects[UnitIDs.front()].Tribe_Combat.TrainLocations;
        }
    }
}

std::string AGE_Frame::GetUnitAttackName(int index) const
{
    return std::format("Amount: {} - Class {}",
        dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Combat.weapon[index].value,
        dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Combat.weapon[index].type);
}

void AGE_Frame::OnUnitAttacksSearch(wxCommandEvent &event)
{
    How2List = ListMode::SEARCH;
    ListUnitAttacks();
}

void AGE_Frame::ListUnitAttacks()
{
    InitSearch(Units_Attacks_Search, Units_Attacks_Search_R);

    Units_Attacks_ListV->Sweep();

    if (Units_ListV->GetSelectedCount() && dataset->master_players[UnitCivID].UnitPointers[UnitIDs.front()] != 0 &&
        dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].master_type >= 50 &&
        dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].master_type <= 80)
    {
        Units_Attacks_Add->Enable(true);
        for (size_t loop = 0; loop < dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Combat.weapon.size(); ++loop)
        {
            std::string Name = std::format("{} - {}", FormatInt(loop), GetUnitAttackName(loop));
            if (SearchMatches(Name))
            {
                Units_Attacks_ListV->names.Add(Name);
                Units_Attacks_ListV->indexes.push_back(loop);
            }
        }
    }
    else
    {
        Units_Attacks_Add->Enable(false);
    }
    RefreshList(Units_Attacks_ListV, &AttackIDs);

    wxCommandEvent e;
    OnUnitAttackSelect(e);
}

void AGE_Frame::OnUnitAttackSelect(wxCommandEvent &event)
{
    size_t selections = Units_Attacks_ListV->GetSelectedCount();
    wxBusyCursor WaitCursor;
    Attacks_Class->clear();
    Attacks_Amount->clear();
    if (selections > 0)
    {
        getSelectedItems(selections, Units_Attacks_ListV, AttackIDs);

        bool showWarning = false;
        wxString warning = "Weapon count of civs\n";
        genie::unit::RGE_Armor_Weapon_Info *AttackPointer;
        for (size_t sel = selections; sel-- > 0;)
        {
            for (short vecCiv = SelectedCivs.size(); vecCiv-- > 0;)
            {
                if (sel == 0 &&
                    dataset->master_players[SelectedCivs[vecCiv]].master_objects[UnitIDs.front()].Combat.weapon.size() !=
                        dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Combat.weapon.size())
                {
                    warning.Append(std::format("{} ", SelectedCivs[vecCiv]));
                    showWarning = true;
                }
                AttackPointer =
                    &dataset->master_players[SelectedCivs[vecCiv]].master_objects[UnitIDs.front()].Combat.weapon[AttackIDs[sel]];

                Attacks_Class->prepend(&AttackPointer->type);
                Attacks_Amount->prepend(&AttackPointer->value);
            }
        }

        if (showWarning)
        {
            warning.Append(std::format("\ndiffers from civ {}", UnitCivID));
            wxMessageBox(warning);
        }
    }
    Attacks_Class->update();
    Attacks_Amount->update();
}

void AGE_Frame::OnUnitAttacksAdd(wxCommandEvent &event)
{
    if (!Units_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    genie::unit::RGE_Armor_Weapon_Info Temp;
    Temp.setGameVersion(GenieVersion);
    for (size_t loop = 0; loop < dataset->master_players.size(); ++loop)
    {
        if (dataset->master_players[loop].UnitPointers[UnitIDs.front()] != 0)
        {
            dataset->master_players[loop].master_objects[UnitIDs.front()].Combat.weapon.push_back(Temp);
        }
    }
    How2List = ListMode::ADD;
    ListUnitAttacks();
}

void AGE_Frame::OnUnitAttacksInsert(wxCommandEvent &event)
{
    if (!Units_Attacks_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    genie::unit::RGE_Armor_Weapon_Info Temp;
    Temp.setGameVersion(GenieVersion);
    for (size_t loop = 0; loop < dataset->master_players.size(); ++loop)
    {
        if (dataset->master_players[loop].UnitPointers[UnitIDs.front()] != 0)
        {
            dataset->master_players[loop].master_objects[UnitIDs.front()].Combat.weapon.insert(
                dataset->master_players[loop].master_objects[UnitIDs.front()].Combat.weapon.begin() + AttackIDs.front(), Temp);
        }
    }
    How2List = ListMode::INSNEW;
    ListUnitAttacks();
}

void AGE_Frame::OnUnitAttacksDelete(wxCommandEvent &event)
{
    size_t selections = Units_Attacks_ListV->GetSelectedCount();
    if (!selections)
    {
        return;
    }

    wxBusyCursor WaitCursor;
    for (short civ = 0; civ < dataset->master_players.size(); ++civ)
    {
        if (dataset->master_players[civ].UnitPointers[UnitIDs.front()] != 0)
        {
            if (dataset->master_players[civ].master_objects[UnitIDs.front()].Combat.weapon.size())
            {
                DeleteFromList(dataset->master_players[civ].master_objects[UnitIDs.front()].Combat.weapon, AttackIDs);
            }
        }
    }
    ListUnitAttacks();
}

void AGE_Frame::OnUnitAttacksCopy(wxCommandEvent &event)
{
    if (!Units_Attacks_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    if (Units_SpecialCopy_Civs->GetValue())
    {
        copies.Dat.AllCivs |= 0x20;
    }
    else
    {
        copies.Dat.AllCivs &= ~0x20;
    }

    if (copies.Dat.AllCivs & 0x20)
    {
        short CivCount = dataset->master_players.size();
        copies.Dat.UnitAttackExists.resize(CivCount);
        copies.Dat.UnitAttacks.resize(CivCount);
        for (short civ = 0, copy = 0; civ < dataset->master_players.size(); ++civ)
        {
            if (dataset->master_players[civ].UnitPointers[UnitIDs.front()] == 0)
            {
                // Graphic set info not usefull.
                copies.Dat.UnitAttackExists[civ] = 255;
                CivCount--;
            }
            else
            {
                // Save info of graphic set to intelligently fill possible gaps when pasting.
                copies.Dat.UnitAttackExists[civ] = 256 + dataset->master_players[civ].culture;
                // Only copy attacks from civs which have this unit enabled.
                CopyFromList(
                    dataset->master_players[civ].master_objects[UnitIDs.front()].Combat.weapon, AttackIDs, copies.Dat.UnitAttacks[copy]);
                copy++;
            }
        }
        copies.Dat.UnitAttacks.resize(CivCount);
    }
    else
    {
        CopyFromList(
            dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Combat.weapon, AttackIDs, copies.Dat.UnitAttacks.front());
    }
    Units_Attacks_ListV->SetFocus();
}

void AGE_Frame::OnUnitAttacksPaste(wxCommandEvent &event)
{
    if (!Units_Attacks_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    if (copies.Dat.AllCivs & 0x20)
    {
        for (size_t civ = 0, copy = 0; civ < dataset->master_players.size(); ++civ)
        {
            if (dataset->master_players[civ].UnitPointers[UnitIDs.front()] == 0)
            {
                // Consume copies.
                if (copies.Dat.UnitAttackExists[civ] > 255)
                {
                    ++copy;
                }
                continue;
            }
            // If the target unit exists then choose from following.
            if (copies.Dat.UnitAttackExists[civ] > 255 && copy < copies.Dat.UnitAttacks.size())
            {
                PasteToList(
                    dataset->master_players[civ].master_objects[UnitIDs.front()].Combat.weapon, AttackIDs, copies.Dat.UnitAttacks[copy]);
                ++copy;
            }
            else
            {
                PasteToList(dataset->master_players[civ].master_objects[UnitIDs.front()].Combat.weapon, AttackIDs,
                    copies.Dat.UnitAttacks.front());
            }
        }
    }
    else
    {
        PasteToList(
            dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Combat.weapon, AttackIDs, copies.Dat.UnitAttacks.front());
    }
    ListUnitAttacks();
}

void AGE_Frame::OnUnitAttacksPasteInsert(wxCommandEvent &event)
{
    if (!Units_Attacks_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    if (copies.Dat.AllCivs & 0x20)
    {
        for (short civ = 0, copy = 0; civ < dataset->master_players.size(); ++civ)
        {
            if (dataset->master_players[civ].UnitPointers[UnitIDs.front()] == 0)
            {
                // Consume copies.
                if (copies.Dat.UnitAttackExists[civ] > 255)
                {
                    ++copy;
                }
                continue;
            }
            // If the target unit exists then choose from following.
            if (copies.Dat.UnitAttackExists[civ] > 255 && copy < copies.Dat.UnitAttacks.size())
            {
                PasteInsertToList(dataset->master_players[civ].master_objects[UnitIDs.front()].Combat.weapon, AttackIDs.front(),
                    copies.Dat.UnitAttacks[copy]);
                copy++;
            }
            else
            {
                PasteInsertToList(dataset->master_players[civ].master_objects[UnitIDs.front()].Combat.weapon, AttackIDs.front(),
                    copies.Dat.UnitAttacks.front());
            }
        }
    }
    else
    {
        PasteInsertToList(dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Combat.weapon, AttackIDs.front(),
            copies.Dat.UnitAttacks.front());
    }
    ListUnitAttacks();
}

void AGE_Frame::OnUnitAttacksCopyToUnits(wxCommandEvent &event)
{
    for (short civ = 0; civ < dataset->master_players.size(); ++civ)
    {
        for (size_t loop = 1; loop < UnitIDs.size(); ++loop)
        {
            dataset->master_players[civ].master_objects[UnitIDs[loop]].Combat.weapon =
                dataset->master_players[civ].master_objects[UnitIDs.front()].Combat.weapon;
        }
    }
}

std::string AGE_Frame::GetUnitArmorName(int index) const
{
    return std::format("Amount: {} - Class {}",
        dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Combat.armor[index].value,
        dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Combat.armor[index].type);
}

void AGE_Frame::OnUnitArmorsSearch(wxCommandEvent &event)
{
    How2List = ListMode::SEARCH;
    ListUnitArmors();
}

void AGE_Frame::ListUnitArmors()
{
    InitSearch(Units_Armors_Search, Units_Armors_Search_R);

    Units_Armors_ListV->Sweep();

    if (Units_ListV->GetSelectedCount() && dataset->master_players[UnitCivID].UnitPointers[UnitIDs.front()] != 0 &&
        dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].master_type >= 50 &&
        dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].master_type <= 80)
    {
        Units_Armors_Add->Enable(true);
        for (size_t loop = 0; loop < dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Combat.armor.size(); ++loop)
        {
            std::string Name = std::format("{} - {}", FormatInt(loop), GetUnitArmorName(loop));
            if (SearchMatches(Name))
            {
                Units_Armors_ListV->names.Add(Name);
                Units_Armors_ListV->indexes.push_back(loop);
            }
        }
    }
    else
    {
        Units_Armors_Add->Enable(false);
    }
    RefreshList(Units_Armors_ListV, &ArmorIDs);

    wxCommandEvent e;
    OnUnitArmorSelect(e);
}

void AGE_Frame::OnUnitArmorSelect(wxCommandEvent &event)
{
    size_t selections = Units_Armors_ListV->GetSelectedCount();
    wxBusyCursor WaitCursor;
    Armors_Class->clear();
    Armors_Amount->clear();
    if (selections > 0)
    {
        getSelectedItems(selections, Units_Armors_ListV, ArmorIDs);

        bool showWarning = false;
        wxString warning = "Armor count of civs\n";
        genie::unit::RGE_Armor_Weapon_Info *ArmorPointer;
        for (size_t sel = selections; sel-- > 0;)
        {
            for (short vecCiv = SelectedCivs.size(); vecCiv-- > 0;)
            {
                if (sel == 0 &&
                    dataset->master_players[SelectedCivs[vecCiv]].master_objects[UnitIDs.front()].Combat.armor.size() !=
                        dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Combat.armor.size())
                {
                    warning.Append(std::format("{} ", SelectedCivs[vecCiv]));
                    showWarning = true;
                }
                ArmorPointer =
                    &dataset->master_players[SelectedCivs[vecCiv]].master_objects[UnitIDs.front()].Combat.armor[ArmorIDs[sel]];

                Armors_Class->prepend(&ArmorPointer->type);
                Armors_Amount->prepend(&ArmorPointer->value);
            }
        }

        if (showWarning)
        {
            warning.Append(std::format("\ndiffers from civ {}", UnitCivID));
            wxMessageBox(warning);
        }
    }
    Armors_Class->update();
    Armors_Amount->update();
}

void AGE_Frame::OnUnitArmorsAdd(wxCommandEvent &event)
{
    if (!Units_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    genie::unit::RGE_Armor_Weapon_Info Temp;
    Temp.setGameVersion(GenieVersion);
    for (size_t loop = 0; loop < dataset->master_players.size(); ++loop)
    {
        if (dataset->master_players[loop].UnitPointers[UnitIDs.front()] != 0)
        {
            dataset->master_players[loop].master_objects[UnitIDs.front()].Combat.armor.push_back(Temp);
        }
    }
    How2List = ListMode::ADD;
    ListUnitArmors();
}

void AGE_Frame::OnUnitArmorsInsert(wxCommandEvent &event)
{
    if (!Units_Armors_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    genie::unit::RGE_Armor_Weapon_Info Temp;
    Temp.setGameVersion(GenieVersion);
    for (size_t loop = 0; loop < dataset->master_players.size(); ++loop)
    {
        if (dataset->master_players[loop].UnitPointers[UnitIDs.front()] != 0)
        {
            dataset->master_players[loop].master_objects[UnitIDs.front()].Combat.armor.insert(
                dataset->master_players[loop].master_objects[UnitIDs.front()].Combat.armor.begin() + ArmorIDs.front(), Temp);
        }
    }
    How2List = ListMode::INSNEW;
    ListUnitArmors();
}

void AGE_Frame::OnUnitArmorsDelete(wxCommandEvent &event)
{
    size_t selections = Units_Armors_ListV->GetSelectedCount();
    if (!selections)
    {
        return;
    }

    wxBusyCursor WaitCursor;
    for (short civ = 0; civ < dataset->master_players.size(); ++civ)
    {
        if (dataset->master_players[civ].UnitPointers[UnitIDs.front()] != 0)
        {
            if (dataset->master_players[civ].master_objects[UnitIDs.front()].Combat.armor.size())
            {
                DeleteFromList(dataset->master_players[civ].master_objects[UnitIDs.front()].Combat.armor, ArmorIDs);
            }
        }
    }
    ListUnitArmors();
}

void AGE_Frame::OnUnitArmorsCopy(wxCommandEvent &event)
{
    if (!Units_Armors_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    if (Units_SpecialCopy_Civs->GetValue())
    {
        copies.Dat.AllCivs |= 0x40;
    }
    else
    {
        copies.Dat.AllCivs &= ~0x40;
    }

    if (copies.Dat.AllCivs & 0x40)
    {
        short CivCount = dataset->master_players.size();
        copies.Dat.UnitArmorExists.resize(CivCount);
        copies.Dat.UnitArmors.resize(CivCount);
        for (short civ = 0, copy = 0; civ < dataset->master_players.size(); ++civ)
        {
            if (dataset->master_players[civ].UnitPointers[UnitIDs.front()] == 0)
            {
                // Graphic set info not usefull.
                copies.Dat.UnitArmorExists[civ] = 255;
                CivCount--;
            }
            else
            {
                // Save info of graphic set to intelligently fill possible gaps when pasting.
                copies.Dat.UnitArmorExists[civ] = 256 + dataset->master_players[civ].culture;
                // Only copy armors from civs which have this unit enabled.
                CopyFromList(
                    dataset->master_players[civ].master_objects[UnitIDs.front()].Combat.armor, ArmorIDs, copies.Dat.UnitArmors[copy]);
                copy++;
            }
        }
        copies.Dat.UnitArmors.resize(CivCount);
    }
    else
    {
        CopyFromList(
            dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Combat.armor, ArmorIDs, copies.Dat.UnitArmors.front());
    }
    Units_Armors_ListV->SetFocus();
}

void AGE_Frame::OnUnitArmorsPaste(wxCommandEvent &event)
{
    if (!Units_Armors_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    if (copies.Dat.AllCivs & 0x40)
    {
        for (size_t civ = 0, copy = 0; civ < dataset->master_players.size(); ++civ)
        {
            if (dataset->master_players[civ].UnitPointers[UnitIDs.front()] == 0)
            {
                // Consume copies.
                if (copies.Dat.UnitArmorExists[civ] > 255)
                {
                    ++copy;
                }
                continue;
            }
            // If the target unit exists then choose from following.
            if (copies.Dat.UnitArmorExists[civ] > 255 && copy < copies.Dat.UnitArmors.size())
            {
                PasteToList(
                    dataset->master_players[civ].master_objects[UnitIDs.front()].Combat.armor, ArmorIDs, copies.Dat.UnitArmors[copy]);
                ++copy;
            }
            else
            {
                PasteToList(
                    dataset->master_players[civ].master_objects[UnitIDs.front()].Combat.armor, ArmorIDs, copies.Dat.UnitArmors.front());
            }
        }
    }
    else
    {
        PasteToList(
            dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Combat.armor, ArmorIDs, copies.Dat.UnitArmors.front());
    }
    ListUnitArmors();
}

void AGE_Frame::OnUnitArmorsPasteInsert(wxCommandEvent &event)
{
    if (!Units_Armors_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    if (copies.Dat.AllCivs & 0x40)
    {
        for (short civ = 0, copy = 0; civ < dataset->master_players.size(); ++civ)
        {
            if (dataset->master_players[civ].UnitPointers[UnitIDs.front()] == 0)
            {
                // Consume copies.
                if (copies.Dat.UnitArmorExists[civ] > 255)
                {
                    ++copy;
                }
                continue;
            }
            // If the target unit exists then choose from following.
            if (copies.Dat.UnitArmorExists[civ] > 255 && copy < copies.Dat.UnitArmors.size())
            {
                PasteInsertToList(dataset->master_players[civ].master_objects[UnitIDs.front()].Combat.armor, ArmorIDs.front(),
                    copies.Dat.UnitArmors[copy]);
                copy++;
            }
            else
            {
                PasteInsertToList(dataset->master_players[civ].master_objects[UnitIDs.front()].Combat.armor, ArmorIDs.front(),
                    copies.Dat.UnitArmors.front());
            }
        }
    }
    else
    {
        PasteInsertToList(dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Combat.armor, ArmorIDs.front(),
            copies.Dat.UnitArmors.front());
    }
    ListUnitArmors();
}

void AGE_Frame::OnUnitArmorsCopyToUnits(wxCommandEvent &event)
{
    for (short civ = 0; civ < dataset->master_players.size(); ++civ)
    {
        for (size_t loop = 1; loop < UnitIDs.size(); ++loop)
        {
            dataset->master_players[civ].master_objects[UnitIDs[loop]].Combat.armor =
                dataset->master_players[civ].master_objects[UnitIDs.front()].Combat.armor;
        }
    }
}

//  AoE/TC/SWGB/CC Unit TaskList

std::string AGE_Frame::GetUnitCommandName(int index) const
{
    short CommandType =
        (GenieVersion >= genie::GV_AoK && (GenieVersion < genie::GV_C15 || GenieVersion > genie::GV_LatestDE2))
        ? dataset->tasks[UnitIDs.front()].list[index].action_type
        : dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Action.tasks[index].action_type;
    size_t taskNameId;
    switch (CommandType)
    {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:  taskNameId = CommandType + 1; break;
        case 20:
        case 21:  taskNameId = CommandType - 4; break;
        case 101:
        case 102:
        case 103:
        case 104:
        case 105:
        case 106:
        case 107:
        case 108:
        case 109:
        case 110:
        case 111: taskNameId = CommandType - 83; break;
        case 120:
        case 121:
        case 122:
        case 123:
        case 124:
        case 125: taskNameId = CommandType - 91; break;
        case 130:
        case 131:
        case 132:
        case 133:
        case 134:
        case 135:
        case 136: taskNameId = CommandType - 95; break;
        case 149:
        case 150:
        case 151:
        case 152:
        case 153:
        case 154:
        case 155: taskNameId = CommandType - 107; break;
        default:  taskNameId = task_names.size();
    }
    if (taskNameId < task_names.size())
    {
        return task_names[taskNameId].ToStdString();
    }
    else
    {
        return "Unk. Type " + FormatInt(CommandType);
    }
}

void AGE_Frame::OnUnitCommandsSearch(wxCommandEvent &event)
{
    How2List = ListMode::SEARCH;
    ListUnitCommands();
}

void AGE_Frame::ListUnitCommands()
{
    InitSearch(Units_Tasks_Search, Units_Tasks_Search_R);

    Units_Tasks_ListV->Sweep();
    action_names.Clear();
    action_names.Add("-1 - None");

    // AoK, TC, SWGB or CC
    if (GenieVersion >= genie::GV_AoK && (GenieVersion < genie::GV_C15 || GenieVersion > genie::GV_LatestDE2))
    {
        if (Units_ListV->GetSelectedCount())
        {
            for (size_t loop = 0; loop < dataset->tasks[UnitIDs.front()].list.size(); ++loop)
            {
                std::string Name = std::format("{} - {}", FormatInt(loop), GetUnitCommandName(loop));
                if (dataset->tasks[UnitIDs.front()].list[loop].object_group != -1)
                {
                    Name += " class " + FormatInt(dataset->tasks[UnitIDs.front()].list[loop].object_group);
                }
                else if (dataset->tasks[UnitIDs.front()].list[loop].object_id != -1)
                {
                    Name += " unit " + FormatInt(dataset->tasks[UnitIDs.front()].list[loop].object_id);
                }

                if (SearchMatches(Name))
                {
                    Units_Tasks_ListV->names.Add(Name);
                    Units_Tasks_ListV->indexes.push_back(loop);
                }
                action_names.Add(Name);
            }
        }
    }
    else // AoE or RoR or AoK DE
    {
        if (Units_ListV->GetSelectedCount() && dataset->master_players[UnitCivID].UnitPointers[UnitIDs.front()] != 0 &&
            dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].master_type >= 40 &&
            dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].master_type <= 80)
        {
            Units_Tasks_Add->Enable(true);
            for (size_t loop = 0; loop < dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Action.tasks.size(); ++loop)
            {
                std::string Name = std::format("{} - {}", FormatInt(loop), GetUnitCommandName(loop));
                if (dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Action.tasks[loop].object_group != -1)
                {
                    Name += " class " +
                        FormatInt(dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Action.tasks[loop].object_group);
                }
                else if (dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Action.tasks[loop].object_id != -1)
                {
                    Name += " unit " +
                        FormatInt(dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Action.tasks[loop].object_id);
                }

                if (SearchMatches(Name))
                {
                    Units_Tasks_ListV->names.Add(Name);
                    Units_Tasks_ListV->indexes.push_back(loop);
                }
                action_names.Add(Name);
            }
        }
        else
        {
            Units_Tasks_Add->Enable(false);
        }
    }
    RefreshList(Units_Tasks_ListV, &CommandIDs);
    Units_DefaultTaskID_ComboBox->Flash();

    wxCommandEvent e;
    OnUnitCommandSelect(e);
}

void AGE_Frame::OnUnitCommandSelect(wxCommandEvent &event)
{
    size_t selections = Units_Tasks_ListV->GetSelectedCount();
    wxBusyCursor WaitCursor;
    for (AGETextCtrl *box : uiGroupUnitTask)
    {
        box->clear();
    }
    Tasks_ID->clear();
    genie::RGE_Task *task_ptr = nullptr;
    if (selections > 0)
    {
        getSelectedItems(selections, Units_Tasks_ListV, CommandIDs);

        bool showWarning = false;
        bool uniqueTasks =
            (GenieVersion < genie::GV_AoK || GenieVersion >= genie::GV_C15 && GenieVersion <= genie::GV_LatestDE2);
        wxString warning = "Command count of civs\n";
        for (size_t sel = selections; sel-- > 0;)
        {
            for (short vecCiv = uniqueTasks ? SelectedCivs.size() : 1; vecCiv-- > 0;)
            {
                if (uniqueTasks)
                {
                    if (sel == 0 &&
                        dataset->master_players[SelectedCivs[vecCiv]].master_objects[UnitIDs.front()].Action.tasks.size() !=
                            dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Action.tasks.size())
                    {
                        warning.Append(std::format("{} ", SelectedCivs[vecCiv]));
                        showWarning = true;
                    }
                    task_ptr =
                        &dataset->master_players[SelectedCivs[vecCiv]].master_objects[UnitIDs.front()].Action.tasks[CommandIDs[sel]];
                }
                else
                {
                    task_ptr = &dataset->tasks[UnitIDs.front()].list[CommandIDs[sel]];
                }

                Tasks_Type->prepend(&task_ptr->task_type);
                Tasks_ID->prepend(&task_ptr->id);
                Tasks_IsDefault->prepend(&task_ptr->is_default);
                Tasks_ActionType->prepend(&task_ptr->action_type);
                Tasks_ClassID->prepend(&task_ptr->object_group);
                Tasks_UnitID->prepend(&task_ptr->object_id);
                Tasks_TerrainID->prepend(&task_ptr->terrain_id);
                Tasks_ResourceIn->prepend(&task_ptr->attribute_type);
                Tasks_ProdResource->prepend(&task_ptr->attribute_type2);
                Tasks_ResourceOut->prepend(&task_ptr->attribute_type3);
                Tasks_Resource->prepend(&task_ptr->attribute_type4);
                Tasks_WorkValue1->prepend(&task_ptr->work_val1);
                Tasks_WorkValue2->prepend(&task_ptr->work_val2);
                Tasks_WorkRange->prepend(&task_ptr->work_range);
                Tasks_AutoSearchTargets->prepend(&task_ptr->search_flag);
                Tasks_SearchWaitTime->prepend(&task_ptr->search_wait_time);
                Tasks_EnableTargeting->prepend(&task_ptr->combat_level);
                Tasks_CombatLevelFlag->prepend(&task_ptr->combat_level_flag);
                Tasks_GatherType->prepend(&task_ptr->work_flag);
                Tasks_WorkFlag2->prepend(&task_ptr->work_flag2);
                Tasks_TargetDiplomacy->prepend(&task_ptr->owner_type);
                Tasks_CarryCheck->prepend(&task_ptr->holding_attr);
                Tasks_PickForConstruction->prepend(&task_ptr->state_building);
                Tasks_Graphics[0]->prepend(&task_ptr->move_sprite);
                Tasks_Graphics[1]->prepend(&task_ptr->work_sprite);
                Tasks_Graphics[2]->prepend(&task_ptr->work_sprite2);
                Tasks_Graphics[3]->prepend(&task_ptr->carry_sprite);
                Tasks_Graphics[4]->prepend(&task_ptr->work_sound);
                Tasks_Graphics[5]->prepend(&task_ptr->work_sound2);
                if (GenieVersion >= genie::GV_C2 && GenieVersion <= genie::GV_LatestDE2)
                {
                    Tasks_Enabled->prepend(&task_ptr->Enabled);
                    Tasks_WwiseResourceGatheringSound->prepend(&task_ptr->WwiseResourceGatheringSoundID);
                    Tasks_WwiseResourceDepositSound->prepend(&task_ptr->WwiseResourceDepositSoundID);
                }
            }

            if (showWarning)
            {
                warning.Append(std::format("\ndiffers from civ {}", UnitCivID));
                wxMessageBox(warning);
            }
        }
    }

    for (AGETextCtrl *box : uiGroupUnitTask)
    {
        box->update();
    }
    Tasks_ID->refill();
    if (task_ptr != nullptr)
    {
        if (task_ptr->action_type >= 0 && task_ptr->action_type <= 14)
        {
            Tasks_ActionType_ComboBox->SetChoice(task_ptr->action_type);
        }
        else if (task_ptr->action_type >= 20 && task_ptr->action_type <= 21)
        {
            Tasks_ActionType_ComboBox->SetChoice(task_ptr->action_type - 5);
        }
        else if (task_ptr->action_type >= 101 && task_ptr->action_type <= 111)
        {
            Tasks_ActionType_ComboBox->SetChoice(task_ptr->action_type - 84);
        }
        else if (task_ptr->action_type >= 120 && task_ptr->action_type <= 125)
        {
            Tasks_ActionType_ComboBox->SetChoice(task_ptr->action_type - 92);
        }
        else if (task_ptr->action_type >= 130 && task_ptr->action_type <= 136)
        {
            Tasks_ActionType_ComboBox->SetChoice(task_ptr->action_type - 96);
        }
        else if (task_ptr->action_type >= 149 && task_ptr->action_type <= 155)
        {
            Tasks_ActionType_ComboBox->SetChoice(task_ptr->action_type - 108);
        }
        else
        {
            Tasks_ActionType_ComboBox->SetChoice(-1);
        }
    }
    wxCommandEvent E;
    OnChooseGraphic(E);
}

void AGE_Frame::OnUnitCommandsAdd(wxCommandEvent &event)
{
    if (!Units_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    genie::RGE_Task Temp;
    Temp.setGameVersion(GenieVersion);
    if (GenieVersion >= genie::GV_AoK && (GenieVersion < genie::GV_C15 || GenieVersion > genie::GV_LatestDE2))
    {
        dataset->tasks[UnitIDs.front()].list.push_back(Temp);
        dataset->tasks[UnitIDs.front()].list[dataset->tasks[UnitIDs.front()].list.size() - 1].id =
            (int16_t)(dataset->tasks[UnitIDs.front()].list.size() - 1); // ID Fix
    }
    else
    {
        for (size_t loop = 0; loop < dataset->master_players.size(); ++loop)
        {
            if (dataset->master_players[loop].UnitPointers[UnitIDs.front()] != 0)
            {
                dataset->master_players[loop].master_objects[UnitIDs.front()].Action.tasks.push_back(Temp);
                dataset->master_players[loop]
                    .master_objects[UnitIDs.front()]
                    .Action.tasks[dataset->master_players.front().master_objects[UnitIDs.front()].Action.tasks.size() - 1]
                    .id = (int16_t)(dataset->master_players.front().master_objects[UnitIDs.front()].Action.tasks.size() - 1); // ID Fix
            }
        }
    }
    How2List = ListMode::ADD;
    ListUnitCommands();
}

void AGE_Frame::OnUnitCommandsInsert(wxCommandEvent &event)
{
    if (!Units_Tasks_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    genie::RGE_Task Temp;
    Temp.setGameVersion(GenieVersion);
    if (GenieVersion >= genie::GV_AoK && (GenieVersion < genie::GV_C15 || GenieVersion > genie::GV_LatestDE2))
    {
        dataset->tasks[UnitIDs.front()].list.insert(
            dataset->tasks[UnitIDs.front()].list.begin() + CommandIDs.front(), Temp);
        for (size_t loop2 = CommandIDs.front(); loop2 < dataset->tasks[UnitIDs.front()].list.size();
            ++loop2) // ID Fix
        {
            dataset->tasks[UnitIDs.front()].list[loop2].id = loop2;
        }
    }
    else
    {
        for (size_t loop = 0; loop < dataset->master_players.size(); ++loop)
        {
            if (dataset->master_players[loop].UnitPointers[UnitIDs.front()] != 0)
            {
                dataset->master_players[loop].master_objects[UnitIDs.front()].Action.tasks.insert(
                    dataset->master_players[loop].master_objects[UnitIDs.front()].Action.tasks.begin() + CommandIDs.front(), Temp);
                for (size_t loop2 = CommandIDs.front();
                    loop2 < dataset->master_players.front().master_objects[UnitIDs.front()].Action.tasks.size(); ++loop2) // ID Fix
                {
                    dataset->master_players[loop].master_objects[UnitIDs.front()].Action.tasks[loop2].id = loop2;
                }
            }
        }
    }
    How2List = ListMode::INSNEW;
    ListUnitCommands();
}

void AGE_Frame::OnUnitCommandsDelete(wxCommandEvent &event)
{
    size_t selections = Units_Tasks_ListV->GetSelectedCount();
    if (!selections)
    {
        return;
    }

    wxBusyCursor WaitCursor;
    if (GenieVersion >= genie::GV_AoK && (GenieVersion < genie::GV_C15 || GenieVersion > genie::GV_LatestDE2))
    {
        DeleteFromList(dataset->tasks[UnitIDs.front()].list, CommandIDs);
    }
    else
    {
        for (short civ = 0; civ < dataset->master_players.size(); ++civ)
        {
            if (dataset->master_players[civ].UnitPointers[UnitIDs.front()] != 0)
            {
                if (dataset->master_players[civ].master_objects[UnitIDs.front()].Action.tasks.size())
                {
                    DeleteFromList(dataset->master_players[civ].master_objects[UnitIDs.front()].Action.tasks, CommandIDs);
                }
            }
        }
    }
    ListUnitCommands();
}

void AGE_Frame::OnUnitCommandsCopy(wxCommandEvent &event)
{
    if (!Units_Tasks_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    if (GenieVersion >= genie::GV_AoK && (GenieVersion < genie::GV_C15 || GenieVersion > genie::GV_LatestDE2))
    {
        copies.Dat.AllCivs |= 0x80;
        copies.Dat.UnitCommandExists.resize(0);
        copies.Dat.UnitCommands.resize(1);
        CopyFromList(dataset->tasks[UnitIDs.front()].list, CommandIDs, copies.Dat.UnitCommands.front());
        return;
    }

    if (Units_SpecialCopy_Civs->GetValue())
    {
        copies.Dat.AllCivs |= 0x80;
    }
    else
    {
        copies.Dat.AllCivs &= ~0x80;
    }

    if (copies.Dat.AllCivs & 0x80)
    {
        short CivCount = dataset->master_players.size();
        copies.Dat.UnitCommandExists.resize(CivCount);
        copies.Dat.UnitCommands.resize(CivCount);
        for (short civ = 0, copy = 0; civ < dataset->master_players.size(); ++civ)
        {
            if (dataset->master_players[civ].UnitPointers[UnitIDs.front()] == 0)
            {
                // Graphic set info not usefull.
                copies.Dat.UnitCommandExists[civ] = 255;
                CivCount--;
            }
            else
            {
                // Save info of graphic set to intelligently fill possible gaps when pasting.
                copies.Dat.UnitCommandExists[civ] = 256 + dataset->master_players[civ].culture;
                // Only copy commands from civs which have this unit enabled.
                CopyFromList(
                    dataset->master_players[civ].master_objects[UnitIDs.front()].Action.tasks, CommandIDs, copies.Dat.UnitCommands[copy]);
                copy++;
            }
        }
        copies.Dat.UnitCommands.resize(CivCount);
    }
    else
    {
        CopyFromList(
            dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Action.tasks, CommandIDs, copies.Dat.UnitCommands.front());
    }
    Units_Tasks_ListV->SetFocus();
}

void AGE_Frame::OnUnitCommandsPaste(wxCommandEvent &event)
{
    if (!Units_Tasks_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    if (GenieVersion >= genie::GV_AoK && (GenieVersion < genie::GV_C15 || GenieVersion > genie::GV_LatestDE2))
    {
        PasteToList(dataset->tasks[UnitIDs.front()].list, CommandIDs, copies.Dat.UnitCommands.front());
    }
    else if (copies.Dat.AllCivs & 0x80)
    {
        for (size_t civ = 0, copy = 0; civ < dataset->master_players.size(); ++civ)
        {
            if (dataset->master_players[civ].UnitPointers[UnitIDs.front()] == 0)
            {
                // Consume copies.
                if (!copies.Dat.UnitCommandExists.empty() && copies.Dat.UnitCommandExists[civ] > 255)
                {
                    ++copy;
                }
                continue;
            }
            // If the target unit exists then choose from following.
            if (!copies.Dat.UnitCommandExists.empty() && copies.Dat.UnitCommandExists[civ] > 255 &&
                copy < copies.Dat.UnitCommands.size())
            {
                PasteToList(
                    dataset->master_players[civ].master_objects[UnitIDs.front()].Action.tasks, CommandIDs, copies.Dat.UnitCommands[copy]);
                ++copy;
            }
            else
            {
                PasteToList(dataset->master_players[civ].master_objects[UnitIDs.front()].Action.tasks, CommandIDs,
                    copies.Dat.UnitCommands.front());
            }
        }
    }
    else
    {
        PasteToList(
            dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Action.tasks, CommandIDs, copies.Dat.UnitCommands.front());
    }
    ListUnitCommands();
}

void AGE_Frame::OnUnitCommandsPasteInsert(wxCommandEvent &event)
{
    if (!Units_Tasks_ListV->GetSelectedCount())
    {
        return;
    }

    wxBusyCursor WaitCursor;
    if (GenieVersion >= genie::GV_AoK && (GenieVersion < genie::GV_C15 || GenieVersion > genie::GV_LatestDE2))
    {
        PasteInsertToList(
            dataset->tasks[UnitIDs.front()].list, CommandIDs.front(), copies.Dat.UnitCommands.front());
    }
    else if (copies.Dat.AllCivs & 0x80)
    {
        for (short civ = 0, copy = 0; civ < dataset->master_players.size(); ++civ)
        {
            if (dataset->master_players[civ].UnitPointers[UnitIDs.front()] == 0)
            {
                // Consume copies.
                if (!copies.Dat.UnitCommandExists.empty() && copies.Dat.UnitCommandExists[civ] > 255)
                {
                    ++copy;
                }
                continue;
            }
            // If the target unit exists then choose from following.
            if (!copies.Dat.UnitCommandExists.empty() && copies.Dat.UnitCommandExists[civ] > 255 &&
                copy < copies.Dat.UnitCommands.size())
            {
                PasteInsertToList(dataset->master_players[civ].master_objects[UnitIDs.front()].Action.tasks, CommandIDs.front(),
                    copies.Dat.UnitCommands[copy]);
                copy++;
            }
            else
            {
                PasteInsertToList(dataset->master_players[civ].master_objects[UnitIDs.front()].Action.tasks, CommandIDs.front(),
                    copies.Dat.UnitCommands.front());
            }
        }
    }
    else
    {
        PasteInsertToList(dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Action.tasks, CommandIDs.front(),
            copies.Dat.UnitCommands.front());
    }
    ListUnitCommands();
}

void AGE_Frame::OnUnitCommandsCopyToUnits(wxCommandEvent &event)
{
    if (GenieVersion < genie::GV_AoK || GenieVersion >= genie::GV_C15 && GenieVersion <= genie::GV_LatestDE2)
    {
        for (short civ = 0; civ < dataset->master_players.size(); ++civ)
        {
            for (size_t loop = 1; loop < UnitIDs.size(); ++loop)
            {
                dataset->master_players[civ].master_objects[UnitIDs[loop]].Action.tasks =
                    dataset->master_players[civ].master_objects[UnitIDs.front()].Action.tasks;
            }
        }
    }
    else
    {
        for (size_t loop = 1; loop < UnitIDs.size(); ++loop)
        {
            dataset->tasks[UnitIDs[loop]].list = dataset->tasks[UnitIDs.front()].list;
        }
    }
}

void AGE_Frame::UnitLangDLLConverter(wxCommandEvent &event)
{
    int32_t DLLValue;
    if (!TryParse(static_cast<wxTextCtrl *>(event.GetEventObject())->GetValue().ToStdString(), DLLValue))
    {
        wxMessageBox("Incorrect input!");
        return;
    }

    if (event.GetId() == Units_LanguageDLLConverter[0]->GetId())
    {
        if (GenieVersion < genie::GV_AoKA)
        {
            DLLValue += 0x10000;
        }
        else
        {
            DLLValue += 79000;
        }
        if (!AutoCopy)
        {
            dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].help_string_id = DLLValue;
        }
        else
        {
            for (short civ = 0; civ < dataset->master_players.size(); ++civ)
            {
                dataset->master_players[civ].master_objects[UnitIDs.front()].help_string_id = DLLValue;
            }
        }
    }
    else
    {
        if (GenieVersion < genie::GV_AoKA)
        {
            DLLValue += 0x20000;
        }
        else
        {
            DLLValue += 140000;
        }
        if (!AutoCopy)
        {
            dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].help_page_id = DLLValue;
        }
        else
        {
            for (short civ = 0; civ < dataset->master_players.size(); ++civ)
            {
                dataset->master_players[civ].master_objects[UnitIDs.front()].help_page_id = DLLValue;
            }
        }
    }
    wxCommandEvent e;
    OnUnitSelect(e);
}

void AGE_Frame::CreateUnitControls()
{
    //  UnitControls new things

    Tab_Units = new ATabPage(TabBar_Main);

    Units_Main = new wxBoxSizer(wxHORIZONTAL);
    Units_Units = new wxStaticBoxSizer(wxVERTICAL, Tab_Units, "Master Objects");
    //Units_Line = new wxStaticLine(Tab_Units, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL, "");
    Units_Special = new wxBoxSizer(wxHORIZONTAL);
    Units_Civs_List = new AGEComboBox(Tab_Units, &civ_names_only, AGETextCtrl::LARGE, false);
    CivComboBoxList.push_back(Units_Civs_List);
    Units_Search = new wxTextCtrl(Tab_Units, wxID_ANY);
    Units_UseAnd[0] = new wxCheckBox(Tab_Units, wxID_ANY, "And");
    Units_Search_R = new wxTextCtrl(Tab_Units, wxID_ANY);
    Units_UseAnd[1] = new wxCheckBox(Tab_Units, wxID_ANY, "And");
    Units_FilterSelector = new AGEComboBox(Tab_Units, &unit_filter_options);
    for (size_t loop = 0; loop < 2; ++loop)
    {
        Units_Searches[loop] = new wxBoxSizer(wxHORIZONTAL);
        Units_SearchFilters[loop] = new AGEComboBox(Tab_Units, &unit_filters, AGETextCtrl::LARGE);
    }
    Units_ListV = new ProperList(Tab_Units, ASize(200, 100));
    wxGridSizer *Units_Buttons = new wxGridSizer(3, 0, 0);
    wxBoxSizer *Units_Buttons1 = new wxBoxSizer(wxHORIZONTAL);
    Units_Add = new wxButton(Tab_Units, wxID_ANY, "Add", wxDefaultPosition, wxSize(10, -1));
    Units_Insert = new wxButton(Tab_Units, wxID_ANY, "Insert New", wxDefaultPosition, wxSize(10, -1));
    Units_Delete = new wxButton(Tab_Units, wxID_ANY, "Delete", wxDefaultPosition, wxSize(10, -1));
    Units_Copy = new wxButton(Tab_Units, wxID_ANY, "Copy *", wxDefaultPosition, wxSize(10, -1));
    Units_Copy->SetToolTip(
        "When \"All civs\" is not selected,\nthis and pasting works just like automatic copy,\n(from current "
        "civilization to selected ones)\ntaking \"Including sprite data\" option into account");
    Units_Paste = new wxButton(Tab_Units, wxID_ANY, "Paste", wxDefaultPosition, wxSize(10, -1));
    Units_PasteInsert = new wxButton(Tab_Units, wxID_ANY, "Ins Copies", wxDefaultPosition, wxSize(10, -1));
    Units_Info = new SolidText(Tab_Units, " Info *");
    Units_Info->SetToolTip("Add/Insert/Delete works for all civilizations\n...");
    //Units_Extract = new wxButton(Tab_Units, wxID_ANY, "Extract", wxDefaultPosition, wxSize(10, -1));
    //Units_Extract->Enable(false);
    //Units_Import = new wxButton(Tab_Units, wxID_ANY, "Import", wxDefaultPosition, wxSize(10, -1));
    //Units_Import->Enable(false);
    Units_SpecialCopy = new wxButton(Tab_Units, wxID_ANY, "S copy", wxDefaultPosition, wxSize(10, -1));
    Units_SpecialPaste = new wxButton(Tab_Units, wxID_ANY, "S paste", wxDefaultPosition, wxSize(10, -1));
    Units_Enable = new wxButton(Tab_Units, wxID_ANY, "Exist", wxDefaultPosition, wxSize(10, -1));
    Units_Disable = new wxButton(Tab_Units, wxID_ANY, "Wipe Out", wxDefaultPosition, wxSize(10, -1));
    Units_SpecialCopy_Options = new AGEComboBox(Tab_Units, &specialcopy_names, AGETextCtrl::NORMAL);
    Units_SpecialCopy_Civs = new wxCheckBox(Tab_Units, wxID_ANY, "All civs *");
    Units_SpecialCopy_Civs->SetToolTip("Whether buttons of units operate on all civs or just on the selected one\nNote "
                                       "that adding, inserting and deleting units always affect all civilizations!");

    unit_filter_options.Add("Types 10, 15, 90, 20+");
    unit_filter_options.Add("Types 30+");
    unit_filter_options.Add("Types 40+");
    unit_filter_options.Add("Types 50+");
    unit_filter_options.Add("Type 60");
    unit_filter_options.Add("Types 70+");
    unit_filter_options.Add("Type 80");
    Units_FilterSelector->Flash();

    const wxString AutoCopyHelpText = "Every civilization has their own unit data, and by default, only non-sprite "
                                      "data changes are copied to other civilizations.";
    Units_DataArea = new wxBoxSizer(wxVERTICAL);
    Units_Top_Holder = new wxBoxSizer(wxHORIZONTAL);
    Units_TopGrid_Holder = new wxWrapSizer();
    Units_AutoCopy = new wxCheckBox(Tab_Units, wxID_ANY, "Automatically");
    Units_AutoCopy->SetToolTip("It is safer to copy automatically than manually.");
    Units_CopyTo = new wxButton(Tab_Units, wxID_ANY, "Copy", wxDefaultPosition, wxSize(40, -1));
    Units_CopyGraphics = new wxCheckBox(Tab_Units, wxID_ANY, "Including sprite data");
    Units_CopyGraphics->SetToolTip(AutoCopyHelpText);
    Units_CopyToText = new SolidText(Tab_Units, " to selected civilizations: ");
    Units_SelectAll = new wxButton(Tab_Units, wxID_ANY, "All", wxDefaultPosition, wxSize(40, -1));
    Units_SelectClear = new wxButton(Tab_Units, wxID_ANY, "None", wxDefaultPosition, wxSize(40, -1));
    Units_GraphicSetText = new SolidText(Tab_Units, " Culture: ");
    Units_GraphicSet = new AGEComboBox(Tab_Units, &graphicset_names, AGETextCtrl::NORMAL);
    visibleUnitCiv = new SolidText(Tab_Units, "Civ ", wxST_NO_AUTORESIZE, wxSize(AGETextCtrl::NORMAL, -1));
    Units_Identity_Holder = new wxStaticBoxSizer(wxVERTICAL, Tab_Units, "");
    Units_Type_Holder = new wxBoxSizer(wxHORIZONTAL);
    Units_Type_Text = new SolidText(Tab_Units, "Master Type");
    Units_Type = new NumberControl(CUByte, Tab_Units, this, &uiGroupUnit, false, AGETextCtrl::SMALL);
    Units_Type_ComboBox = new AGEComboBox(Tab_Units, &unit_type_names, AGETextCtrl::LARGE);
    Units_Class = new NumberControl(CShort, Tab_Units, this, &uiGroupUnit);
    Units_Class->SetToolTip("Determines many things and works in conjunction with other variables");
    Units_Class_ComboBox[0] = new LinkedComboBox(Tab_Units, Units_Class, &class_names);
    Units_Scroller = new AScrolled(Tab_Units);
    Units_ScrollSpace = new wxBoxSizer(wxVERTICAL);
    Units_TypeArea_Holder = new wxBoxSizer(wxHORIZONTAL);
    Units_LangDLLArea_Holder = new wxStaticBoxSizer(wxVERTICAL, Units_Scroller, "String IDs");
    Units_GraphicsArea_Holder = new wxStaticBoxSizer(wxVERTICAL, Units_Scroller, "Sprites");
    SolidText *AutoCopyHelp = new SolidText(Units_Scroller, AutoCopyHelpText);
    Units_GraphicsArea1_Holder = new wxBoxSizer(wxHORIZONTAL);
    Units_GraphicsArea4_Holder = new wxBoxSizer(wxVERTICAL);
    Units_GraphicsArea5_Holder = new wxFlexGridSizer(4, 5, 5);
    Units_StatsArea_Holder = new wxStaticBoxSizer(wxVERTICAL, Units_Scroller, "Stats");
    Units_StatsArea1A_Sizer = new wxBoxSizer(wxHORIZONTAL);
    Units_StatsArea1B_Sizer = new wxBoxSizer(wxHORIZONTAL);
    Units_Garrison_Grid = new wxFlexGridSizer(4, 0, 5);
    Units_Resource_Grid = new wxFlexGridSizer(6, 0, 5);
    Units_Charge_Grid = new wxFlexGridSizer(5, 0, 5);
    Units_ProjectileArea_Holder = new wxStaticBoxSizer(wxVERTICAL, Units_Scroller, "Missiles");
    Units_P1 = new wxBoxSizer(wxHORIZONTAL);
    Units_P2 = new wxBoxSizer(wxHORIZONTAL);
    Units_P3 = new wxBoxSizer(wxHORIZONTAL);
    Units_Attributes_Holder = new wxStaticBoxSizer(wxVERTICAL, Units_Scroller, "Attributes");
    Units_AB1_Grid = new wxFlexGridSizer(3, 5, 5);
    Units_A1_Grid = new wxBoxSizer(wxHORIZONTAL);
    Units_A2_Grid = new wxBoxSizer(wxHORIZONTAL);
    Units_A3_Grid = new wxBoxSizer(wxHORIZONTAL);
    Units_A4_Grid = new wxBoxSizer(wxHORIZONTAL);
    Units_A5_Grid = new wxGridSizer(4, 0, 5);
    Units_AM1_Grid = new wxFlexGridSizer(6, 5, 5);
    Units_AS_Holder = new wxBoxSizer(wxHORIZONTAL);
    Units_AS2_Holder = new wxBoxSizer(wxHORIZONTAL);
    Units_AS1_Grid = new wxBoxSizer(wxHORIZONTAL);
    Units_LangRegular_Holder = new wxBoxSizer(wxHORIZONTAL);
    Units_LangHotKey_Holder = new wxBoxSizer(wxHORIZONTAL);
    Units_Tracking_Grid = new wxBoxSizer(wxHORIZONTAL);
    Units_Training_Grid = new wxBoxSizer(wxHORIZONTAL);
    Units_SoundsArea_Holder = new wxStaticBoxSizer(wxVERTICAL, Units_Scroller, "Sounds (that only you hear)");
    Units_SoundsArea1_Holder = new wxBoxSizer(wxHORIZONTAL);
    Units_SoundsArea2_Grid = new wxBoxSizer(wxHORIZONTAL);
    Units_Obsoletes_Holder = new wxFlexGridSizer(5, 5, 5);
    Units_Obsoletes_Area = new wxStaticBoxSizer(wxHORIZONTAL, Units_Scroller, "Obsolete Variables");
    TasksArea_Holder = new wxStaticBoxSizer(wxHORIZONTAL, Units_Scroller,
        "Tasks (Shared by all civilizations in legacy Age of Empires II and Star Wars Galactic Battlegrounds)");

    //  Invisible Holder Windows
    //  Type 10+

    Units_ID1_Holder = new wxBoxSizer(wxVERTICAL);
    Units_LanguageDLLName_Holder = new wxBoxSizer(wxVERTICAL);
    Units_LanguageDLLCreation_Holder = new wxBoxSizer(wxVERTICAL);
    Units_StandingGraphic_Holder = new wxBoxSizer(wxVERTICAL);
    Units_StandingGraphic_Grid = new wxGridSizer(2, 0, 5);
    Units_DyingGraphic_Holder = new wxBoxSizer(wxVERTICAL);
    Units_DyingGraphic_Grid = new wxGridSizer(2, 0, 5);
    Units_UndeadMode_Holder = new wxBoxSizer(wxHORIZONTAL);
    Units_HitPoints_Holder = new wxBoxSizer(wxVERTICAL);
    Units_LineOfSight_Holder = new wxBoxSizer(wxVERTICAL);
    Units_SizeRadius_Holder = new wxBoxSizer(wxVERTICAL);
    Units_SizeRadius_Grid = new wxBoxSizer(wxHORIZONTAL);
    Units_MinCollisionSizeMultiplier_Holder = new wxBoxSizer(wxVERTICAL);
    Units_TrainSound_Holder = new wxBoxSizer(wxVERTICAL);
    Units_DamageSound_Holder = new wxBoxSizer(wxVERTICAL);
    Units_DeadUnitID_Holder = new wxBoxSizer(wxVERTICAL);
    Units_BloodUnitID_Holder = new wxBoxSizer(wxVERTICAL);
    Units_SortNumber_Holder = new wxBoxSizer(wxVERTICAL);
    Units_CanBeBuiltOn_Holder = new wxBoxSizer(wxHORIZONTAL);
    Units_IconID_Holder = new wxBoxSizer(wxVERTICAL);
    wxSizer *Units_IconID_Grid = new wxBoxSizer(wxHORIZONTAL);
    Units_HideInEditor_Holder = new wxBoxSizer(wxHORIZONTAL);
    Units_Portrait_Holder = new wxBoxSizer(wxVERTICAL);
    Units_Enabled_Holder = new wxBoxSizer(wxHORIZONTAL);
    Units_Disabled_Holder = new wxBoxSizer(wxHORIZONTAL);
    Units_PlacementSideTerrain_Holder = new wxBoxSizer(wxVERTICAL);
    Units_PlacementSideTerrainGrid_Holder = new wxGridSizer(2, 0, 5);
    Units_PlacementTerrain_Holder = new wxBoxSizer(wxVERTICAL);
    Units_PlacementTerrainGrid_Holder = new wxGridSizer(2, 0, 5);
    Units_ClearanceSize_Holder = new wxBoxSizer(wxVERTICAL);
    Units_ClearanceSize_Grid = new wxBoxSizer(wxHORIZONTAL);
    Units_HillMode_Holder = new wxBoxSizer(wxVERTICAL);
    Units_FogVisibility_Holder = new wxBoxSizer(wxVERTICAL);
    Units_TerrainRestriction_Holder = new wxBoxSizer(wxVERTICAL);
    Units_FlyMode_Holder = new wxBoxSizer(wxHORIZONTAL);
    Units_BlastDefenseLevel_Holder = new wxBoxSizer(wxVERTICAL);
    Units_CombatLevel_Holder = new wxBoxSizer(wxVERTICAL);
    Units_InteractionMode_Holder = new wxBoxSizer(wxVERTICAL);
    Units_MinimapMode_Holder = new wxBoxSizer(wxVERTICAL);
    Units_InterfaceKind_Holder = new wxBoxSizer(wxVERTICAL);
    Units_MultipleAttributeMode_Holder = new wxBoxSizer(wxVERTICAL);
    Units_MinimapColor_Holder = new wxBoxSizer(wxVERTICAL);
    Units_LanguageDLLHelp_Holder = new wxBoxSizer(wxVERTICAL);
    Units_LanguageDLLConverter_Holder[0] = new wxBoxSizer(wxVERTICAL);
    Units_LanguageDLLConverter_Holder[1] = new wxBoxSizer(wxVERTICAL);
    Units_LanguageDLLHotKeyText_Holder = new wxBoxSizer(wxVERTICAL);
    Units_Recyclable_Holder = new wxBoxSizer(wxHORIZONTAL);
    Units_TrackAsResource_Holder = new wxBoxSizer(wxHORIZONTAL);
    Units_CreateDoppelgangerOnDeath_Holder = new wxBoxSizer(wxVERTICAL);
    Units_ResourceGroup_Holder = new wxBoxSizer(wxVERTICAL);
    Units_OcclusionMode_Holder = new wxBoxSizer(wxVERTICAL);
    Units_ObstructionType_Holder = new wxBoxSizer(wxVERTICAL);
    Units_ObstructionClass_Holder = new wxBoxSizer(wxVERTICAL);
    Units_Trait_Holder = new wxBoxSizer(wxVERTICAL);
    Units_Civ_Holder = new wxBoxSizer(wxVERTICAL);
    Units_Nothing_Holder = new wxBoxSizer(wxVERTICAL);
    Units_SelectionEffect_Holder = new wxBoxSizer(wxVERTICAL);
    Units_EditorSelectionColour_Holder = new wxBoxSizer(wxVERTICAL);
    Units_SelectionRadius_Holder = new wxBoxSizer(wxVERTICAL);
    Units_ResourceStorageHeader_Holder = new wxStaticBoxSizer(wxHORIZONTAL, Units_Scroller, "Resource Storages");
    Units_ResourceStorage_Texts = new wxBoxSizer(wxVERTICAL);
    for (wxBoxSizer *&sizer : Units_ResourceStorage_Holder)
    {
        sizer = new wxBoxSizer(wxVERTICAL);
    }
    Units_SelectionSound_Holder = new wxBoxSizer(wxVERTICAL);
    Units_DyingSound_Holder = new wxBoxSizer(wxVERTICAL);
    Units_AttackReaction_Holder = new wxBoxSizer(wxVERTICAL);
    Units_ConvertTerrain_Holder = new wxBoxSizer(wxVERTICAL);
    Units_Name_Holder = new wxBoxSizer(wxVERTICAL);
    Units_Name2_Holder = new wxBoxSizer(wxVERTICAL);
    Units_Unitline_Holder = new wxBoxSizer(wxVERTICAL);
    Units_MinTechLevel_Holder = new wxBoxSizer(wxVERTICAL);
    Units_CopyID_Holder = new wxBoxSizer(wxVERTICAL);
    Units_BaseID_Holder = new wxBoxSizer(wxVERTICAL);
    Units_TelemetryID_Holder = new wxBoxSizer(wxVERTICAL);

    //  Type 20+

    Units_Speed_Holder = new wxBoxSizer(wxVERTICAL);

    //  Type 30+

    Units_WalkingGraphic_Holder = new wxBoxSizer(wxVERTICAL);
    Units_WalkingGraphic_Grid = new wxGridSizer(2, 0, 5);
    Units_RotationSpeed_Holder = new wxBoxSizer(wxVERTICAL);
    Units_SizeClass_Holder = new wxBoxSizer(wxVERTICAL);
    Units_TrackingUnit_Holder = new wxBoxSizer(wxVERTICAL);
    Units_TrackingUnitMode_Holder = new wxBoxSizer(wxVERTICAL);
    Units_TrackingUnitDensity_Holder = new wxBoxSizer(wxVERTICAL);
    Units_MoveAlgorithm_Holder = new wxBoxSizer(wxVERTICAL);
    Units_RotationAngles_Holder = new wxBoxSizer(wxVERTICAL);
    Units_RotationAngles_Grid = new wxFlexGridSizer(5, 0, 5);

    //  Type 40+

    Units_DefaultTaskID_Holder = new wxBoxSizer(wxVERTICAL);
    Units_SearchRadius_Holder = new wxBoxSizer(wxVERTICAL);
    Units_TaskSwapGroup_Holder = new wxBoxSizer(wxVERTICAL);
    Units_AttackSound_Holder = new wxBoxSizer(wxVERTICAL);
    Units_MoveSound_Holder = new wxBoxSizer(wxVERTICAL);
    Units_RunPattern_Holder = new wxBoxSizer(wxVERTICAL);
    Units_Exists_Holder = new wxBoxSizer(wxVERTICAL);

    //  Type 50+

    Units_BaseArmor_Holder = new wxBoxSizer(wxVERTICAL);
    Units_DefenseTerrainBonus_Holder = new wxBoxSizer(wxVERTICAL);
    Units_BonusDamageResistance_Holder = new wxBoxSizer(wxVERTICAL);
    Units_MaxRange_Holder = new wxBoxSizer(wxVERTICAL);
    Units_BlastWidth_Holder = new wxBoxSizer(wxVERTICAL);
    Units_ReloadTime_Holder = new wxBoxSizer(wxVERTICAL);
    Units_ProjectileUnitID_Holder = new wxBoxSizer(wxVERTICAL);
    Units_AccuracyPercent_Holder = new wxBoxSizer(wxVERTICAL);
    Units_TowerMode_Holder = new wxBoxSizer(wxVERTICAL);
    Units_Delay_Holder = new wxBoxSizer(wxVERTICAL);
    Units_GraphicDisplacement_Holder = new wxBoxSizer(wxVERTICAL);
    Units_GraphicDisplacement_Grid = new wxBoxSizer(wxHORIZONTAL);
    Units_BlastAttackLevel_Holder = new wxBoxSizer(wxVERTICAL);
    Units_BlastDamage_Holder = new wxBoxSizer(wxVERTICAL);
    Units_FriendlyFire_Holder = new wxBoxSizer(wxVERTICAL);
    Units_DamageReflection_Holder = new wxBoxSizer(wxVERTICAL);
    Units_InterruptFrame_Holder = new wxBoxSizer(wxVERTICAL);
    Units_MinRange_Holder = new wxBoxSizer(wxVERTICAL);
    Units_AccuracyDispersion_Holder = new wxBoxSizer(wxVERTICAL);
    Units_AttackGraphic_Holder = new wxBoxSizer(wxVERTICAL);
    Units_DisplayedMeleeArmour_Holder = new wxBoxSizer(wxVERTICAL);
    Units_DisplayedAttack_Holder = new wxBoxSizer(wxVERTICAL);
    Units_DisplayedRange_Holder = new wxBoxSizer(wxVERTICAL);
    Units_DisplayedReloadTime_Holder = new wxBoxSizer(wxVERTICAL);
    Units_AttackGraphic2_Holder = new wxBoxSizer(wxVERTICAL);

    //  Type 60 only

    Units_ProjectileType_Holder = new wxBoxSizer(wxVERTICAL);
    Units_SmartMode_Holder = new wxBoxSizer(wxVERTICAL);
    Units_HitMode_Holder = new wxBoxSizer(wxVERTICAL);
    Units_VanishMode_Holder = new wxBoxSizer(wxVERTICAL);
    Units_AreaEffectSpecials_Holder = new wxBoxSizer(wxVERTICAL);
    Units_ProjectileArc_Holder = new wxBoxSizer(wxVERTICAL);

    //  Type 70+

    Units_CostHeader_Holder = new wxStaticBoxSizer(wxHORIZONTAL, Units_Scroller, "Costs");
    Unit_Cost_Texts = new wxBoxSizer(wxVERTICAL);
    for (wxBoxSizer *&sizer : Unit_Cost_Sizers)
    {
        sizer = new wxBoxSizer(wxVERTICAL);
    }
    Units_RearAttackModifier_Holder = new wxBoxSizer(wxVERTICAL);
    Units_FlankAttackModifier_Holder = new wxBoxSizer(wxVERTICAL);
    Units_CreatableType_Holder = new wxBoxSizer(wxVERTICAL);
    Units_HeroMode_Holder = new wxBoxSizer(wxHORIZONTAL);
    Units_GarrisonGraphic_Holder = new wxBoxSizer(wxVERTICAL);
    Units_MissileCount_Holder = new wxBoxSizer(wxVERTICAL);
    Units_MissileDuplicationCount_Holder = new wxBoxSizer(wxVERTICAL);
    Units_AttackMissileDuplicationSpawning_Holder = new wxBoxSizer(wxVERTICAL);
    Units_AttackMissileDuplicationSpawning_Grid = new wxBoxSizer(wxHORIZONTAL);
    Units_AttackMissileDuplicationUnit_Holder = new wxBoxSizer(wxVERTICAL);
    Units_ChargeProjectileUnit_Holder = new wxBoxSizer(wxVERTICAL);
    Units_ChargingGraphic_Holder = new wxBoxSizer(wxVERTICAL);
    Units_ChargingMode_Holder = new wxBoxSizer(wxVERTICAL);
    Units_AttackPriority_Holder = new wxBoxSizer(wxVERTICAL);
    Units_InvulnerabilityLevel_Holder = new wxBoxSizer(wxVERTICAL);
    Units_ButtonIconID_Holder = new wxBoxSizer(wxVERTICAL);
    Units_ButtonShortTooltipID_Holder = new wxBoxSizer(wxVERTICAL);
    Units_ButtonExtendedTooltipID_Holder = new wxBoxSizer(wxVERTICAL);
    Units_ButtonHotkeyAction_Holder = new wxBoxSizer(wxVERTICAL);
    Units_DisplayedPierceArmour_Holder = new wxBoxSizer(wxVERTICAL);
    Units_SpawningGraphic_Holder = new wxBoxSizer(wxVERTICAL);
    Units_UpgradeGraphic_Holder = new wxBoxSizer(wxVERTICAL);
    Units_HeroGlowGraphic_Holder = new wxBoxSizer(wxVERTICAL);
    Units_IdleAttackGraphic_Holder = new wxBoxSizer(wxVERTICAL);
    Units_ChargeTarget_Holder = new wxBoxSizer(wxVERTICAL);

    //  Type 80

    Units_ConstructionGraphicID_Holder = new wxBoxSizer(wxVERTICAL);
    Units_SnowGraphicID_Holder = new wxBoxSizer(wxVERTICAL);
    Units_DestructionGraphicID_Holder = new wxBoxSizer(wxVERTICAL);
    Units_DestructionRubbleGraphicID_Holder = new wxBoxSizer(wxVERTICAL);
    Units_ResearchingGraphic_Holder = new wxBoxSizer(wxVERTICAL);
    Units_ResearchCompletedGraphic_Holder = new wxBoxSizer(wxVERTICAL);
    Units_AdjacentMode_Holder = new wxBoxSizer(wxHORIZONTAL);
    Units_IconAngle_Holder = new wxBoxSizer(wxVERTICAL);
    Units_BuildAndVanish_Holder = new wxBoxSizer(wxHORIZONTAL);
    Units_StackUnitID_Holder = new wxBoxSizer(wxVERTICAL);
    Units_TerrainID_Holder = new wxBoxSizer(wxVERTICAL);
    Units_OldOverlayID_Holder = new wxBoxSizer(wxVERTICAL);
    Units_ResearchID_Holder = new wxBoxSizer(wxVERTICAL);
    Units_CanBurn_Holder = new wxBoxSizer(wxVERTICAL);
    Units_AnnexUnit1_Holder = new wxBoxSizer(wxVERTICAL);
    Units_AnnexUnit_Grid = new wxGridSizer(4, 0, 5);
    Units_AnnexUnitMisplacement1_Holder = new wxBoxSizer(wxVERTICAL);
    Units_AnnexUnitMisplacement_Grid = new wxGridSizer(4, 0, 5);
    Units_HeadUnit_Holder = new wxBoxSizer(wxVERTICAL);
    Units_TransformUnit_Holder = new wxBoxSizer(wxVERTICAL);
    Units_TransformSound_Holder = new wxBoxSizer(wxVERTICAL);
    Units_ConstructionSound_Holder = new wxBoxSizer(wxVERTICAL);
    Units_GarrisonRepairRate_Holder = new wxBoxSizer(wxVERTICAL);
    Units_PileUnit_Holder = new wxBoxSizer(wxVERTICAL);
    Units_LootSwitch_Holder = new wxBoxSizer(wxVERTICAL);
    Units_LootSwitch_Grid = new wxGridSizer(6, 0, 5);

    //  Data Container Names
    //  Type 10+

    Units_ID1_Text = new SolidText(Tab_Units, " ID");
    Units_LanguageDLLName_Text = new SolidText(Units_Scroller, " String ID *");
    Units_LanguageDLLCreation_Text = new SolidText(Units_Scroller, " String ID 2");
    Units_Class_Text = new SolidText(Tab_Units, "  Object Group");
    Units_StandingGraphic_Text = new SolidText(Units_Scroller, " Sprite / Sprite 2 *");
    Units_DyingGraphic_Text = new SolidText(Units_Scroller, " Death Sprite / Undead Sprite");
    Units_HitPoints_Text = new SolidText(Units_Scroller, " Hit Points *");
    Units_LineOfSight_Text = new SolidText(Units_Scroller, " Line of Sight *");
    Units_GarrisonCapacity_Text = new SolidText(Units_Scroller, " Obj Max");
    Units_SizeRadius_Text = new SolidText(Units_Scroller, " Radius XYZ *");
    Units_MinCollisionSizeMultiplier_Text = new SolidText(Units_Scroller, " Min CS Multiplier *");
    Units_TrainSound_Text = new SolidText(Units_Scroller, " Created Sound");
    Units_DamageSound_Text = new SolidText(Units_Scroller, " Damage Sound");
    Units_DeadUnitID_Text = new SolidText(Units_Scroller, " Death Spawn Obj ID");
    Units_BloodUnitID_Text = new SolidText(Units_Scroller, " Blood Unit");
    Units_SortNumber_Text = new SolidText(Units_Scroller, " Sort Number *");
    Units_IconID_Text = new SolidText(Units_Scroller, " Button *");
    Units_Portrait_Text = new SolidText(Units_Scroller, " Portrait Pict *");
    Units_PlacementSideTerrain_Text = new SolidText(Units_Scroller, " Tile Req 1 / 2 *");
    Units_PlacementTerrain_Text = new SolidText(Units_Scroller, " Center Tile Req 1 / 2");
    Units_ClearanceSize_Text = new SolidText(Units_Scroller, " Construction Radius XY");
    Units_HillMode_Text = new SolidText(Units_Scroller, " Elevation Flag *");
    Units_TerrainRestriction_Text = new SolidText(Units_Scroller, " Terrain *");
    Units_ResourceCapacity_Text = new SolidText(Units_Scroller, " Attr. Max Amount");
    Units_ResourceDecay_Text = new SolidText(Units_Scroller, " Attribute Rot *");
    Units_BlastDefenseLevel_Text = new SolidText(Units_Scroller, " Area Eff. Obj Level *");
    Units_CombatLevel_Text = new SolidText(Units_Scroller, " Combat Level *");
    Units_InteractionMode_Text = new SolidText(Units_Scroller, " Select Level *");
    Units_MinimapMode_Text = new SolidText(Units_Scroller, " Map Draw Level *");
    Units_InterfaceKind_Text = new SolidText(Units_Scroller, " Unit Level *");
    Units_MultipleAttributeMode_Text = new SolidText(Units_Scroller, " Multiple Attr. Mod *");
    Units_MinimapColor_Text = new SolidText(Units_Scroller, " Map Color *");
    Units_LanguageDLLHelp_Text = new SolidText(Units_Scroller, " Help String ID *");
    Units_LanguageDLLConverter_Text[0] = new SolidText(Units_Scroller, " Help Converter *");
    Units_LanguageDLLConverter_Text[1] = new SolidText(Units_Scroller, " Help Page Converter *");
    Units_LanguageDLLHotKeyText_Text = new SolidText(Units_Scroller, " Help Page ID *");
    Units_HotKey_Text = new SolidText(Units_Scroller, " Hotkey ID *");
    Units_CreateDoppelgangerOnDeath_Text = new SolidText(Units_Scroller, " Doppleganger *");
    Units_ResourceGroup_Text = new SolidText(Units_Scroller, " Resource Group *");
    Units_OcclusionMode_Text = new SolidText(Units_Scroller, " Occlusion Flag *");
    Units_ObstructionType_Text = new SolidText(Units_Scroller, " Obstruction Type *");
    Units_ObstructionClass_Text = new SolidText(Units_Scroller, " Obstruction Class *");
    Units_Trait_Text = new SolidText(Units_Scroller, " Object Flags *");
    Units_Civ_Text = new SolidText(Units_Scroller, " Civilization");
    Units_Nothing_Text = new SolidText(Units_Scroller, " Trait Piece *");
    Units_SelectionEffect_Text = new SolidText(Units_Scroller, " Draw Flag *");
    Units_EditorSelectionColour_Text = new SolidText(Units_Scroller, " Draw Color");
    Units_SelectionRadius_Text = new SolidText(Units_Scroller, " Outline Radius XYZ *");
    ResourceStorage_Type_Text =
        new SolidText(Units_Scroller, "Attr. Type Held", wxALIGN_RIGHT | wxST_NO_AUTORESIZE, wxSize(90, -1));
    ResourceStorage_Amount_Text =
        new SolidText(Units_Scroller, "Attr. Amount", wxALIGN_RIGHT | wxST_NO_AUTORESIZE, wxSize(90, -1));
    ResourceStorage_Mode_Text =
        new SolidText(Units_Scroller, "Attribute Flag *", wxALIGN_RIGHT | wxST_NO_AUTORESIZE, wxSize(90, -1));
    Units_SelectionSound_Text = new SolidText(Units_Scroller, " Selected Sound");
    Units_DyingSound_Text = new SolidText(Units_Scroller, " Death Sound");
    Units_AttackReaction_Text = new SolidText(Units_Scroller, " Attack Reaction *");
    Units_ConvertTerrain_Text = new SolidText(Units_Scroller, " Convert Terrain *");
    Units_Name_Text = new SolidText(Tab_Units, " Name");
    Units_Name2_Text = new SolidText(Tab_Units, " Internal Name 2");
    Units_Unitline_Text = new SolidText(Units_Scroller, " AI Unitline");
    Units_MinTechLevel_Text = new SolidText(Units_Scroller, " Min Tech Level");
    Units_CopyID_Text = new SolidText(Tab_Units, " Copy ID");
    Units_BaseID_Text = new SolidText(Tab_Units, " Base ID");
    Units_TelemetryID_Text = new SolidText(Tab_Units, " Tracking ID");

    //  Type 20+

    Units_Speed_Text = new SolidText(Units_Scroller, " Speed");

    //  Type 30+

    Units_WalkingGraphic_Text = new SolidText(Units_Scroller, " Move Sprite / Run Sprite");
    Units_RotationSpeed_Text = new SolidText(Units_Scroller, " Turn Speed *");
    Units_SizeClass_Text = new SolidText(Units_Scroller, " Size Class");
    Units_TrackingUnit_Text = new SolidText(Units_Scroller, " Obj Trail ID");
    Units_TrackingUnitMode_Text = new SolidText(Units_Scroller, " Obj Trail Options *");
    Units_TrackingUnitDensity_Text = new SolidText(Units_Scroller, " Obj Trail Spacing *");
    Units_MoveAlgorithm_Text = new SolidText(Units_Scroller, " Move Algorithm");
    Units_RotationAngles_Label = " Rotation Factors *";
    Units_RotationAngles_Text = new SolidText(Units_Scroller, Units_RotationAngles_Label);
    Units_TurnStats_Text[0] = new SolidText(Units_Scroller, " Turn Radius");
    Units_TurnStats_Text[1] = new SolidText(Units_Scroller, " Turn Radius Speed");
    Units_TurnStats_Text[2] = new SolidText(Units_Scroller, " Max Yaw Moving");
    Units_TurnStats_Text[3] = new SolidText(Units_Scroller, " Stat. Yaw Rev. Time");
    Units_TurnStats_Text[4] = new SolidText(Units_Scroller, " Max Yaw Stationary");

    //  Type 40+

    Units_SearchRadius_Text = new SolidText(Units_Scroller, " Search Radius");
    Units_WorkRate_Text = new SolidText(Units_Scroller, " Work Rate");
    Units_TaskSwapGroup_Text = new SolidText(Units_Scroller, " Task by Group *");
    Units_AttackSound_Text = new SolidText(Units_Scroller, " Command Sound");
    Units_MoveSound_Text = new SolidText(Units_Scroller, " Move Sound");
    Units_Exists_Text = new SolidText(Units_Scroller, " Exists");

    //  Type 50+

    Units_BaseArmor_Text = new SolidText(Units_Scroller, " Base Armor *");
    Units_DefenseTerrainBonus_Text = new SolidText(Units_Scroller, " Defense Terrain Bonus *");
    Units_BonusDamageResistance_Text = new SolidText(Units_Scroller, " Bonus Damage Resist *");
    Units_MaxRange_Text = new SolidText(Units_Scroller, " Weapon Range");
    Units_BlastWidth_Text = new SolidText(Units_Scroller, " Area Effect Range *");
    Units_ReloadTime_Text = new SolidText(Units_Scroller, " Speed of Attack");
    Units_ProjectileUnitID_Text = new SolidText(Units_Scroller, " Missile ID");
    Units_AccuracyPercent_Text = new SolidText(Units_Scroller, " Base Hit Chance");
    Units_Delay_Text = new SolidText(Units_Scroller, " Fire Missile at Frame *");
    Units_GraphicDisplacement_Text = new SolidText(Units_Scroller, " Weapon Offset XYZ *");
    Units_BlastAttackLevel_Text = new SolidText(Units_Scroller, " Area Effect Level *");
    Units_BlastDamage_Text = new SolidText(Units_Scroller, " Blast Damage *");
    Units_FriendlyFire_Text = new SolidText(Units_Scroller, " Friendly Fire Damage *");
    Units_DamageReflection_Text =
        new SolidText(Units_Scroller, " Dmg Reflection *"); // Need a short name for the layout.
    Units_InterruptFrame_Text = new SolidText(Units_Scroller, " Interrupt Frame *");
    Units_MinRange_Text = new SolidText(Units_Scroller, " Min. Weapon Range");
    Units_AccuracyDispersion_Text = new SolidText(Units_Scroller, " Missed Missile Spread *");
    Units_AttackGraphic_Text = new SolidText(Units_Scroller, " Fight Sprite");
    Units_AttackGraphic2_Text = new SolidText(Units_Scroller, " Fight Sprite 2");
    Units_DisplayedMeleeArmour_Text = new SolidText(Units_Scroller, " Orig. Armor");
    Units_DisplayedAttack_Text = new SolidText(Units_Scroller, " Orig. Weapon");
    Units_DisplayedRange_Text = new SolidText(Units_Scroller, " Orig. Weapon Range");
    Units_DisplayedReloadTime_Text = new SolidText(Units_Scroller, " Orig. Speed of Attack");

    //  Type 60 only

    Units_ProjectileType_Text = new SolidText(Units_Scroller, " Missile Type *");
    Units_SmartMode_Text = new SolidText(Units_Scroller, " Targeting Type *");
    Units_HitMode_Text = new SolidText(Units_Scroller, " Missile Hit Info *");
    Units_VanishMode_Text = new SolidText(Units_Scroller, " Missile Die Info *");
    Units_AreaEffectSpecials_Text = new SolidText(Units_Scroller, " Area Effect Specials *");
    Units_ProjectileArc_Text = new SolidText(Units_Scroller, " Ballistics Ratio");

    //  Type 70+

    Units_CostType_Text = new SolidText(Units_Scroller, "Type", wxALIGN_RIGHT | wxST_NO_AUTORESIZE, wxSize(90, -1));
    Units_CostAmount_Text = new SolidText(Units_Scroller, "Amount", wxALIGN_RIGHT | wxST_NO_AUTORESIZE, wxSize(90, -1));
    Units_CostUsed_Text = new SolidText(Units_Scroller, "Flag", wxALIGN_RIGHT | wxST_NO_AUTORESIZE, wxSize(90, -1));
    Units_RearAttackModifier_Text = new SolidText(Units_Scroller, " Rear Attack Mod.");
    Units_FlankAttackModifier_Text = new SolidText(Units_Scroller, " Flank Attack Mod.");
    Units_CreatableType_Text = new SolidText(Units_Scroller, " Tribe Unit Type *");
    Units_GarrisonGraphic_Text = new SolidText(Units_Scroller, " Garrison Sprite");
    Units_MissileCount_Text = new SolidText(Units_Scroller, " Volley Fire Amount *");
    Units_MissileDuplicationCount_Text = new SolidText(Units_Scroller, " Max Attacks in Volley *");
    Units_AttackMissileDuplicationSpawning_Text = new SolidText(Units_Scroller, " Volley Spread XY / Start Spread Adjustment *");
    Units_AttackMissileDuplicationUnit_Text = new SolidText(Units_Scroller, " Volley Missile ID *");
    Units_ChargeProjectileUnit_Text = new SolidText(Units_Scroller, " Charge Projectile Unit *");
    Units_ChargingGraphic_Text = new SolidText(Units_Scroller, " Special Attack Sprite *");
    Units_ChargingMode_Text = new SolidText(Units_Scroller, " Special Attack Flag *");
    Units_AttackPriority_Text = new SolidText(Units_Scroller, " Attack Priority *");
    Units_InvulnerabilityLevel_Text = new SolidText(Units_Scroller, " Invulnerability Level *");
    Units_ButtonIconID_Text = new SolidText(Units_Scroller, " Button Icon *");
    Units_ButtonShortTooltipID_Text = new SolidText(Units_Scroller, " Short Tooltip *");
    Units_ButtonExtendedTooltipID_Text = new SolidText(Units_Scroller, " Long Tooltip *");
    Units_ButtonHotkeyAction_Text = new SolidText(Units_Scroller, " Hotkey Action *");
    Units_DisplayedPierceArmour_Text = new SolidText(Units_Scroller, " Orig. Pierce Armor");
    Units_SpawningGraphic_Text = new SolidText(Units_Scroller, " Spawning Sprite");
    Units_UpgradeGraphic_Text = new SolidText(Units_Scroller, " Upgrade Sprite");
    Units_HeroGlowGraphic_Text = new SolidText(Units_Scroller, " Hero Glow Sprite");
    Units_IdleAttackGraphic_Text = new SolidText(Units_Scroller, " Idle Attack Sprite");
    Units_MaxCharge_Text = new SolidText(Units_Scroller, " Max Charge");
    Units_RechargeRate_Text = new SolidText(Units_Scroller, " Recharge Rate");
    Units_ChargeEvent_Text = new SolidText(Units_Scroller, " Charge Event *");
    Units_ChargeType_Text = new SolidText(Units_Scroller, " Charge Type *");
    Units_ChargeTarget_Text = new SolidText(Units_Scroller, " Charge Target *");
    Units_MinConversionTimeMod_Text = new SolidText(Units_Scroller, " Min Conv Time *");
    Units_MaxConversionTimeMod_Text = new SolidText(Units_Scroller, " Max Conv Time *");
    Units_GarrisonFirepower_Text = new SolidText(Units_Scroller, " Garrison Firepower *");
    Units_ConversionChanceMod_Text = new SolidText(Units_Scroller, " Conv Chance *");

    //  Type 80

    Units_ConstructionGraphicID_Text = new SolidText(Units_Scroller, " Construction Sprite");
    Units_SnowGraphicID_Text = new SolidText(Units_Scroller, " Snow Sprite");
    Units_DestructionGraphicID_Text = new SolidText(Units_Scroller, " Destruction Sprite");
    Units_DestructionRubbleGraphicID_Text = new SolidText(Units_Scroller, " Destruction Rubble Sprite");
    Units_ResearchingGraphic_Text = new SolidText(Units_Scroller, " Researching Sprite");
    Units_ResearchCompletedGraphic_Text = new SolidText(Units_Scroller, " Research Completed Sprite");
    Units_IconAngle_Text = new SolidText(Units_Scroller, " Facet *");
    Units_StackUnitID_Text = new SolidText(Units_Scroller, " On Build Make Obj *");
    Units_TerrainID_Text = new SolidText(Units_Scroller, " On Build Make Tile *");
    Units_OldOverlayID_Text = new SolidText(Units_Scroller, " On Build Make Overlay *");
    Units_ResearchID_Text = new SolidText(Units_Scroller, " On Build Make Tech *");
    Units_CanBurn_Text = new SolidText(Units_Scroller, " Can Burn");
    Units_AnnexUnit_Text = new SolidText(Units_Scroller, " Linked ID");
    Units_AnnexUnitMisplacement_Text = new SolidText(Units_Scroller, " Linked X / Y");
    Units_HeadUnit_Text = new SolidText(Units_Scroller, " Construction ID *");
    Units_TransformUnit_Text = new SolidText(Units_Scroller, " Open Close ID *");
    Units_TransformSound_Text = new SolidText(Units_Scroller, " Open Close Sound *");
    Units_ConstructionSound_Text = new SolidText(Units_Scroller, " Construction Sound");
    Units_GarrisonType_Text = new SolidText(Units_Scroller, " Garrison Units *");
    Units_GarrisonHealRate_Text = new SolidText(Units_Scroller, " Garrison Heal Rate *");
    Units_GarrisonRepairRate_Text = new SolidText(Units_Scroller, " Garrison Repair Rate");
    Units_PileUnit_Text = new SolidText(Units_Scroller, " Salvage ID *");
    Units_LootSwitch_Text = new SolidText(Units_Scroller, " Pillage Attr *");

    //  Data Containers

    Units_ID1 = new NumberControl(CShort, Tab_Units, this, nullptr, true, AGETextCtrl::SMALL);
    Units_CopyID = new NumberControl(CShort, Tab_Units, this, nullptr, true, AGETextCtrl::SMALL);
    Units_BaseID = new NumberControl(CShort, Tab_Units, this, nullptr, true, AGETextCtrl::SMALL);
    Units_TelemetryID = new NumberControl(CShort, Tab_Units, this, &uiGroupUnit);
    Units_Name = new StringControl(Tab_Units, this, &uiGroupUnit, maxStringlength, false);
    Units_Name2 = new StringControl(Tab_Units, this, &uiGroupUnit, maxStringlength, false);
    Units_LanguageDLLName = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit, false);
    Units_LanguageDLLName->SetToolTip(
        "Usual Unit File Pattern for The Conquerors\nString ID: 5000-5999\n"
        "String ID 2: String ID +1000\nHotkey ID: String ID 2 +10000\nHelp String ID: String ID +100000, in file String ID +21000\n"
        "Help Page ID: String ID +150000, in file String ID +10000\nTech Tree: String ID +9000");
    Units_DLL_LanguageName = new TextIndexControl(Units_Scroller, ASize(200, 25));
    Units_LanguageDLLCreation = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit, false);
    Units_DLL_LanguageCreation = new TextIndexControl(Units_Scroller, ASize(200, 25));
    Units_DLL_HotKey4 = new TextIndexControl(Units_Scroller, ASize(100, 25));
    Units_LanguageDLLHelp = new NumberControl(CLong, Units_Scroller, this, &uiGroupUnit, false);
    Units_LanguageDLLHelp->SetToolTip("100000 + String ID\nThis is linked to the help text below");
    Units_LanguageDLLConverter[0] =
        new wxTextCtrl(Units_Scroller, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER);
    Units_LanguageDLLConverter[0]->SetToolTip(
        "Hit enter to get the correction into dat file" /* Language help text in file\nHit enter to get the correction into dat file */);
    Units_DLL_LanguageHelp = new TextIndexControl(Units_Scroller, ASize(610, 55));
    Units_LanguageDLLHotKeyText = new NumberControl(CLong, Units_Scroller, this, &uiGroupUnit, false);
    Units_LanguageDLLHotKeyText->SetToolTip("150000 + String ID\nThis seems to be used only in AoE (not "
                                            "RoR)\nThis language line has other purposes in SWGB and CC");
    Units_LanguageDLLConverter[1] =
        new wxTextCtrl(Units_Scroller, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER);
    Units_LanguageDLLConverter[1]->SetToolTip(
        "Hit enter to get the correction into dat file" /* Language hotkey text in file\nHit enter to get the correction into dat file */);
    Units_DLL_LanguageHKText = new TextIndexControl(Units_Scroller, ASize(610, 25));

    wxArrayString choices;
    choices.Add("Sprite" /* Stand 1 */);
    choices.Add("Sprite 2");
    choices.Add("Death");
    choices.Add("Undead");
    choices.Add("Move" /* Walk */);
    choices.Add("Run");
    choices.Add("Construct");
    choices.Add("Fight");
    slp_radio = new wxRadioBox(Units_Scroller, wxID_ANY, "Sprite view", wxDefaultPosition, wxDefaultSize, choices);
    slp_snow = new wxCheckBox(Units_Scroller, wxID_ANY, "Snow");
    slp_garrison = new wxCheckBox(Units_Scroller, wxID_ANY, "Garrison");
    wxSizer *sizer_slp = new wxBoxSizer(wxHORIZONTAL);
    wxSizer *sizer_slp2 = new wxBoxSizer(wxVERTICAL);
    Units_DamageGraphics = new wxStaticBoxSizer(wxHORIZONTAL, Units_Scroller, "Damage Sprites");
    Units_DamageGraphics_ListArea = new wxBoxSizer(wxVERTICAL);
    Units_DamageGraphics_Search = new wxTextCtrl(Units_Scroller, wxID_ANY);
    Units_DamageGraphics_Search_R = new wxTextCtrl(Units_Scroller, wxID_ANY);
    Units_DamageGraphics_ListV = new ProperList(Units_Scroller, ASize(140, 100));
    Units_DamageGraphics_Buttons = new wxGridSizer(3, 0, 0);
    Units_DamageGraphics_Add = new wxButton(Units_Scroller, wxID_ANY, "Add", wxDefaultPosition, wxSize(10, -1));
    Units_DamageGraphics_Insert = new wxButton(Units_Scroller, wxID_ANY, "Ins New", wxDefaultPosition, wxSize(10, -1));
    Units_DamageGraphics_Delete = new wxButton(Units_Scroller, wxID_ANY, "Delete", wxDefaultPosition, wxSize(10, -1));
    Units_DamageGraphics_Copy = new wxButton(Units_Scroller, wxID_ANY, "Copy *", wxDefaultPosition, wxSize(10, -1));
    Units_DamageGraphics_Copy->SetToolTip(
        "When \"All civs\" is not selected,\nthis and pasting works only for current civilization");
    Units_DamageGraphics_Paste = new wxButton(Units_Scroller, wxID_ANY, "Paste", wxDefaultPosition, wxSize(10, -1));
    Units_DamageGraphics_PasteInsert =
        new wxButton(Units_Scroller, wxID_ANY, "Ins Cpys", wxDefaultPosition, wxSize(10, -1));
    Units_DamageGraphics_CopyToUnits =
        new wxButton(Units_Scroller, wxID_ANY, "Copy all to selected units", wxDefaultPosition, wxSize(10, -1));
    Units_DamageGraphics_Holder_Data = new wxBoxSizer(wxVERTICAL);
    slp_dmg_unit = new wxCheckBox(Units_Scroller, wxID_ANY, "View damage sprite");
    DamageGraphics_GraphicID_Holder = new wxBoxSizer(wxVERTICAL);
    DamageGraphics_GraphicID_Text = new SolidText(Units_Scroller, " Sprite");
    DamageGraphics_GraphicID = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnitDmgGraphic, false);
    DamageGraphics_GraphicID_ComboBox =
        new LinkedComboBox(Units_Scroller, DamageGraphics_GraphicID, &graphic_names, false);
    GraphicComboBoxList.push_back(DamageGraphics_GraphicID_ComboBox);
    DamageGraphics_DamagePercent_Holder = new wxBoxSizer(wxVERTICAL);
    DamageGraphics_DamagePercent_Text = new SolidText(Units_Scroller, " Damage Percent");
    DamageGraphics_DamagePercent = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnitDmgGraphic, false);
    DamageGraphics_ApplyMode_Holder = new wxBoxSizer(wxVERTICAL);
    DamageGraphics_ApplyMode_Text = new SolidText(Units_Scroller, " Flag *");
    DamageGraphics_ApplyMode = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnitDmgGraphic);
    DamageGraphics_ApplyMode->SetToolTip(
        "0   Overlay (flames on buildings)\n1   Overlay randomly\n2   Replace sprite (damaged walls)");

    Units_IconID = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit, false, AGETextCtrl::SMALL);
    Units_IconID->SetToolTip("Button Pict\nDownload Turtle Pack from AoKH to add more than 127 icons.");
    Units_IconID_SLP = new APanel(Units_Scroller, ASize(55, 50));
    Units_IconAngle = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit, false, AGETextCtrl::SMALL);
    Units_IconAngle->SetToolTip("Building Facet\nEffect attribute 17 changes this\n0   Default\n1+ Use icon from 2nd age etc\nIn AoE 1 "
                                "can be used to set the unit\nhave icon sprites of later ages straight in stone age");
    Units_ChargingGraphic = new NumberControl(CLong, Units_Scroller, this, &uiGroupUnit, false);
    Units_ChargingGraphic->SetToolTip("Activates depending on special ability");
    Units_ChargingGraphic_ComboBox = new LinkedComboBox(Units_Scroller, Units_ChargingGraphic, &graphic_names, false);
    GraphicComboBoxList.push_back(Units_ChargingGraphic_ComboBox);
    for (size_t loop = 0; loop < 2; ++loop)
    {
        Units_StandingGraphic[loop] = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit, false);
        Units_StandingGraphic[loop]->SetToolTip("Half of units in group use 1st,\nthe rest use 2nd");
        Units_StandingGraphic_ComboBox[loop] =
            new LinkedComboBox(Units_Scroller, Units_StandingGraphic[loop], &graphic_names, false);
        GraphicComboBoxList.push_back(Units_StandingGraphic_ComboBox[loop]);
    }
    for (size_t loop = 0; loop < 2; ++loop)
    {
        Units_DyingGraphic[loop] = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit, false);
        Units_DyingGraphic_ComboBox[loop] =
            new LinkedComboBox(Units_Scroller, Units_DyingGraphic[loop], &graphic_names, false);
        GraphicComboBoxList.push_back(Units_DyingGraphic_ComboBox[loop]);
    }
    for (size_t loop = 0; loop < 2; ++loop)
    {
        Units_WalkingGraphic[loop] = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit, false);
        Units_WalkingGraphic_ComboBox[loop] =
            new LinkedComboBox(Units_Scroller, Units_WalkingGraphic[loop], &graphic_names, false);
        GraphicComboBoxList.push_back(Units_WalkingGraphic_ComboBox[loop]);
    }
    Units_SnowGraphicID = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit, false);
    Units_SnowGraphicID_ComboBox = new LinkedComboBox(Units_Scroller, Units_SnowGraphicID, &graphic_names, false);
    GraphicComboBoxList.push_back(Units_SnowGraphicID_ComboBox);
    Units_ConstructionGraphicID = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit, false);
    Units_ConstructionGraphicID_ComboBox =
        new LinkedComboBox(Units_Scroller, Units_ConstructionGraphicID, &graphic_names, false);
    GraphicComboBoxList.push_back(Units_ConstructionGraphicID_ComboBox);
    Units_AttackGraphic = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit, false);
    Units_AttackGraphic_ComboBox = new LinkedComboBox(Units_Scroller, Units_AttackGraphic, &graphic_names, false);
    GraphicComboBoxList.push_back(Units_AttackGraphic_ComboBox);
    Units_GarrisonGraphic = new NumberControl(CLong, Units_Scroller, this, &uiGroupUnit, false);
    Units_GarrisonGraphic_ComboBox = new LinkedComboBox(Units_Scroller, Units_GarrisonGraphic, &graphic_names, false);
    GraphicComboBoxList.push_back(Units_GarrisonGraphic_ComboBox);
    Units_DestructionGraphicID = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit, false);
    Units_DestructionGraphicID_ComboBox =
        new LinkedComboBox(Units_Scroller, Units_DestructionGraphicID, &graphic_names, false);
    GraphicComboBoxList.push_back(Units_DestructionGraphicID_ComboBox);
    Units_DestructionRubbleGraphicID = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit, false);
    Units_DestructionRubbleGraphicID_ComboBox =
        new LinkedComboBox(Units_Scroller, Units_DestructionRubbleGraphicID, &graphic_names, false);
    GraphicComboBoxList.push_back(Units_DestructionRubbleGraphicID_ComboBox);
    Units_AttackGraphic2 = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit, false);
    Units_AttackGraphic2_ComboBox = new LinkedComboBox(Units_Scroller, Units_AttackGraphic2, &graphic_names, false);
    GraphicComboBoxList.push_back(Units_AttackGraphic2_ComboBox);
    Units_IdleAttackGraphic = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit, false);
    Units_IdleAttackGraphic_ComboBox =
        new LinkedComboBox(Units_Scroller, Units_IdleAttackGraphic, &graphic_names, false);
    GraphicComboBoxList.push_back(Units_IdleAttackGraphic_ComboBox);
    Units_SpawningGraphic = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit, false);
    Units_SpawningGraphic_ComboBox = new LinkedComboBox(Units_Scroller, Units_SpawningGraphic, &graphic_names, false);
    GraphicComboBoxList.push_back(Units_SpawningGraphic_ComboBox);
    Units_UpgradeGraphic = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit, false);
    Units_UpgradeGraphic_ComboBox = new LinkedComboBox(Units_Scroller, Units_UpgradeGraphic, &graphic_names, false);
    GraphicComboBoxList.push_back(Units_UpgradeGraphic_ComboBox);
    Units_HeroGlowGraphic = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit, false);
    Units_HeroGlowGraphic_ComboBox = new LinkedComboBox(Units_Scroller, Units_HeroGlowGraphic, &graphic_names, false);
    GraphicComboBoxList.push_back(Units_HeroGlowGraphic_ComboBox);
    Units_ResearchingGraphic = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit, false);
    Units_ResearchingGraphic_ComboBox =
        new LinkedComboBox(Units_Scroller, Units_ResearchingGraphic, &graphic_names, false);
    GraphicComboBoxList.push_back(Units_ResearchingGraphic_ComboBox);
    Units_ResearchCompletedGraphic = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit, false);
    Units_ResearchCompletedGraphic_ComboBox =
        new LinkedComboBox(Units_Scroller, Units_ResearchCompletedGraphic, &graphic_names, false);
    GraphicComboBoxList.push_back(Units_ResearchCompletedGraphic_ComboBox);

    Units_HitPoints = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_HitPoints->SetToolTip("-1 Instantly dying unit");
    Units_Speed = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_RotationSpeed = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_RotationSpeed->SetToolTip("Makes it slower");
    Units_LineOfSight = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_LineOfSight->SetToolTip("Maximum (effective) value is 20");
    Units_SearchRadius = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_MaxRange = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_MinRange = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_DisplayedRange = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);

    Units_Attacks = new wxStaticBoxSizer(wxHORIZONTAL, Units_Scroller, "Weapons");
    Units_Attacks_ListArea = new wxBoxSizer(wxVERTICAL);
    Units_Attacks_DataArea = new wxBoxSizer(wxVERTICAL);
    Units_Attacks_Search = new wxTextCtrl(Units_Scroller, wxID_ANY);
    Units_Attacks_Search_R = new wxTextCtrl(Units_Scroller, wxID_ANY);
    Units_Attacks_ListV = new ProperList(Units_Scroller, ASize(140, 100));
    Units_Attacks_Buttons = new wxGridSizer(3, 0, 0);
    Units_Attacks_Add = new wxButton(Units_Scroller, wxID_ANY, "Add", wxDefaultPosition, wxSize(10, -1));
    Units_Attacks_Insert = new wxButton(Units_Scroller, wxID_ANY, "Ins New", wxDefaultPosition, wxSize(10, -1));
    Units_Attacks_Delete = new wxButton(Units_Scroller, wxID_ANY, "Delete", wxDefaultPosition, wxSize(10, -1));
    Units_Attacks_Copy = new wxButton(Units_Scroller, wxID_ANY, "Copy *", wxDefaultPosition, wxSize(10, -1));
    Units_Attacks_Copy->SetToolTip(
        "When \"All civs\" is not selected,\nthis and pasting works only for current civilization");
    Units_Attacks_Paste = new wxButton(Units_Scroller, wxID_ANY, "Paste", wxDefaultPosition, wxSize(10, -1));
    Units_Attacks_PasteInsert = new wxButton(Units_Scroller, wxID_ANY, "Ins Cpys", wxDefaultPosition, wxSize(10, -1));
    Units_Attacks_CopyToUnits =
        new wxButton(Units_Scroller, wxID_ANY, "Copy all to selected units", wxDefaultPosition, wxSize(10, -1));
    Units_Attacks_Holder = new wxBoxSizer(wxHORIZONTAL);
    Units_Attacks_Holder_Data = new wxFlexGridSizer(2, 5, 5);
    Attacks_Amount_Holder = new wxBoxSizer(wxVERTICAL);
    Attacks_Amount_Text = new SolidText(Units_Scroller, " Value");
    Attacks_Amount = new NumberControl(CShort, Units_Scroller, this, nullptr, false);
    Attacks_Class_Holder = new wxBoxSizer(wxVERTICAL);
    Attacks_Class_Text = new SolidText(Units_Scroller, " Type *");
    Attacks_Class = new NumberControl(CShort, Units_Scroller, this, nullptr, false);
    Attacks_Class->SetToolTip("Armor type that this unit can damage\nYou can make your own types");
    Attacks_Class_ComboBox[0] = new LinkedComboBox(Units_Scroller, Attacks_Class, &armor_names, false);

    Units_DisplayedAttack = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_Delay = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_Delay->SetToolTip("Frame delay before missile is shot");
    Units_AccuracyPercent = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_AccuracyDispersion = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_AccuracyDispersion->SetToolTip("Arc multiplier of the sector where the missiles may hit.\nHigher values "
                                         "will make missed hits disperse more.");
    Units_ReloadTime = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_DisplayedReloadTime = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_BlastWidth = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_BlastWidth->SetToolTip(
        "If object has 0 area effect range\nand does not hit the unit it had targeted\nalways does half damage");
    Units_BlastAttackLevel = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_BlastAttackLevel->SetToolTip(
        "Area effect damages units that have higher or same area effect object level\n0   Damages resources also\n1   Damages trees "
        "also\n2   Damages nearby units\n3   Damages only targeted unit");
    Units_BlastDamage = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_BlastDamage->SetToolTip("Area damage. If the value is above 0, it's a multiplier applied to the base attack. "
                                  "If the value is negative, it does a fixed amount of damage.");
    Units_FriendlyFireDamage = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_FriendlyFireDamage->SetToolTip(
        "Friendly fire. Multiplier on the amount of friendly fire this unit receives from area attacks.");
    Units_DamageReflection = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_DamageReflection->SetToolTip(
        "Damage reflection. Damage percentage the attacking unit takes when damaging this unit.");
    Units_InterruptFrame = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_InterruptFrame->SetToolTip("Interrupt Frame. Frame in the attack animation in which the unit is allowed to "
                                     "chase or reset during volley attacks.");

    Units_Armors = new wxStaticBoxSizer(wxHORIZONTAL, Units_Scroller, "Armors");
    Units_Armors_ListArea = new wxBoxSizer(wxVERTICAL);
    Units_Armors_DataArea = new wxBoxSizer(wxVERTICAL);
    Units_Armors_Search = new wxTextCtrl(Units_Scroller, wxID_ANY);
    Units_Armors_Search_R = new wxTextCtrl(Units_Scroller, wxID_ANY);
    Units_Armors_ListV = new ProperList(Units_Scroller, ASize(140, 100));
    Units_Armors_Buttons = new wxGridSizer(3, 0, 0);
    Units_Armors_Add = new wxButton(Units_Scroller, wxID_ANY, "Add", wxDefaultPosition, wxSize(10, -1));
    Units_Armors_Insert = new wxButton(Units_Scroller, wxID_ANY, "Ins New", wxDefaultPosition, wxSize(10, -1));
    Units_Armors_Delete = new wxButton(Units_Scroller, wxID_ANY, "Delete", wxDefaultPosition, wxSize(10, -1));
    Units_Armors_Copy = new wxButton(Units_Scroller, wxID_ANY, "Copy *", wxDefaultPosition, wxSize(10, -1));
    Units_Armors_Copy->SetToolTip(
        "When \"All civs\" is not selected,\nthis and pasting works only for current civilization");
    Units_Armors_Paste = new wxButton(Units_Scroller, wxID_ANY, "Paste", wxDefaultPosition, wxSize(10, -1));
    Units_Armors_PasteInsert = new wxButton(Units_Scroller, wxID_ANY, "Ins Cpys", wxDefaultPosition, wxSize(10, -1));
    Units_Armors_CopyToUnits =
        new wxButton(Units_Scroller, wxID_ANY, "Copy all to selected units", wxDefaultPosition, wxSize(10, -1));
    Units_Armors_Holder = new wxBoxSizer(wxHORIZONTAL);
    Units_Armors_Holder_Data3 = new wxBoxSizer(wxVERTICAL);
    Units_Defense_Holder = new wxFlexGridSizer(2, 5, 5);
    Armors_Amount_Holder = new wxBoxSizer(wxVERTICAL);
    Armors_Amount_Text = new SolidText(Units_Scroller, " Value");
    Armors_Amount = new NumberControl(CShort, Units_Scroller, this, nullptr, false);
    Armors_Class_Holder = new wxBoxSizer(wxVERTICAL);
    Armors_Class_Text = new SolidText(Units_Scroller, " Type *");
    Armors_Class = new NumberControl(CShort, Units_Scroller, this, nullptr, false);
    Armors_Class->SetToolTip("Weapon type from which this unit can take damage\nYou can make your own types");
    Attacks_Class_ComboBox[1] = new LinkedComboBox(Units_Scroller, Armors_Class, &armor_names, false);

    Units_BlastDefenseLevel = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_BlastDefenseLevel->SetToolTip("Receive area effect damage from units that have lower or same area effect level");
    Units_BonusDamageResistance = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_BonusDamageResistance->SetToolTip("Damage resistance for bonus armors (all but 3, 4, and 31)");
    Units_BaseArmor = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_BaseArmor->SetToolTip("This armor is used for weapon types that have no corresponding armor type\n"
                                "Can be negative only in The Conquerors and later games");
    Units_DefenseTerrainBonus = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_DefenseTerrainBonus->SetToolTip(
        "Terrain table ID\n"
        "Receive damage based on which terrain this unit stands on.\nEffect attribute 18 changes this.\n"
        "The damage received by this unit is\nmultiplied by the accessible values on\n"
        "the specified terrain table.");
    Units_DefenseTerrainBonus_ComboBox =
        new LinkedComboBox(Units_Scroller, Units_DefenseTerrainBonus, &restriction_names);
    TerrainRestrictionComboBoxList.push_back(Units_DefenseTerrainBonus_ComboBox);
    Units_DisplayedMeleeArmour = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_DisplayedPierceArmour = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);

    Units_ResourceCapacity = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_ResourceDecay = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_ResourceDecay->SetToolTip("Can alter decay time of corpses\nSet to -1 for never decaying");
    Units_WorkRate = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_MinConversionTimeMod = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_MinConversionTimeMod->SetToolTip("Modifier to the minimum time it can take to convert this unit.");
    Units_MaxConversionTimeMod = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_MaxConversionTimeMod->SetToolTip("Modifier to the maximum time it can take to convert this unit.");
    Units_ConversionChanceMod = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_ConversionChanceMod->SetToolTip("Modifier to the overall chance it takes to convert this unit.");
    Units_GarrisonCapacity = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_GarrisonType = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit, false);
    Units_GarrisonType->SetToolTip("You can garrison any type,\nif you add the garrison action targeting this "
                                   "class/unit,\nbut you may need to hold the alt key while choosing to garrison.");
    Units_GarrisonType_Grid = new wxBoxSizer(wxHORIZONTAL);
    for (wxCheckBox *&CheckBox : Units_GarrisonType_CheckBox)
    {
        CheckBox = new wxCheckBox(Units_Scroller, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize(15, -1));
    }
    Units_GarrisonType_CheckBox[0]->SetToolTip("Villager/Worker");
    Units_GarrisonType_CheckBox[1]->SetToolTip("Infantry");
    Units_GarrisonType_CheckBox[2]->SetToolTip("Cavalry/Mounted");
    Units_GarrisonType_CheckBox[3]->SetToolTip("Monk/Jedi");
    Units_GarrisonType_CheckBox[4]->SetToolTip("SW: Livestock");
    Units_GarrisonHealRate = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_GarrisonHealRate->SetToolTip("Healing speed factor of units garrisoned in building");
    Units_GarrisonFirepower = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_GarrisonFirepower->SetToolTip(
        "Controls whether this unit garrisoned modifies the firepower of the building. Positive is a multiplier, "
        "negative is a flat value override. 0 does not modify");
    Units_MaxCharge = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_RechargeRate = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_ChargeEvent = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_ChargeEvent->SetToolTip("1   Deduct 1 from the charge when attack animation completes");
    Units_ChargeType = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_ChargeType->SetToolTip("1   Attack\n2   Hit Points");
    Units_ChargeTarget = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_ChargeTarget->SetToolTip("Set to -1 to use active ability");
    Units_ChargeTarget_Grid = new wxBoxSizer(wxHORIZONTAL);
    for (wxCheckBox *&CheckBox : Units_ChargeTarget_CheckBox)
    {
        CheckBox = new wxCheckBox(Units_Scroller, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize(15, -1));
    }
    Units_ChargeTarget_CheckBox[0]->SetToolTip("Infantry");
    Units_ChargeTarget_CheckBox[1]->SetToolTip("Cavalry");
    Units_ChargeTarget_CheckBox[2]->SetToolTip("Archers");
    Units_ChargeTarget_CheckBox[3]->SetToolTip("Cavalry Archers");
    Units_ChargeTarget_CheckBox[4]->SetToolTip("Monks");
    Units_ChargeTarget_CheckBox[5]->SetToolTip("Villagers/Trade Carts");
    Units_ChargeTarget_CheckBox[6]->SetToolTip("Ships");
    Units_ChargeTarget_CheckBox[7]->SetToolTip("Siege");
    Units_ChargeTarget_CheckBox[8]->SetToolTip("Buildings");

    Units_ProjectileUnitID = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_ProjectileUnitID_ComboBox = new LinkedComboBox(Units_Scroller, Units_ProjectileUnitID, &unit_names);
    UnitComboBoxList.push_back(Units_ProjectileUnitID_ComboBox);
    Units_AttackMissileDuplicationUnit = new NumberControl(CLong, Units_Scroller, this, &uiGroupUnit);
    Units_AttackMissileDuplicationUnit->SetToolTip("Uses its own weapon values!");
    Units_AttackMissileDuplicationUnit_ComboBox =
        new LinkedComboBox(Units_Scroller, Units_AttackMissileDuplicationUnit, &unit_names);
    UnitComboBoxList.push_back(Units_AttackMissileDuplicationUnit_ComboBox);
    Units_ChargeProjectileUnit = new NumberControl(CLong, Units_Scroller, this, &uiGroupUnit);
    Units_ChargeProjectileUnit->SetToolTip("Uses its own weapon values!");
    Units_ChargeProjectileUnit_ComboBox = new LinkedComboBox(Units_Scroller, Units_ChargeProjectileUnit, &unit_names);
    UnitComboBoxList.push_back(Units_ChargeProjectileUnit_ComboBox);
    Units_MissileCount = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_MissileCount->SetToolTip("Total missiles including both normal and duplicated missiles");
    Units_MissileDuplicationCount = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_MissileDuplicationCount->SetToolTip("Total missiles when obj max is full");
    for (size_t loop = 0; loop < 3; ++loop)
    {
        Units_GraphicDisplacement[loop] = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    }
    Units_GraphicDisplacement[0]->SetToolTip("Left/Right distance");
    Units_GraphicDisplacement[1]->SetToolTip("Spawning distance from the unit");
    Units_GraphicDisplacement[2]->SetToolTip("Height");
    for (size_t loop = 0; loop < 3; ++loop)
    {
        Units_AttackMissileDuplicationSpawning[loop] = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    }
    Units_AttackMissileDuplicationSpawning[0]->SetToolTip("Spawning area's width");
    Units_AttackMissileDuplicationSpawning[1]->SetToolTip("Spawning area's length");
    Units_AttackMissileDuplicationSpawning[2]->SetToolTip(
        "Spawning point's randomness inside the spawning area\n"
        "0   From a single spot\n1   Totally randomly inside the spawning area\n1+ Less randomly");

    Units_ProjectileType = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_ProjectileType->SetToolTip(
        "0   Straight\n1   Homing?"
        ", projectile falls vertically to the bottom of the map\n2   Velocity homing?\n3   Teleporting missile");
    Units_SmartMode = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_SmartMode->SetToolTip("Effect attribute 19 changes this\n0   Shoot where the target is now\n"
                                "1   Shoot where the target is going to be");
    Units_HitMode = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_HitMode->SetToolTip("0   Continue after hitting an obstacle\n1   Disappear once an obstacle is hit\n"
                              "2   Hit all. Damages target and resting position?");
    Units_VanishMode = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_VanishMode->SetToolTip("Only affects sprite of the missile\n0   Stops sprite at target\n"
                                 "1   Sprite passes through the target instead of stopping");
    Units_AreaEffectSpecials = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_AreaEffectSpecials->SetToolTip("0   Normal\n1   Random (bullets)\n2   Random explosions");
    Units_ProjectileArc = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);

    Units_Enabled = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit, true, AGETextCtrl::SMALL);
    Units_Enabled->SetToolTip("0   Requires a technology to be available\n1   Available without a technology");
    Units_Enabled_CheckBox = new LinkedCheckBox(Units_Scroller, "Available *", Units_Enabled);
    Units_Disabled = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit, true, AGETextCtrl::SMALL);
    Units_Disabled->SetToolTip("Not scanned but set to 0\nCan change during gameplay\n"
                               "Mostly for different game modes and disables defined in scenarios\n"
                               "0   Default\n1   Prevents enabling/disabling with a tech");
    Units_Disabled_CheckBox = new LinkedCheckBox(Units_Scroller, "Disabled *", Units_Disabled);
    Units_UndeadMode = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit, true, AGETextCtrl::SMALL);
    Units_UndeadMode->SetToolTip("After 1st dying sprite:\n0   Transform into dead unit\n1   Show undead sprite");
    Units_UndeadMode_CheckBox = new LinkedCheckBox(Units_Scroller, "Undead Flag *", Units_UndeadMode);
    Units_CanBeBuiltOn = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit, true, AGETextCtrl::SMALL);
    Units_CanBeBuiltOn->SetToolTip("0   Default\n1   Sprite stays at highest elevation until destination is "
                                   "reached\n2+ Sprite is not affected by elevation");
    Units_CanBeBuiltOn_CheckBox = new LinkedCheckBox(Units_Scroller, "Can be Built on *", Units_CanBeBuiltOn);
    Units_HideInEditor = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit, true, AGETextCtrl::SMALL);
    Units_HideInEditor->SetToolTip(
        "Possible values: 0, 1 and as boolean\nAoE2DE: 2 Show in others tab in scenario editor");
    Units_HideInEditor_CheckBox = new LinkedCheckBox(Units_Scroller, "Hide in Scen. Editor *", Units_HideInEditor);
    Units_FlyMode = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit, true, AGETextCtrl::SMALL);
    Units_FlyMode->SetToolTip(
        "Controls sprite altitude when teleporting\n0   Stay on ground\n1   Sprite appear higher than the shadow");
    Units_FlyMode_CheckBox = new LinkedCheckBox(Units_Scroller, "Movement Type *", Units_FlyMode);
    Units_Recyclable = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit, true, AGETextCtrl::SMALL);
    Units_Recyclable->SetToolTip("Unselectable\nNot scanned but set to 1 for class 11\nCan change during gameplay");
    Units_Recyclable_CheckBox = new LinkedCheckBox(Units_Scroller, "Recyclable *", Units_Recyclable);
    Units_TrackAsResource = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit, true, AGETextCtrl::SMALL);
    Units_TrackAsResource->SetToolTip("Can be gathered\nAllows automatic gathering and handles fog visibility");
    Units_TrackAsResource_CheckBox = new LinkedCheckBox(Units_Scroller, "Track as Resource *", Units_TrackAsResource);
    Units_HeroMode = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit, true, AGETextCtrl::SMALL);
    Units_HeroMode_CheckBox = new LinkedCheckBox(Units_Scroller, "Hero Flag", Units_HeroMode);
    Units_AdjacentMode = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit, true, AGETextCtrl::SMALL);
    Units_AdjacentMode->SetToolTip(
        "0   Default\n1   Adjacent buildings can change sprite of this unit\nThis changes the sprite angle");
    Units_AdjacentMode_CheckBox = new LinkedCheckBox(Units_Scroller, "Bldg. Connect Flag *", Units_AdjacentMode);
    Units_DisappearsWhenBuilt = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit, true, AGETextCtrl::SMALL);
    Units_DisappearsWhenBuilt->SetToolTip(
        "Useful for stack unit placement\n0   Default\n1   Makes the building disappear when built");
    Units_BuildAndVanish_CheckBox = new LinkedCheckBox(Units_Scroller, "Build and Go Away *", Units_DisappearsWhenBuilt);

    Units_SortNumber = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_SortNumber->SetToolTip("Units with low sort numbers are drawn last\n0   Can be placed on top of other units "
                                 "in scenario editor\n5   Cannot be placed on top of other units in scenario editor");
    Units_HillMode = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_HillMode->SetToolTip("0   No restriction\n1   Cannot place on corners of hills\n2   Can only place on flat "
                               "land\n3   Allows one elevation difference");
    Units_FogVisibility_Text = new SolidText(Units_Scroller, " Fog Flag *");
    Units_FogVisibility = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_FogVisibility->SetToolTip(
        "0   Not visible\n1   Always visible\n2   Visible if alive\n3   Inverted visibility\n4   Check doppelganger");
    Units_CombatLevel = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_CombatLevel->SetToolTip(
        "Mainly used in trigger conditions\n0   None\n1   Base\n2   Building\n3   Civilian\n4   Soldier\n5   Priest\n");
    Units_InteractionMode = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_InteractionMode->SetToolTip(
        "0   None. No interaction.\n"
        "1   Object. Can pick.\n2   Resource. Can select, unable to attack or move.\n"
        "3   Building. Can select and attack, unable to move.\n4   Unit. Can select, attack and move.");
    Units_AttackPriority = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_AttackPriority->SetToolTip("Set Priority\n"
                                     "0   Default\n"
                                     "1   Units > Buildings\n"
                                     "2   Buildings > Units\n"
                                     "3   Buildings only");
    Units_MinimapMode = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_MinimapMode->SetToolTip(
        "0   None. No dot on minimap.\n"
        "1   Unit. Square dot turning white when selected.\n"
        "2   Building. Diamond dot turning white when selected.\n"
        "3   Terrain. Diamond dot keeping color.\n4   Terrain. Larger spot, not following the unit,\n"
        "      no blinking when attacked, everyone can see it.");
    Units_MinimapColor = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_MinimapColor->SetToolTip("Map draw levels 3 and 4 allow this to work");
    Units_CreateDoppelgangerOnDeath = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_CreateDoppelgangerOnDeath->SetToolTip("Create Doppleganger on Death\n"
                                                "0   None\n1   After death\n2   When dying");
    Units_ResourceGroup = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_ResourceGroup->SetToolTip("Visible resource group\nNeeds to be gatherable\n"
                                    "0   Tree\n1   Berry\n2   Fish\n3   Stone/ore\n4   Gold/nova");
    Units_TaskSwapGroup = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_TaskSwapGroup->SetToolTip(
        "When tasking the unit, it will transform into another unit,\n"
        "if the action is not found in this unit, but exists on another unit,\nthat uses the same task swap group.\n"
        "Changes according to task\n1   Male villager\n2   Female villager\n3+ Free slots");
    Units_InvulnerabilityLevel = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_InvulnerabilityLevel->SetToolTip(
        "The unit that has this attribute set\nwill never go below the determined HP.\nIf it receives additional "
        "damage\nthe HP is clamped at this value\nand the unit is not allowed to die.\n> 0   multiplier of base HP\n< "
        "0   set value of HP");
    Units_InvulnerabilityLevel_Text = new SolidText(Units_Scroller, " Invulnerability Level *");
    Units_ChargingMode = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_ChargingMode->SetToolTip(
        "0   None\nThese work only when facing the hit angle.\n"
        "1   Block\n    Activates special sprite when receiving damage and\n    not pursuing the attacker.\n"
        "    While idle, blocking decreases damage taken by 1/3.\n"
        "2   Counter Charge\n    Activates special sprite when idle and enemy is near.\n"
        "    While idle, attacks back once on first received hit.\n"
        "    Enemy must be unit type 70 and have less than 0.2 max range.\n"
        "3   Charge\n    Activates special sprite when closer than two tiles to the target.\n"
        "    Deals 2X damage on 1st hit.\nPlanned but never implemented ship special attacks:\n"
        "Read the design document of Age of Empires II.\n"
        "These were supposed to be mutually exclusive technologies.\n"
        "4   Ram\n    Charge against another ship, losing some hit points yourself.\n"
        "5   Greek Fire\n    Fry units on ships passing through your sea of fire.\n"
        "6   Board\n    Attach to another ship, resulting in takeover or sinking.");
    Units_ButtonIconID = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_ButtonIconID->SetToolTip(
        "Icon material ID used by the button\n"
        "For example having this attribute set to 90 will make the button use the icon with IconAction090 material");
    Units_ButtonShortTooltipID = new NumberControl(CLong, Units_Scroller, this, &uiGroupUnit);
    Units_ButtonShortTooltipID->SetToolTip(
        "String ID which is displayed as tooltip for the ability button when extended tooltips are off");
    Units_ButtonExtendedTooltipID = new NumberControl(CLong, Units_Scroller, this, &uiGroupUnit);
    Units_ButtonExtendedTooltipID->SetToolTip(
        "String ID which is displayed as tooltip for the ability button when extended tooltips are enabled");
    Units_ButtonHotkeyAction = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_ButtonHotkeyAction->SetToolTip("button_action_list of the hotkey to use for the button");

    Units_Trait = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit, false);
    Units_Trait->SetToolTip("This is a byte of eight booleans\nYou can combine these flags");
    Units_Trait_Grid = new wxBoxSizer(wxHORIZONTAL);
    for (wxCheckBox *&CheckBox : Units_Trait_CheckBox)
    {
        CheckBox = new wxCheckBox(Units_Scroller, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize(15, -1));
    }
    Units_Trait_CheckBox[0]->SetToolTip("Garrison unit");
    Units_Trait_CheckBox[1]->SetToolTip("Ship unit");
    Units_Trait_CheckBox[2]->SetToolTip("SW: Stealth unit");
    Units_Trait_CheckBox[3]->SetToolTip("SW: Detector unit");
    Units_Trait_CheckBox[4]->SetToolTip("SW: Mechanical unit");
    Units_Trait_CheckBox[5]->SetToolTip("SW: Biological unit");
    Units_Trait_CheckBox[6]->SetToolTip("SW: Self-shielding unit");
    Units_Trait_CheckBox[7]->SetToolTip("SW: Invisible unit");
    Units_Civ = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_Civ_ComboBox = new LinkedComboBox(Units_Scroller, Units_Civ, &civ_names);
    CivComboBoxList.push_back(Units_Civ_ComboBox);
    Units_Nothing = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_Nothing->SetToolTip("This is actually leftover from attribute+civ variable\nProbably useless");
    Units_DeadUnitID = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_DeadUnitID_ComboBox = new LinkedComboBox(Units_Scroller, Units_DeadUnitID, &unit_names);
    UnitComboBoxList.push_back(Units_DeadUnitID_ComboBox);
    Units_BloodUnitID = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_BloodUnitID_ComboBox = new LinkedComboBox(Units_Scroller, Units_BloodUnitID, &unit_names);
    UnitComboBoxList.push_back(Units_BloodUnitID_ComboBox);
    Units_Unitline = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_Unitline_ComboBox = new LinkedComboBox(Units_Scroller, Units_Unitline, &unitline_names);
    Units_MinTechLevel = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_MinTechLevel_ComboBox = new LinkedComboBox(Units_Scroller, Units_MinTechLevel, &research_names);
    ResearchComboBoxList.push_back(Units_MinTechLevel_ComboBox);
    for (size_t loop = 0; loop < 2; ++loop)
    {
        Units_PlacementTerrain[loop] = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
        Units_PlacementTerrain_ComboBox[loop] =
            new LinkedComboBox(Units_Scroller, Units_PlacementTerrain[loop], &terrain_names);
        TerrainComboBoxList.push_back(Units_PlacementTerrain_ComboBox[loop]);
    }
    for (size_t loop = 0; loop < 2; ++loop)
    {
        Units_PlacementSideTerrain[loop] = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
        Units_PlacementSideTerrain[loop]->SetToolTip("Required terrain on some side");
        Units_PlacementSideTerrain_ComboBox[loop] =
            new LinkedComboBox(Units_Scroller, Units_PlacementSideTerrain[loop], &terrain_names);
        TerrainComboBoxList.push_back(Units_PlacementSideTerrain_ComboBox[loop]);
    }
    Units_TerrainRestriction = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_TerrainRestriction->SetToolTip("Must use valid index here (not -1)");
    Units_TerrainRestriction_ComboBox =
        new LinkedComboBox(Units_Scroller, Units_TerrainRestriction, &restriction_names);
    TerrainRestrictionComboBoxList.push_back(Units_TerrainRestriction_ComboBox);
    Units_TerrainID = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_TerrainID->SetToolTip("Terrain produced under a building when completed");
    Units_TerrainID_ComboBox = new LinkedComboBox(Units_Scroller, Units_TerrainID, &terrain_names);
    TerrainComboBoxList.push_back(Units_TerrainID_ComboBox);
    Units_ResearchID = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_ResearchID->SetToolTip("Causes that technology to be researched when the building is created");
    Units_ResearchID_ComboBox = new LinkedComboBox(Units_Scroller, Units_ResearchID, &research_names);
    ResearchComboBoxList.push_back(Units_ResearchID_ComboBox);
    Units_DefaultTaskID_Text = new SolidText(Units_Scroller, " Default Task *");
    Units_DefaultTaskID = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_DefaultTaskID->SetToolTip("Unit task ID executed when idle.\nTo get the unit auto-converted to enemy,\nuse "
                                    "unit command 107, which sheep and monument have.");
    Units_DefaultTaskID_ComboBox = new LinkedComboBox(Units_Scroller, Units_DefaultTaskID, &action_names);

    Units_DropSites = new wxStaticBoxSizer(wxHORIZONTAL, Units_Scroller, "Drop Sites");
    Units_DropSites_ListArea = new wxBoxSizer(wxVERTICAL);
    Units_DropSites_Search = new wxTextCtrl(Units_Scroller, wxID_ANY);
    Units_DropSites_Search_R = new wxTextCtrl(Units_Scroller, wxID_ANY);
    Units_DropSites_ListV = new ProperList(Units_Scroller, ASize(140, 100));
    Units_DropSites_Buttons_Upper = new wxBoxSizer(wxHORIZONTAL);
    Units_DropSites_Buttons_Lower = new wxBoxSizer(wxHORIZONTAL);
    Units_DropSites_Add = new wxButton(Units_Scroller, wxID_ANY, "Add", wxDefaultPosition, wxSize(10, -1));
    Units_DropSites_Insert = new wxButton(Units_Scroller, wxID_ANY, "Ins New", wxDefaultPosition, wxSize(10, -1));
    Units_DropSites_Delete = new wxButton(Units_Scroller, wxID_ANY, "Delete", wxDefaultPosition, wxSize(10, -1));
    Units_DropSites_Copy = new wxButton(Units_Scroller, wxID_ANY, "Copy *", wxDefaultPosition, wxSize(10, -1));
    Units_DropSites_Copy->SetToolTip(
        "When \"All civs\" is not selected,\nthis and pasting works only for current civilization");
    Units_DropSites_Paste = new wxButton(Units_Scroller, wxID_ANY, "Paste", wxDefaultPosition, wxSize(10, -1));
    Units_DropSites_PasteInsert =
        new wxButton(Units_Scroller, wxID_ANY, "Ins Copies", wxDefaultPosition, wxSize(10, -1));
    Units_DropSites_CopyToUnits =
        new wxButton(Units_Scroller, wxID_ANY, "Copy all to selected units", wxDefaultPosition, wxSize(10, -1));
    DropSites_UnitID_Holder = new wxBoxSizer(wxVERTICAL);
    DropSites_UnitID_Text = new SolidText(Units_Scroller, " Drop Site *");
    DropSites_UnitID = new NumberControl(CShort, Units_Scroller, this, nullptr, false);
    DropSites_UnitID->SetToolTip("Giving to a villager drop site to cart-like unit\ncan allow you to have mobile "
                                 "resource-gatherers,\nsimilar to those in Age of Mythology.");
    DropSites_UnitID_ComboBox = new LinkedComboBox(Units_Scroller, DropSites_UnitID, &unit_names, false);
    UnitComboBoxList.push_back(DropSites_UnitID_ComboBox);

    for (size_t loop = 0; loop < 3; ++loop)
    {
        Units_SizeRadius[loop] = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit, loop == 2);
    }
    Units_MinCollisionSizeMultiplier = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_MinCollisionSizeMultiplier->SetToolTip("Scales collision size under certain circumstances.");
    Units_SelectionRadiusBox = new wxBoxSizer(wxHORIZONTAL);
    for (size_t loop = 0; loop < 3; ++loop)
    {
        Units_SelectionRadius[loop] = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit, loop == 2);
    }
    for (size_t loop = 0; loop < 2; ++loop)
    {
        Units_ClearanceSize[loop] = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit, false);
    }
    Units_SizeRadius[2]->SetToolTip(
        "Setting \"can be built on\" to 1 and this to 0 causes\nfarms to be walkable in AoE/RoR.");
    Units_SelectionRadius[2]->SetToolTip(
        "Determines HP bar location\nVertical half tile (elevation height?) distance from the top corner?");

    Units_OcclusionMode = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_OcclusionMode->SetToolTip(
        "Combinable bit field\n0   No outline\n"
        "1   Outline displayed through occlusion\n2   Occludes others\n4   Outline displayed while constructing");
    Units_ObstructionType = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_ObstructionType->SetToolTip(
        "0, 1   Square outline, and passable\n"
        "2   Solid square outline, and has collision box\n3   Square outline, and has collision box\n"
        "4   Is passable, but has no outline\n5   Round outline, and has collision box\n"
        "10   Like 2, designed for mountains");
    Units_ObstructionClass = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_ObstructionClass->SetToolTip("0   Forces default obstruction type\n1   Resource\n2   Unit\n3   Building\n"
                                       "4   Wall\n5   Gate, allows trespassing\n6   Cliff, blocks walling");
    Units_SelectionEffect = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_SelectionEffect->SetToolTip("0   Has hit point bar\n1   Has hit point bar and outline\n"
                                      "2   No hit point bar or outline\n3   No hit point bar, but has outline");
    Units_EditorSelectionColour = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_TrackingUnit = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_TrackingUnit_ComboBox = new LinkedComboBox(Units_Scroller, Units_TrackingUnit, &unit_names);
    UnitComboBoxList.push_back(Units_TrackingUnit_ComboBox);
    Units_TrackingUnitMode = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_TrackingUnitMode->SetToolTip("0   Not used\n1   Appears while moving and at the start of the game\n"
                                       "2   Appears while moving, based on density");
    Units_TrackingUnitDensity = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_TrackingUnitDensity->SetToolTip("Only with trail mode 2");
    for (size_t loop = 0; loop < Units_RotationAngles.size(); ++loop)
    {
        Units_RotationAngles[loop] = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    }
    wxString rot360 = "360 degrees when multiplying with 4th box radian value";
    Units_RotationAngles[2]->SetToolTip(rot360);
    Units_RotationAngles[3]->SetToolTip("Used to get 3rd and 5th box to 360 degrees");
    Units_RotationAngles[4]->SetToolTip(rot360);
    Units_InterfaceKind = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_InterfaceKind->SetToolTip(
        "Unit Level\nClass and this sets the interface for this unit\n0   None\n"
        "1   Resource\n2   Building (build page 1)\n3   Civilian\n4   Soldier\n5   Trade Unit\n6   Priest\n"
        "7   Transport Ship\n8   Relic / Priest with Relic\n9   Fishing Boat\n"
        "10   (A=2&8) Military Building (build page 2)\n11   Shield Building (build page 3)");

    Units_TrainLocations = new wxStaticBoxSizer(wxHORIZONTAL, Units_Scroller, "Train Locations");
    Units_TrainLocations_ListArea = new wxBoxSizer(wxVERTICAL);
    Units_TrainLocations_DataArea = new wxBoxSizer(wxVERTICAL);
    Units_TrainLocations_Search = new wxTextCtrl(Units_Scroller, wxID_ANY);
    Units_TrainLocations_Search_R = new wxTextCtrl(Units_Scroller, wxID_ANY);
    Units_TrainLocations_ListV = new ProperList(Units_Scroller, ASize(300, 100));
    Units_TrainLocations_Buttons = new wxGridSizer(3, 0, 0);
    Units_TrainLocations_Add = new wxButton(Units_Scroller, wxID_ANY, "Add", wxDefaultPosition, wxSize(10, -1));
    Units_TrainLocations_Insert = new wxButton(Units_Scroller, wxID_ANY, "Ins New", wxDefaultPosition, wxSize(10, -1));
    Units_TrainLocations_Delete = new wxButton(Units_Scroller, wxID_ANY, "Delete", wxDefaultPosition, wxSize(10, -1));
    Units_TrainLocations_Copy = new wxButton(Units_Scroller, wxID_ANY, "Copy *", wxDefaultPosition, wxSize(10, -1));
    Units_TrainLocations_Copy->SetToolTip(
        "When \"All civs\" is not selected,\nthis and pasting works only for current civilization");
    Units_TrainLocations_Paste = new wxButton(Units_Scroller, wxID_ANY, "Paste", wxDefaultPosition, wxSize(10, -1));
    Units_TrainLocations_PasteInsert =
        new wxButton(Units_Scroller, wxID_ANY, "Ins Copies", wxDefaultPosition, wxSize(10, -1));
    Units_TrainLocations_CopyToUnits =
        new wxButton(Units_Scroller, wxID_ANY, "Copy all to selected units", wxDefaultPosition, wxSize(10, -1));
    Units_TrainLocations_Holder = new wxBoxSizer(wxHORIZONTAL);

    TrainLocations_UnitID_Holder = new wxBoxSizer(wxVERTICAL);
    TrainLocations_UnitID_Text = new SolidText(Units_Scroller, " ID of Building Obj");
    TrainLocations_UnitID = new NumberControl(CShort, Units_Scroller, this, nullptr, false);
    TrainLocations_UnitID_ComboBox = new LinkedComboBox(Units_Scroller, TrainLocations_UnitID, &unit_names, false);
    UnitComboBoxList.push_back(TrainLocations_UnitID_ComboBox);

    TrainLocations_TrainTime_Holder = new wxBoxSizer(wxVERTICAL);
    TrainLocations_TrainTime_Text = new SolidText(Units_Scroller, " Build Pts Required");
    TrainLocations_TrainTime = new NumberControl(CShort, Units_Scroller, this, nullptr, false);

    TrainLocations_ButtonID_Holder = new wxBoxSizer(wxVERTICAL);
    TrainLocations_ButtonID_Text = new SolidText(Units_Scroller, " Button Location *");
    TrainLocations_ButtonID = new NumberControl(CUByte, Units_Scroller, this, nullptr, false);
    TrainLocations_ButtonID->SetToolTip(
        "First page (also second in TC) 1-15\nSecond (dock) page 21-35\nThird page same as first (Star Wars)\nFirst "
        "page in AoE/RoR 1-10\nSecond page in AoE/RoR 11-20");

    TrainLocations_HotkeyID_Holder = new wxBoxSizer(wxVERTICAL);
    TrainLocations_HotkeyID_Text = new SolidText(Units_Scroller, " Hotkey ID *");
    TrainLocations_HotkeyID = new NumberControl(CLong, Units_Scroller, this, nullptr, false);
    TrainLocations_HotkeyID->SetToolTip("10000 + String ID 2 (usually)");

    for (size_t loop = 0; loop < 3; ++loop)
    {
        ResourceStorage_Type[loop] = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
        ResourceStorage_Type_ComboBox[loop] =
            new LinkedComboBox(Units_Scroller, ResourceStorage_Type[loop], &resource_names);
        ResourceComboBoxList.push_back(ResourceStorage_Type_ComboBox[loop]);
        ResourceStorage_Amount[loop] = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
        ResourceStorage_Mode[loop] = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
        ResourceStorage_Mode[loop]->SetToolTip(
            "Attribute Flag\n0   Keep. Decayable resource.\n"
            "1   Give. Stored after death also.\n2   Give and take. Resets on dying, enables instantly.\n"
            "4   Building. Resets on dying, enables on completion.\nUP: 8   Stored on completion and stays after "
            "death.\nAoE2DE: 32   Stored throughout dying animation.");
    }
    for (size_t loop = 0; loop < 3; ++loop)
    {
        Units_CostType[loop] = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
        Units_CostType_ComboBox[loop] = new LinkedComboBox(Units_Scroller, Units_CostType[loop], &resource_names);
        ResourceComboBoxList.push_back(Units_CostType_ComboBox[loop]);
        Units_CostAmount[loop] = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
        Units_CostUsed[loop] = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
        Units_CostUsed[loop]->SetToolTip("If set to 0 and there is an amount, the amount is required but not paid");
        Units_CostUsed_CheckBox[loop] = new LinkedCheckBox(Units_Scroller, "Paid", Units_CostUsed[loop]);
    }
    Units_StackUnitID = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_StackUnitID->SetToolTip("Second building to be placed directly on top of this building\nAdditional building "
                                  "gets added every time you load the scenario");
    Units_StackUnitID_ComboBox = new LinkedComboBox(Units_Scroller, Units_StackUnitID, &unit_names);
    UnitComboBoxList.push_back(Units_StackUnitID_ComboBox);
    Units_HeadUnit = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_HeadUnit->SetToolTip("The building that an annex building is attached to");
    Units_HeadUnit_ComboBox = new LinkedComboBox(Units_Scroller, Units_HeadUnit, &unit_names);
    UnitComboBoxList.push_back(Units_HeadUnit_ComboBox);
    Units_TransformUnit = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_TransformUnit->SetToolTip("Determines what the unit changes into when given the order to unpack");
    Units_TransformUnit_ComboBox = new LinkedComboBox(Units_Scroller, Units_TransformUnit, &unit_names);
    UnitComboBoxList.push_back(Units_TransformUnit_ComboBox);
    Units_PileUnit = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_PileUnit->SetToolTip("Appears when the building dies\nDoes not appear with delete command");
    Units_PileUnit_ComboBox = new LinkedComboBox(Units_Scroller, Units_PileUnit, &unit_names);
    UnitComboBoxList.push_back(Units_PileUnit_ComboBox);
    for (size_t loop = 0; loop < 4; ++loop)
    {
        Units_AnnexUnit[loop] = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
        Units_AnnexUnit_ComboBox[loop] = new LinkedComboBox(Units_Scroller, Units_AnnexUnit[loop], &unit_names);
        UnitComboBoxList.push_back(Units_AnnexUnit_ComboBox[loop]);
    }
    for (size_t loop = 0; loop < 4; ++loop)
    {
        for (size_t loop2 = 0; loop2 < 2; ++loop2)
        {
            Units_AnnexUnitMisplacement[loop][loop2] =
                new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit, false, AGETextCtrl::LARGE);
        }
    }
    for (size_t loop = 0; loop < Units_LootSwitch.size(); ++loop)
    {
        Units_LootSwitch[loop] =
            new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit, true, AGETextCtrl::SMALL);
    }
    Units_LootSwitch[0]->SetToolTip("Stone Loot Switch");
    Units_LootSwitch[1]->SetToolTip("Wood Loot Switch");
    Units_LootSwitch[2]->SetToolTip("Ore Loot Switch");
    Units_LootSwitch[3]->SetToolTip("Gold Loot Switch");
    Units_LootSwitch[4]->SetToolTip("Food Loot Switch");
    Units_LootSwitch[5]->SetToolTip("Goods Loot Switch");

    Units_WwiseSelectionSound = new NumberControl(CULong, Units_Scroller, this, &uiGroupUnit);
    Units_SelectionSound = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_SelectionSound_ComboBox = new LinkedComboBox(Units_Scroller, Units_SelectionSound, &sound_names);
    SoundComboBoxList.push_back(Units_SelectionSound_ComboBox);
    Units_WwiseDyingSound = new NumberControl(CULong, Units_Scroller, this, &uiGroupUnit);
    Units_DyingSound = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_DyingSound_ComboBox = new LinkedComboBox(Units_Scroller, Units_DyingSound, &sound_names);
    SoundComboBoxList.push_back(Units_DyingSound_ComboBox);
    Units_WwiseTrainSound = new NumberControl(CULong, Units_Scroller, this, &uiGroupUnit);
    Units_TrainSound = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_TrainSound_ComboBox = new LinkedComboBox(Units_Scroller, Units_TrainSound, &sound_names);
    SoundComboBoxList.push_back(Units_TrainSound_ComboBox);
    Units_WwiseDamageSound = new NumberControl(CULong, Units_Scroller, this, &uiGroupUnit);
    Units_DamageSound = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_DamageSound_ComboBox = new LinkedComboBox(Units_Scroller, Units_DamageSound, &sound_names);
    SoundComboBoxList.push_back(Units_DamageSound_ComboBox);
    Units_WwiseAttackSound = new NumberControl(CULong, Units_Scroller, this, &uiGroupUnit);
    Units_AttackSound = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_AttackSound_ComboBox = new LinkedComboBox(Units_Scroller, Units_AttackSound, &sound_names);
    SoundComboBoxList.push_back(Units_AttackSound_ComboBox);
    Units_WwiseMoveSound = new NumberControl(CULong, Units_Scroller, this, &uiGroupUnit);
    Units_MoveSound = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_MoveSound_ComboBox = new LinkedComboBox(Units_Scroller, Units_MoveSound, &sound_names);
    SoundComboBoxList.push_back(Units_MoveSound_ComboBox);
    Units_WwiseConstructionSound = new NumberControl(CULong, Units_Scroller, this, &uiGroupUnit);
    Units_ConstructionSound = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_ConstructionSound_ComboBox = new LinkedComboBox(Units_Scroller, Units_ConstructionSound, &sound_names);
    SoundComboBoxList.push_back(Units_ConstructionSound_ComboBox);
    Units_WwiseTransformSound = new NumberControl(CULong, Units_Scroller, this, &uiGroupUnit);
    Units_TransformSound = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_TransformSound->SetToolTip("Unused\nDevelopers forgot to implement this?");
    Units_TransformSound_ComboBox = new LinkedComboBox(Units_Scroller, Units_TransformSound, &sound_names);
    SoundComboBoxList.push_back(Units_TransformSound_ComboBox);

    Units_Portrait = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_Portrait->SetToolTip("Was probably used similarly to unit icon");
    Units_MultipleAttributeMode = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_MultipleAttributeMode->SetToolTip("1 on more or less living things");
    Units_AttackReaction = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_AttackReaction->SetToolTip("0   None\n1   Run\n2   Run work\n"
                                     "3   Fight\n4   Fight work\n5   Fight run\n6   Fight run work\n");
    Units_ConvertTerrain = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_ConvertTerrain->SetToolTip(
        "Some alpha feature that let units change terrain under them.\nSpecifically from passable to impassable.");

    Units_SizeClass = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_MoveAlgorithm = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);

    Units_RunPattern_Text = new SolidText(Units_Scroller, " Run Pattern *");
    Units_RunPattern = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_RunPattern->SetToolTip("0   Escape straight\n1   Escape randomly");

    Units_TowerMode_Text = new SolidText(Units_Scroller, " Break off Combat");
    Units_TowerMode = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);

    Units_OldOverlayID = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnit);
    Units_OldOverlayID->SetToolTip("ES forgot to remove this before AoE was released.\nThis points to removed data "
                                   "block\nthat was like terrain borders.\nYou could build roads back in 1996.");

    Units_RearAttackModifier = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_FlankAttackModifier = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);
    Units_CreatableType = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_CreatableType->SetToolTip(
        "0   None\n1   Villager\n2   Infantry\n3   Cavalry\n4   Relic\n5   Archer\n6   Monk\n");

    Units_CanBurn = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    Units_GarrisonRepairRate = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnit);

    TaskHolder_Lists = new wxBoxSizer(wxVERTICAL);
    Units_UnitHeads_Name = new SolidText(Units_Scroller, "Unit Header");
    Units_Tasks_Search = new wxTextCtrl(Units_Scroller, wxID_ANY);
    Units_Tasks_Search_R = new wxTextCtrl(Units_Scroller, wxID_ANY);
    Units_Tasks_ListV = new ProperList(Units_Scroller, ASize(140, 190));
    Units_Tasks_Buttons = new wxGridSizer(3, 0, 0);
    Units_Tasks_Add = new wxButton(Units_Scroller, wxID_ANY, "Add", wxDefaultPosition, wxSize(10, -1));
    Units_Tasks_Insert = new wxButton(Units_Scroller, wxID_ANY, "Ins New", wxDefaultPosition, wxSize(10, -1));
    Units_Tasks_Delete = new wxButton(Units_Scroller, wxID_ANY, "Delete", wxDefaultPosition, wxSize(10, -1));
    Units_Tasks_Copy = new wxButton(Units_Scroller, wxID_ANY, "Copy *", wxDefaultPosition, wxSize(10, -1));
    Units_Tasks_Copy->SetToolTip(
        "When \"All civs\" is not selected,\nthis and pasting works only for current civilization");
    Units_Tasks_Paste = new wxButton(Units_Scroller, wxID_ANY, "Paste", wxDefaultPosition, wxSize(10, -1));
    Units_Tasks_PasteInsert = new wxButton(Units_Scroller, wxID_ANY, "Ins Copies", wxDefaultPosition, wxSize(10, -1));
    Units_Tasks_CopyToUnits =
        new wxButton(Units_Scroller, wxID_ANY, "Copy all to selected units", wxDefaultPosition, wxSize(10, -1));
    TaskHolder_Data = new wxBoxSizer(wxVERTICAL);
    Tasks_Known1 = new wxBoxSizer(wxHORIZONTAL);
    Tasks_Known2 = new wxFlexGridSizer(3, 5, 5);
    Tasks_Known3 = new wxBoxSizer(wxHORIZONTAL);
    Tasks_Known4 = new wxFlexGridSizer(3, 5, 5);
    Tasks_Known5 = new wxFlexGridSizer(3, 5, 5);
    Units_Exists = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnit);
    wxArrayString action_choices;
    action_choices.Add("None");
    action_choices.Add("Move");
    action_choices.Add("Proceed");
    action_choices.Add("Work");
    action_choices.Add("Carry");
    slp_unit_actions = new wxRadioBox(
        Units_Scroller, wxID_ANY, "Sprite view", wxDefaultPosition, wxDefaultSize, action_choices, 0, wxVERTICAL);

    Tasks_Type_Holder = new wxBoxSizer(wxVERTICAL);
    Tasks_Type_Text = new SolidText(Units_Scroller, " Task Type");
    Tasks_Type = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnitTask, true, AGETextCtrl::MEDIUM);
    Tasks_ID_Holder = new wxBoxSizer(wxVERTICAL);
    Tasks_ID_Text = new SolidText(Units_Scroller, " ID");
    Tasks_ID = new NumberControl(CShort, Units_Scroller, this, nullptr, true, AGETextCtrl::MEDIUM);
    Tasks_IsDefault_Holder = new wxBoxSizer(wxVERTICAL);
    Tasks_IsDefault = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnitTask);
    Tasks_IsDefault->SetToolTip(
        "Basically useless\nUsed to setup task when discovered,\nbut you can directly set it in unit data above");
    Tasks_IsDefault_Text = new LinkedCheckBox(Units_Scroller, "Is Default *", Tasks_IsDefault);
    Tasks_ActionType_Holder = new wxBoxSizer(wxVERTICAL);
    Tasks_ActionType_Text = new SolidText(Units_Scroller, " Action Type");
    Tasks_ActionType = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnitTask, false);
    Tasks_ActionType_ComboBox =
        new LinkedComboBox(Units_Scroller, Tasks_ActionType, &task_names, false, AGETextCtrl::GIANT);
    Tasks_ClassID_Holder = new wxBoxSizer(wxVERTICAL);
    Tasks_ClassID_Text = new SolidText(Units_Scroller, " Object Group");
    Tasks_ClassID = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnitTask);
    Units_Class_ComboBox[1] = new LinkedComboBox(Units_Scroller, Tasks_ClassID, &class_names);
    Tasks_UnitID_Holder = new wxBoxSizer(wxVERTICAL);
    Tasks_UnitID_Text = new SolidText(Units_Scroller, " Object ID");
    Tasks_UnitID = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnitTask);
    Tasks_UnitID_ComboBox = new LinkedComboBox(Units_Scroller, Tasks_UnitID, &unit_names);
    UnitComboBoxList.push_back(Tasks_UnitID_ComboBox);
    Tasks_TerrainID_Holder = new wxBoxSizer(wxVERTICAL);
    Tasks_TerrainID_Text = new SolidText(Units_Scroller, " Terrain ID");
    Tasks_TerrainID = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnitTask);
    Tasks_TerrainID_ComboBox = new LinkedComboBox(Units_Scroller, Tasks_TerrainID, &terrain_names);
    TerrainComboBoxList.push_back(Tasks_TerrainID_ComboBox);
    Tasks_ResourceIn_Holder = new wxBoxSizer(wxVERTICAL);
    Tasks_ResourceIn_Text = new SolidText(Units_Scroller, " Attribute Type *");
    Tasks_ResourceIn = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnitTask);
    Tasks_ResourceIn->SetToolTip("Resource gained by gathering");
    Tasks_ResourceIn_ComboBox = new LinkedComboBox(Units_Scroller, Tasks_ResourceIn, &resource_names);
    ResourceComboBoxList.push_back(Tasks_ResourceIn_ComboBox);
    Tasks_ProdResource_Holder = new wxBoxSizer(wxVERTICAL);
    Tasks_ProdResource_Text = new SolidText(Units_Scroller, " Attribute Type 2 *");
    Tasks_ProdResource = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnitTask, false);
    Tasks_ProdResource->SetToolTip("Resource that multiplies the amount you gather");
    Tasks_ProdResource_ComboBox = new LinkedComboBox(Units_Scroller, Tasks_ProdResource, &resource_names);
    ResourceComboBoxList.push_back(Tasks_ProdResource_ComboBox);
    Tasks_ResourceOut_Holder = new wxBoxSizer(wxVERTICAL);
    Tasks_ResourceOut_Text = new SolidText(Units_Scroller, " Attribute Type 3 *");
    Tasks_ResourceOut = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnitTask);
    Tasks_ResourceOut->SetToolTip("Resource deposited on drop site");
    Tasks_ResourceOut_ComboBox = new LinkedComboBox(Units_Scroller, Tasks_ResourceOut, &resource_names);
    ResourceComboBoxList.push_back(Tasks_ResourceOut_ComboBox);
    Tasks_Resource_Holder = new wxBoxSizer(wxVERTICAL);
    Tasks_Resource_Text = new SolidText(Units_Scroller, " Attribute Type 4");
    Tasks_Resource = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnitTask);
    Tasks_Resource_ComboBox = new LinkedComboBox(Units_Scroller, Tasks_Resource, &resource_names);
    ResourceComboBoxList.push_back(Tasks_Resource_ComboBox);
    Tasks_WorkValue1_Holder = new wxBoxSizer(wxVERTICAL);
    Tasks_WorkValue1_Text = new SolidText(Units_Scroller, " Work Value 1 *");
    Tasks_WorkValue1 = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnitTask);
    Tasks_WorkValue1->SetToolTip("Work rate modifier\nMinimum conversion time");
    Tasks_WorkValue2_Holder = new wxBoxSizer(wxVERTICAL);
    Tasks_WorkValue2_Text = new SolidText(Units_Scroller, " Work Value 2 *");
    Tasks_WorkValue2 = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnitTask);
    Tasks_WorkValue2->SetToolTip("Maximum conversion time");
    Tasks_WorkRange_Holder = new wxBoxSizer(wxVERTICAL);
    Tasks_WorkRange_Text = new SolidText(Units_Scroller, " Work Range");
    Tasks_WorkRange = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnitTask);
    for (size_t loop = 0; loop < Tasks_Graphics.size(); ++loop)
    {
        Tasks_Graphics_Holder[loop] = new wxBoxSizer(wxVERTICAL);
        Tasks_Graphics[loop] =
            new NumberControl(CShort, Units_Scroller, this, &uiGroupUnitTask, false, AGETextCtrl::SMALL);
    }
    for (size_t loop = 0; loop < 4; ++loop)
    {
        Tasks_Graphics_ComboBox[loop] = new LinkedComboBox(Units_Scroller, Tasks_Graphics[loop], &graphic_names, false);
        GraphicComboBoxList.push_back(Tasks_Graphics_ComboBox[loop]);
    }
    for (size_t loop = 4; loop < 6; ++loop)
    {
        Tasks_Graphics_ComboBox[loop] = new LinkedComboBox(Units_Scroller, Tasks_Graphics[loop], &sound_names);
        SoundComboBoxList.push_back(Tasks_Graphics_ComboBox[loop]);
    }
    Tasks_WwiseResourceGatheringSound = new NumberControl(CULong, Units_Scroller, this, &uiGroupUnitTask);
    Tasks_WwiseResourceDepositSound = new NumberControl(CULong, Units_Scroller, this, &uiGroupUnitTask);
    Tasks_Graphics_Text[0] = new SolidText(Units_Scroller, " Move Sprite *");
    Tasks_Graphics[0]->SetToolTip("Used when walking with a tool, but carrying no resources");
    Tasks_Graphics_Text[1] = new SolidText(Units_Scroller, " Work Sprite *");
    Tasks_Graphics[1]->SetToolTip("Used when proceeding to gather a resource or attack");
    Tasks_Graphics_Text[2] = new SolidText(Units_Scroller, " Work Sprite 2 *");
    Tasks_Graphics[2]->SetToolTip("Used when actually gathering a resource or attacking/converting");
    Tasks_Graphics_Text[3] = new SolidText(Units_Scroller, " Carry Sprite *");
    Tasks_Graphics[3]->SetToolTip("Used when carrying a resource");
    Tasks_Graphics_Text[4] = new SolidText(Units_Scroller, " Work Sound *");
    Tasks_Graphics[4]->SetToolTip("Example: Plays when lumberjack starts chopping wood");
    Tasks_Graphics_Text[5] = new SolidText(Units_Scroller, " Work Sound 2 *");
    Tasks_Graphics[5]->SetToolTip("Example: Plays when lumberjack drops his wood into TC");
    Tasks_AutoSearchTargets_Holder = new wxBoxSizer(wxVERTICAL);
    Tasks_AutoSearchTargets_Text = new SolidText(Units_Scroller, " Search Flag *");
    Tasks_AutoSearchTargets = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnitTask);
    Tasks_AutoSearchTargets->SetToolTip("If 1, then auto-search for targets");
    Tasks_EnableTargeting_Holder = new wxBoxSizer(wxVERTICAL);
    Tasks_EnableTargeting_Text = new SolidText(Units_Scroller, " Combat Level *");
    Tasks_EnableTargeting = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnitTask);
    Tasks_EnableTargeting->SetToolTip("AoE alphas: Target choosing based on combat level\n0   No targeting\n1   Allows "
                                      "units to select their targets");
    Tasks_TargetDiplomacy_Holder = new wxBoxSizer(wxVERTICAL);
    Tasks_TargetDiplomacy_Text = new SolidText(Units_Scroller, " Owner Type *");
    Tasks_TargetDiplomacy = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnitTask);
    Tasks_TargetDiplomacy->SetToolTip(
        "Owner Type\nDetermines what you can select as targets\n"
        "0, 7+ All objects\n1   Your objects only\n2   Neutral and enemy objects only\n3   Gaia only\n"
        "4   Gaia, your and ally objects only\n5   Gaia, neutral and enemy objects only\n6   All but your objects");
    Tasks_CarryCheck_Holder = new wxBoxSizer(wxVERTICAL);
    Tasks_CarryCheck = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnitTask);
    Tasks_CarryCheck->SetToolTip("Holding Attribute\n0   Right-click target is defined by the target diplomacy.\n1   "
                                 "Preceding the above, checks if target has more than 0 resource.");
    Tasks_CarryCheck_Text = new LinkedCheckBox(Units_Scroller, "Holding Attr *", Tasks_CarryCheck);
    Tasks_PickForConstruction_Holder = new wxBoxSizer(wxVERTICAL);
    Tasks_PickForConstruction = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnitTask);
    Tasks_PickForConstruction->SetToolTip("1   Choose this task if targeting a construction");
    Tasks_PickForConstruction_Text = new LinkedCheckBox(Units_Scroller, "State Building *", Tasks_PickForConstruction);
    Tasks_GatherType_Holder = new wxBoxSizer(wxVERTICAL);
    Tasks_GatherType_Text = new SolidText(Units_Scroller, " Work Flag *");
    Tasks_GatherType = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnitTask);
    Tasks_GatherType->SetToolTip("Work Flag 1\nAoE 1: Used when farm is dead but still exists\n0   Plunder from "
                                 "resource\n1   Plunder from players\n2   Raider thing?");
    Tasks_SearchWaitTime_Holder = new wxBoxSizer(wxVERTICAL);
    Tasks_SearchWaitTime_Text = new SolidText(Units_Scroller, " Search Wait Time *");
    Tasks_SearchWaitTime = new NumberControl(CFloat, Units_Scroller, this, &uiGroupUnitTask);
    Tasks_SearchWaitTime->SetToolTip("Unused");
    Tasks_CombatLevelFlag_Holder = new wxBoxSizer(wxVERTICAL);
    Tasks_CombatLevelFlag = new NumberControl(CUByte, Units_Scroller, this, &uiGroupUnitTask);
    Tasks_CombatLevelFlag_Text = new LinkedCheckBox(Units_Scroller, "Combat Level Flag", Tasks_CombatLevelFlag);
    Tasks_WorkFlag2_Holder = new wxBoxSizer(wxVERTICAL);
    Tasks_WorkFlag2_Text = new SolidText(Units_Scroller, " Work Flag 2 *");
    Tasks_WorkFlag2 = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnitTask);
    Tasks_WorkFlag2->SetToolTip("Unused");
    Tasks_Enabled_Holder = new wxBoxSizer(wxVERTICAL);
    Tasks_Enabled_Text = new SolidText(Units_Scroller, "Enabled *");
    Tasks_Enabled = new NumberControl(CShort, Units_Scroller, this, &uiGroupUnitTask);
    Tasks_Enabled->SetToolTip("If the value of this dropdown is -1, the task is enabled.\n"
                              "If the dropdown is set to a custom resource, the following applies:\n"
                              "If the value of this resource is <=0, disable the task, if >0, enable it.");
    Tasks_Enabled_ComboBox = new LinkedComboBox(Units_Scroller, Tasks_Enabled, &resource_names);
    ResourceComboBoxList.push_back(Tasks_Enabled_ComboBox);

    //  UnitControls actual interface

    unit_type_names.Add("Invalid");
    unit_type_names.Add("10 - RGE_Static"); // Static
    unit_type_names.Add("15 - TRIBE_Tree");
    unit_type_names.Add("20 - RGE_Animated");
    unit_type_names.Add("25 - RGE_Doppleganger");
    unit_type_names.Add("30 - RGE_Moving");
    unit_type_names.Add("40 - RGE_Action"); // Action
    unit_type_names.Add("50 - RGE_Combat");
    unit_type_names.Add("60 - RGE_Missile");
    unit_type_names.Add("70 - TRIBE_Combat"); // Combat
    unit_type_names.Add("80 - TRIBE_Building");
    unit_type_names.Add("90 - TRIBE_Tree (AoE1)");
    Units_Type_ComboBox->Flash();

    specialcopy_names.Add("Special: sprite data only");
    Units_SpecialCopy_Options->Flash();

    Units_Buttons->Add(Units_Add, 1, wxEXPAND);
    Units_Buttons->Add(Units_Delete, 1, wxEXPAND);
    Units_Buttons->Add(Units_Insert, 1, wxEXPAND);
    Units_Buttons->Add(Units_Copy, 1, wxEXPAND);
    Units_Buttons->Add(Units_Paste, 1, wxEXPAND);
    Units_Buttons->Add(Units_PasteInsert, 1, wxEXPAND);
    Units_Buttons->Add(Units_Info, 1, wxEXPAND);
    Units_Buttons1->Add(Units_SpecialCopy, 10, wxEXPAND);
    Units_Buttons1->Add(Units_SpecialPaste, 10, wxEXPAND);
    Units_Buttons1->Add(Units_Enable, 8, wxEXPAND);
    Units_Buttons1->Add(Units_Disable, 12, wxEXPAND);
    Units_Special->Add(Units_SpecialCopy_Options, 1, wxEXPAND);
    Units_Special->Add(Units_SpecialCopy_Civs, 0, wxLEFT, 2);

    Units_Searches[0]->Add(Units_Search, 1, wxEXPAND);
    Units_Searches[0]->Add(Units_UseAnd[0], 0, wxLEFT, 2);
    Units_Searches[1]->Add(Units_Search_R, 1, wxEXPAND);
    Units_Searches[1]->Add(Units_UseAnd[1], 0, wxLEFT, 2);

    Units_Units->Add(Units_Civs_List, 0, wxEXPAND | wxBOTTOM, 2);
    for (size_t loop = 0; loop < 2; ++loop)
    {
        Units_Units->Add(Units_Searches[loop], 0, wxEXPAND);
    }
    Units_Units->Add(Units_FilterSelector, 0, wxEXPAND);
    for (size_t loop = 0; loop < 2; ++loop)
    {
        Units_Units->Add(Units_SearchFilters[loop], 0, wxEXPAND);
    }
    Units_Units->Add(Units_ListV, 1, wxEXPAND | wxBOTTOM | wxTOP, 2);
    Units_Units->Add(Units_Buttons, 0, wxEXPAND);
    Units_Units->Add(Units_Buttons1, 0, wxEXPAND);
    Units_Units->Add(Units_Special, 0, wxEXPAND | wxTOP, 2);

    Units_Type_Holder->Add(visibleUnitCiv);
    Units_Type_Holder->Add(Units_Type_Text);
    Units_Type_Holder->Add(Units_Type);
    Units_Type_Holder->Add(Units_Type_ComboBox);
    Units_Type_Holder->Add(Units_Class_Text);
    Units_Type_Holder->Add(Units_Class);
    Units_Type_Holder->Add(Units_Class_ComboBox[0]);

    //  Type 10+

    Units_ID1_Holder->Add(Units_ID1_Text);
    Units_HitPoints_Holder->Add(Units_HitPoints_Text);
    Units_LineOfSight_Holder->Add(Units_LineOfSight_Text);
    Units_SizeRadius_Holder->Add(Units_SizeRadius_Text);
    Units_MinCollisionSizeMultiplier_Holder->Add(Units_MinCollisionSizeMultiplier_Text);
    Units_DeadUnitID_Holder->Add(Units_DeadUnitID_Text);
    Units_BloodUnitID_Holder->Add(Units_BloodUnitID_Text);
    Units_SortNumber_Holder->Add(Units_SortNumber_Text);
    Units_IconAngle_Holder->Add(Units_IconID_Text);
    Units_Portrait_Holder->Add(Units_Portrait_Text);
    Units_PlacementSideTerrain_Holder->Add(Units_PlacementSideTerrain_Text);
    Units_PlacementTerrain_Holder->Add(Units_PlacementTerrain_Text);
    Units_ClearanceSize_Holder->Add(Units_ClearanceSize_Text);
    Units_HillMode_Holder->Add(Units_HillMode_Text);
    Units_TerrainRestriction_Holder->Add(Units_TerrainRestriction_Text);
    Units_BlastDefenseLevel_Holder->Add(Units_BlastDefenseLevel_Text);
    Units_CombatLevel_Holder->Add(Units_CombatLevel_Text);
    Units_InteractionMode_Holder->Add(Units_InteractionMode_Text);
    Units_MinimapMode_Holder->Add(Units_MinimapMode_Text);
    Units_InterfaceKind_Holder->Add(Units_InterfaceKind_Text);
    Units_MultipleAttributeMode_Holder->Add(Units_MultipleAttributeMode_Text);
    Units_MinimapColor_Holder->Add(Units_MinimapColor_Text);
    Units_CreateDoppelgangerOnDeath_Holder->Add(Units_CreateDoppelgangerOnDeath_Text);
    Units_ResourceGroup_Holder->Add(Units_ResourceGroup_Text);
    Units_OcclusionMode_Holder->Add(Units_OcclusionMode_Text);
    Units_ObstructionType_Holder->Add(Units_ObstructionType_Text);
    Units_ObstructionClass_Holder->Add(Units_ObstructionClass_Text);
    Units_Civ_Holder->Add(Units_Civ_Text);
    Units_Nothing_Holder->Add(Units_Nothing_Text);
    Units_Trait_Holder->Add(Units_Trait_Text);
    Units_SelectionEffect_Holder->Add(Units_SelectionEffect_Text);
    Units_EditorSelectionColour_Holder->Add(Units_EditorSelectionColour_Text);
    Units_SelectionRadius_Holder->Add(Units_SelectionRadius_Text);
    Units_SelectionSound_Holder->Add(Units_SelectionSound_Text);
    Units_DyingSound_Holder->Add(Units_DyingSound_Text);
    Units_AttackReaction_Holder->Add(Units_AttackReaction_Text);
    Units_ConvertTerrain_Holder->Add(Units_ConvertTerrain_Text);
    Units_Name_Holder->Add(Units_Name_Text);
    Units_Name2_Holder->Add(Units_Name2_Text);
    Units_Unitline_Holder->Add(Units_Unitline_Text);
    Units_MinTechLevel_Holder->Add(Units_MinTechLevel_Text);
    Units_CopyID_Holder->Add(Units_CopyID_Text);
    Units_BaseID_Holder->Add(Units_BaseID_Text);
    Units_TelemetryID_Holder->Add(Units_TelemetryID_Text);

    //  Type 20+

    Units_Speed_Holder->Add(Units_Speed_Text);

    //  Type 30+

    Units_RotationSpeed_Holder->Add(Units_RotationSpeed_Text);
    Units_SizeClass_Holder->Add(Units_SizeClass_Text);
    Units_TrackingUnit_Holder->Add(Units_TrackingUnit_Text);
    Units_TrackingUnitMode_Holder->Add(Units_TrackingUnitMode_Text);
    Units_TrackingUnitDensity_Holder->Add(Units_TrackingUnitDensity_Text);
    Units_MoveAlgorithm_Holder->Add(Units_MoveAlgorithm_Text);
    Units_RotationAngles_Holder->Add(Units_RotationAngles_Text);

    //  Type 40+

    Units_SearchRadius_Holder->Add(Units_SearchRadius_Text);
    Units_TaskSwapGroup_Holder->Add(Units_TaskSwapGroup_Text);
    Units_AttackSound_Holder->Add(Units_AttackSound_Text);
    Units_MoveSound_Holder->Add(Units_MoveSound_Text);
    Units_Exists_Holder->Add(Units_Exists_Text);

    //  Type 50+

    Units_BaseArmor_Holder->Add(Units_BaseArmor_Text);
    Units_DefenseTerrainBonus_Holder->Add(Units_DefenseTerrainBonus_Text);
    Units_BonusDamageResistance_Holder->Add(Units_BonusDamageResistance_Text);
    Units_MaxRange_Holder->Add(Units_MaxRange_Text);
    Units_BlastWidth_Holder->Add(Units_BlastWidth_Text);
    Units_ReloadTime_Holder->Add(Units_ReloadTime_Text);
    Units_AccuracyPercent_Holder->Add(Units_AccuracyPercent_Text);
    Units_Delay_Holder->Add(Units_Delay_Text);
    Units_GraphicDisplacement_Holder->Add(Units_GraphicDisplacement_Text);
    Units_BlastAttackLevel_Holder->Add(Units_BlastAttackLevel_Text);
    Units_BlastDamage_Holder->Add(Units_BlastDamage_Text);
    Units_FriendlyFire_Holder->Add(Units_FriendlyFire_Text);
    Units_DamageReflection_Holder->Add(Units_DamageReflection_Text);
    Units_InterruptFrame_Holder->Add(Units_InterruptFrame_Text);
    Units_MinRange_Holder->Add(Units_MinRange_Text);
    Units_AccuracyDispersion_Holder->Add(Units_AccuracyDispersion_Text);
    Units_AttackGraphic_Holder->Add(Units_AttackGraphic_Text);
    Units_AttackGraphic2_Holder->Add(Units_AttackGraphic2_Text);
    Units_DisplayedMeleeArmour_Holder->Add(Units_DisplayedMeleeArmour_Text);
    Units_DisplayedAttack_Holder->Add(Units_DisplayedAttack_Text);
    Units_DisplayedRange_Holder->Add(Units_DisplayedRange_Text);
    Units_DisplayedReloadTime_Holder->Add(Units_DisplayedReloadTime_Text);

    //  Type 60 only

    Units_ProjectileType_Holder->Add(Units_ProjectileType_Text);
    Units_SmartMode_Holder->Add(Units_SmartMode_Text);
    Units_HitMode_Holder->Add(Units_HitMode_Text);
    Units_VanishMode_Holder->Add(Units_VanishMode_Text);
    Units_AreaEffectSpecials_Holder->Add(Units_AreaEffectSpecials_Text);
    Units_ProjectileArc_Holder->Add(Units_ProjectileArc_Text);

    //  Type 70+

    Unit_Cost_Texts->Add(Units_CostType_Text);
    Unit_Cost_Texts->AddSpacer(35);
    Unit_Cost_Texts->Add(Units_CostAmount_Text);
    Unit_Cost_Texts->AddSpacer(15);
    Unit_Cost_Texts->Add(Units_CostUsed_Text);
    Units_RearAttackModifier_Holder->Add(Units_RearAttackModifier_Text);
    Units_FlankAttackModifier_Holder->Add(Units_FlankAttackModifier_Text);
    Units_CreatableType_Holder->Add(Units_CreatableType_Text);
    Units_MissileCount_Holder->Add(Units_MissileCount_Text);
    Units_MissileDuplicationCount_Holder->Add(Units_MissileDuplicationCount_Text);
    Units_AttackMissileDuplicationSpawning_Holder->Add(Units_AttackMissileDuplicationSpawning_Text);
    Units_ChargingMode_Holder->Add(Units_ChargingMode_Text);
    Units_AttackPriority_Holder->Add(Units_AttackPriority_Text);
    Units_InvulnerabilityLevel_Holder->Add(Units_InvulnerabilityLevel_Text);
    Units_ButtonIconID_Holder->Add(Units_ButtonIconID_Text);
    Units_ButtonShortTooltipID_Holder->Add(Units_ButtonShortTooltipID_Text);
    Units_ButtonExtendedTooltipID_Holder->Add(Units_ButtonExtendedTooltipID_Text);
    Units_ButtonHotkeyAction_Holder->Add(Units_ButtonHotkeyAction_Text);
    Units_DisplayedPierceArmour_Holder->Add(Units_DisplayedPierceArmour_Text);
    Units_SpawningGraphic_Holder->Add(Units_SpawningGraphic_Text);
    Units_UpgradeGraphic_Holder->Add(Units_UpgradeGraphic_Text);
    Units_HeroGlowGraphic_Holder->Add(Units_HeroGlowGraphic_Text);
    Units_IdleAttackGraphic_Holder->Add(Units_IdleAttackGraphic_Text);

    //  Type 80

    Units_ConstructionGraphicID_Holder->Add(Units_ConstructionGraphicID_Text);
    Units_SnowGraphicID_Holder->Add(Units_SnowGraphicID_Text);
    Units_DestructionGraphicID_Holder->Add(Units_DestructionGraphicID_Text);
    Units_DestructionRubbleGraphicID_Holder->Add(Units_DestructionRubbleGraphicID_Text);
    Units_ResearchingGraphic_Holder->Add(Units_ResearchingGraphic_Text);
    Units_ResearchCompletedGraphic_Holder->Add(Units_ResearchCompletedGraphic_Text);
    Units_IconAngle_Holder->Add(Units_IconAngle_Text, 0, wxTOP, 10);
    Units_StackUnitID_Holder->Add(Units_StackUnitID_Text);
    Units_TerrainID_Holder->Add(Units_TerrainID_Text);
    Units_OldOverlayID_Holder->Add(Units_OldOverlayID_Text);
    Units_ResearchID_Holder->Add(Units_ResearchID_Text);
    Units_CanBurn_Holder->Add(Units_CanBurn_Text);
    Units_AnnexUnit1_Holder->Add(Units_AnnexUnit_Text);
    Units_AnnexUnitMisplacement1_Holder->Add(Units_AnnexUnitMisplacement_Text);
    Units_HeadUnit_Holder->Add(Units_HeadUnit_Text);
    Units_TransformUnit_Holder->Add(Units_TransformUnit_Text);
    Units_TransformSound_Holder->Add(Units_TransformSound_Text);
    Units_ConstructionSound_Holder->Add(Units_ConstructionSound_Text);
    Units_GarrisonRepairRate_Holder->Add(Units_GarrisonRepairRate_Text);
    Units_PileUnit_Holder->Add(Units_PileUnit_Text);
    Units_LootSwitch_Holder->Add(Units_LootSwitch_Text);

    //  Type 10+

    Units_ID1_Holder->Add(Units_ID1);
    Units_UndeadMode_Holder->Add(Units_UndeadMode);
    Units_UndeadMode_Holder->Add(Units_UndeadMode_CheckBox, 0, wxLEFT, 2);
    Units_HitPoints_Holder->Add(Units_HitPoints);
    Units_LineOfSight_Holder->Add(Units_LineOfSight);
    for (size_t loop = 0; loop < 3; ++loop)
    {
        Units_SizeRadius_Grid->Add(Units_SizeRadius[loop]);
    }
    Units_MinCollisionSizeMultiplier_Holder->Add(Units_MinCollisionSizeMultiplier);
    Units_SizeRadius_Holder->Add(Units_SizeRadius_Grid);
    Units_DeadUnitID_Holder->Add(Units_DeadUnitID, 0, wxEXPAND);
    Units_DeadUnitID_Holder->Add(Units_DeadUnitID_ComboBox);
    Units_BloodUnitID_Holder->Add(Units_BloodUnitID, 0, wxEXPAND);
    Units_BloodUnitID_Holder->Add(Units_BloodUnitID_ComboBox);
    Units_SortNumber_Holder->Add(Units_SortNumber);
    Units_CanBeBuiltOn_Holder->Add(Units_CanBeBuiltOn);
    Units_CanBeBuiltOn_Holder->Add(Units_CanBeBuiltOn_CheckBox, 0, wxLEFT, 2);
    Units_IconID_Holder->Add(Units_IconID);
    Units_HideInEditor_Holder->Add(Units_HideInEditor);
    Units_HideInEditor_Holder->Add(Units_HideInEditor_CheckBox, 0, wxLEFT, 2);
    Units_Portrait_Holder->Add(Units_Portrait);
    Units_Enabled_Holder->Add(Units_Enabled);
    Units_Enabled_Holder->Add(Units_Enabled_CheckBox, 0, wxLEFT, 2);
    Units_Disabled_Holder->Add(Units_Disabled);
    Units_Disabled_Holder->Add(Units_Disabled_CheckBox, 0, wxLEFT, 2);
    for (size_t loop = 0; loop < 2; ++loop)
    {
        Units_PlacementSideTerrainGrid_Holder->Add(Units_PlacementSideTerrain[loop], 0, wxEXPAND);
    }
    for (size_t loop = 0; loop < 2; ++loop)
    {
        Units_PlacementSideTerrainGrid_Holder->Add(Units_PlacementSideTerrain_ComboBox[loop]);
    }
    Units_PlacementSideTerrain_Holder->Add(Units_PlacementSideTerrainGrid_Holder);
    for (size_t loop = 0; loop < 2; ++loop)
    {
        Units_PlacementTerrainGrid_Holder->Add(Units_PlacementTerrain[loop], 0, wxEXPAND);
    }
    for (size_t loop = 0; loop < 2; ++loop)
    {
        Units_PlacementTerrainGrid_Holder->Add(Units_PlacementTerrain_ComboBox[loop]);
    }
    Units_PlacementTerrain_Holder->Add(Units_PlacementTerrainGrid_Holder);
    for (size_t loop = 0; loop < 2; ++loop)
    {
        Units_ClearanceSize_Grid->Add(Units_ClearanceSize[loop]);
    }
    Units_ClearanceSize_Holder->Add(Units_ClearanceSize_Grid);
    Units_HillMode_Holder->Add(Units_HillMode);
    Units_FogVisibility_Holder->Add(Units_FogVisibility_Text);
    Units_FogVisibility_Holder->Add(Units_FogVisibility);
    Units_TerrainRestriction_Holder->Add(Units_TerrainRestriction, 0, wxEXPAND);
    Units_TerrainRestriction_Holder->Add(Units_TerrainRestriction_ComboBox);
    Units_FlyMode_Holder->Add(Units_FlyMode);
    Units_FlyMode_Holder->Add(Units_FlyMode_CheckBox, 0, wxLEFT, 2);
    Units_BlastDefenseLevel_Holder->Add(Units_BlastDefenseLevel);
    Units_CombatLevel_Holder->Add(Units_CombatLevel);
    Units_InteractionMode_Holder->Add(Units_InteractionMode);
    Units_MinimapMode_Holder->Add(Units_MinimapMode);
    Units_InterfaceKind_Holder->Add(Units_InterfaceKind);
    Units_MultipleAttributeMode_Holder->Add(Units_MultipleAttributeMode);
    Units_MinimapColor_Holder->Add(Units_MinimapColor);
    Units_Recyclable_Holder->Add(Units_Recyclable);
    Units_Recyclable_Holder->Add(Units_Recyclable_CheckBox, 0, wxLEFT, 2);
    Units_TrackAsResource_Holder->Add(Units_TrackAsResource);
    Units_TrackAsResource_Holder->Add(Units_TrackAsResource_CheckBox, 0, wxLEFT, 2);
    Units_CreateDoppelgangerOnDeath_Holder->Add(Units_CreateDoppelgangerOnDeath);
    Units_ResourceGroup_Holder->Add(Units_ResourceGroup);
    Units_OcclusionMode_Holder->Add(Units_OcclusionMode);
    Units_ObstructionType_Holder->Add(Units_ObstructionType);
    Units_ObstructionClass_Holder->Add(Units_ObstructionClass);
    for (wxCheckBox *CheckBox : Units_Trait_CheckBox)
    {
        Units_Trait_Grid->Add(CheckBox);
    }
    Units_Trait_Holder->Add(Units_Trait, 0, wxEXPAND);
    Units_Trait_Holder->Add(Units_Trait_Grid);
    Units_Civ_Holder->Add(Units_Civ, 0, wxEXPAND);
    Units_Civ_Holder->Add(Units_Civ_ComboBox);
    Units_Nothing_Holder->Add(Units_Nothing);
    Units_SelectionEffect_Holder->Add(Units_SelectionEffect);
    Units_EditorSelectionColour_Holder->Add(Units_EditorSelectionColour, 0, wxEXPAND);
    for (size_t loop = 0; loop < 3; ++loop)
    {
        Units_SelectionRadiusBox->Add(Units_SelectionRadius[loop]);
    }
    Units_SelectionRadius_Holder->Add(Units_SelectionRadiusBox);
    Units_SelectionSound_Holder->Add(Units_WwiseSelectionSound, 0, wxEXPAND);
    Units_SelectionSound_Holder->Add(Units_SelectionSound, 0, wxEXPAND);
    Units_SelectionSound_Holder->Add(Units_SelectionSound_ComboBox);
    Units_DyingSound_Holder->Add(Units_WwiseDyingSound, 0, wxEXPAND);
    Units_DyingSound_Holder->Add(Units_DyingSound, 0, wxEXPAND);
    Units_DyingSound_Holder->Add(Units_DyingSound_ComboBox);
    Units_AttackReaction_Holder->Add(Units_AttackReaction);
    Units_ConvertTerrain_Holder->Add(Units_ConvertTerrain);
    Units_Name_Holder->Add(Units_Name);
    Units_Name2_Holder->Add(Units_Name2);
    Units_Unitline_Holder->Add(Units_Unitline, 0, wxEXPAND);
    Units_Unitline_Holder->Add(Units_Unitline_ComboBox);
    Units_MinTechLevel_Holder->Add(Units_MinTechLevel, 0, wxEXPAND);
    Units_MinTechLevel_Holder->Add(Units_MinTechLevel_ComboBox);
    Units_CopyID_Holder->Add(Units_CopyID);
    Units_BaseID_Holder->Add(Units_BaseID);
    Units_TelemetryID_Holder->Add(Units_TelemetryID);

    //  Type 20+

    Units_Speed_Holder->Add(Units_Speed);

    //  Type 30+

    Units_RotationSpeed_Holder->Add(Units_RotationSpeed);
    Units_SizeClass_Holder->Add(Units_SizeClass);
    Units_TrackingUnit_Holder->Add(Units_TrackingUnit, 0, wxEXPAND);
    Units_TrackingUnit_Holder->Add(Units_TrackingUnit_ComboBox);
    Units_TrackingUnitMode_Holder->Add(Units_TrackingUnitMode, 0, wxEXPAND);
    Units_TrackingUnitDensity_Holder->Add(Units_TrackingUnitDensity, 0, wxEXPAND);
    Units_MoveAlgorithm_Holder->Add(Units_MoveAlgorithm);
    for (size_t loop = 0; loop < Units_RotationAngles.size(); ++loop)
    {
        Units_RotationAngles_Grid->Add(Units_TurnStats_Text[loop]);
    }
    for (size_t loop = 0; loop < Units_RotationAngles.size(); ++loop)
    {
        Units_RotationAngles_Grid->Add(Units_RotationAngles[loop]);
    }
    Units_RotationAngles_Holder->Add(Units_RotationAngles_Grid);

    //  Type 40+

    Units_DefaultTaskID_Holder->Add(Units_DefaultTaskID_Text);
    Units_DefaultTaskID_Holder->Add(Units_DefaultTaskID, 0, wxEXPAND);
    Units_DefaultTaskID_Holder->Add(Units_DefaultTaskID_ComboBox);
    Units_SearchRadius_Holder->Add(Units_SearchRadius);
    Units_TaskSwapGroup_Holder->Add(Units_TaskSwapGroup);
    Units_AttackSound_Holder->Add(Units_WwiseAttackSound, 0, wxEXPAND);
    Units_AttackSound_Holder->Add(Units_AttackSound, 0, wxEXPAND);
    Units_AttackSound_Holder->Add(Units_AttackSound_ComboBox);
    Units_MoveSound_Holder->Add(Units_WwiseMoveSound, 0, wxEXPAND);
    Units_MoveSound_Holder->Add(Units_MoveSound, 0, wxEXPAND);
    Units_MoveSound_Holder->Add(Units_MoveSound_ComboBox);
    Units_RunPattern_Holder->Add(Units_RunPattern_Text);
    Units_RunPattern_Holder->Add(Units_RunPattern);
    Units_Exists_Holder->Add(Units_Exists);

    //  Type 50+

    Units_BaseArmor_Holder->Add(Units_BaseArmor);
    Units_DefenseTerrainBonus_Holder->Add(Units_DefenseTerrainBonus, 0, wxEXPAND);
    Units_DefenseTerrainBonus_Holder->Add(Units_DefenseTerrainBonus_ComboBox);
    Units_BonusDamageResistance_Holder->Add(Units_BonusDamageResistance);
    Units_MaxRange_Holder->Add(Units_MaxRange);
    Units_BlastWidth_Holder->Add(Units_BlastWidth);
    Units_ReloadTime_Holder->Add(Units_ReloadTime);
    Units_AccuracyPercent_Holder->Add(Units_AccuracyPercent);
    Units_TowerMode_Holder->Add(Units_TowerMode_Text);
    Units_TowerMode_Holder->Add(Units_TowerMode);
    Units_Delay_Holder->Add(Units_Delay);
    for (size_t loop = 0; loop < 3; ++loop)
    {
        Units_GraphicDisplacement_Grid->Add(Units_GraphicDisplacement[loop]);
    }
    Units_GraphicDisplacement_Holder->Add(Units_GraphicDisplacement_Grid);
    Units_BlastAttackLevel_Holder->Add(Units_BlastAttackLevel);
    Units_BlastDamage_Holder->Add(Units_BlastDamage);
    Units_FriendlyFire_Holder->Add(Units_FriendlyFireDamage);
    Units_DamageReflection_Holder->Add(Units_DamageReflection);
    Units_InterruptFrame_Holder->Add(Units_InterruptFrame);
    Units_MinRange_Holder->Add(Units_MinRange);
    Units_AccuracyDispersion_Holder->Add(Units_AccuracyDispersion);
    Units_AttackGraphic_Holder->Add(Units_AttackGraphic, 0, wxEXPAND);
    Units_AttackGraphic_Holder->Add(Units_AttackGraphic_ComboBox);
    Units_DisplayedMeleeArmour_Holder->Add(Units_DisplayedMeleeArmour);
    Units_DisplayedAttack_Holder->Add(Units_DisplayedAttack);
    Units_DisplayedRange_Holder->Add(Units_DisplayedRange);
    Units_DisplayedReloadTime_Holder->Add(Units_DisplayedReloadTime);
    Units_AttackGraphic2_Holder->Add(Units_AttackGraphic2, 0, wxEXPAND);
    Units_AttackGraphic2_Holder->Add(Units_AttackGraphic2_ComboBox);

    //  Type 60 only

    Units_ProjectileType_Holder->Add(Units_ProjectileType);
    Units_SmartMode_Holder->Add(Units_SmartMode);
    Units_HitMode_Holder->Add(Units_HitMode);
    Units_VanishMode_Holder->Add(Units_VanishMode);
    Units_AreaEffectSpecials_Holder->Add(Units_AreaEffectSpecials);
    Units_ProjectileArc_Holder->Add(Units_ProjectileArc);

    //  Type 70+

    for (size_t loop = 0; loop < 3; ++loop)
    {
        wxBoxSizer *sizer_cost = new wxBoxSizer(wxHORIZONTAL);
        sizer_cost->Add(Units_CostUsed[loop]);
        sizer_cost->Add(Units_CostUsed_CheckBox[loop], 0, wxLEFT, 5);
        Unit_Cost_Sizers[loop]->Add(Units_CostType[loop], 0, wxEXPAND);
        Unit_Cost_Sizers[loop]->Add(Units_CostType_ComboBox[loop]);
        Unit_Cost_Sizers[loop]->Add(Units_CostAmount[loop], 0, wxEXPAND | wxTOP, 5);
        Unit_Cost_Sizers[loop]->Add(sizer_cost, 0, wxEXPAND | wxTOP, 5);
    }
    Units_RearAttackModifier_Holder->Add(Units_RearAttackModifier);
    Units_FlankAttackModifier_Holder->Add(Units_FlankAttackModifier);
    Units_CreatableType_Holder->Add(Units_CreatableType);
    Units_HeroMode_Holder->Add(Units_HeroMode);
    Units_HeroMode_Holder->Add(Units_HeroMode_CheckBox, 0, wxLEFT, 2);
    Units_MissileCount_Holder->Add(Units_MissileCount);
    Units_MissileDuplicationCount_Holder->Add(Units_MissileDuplicationCount, 0, wxEXPAND);
    for (size_t loop = 0; loop < 3; ++loop)
    {
        Units_AttackMissileDuplicationSpawning_Grid->Add(Units_AttackMissileDuplicationSpawning[loop]);
    }
    Units_AttackMissileDuplicationSpawning_Holder->Add(Units_AttackMissileDuplicationSpawning_Grid);
    Units_ChargingMode_Holder->Add(Units_ChargingMode);
    Units_AttackPriority_Holder->Add(Units_AttackPriority);
    Units_InvulnerabilityLevel_Holder->Add(Units_InvulnerabilityLevel);
    Units_ButtonIconID_Holder->Add(Units_ButtonIconID);
    Units_ButtonShortTooltipID_Holder->Add(Units_ButtonShortTooltipID);
    Units_ButtonExtendedTooltipID_Holder->Add(Units_ButtonExtendedTooltipID);
    Units_ButtonHotkeyAction_Holder->Add(Units_ButtonHotkeyAction);
    Units_DisplayedPierceArmour_Holder->Add(Units_DisplayedPierceArmour);
    Units_SpawningGraphic_Holder->Add(Units_SpawningGraphic, 0, wxEXPAND);
    Units_SpawningGraphic_Holder->Add(Units_SpawningGraphic_ComboBox);
    Units_UpgradeGraphic_Holder->Add(Units_UpgradeGraphic, 0, wxEXPAND);
    Units_UpgradeGraphic_Holder->Add(Units_UpgradeGraphic_ComboBox);
    Units_HeroGlowGraphic_Holder->Add(Units_HeroGlowGraphic, 0, wxEXPAND);
    Units_HeroGlowGraphic_Holder->Add(Units_HeroGlowGraphic_ComboBox);
    Units_IdleAttackGraphic_Holder->Add(Units_IdleAttackGraphic, 0, wxEXPAND);
    Units_IdleAttackGraphic_Holder->Add(Units_IdleAttackGraphic_ComboBox);

    //  Type 80

    Units_ConstructionGraphicID_Holder->Add(Units_ConstructionGraphicID, 0, wxEXPAND);
    Units_ConstructionGraphicID_Holder->Add(Units_ConstructionGraphicID_ComboBox);
    Units_SnowGraphicID_Holder->Add(Units_SnowGraphicID, 0, wxEXPAND);
    Units_SnowGraphicID_Holder->Add(Units_SnowGraphicID_ComboBox);
    Units_DestructionGraphicID_Holder->Add(Units_DestructionGraphicID, 0, wxEXPAND);
    Units_DestructionGraphicID_Holder->Add(Units_DestructionGraphicID_ComboBox);
    Units_DestructionRubbleGraphicID_Holder->Add(Units_DestructionRubbleGraphicID, 0, wxEXPAND);
    Units_DestructionRubbleGraphicID_Holder->Add(Units_DestructionRubbleGraphicID_ComboBox);
    Units_ResearchingGraphic_Holder->Add(Units_ResearchingGraphic, 0, wxEXPAND);
    Units_ResearchingGraphic_Holder->Add(Units_ResearchingGraphic_ComboBox);
    Units_ResearchCompletedGraphic_Holder->Add(Units_ResearchCompletedGraphic, 0, wxEXPAND);
    Units_ResearchCompletedGraphic_Holder->Add(Units_ResearchCompletedGraphic_ComboBox);
    Units_AdjacentMode_Holder->Add(Units_AdjacentMode);
    Units_AdjacentMode_Holder->Add(Units_AdjacentMode_CheckBox, 0, wxLEFT, 2);
    Units_BuildAndVanish_Holder->Add(Units_DisappearsWhenBuilt);
    Units_BuildAndVanish_Holder->Add(Units_BuildAndVanish_CheckBox, 0, wxLEFT, 2);
    Units_IconID_Holder->Add(Units_IconAngle);
    Units_StackUnitID_Holder->Add(Units_StackUnitID, 0, wxEXPAND);
    Units_StackUnitID_Holder->Add(Units_StackUnitID_ComboBox);
    Units_TerrainID_Holder->Add(Units_TerrainID, 0, wxEXPAND);
    Units_TerrainID_Holder->Add(Units_TerrainID_ComboBox);
    Units_OldOverlayID_Holder->Add(Units_OldOverlayID);
    Units_ResearchID_Holder->Add(Units_ResearchID, 0, wxEXPAND);
    Units_ResearchID_Holder->Add(Units_ResearchID_ComboBox);
    Units_CanBurn_Holder->Add(Units_CanBurn);
    for (size_t loop = 0; loop < 4; ++loop)
    {
        Units_AnnexUnit_Grid->Add(Units_AnnexUnit[loop], 0, wxEXPAND);
    }
    for (size_t loop = 0; loop < 4; ++loop)
    {
        Units_AnnexUnit_Grid->Add(Units_AnnexUnit_ComboBox[loop]);
    }
    Units_AnnexUnit1_Holder->Add(Units_AnnexUnit_Grid);
    for (size_t loop = 0; loop < 4; ++loop)
    {
        Units_AnnexUnitMisplacement_Grid->Add(Units_AnnexUnitMisplacement[loop][0]);
    }
    for (size_t loop = 0; loop < 4; ++loop)
    {
        Units_AnnexUnitMisplacement_Grid->Add(Units_AnnexUnitMisplacement[loop][1]);
    }
    Units_AnnexUnitMisplacement1_Holder->Add(Units_AnnexUnitMisplacement_Grid);
    Units_HeadUnit_Holder->Add(Units_HeadUnit, 0, wxEXPAND);
    Units_HeadUnit_Holder->Add(Units_HeadUnit_ComboBox);
    Units_TransformUnit_Holder->Add(Units_TransformUnit, 0, wxEXPAND);
    Units_TransformUnit_Holder->Add(Units_TransformUnit_ComboBox);
    Units_TransformSound_Holder->Add(Units_WwiseTransformSound, 0, wxEXPAND);
    Units_TransformSound_Holder->Add(Units_TransformSound, 0, wxEXPAND);
    Units_TransformSound_Holder->Add(Units_TransformSound_ComboBox);
    Units_ConstructionSound_Holder->Add(Units_WwiseConstructionSound, 0, wxEXPAND);
    Units_ConstructionSound_Holder->Add(Units_ConstructionSound, 0, wxEXPAND);
    Units_ConstructionSound_Holder->Add(Units_ConstructionSound_ComboBox);
    Units_GarrisonRepairRate_Holder->Add(Units_GarrisonRepairRate);
    Units_PileUnit_Holder->Add(Units_PileUnit, 0, wxEXPAND);
    Units_PileUnit_Holder->Add(Units_PileUnit_ComboBox);
    for (size_t loop = 0; loop < Units_LootSwitch.size(); ++loop)
    {
        Units_LootSwitch_Grid->Add(Units_LootSwitch[loop]);
    }
    Units_LootSwitch_Holder->Add(Units_LootSwitch_Grid);

    Units_ResourceStorage_Texts->Add(ResourceStorage_Type_Text);
    Units_ResourceStorage_Texts->AddSpacer(35);
    Units_ResourceStorage_Texts->Add(ResourceStorage_Amount_Text);
    Units_ResourceStorage_Texts->AddSpacer(15);
    Units_ResourceStorage_Texts->Add(ResourceStorage_Mode_Text);
    for (size_t loop = 0; loop < 3; ++loop)
    {
        Units_ResourceStorage_Holder[loop]->Add(ResourceStorage_Type[loop], 0, wxEXPAND);
        Units_ResourceStorage_Holder[loop]->Add(ResourceStorage_Type_ComboBox[loop]);
        Units_ResourceStorage_Holder[loop]->Add(ResourceStorage_Amount[loop], 0, wxEXPAND | wxTOP, 5);
        Units_ResourceStorage_Holder[loop]->Add(ResourceStorage_Mode[loop], 0, wxTOP, 5);
    }

    Attacks_Class_Holder->Add(Attacks_Class_Text);
    Attacks_Class_Holder->Add(Attacks_Class, 0, wxEXPAND);
    Attacks_Class_Holder->Add(Attacks_Class_ComboBox[0]);
    Attacks_Amount_Holder->Add(Attacks_Amount_Text);
    Attacks_Amount_Holder->Add(Attacks_Amount);

    Units_Attacks_Buttons->Add(Units_Attacks_Add, 1, wxEXPAND);
    Units_Attacks_Buttons->Add(Units_Attacks_Delete, 1, wxEXPAND);
    Units_Attacks_Buttons->Add(Units_Attacks_Insert, 1, wxEXPAND);
    Units_Attacks_Buttons->Add(Units_Attacks_Copy, 1, wxEXPAND);
    Units_Attacks_Buttons->Add(Units_Attacks_Paste, 1, wxEXPAND);
    Units_Attacks_Buttons->Add(Units_Attacks_PasteInsert, 1, wxEXPAND);

    Units_Attacks_ListArea->Add(Units_Attacks_Search, 0, wxEXPAND);
    Units_Attacks_ListArea->Add(Units_Attacks_Search_R, 0, wxEXPAND);
    Units_Attacks_ListArea->Add(Units_Attacks_ListV, 1, wxEXPAND | wxBOTTOM | wxTOP, 2);
    Units_Attacks_ListArea->Add(Units_Attacks_Buttons, 0, wxEXPAND);
    Units_Attacks_ListArea->Add(Units_Attacks_CopyToUnits, 0, wxEXPAND | wxTOP, 2);

    Armors_Class_Holder->Add(Armors_Class_Text);
    Armors_Class_Holder->Add(Armors_Class, 0, wxEXPAND);
    Armors_Class_Holder->Add(Attacks_Class_ComboBox[1]);
    Armors_Amount_Holder->Add(Armors_Amount_Text);
    Armors_Amount_Holder->Add(Armors_Amount);

    Units_Armors_Buttons->Add(Units_Armors_Add, 1, wxEXPAND);
    Units_Armors_Buttons->Add(Units_Armors_Delete, 1, wxEXPAND);
    Units_Armors_Buttons->Add(Units_Armors_Insert, 1, wxEXPAND);
    Units_Armors_Buttons->Add(Units_Armors_Copy, 1, wxEXPAND);
    Units_Armors_Buttons->Add(Units_Armors_Paste, 1, wxEXPAND);
    Units_Armors_Buttons->Add(Units_Armors_PasteInsert, 1, wxEXPAND);

    Units_Armors_ListArea->Add(Units_Armors_Search, 0, wxEXPAND);
    Units_Armors_ListArea->Add(Units_Armors_Search_R, 0, wxEXPAND);
    Units_Armors_ListArea->Add(Units_Armors_ListV, 1, wxEXPAND | wxBOTTOM | wxTOP, 2);
    Units_Armors_ListArea->Add(Units_Armors_Buttons, 0, wxEXPAND);
    Units_Armors_ListArea->Add(Units_Armors_CopyToUnits, 0, wxEXPAND | wxTOP, 2);

    Tasks_Type_Holder->Add(Tasks_Type_Text);
    Tasks_Type_Holder->Add(Tasks_Type);
    Tasks_ID_Holder->Add(Tasks_ID_Text);
    Tasks_ID_Holder->Add(Tasks_ID);
    Tasks_IsDefault_Holder->Add(Tasks_IsDefault_Text);
    Tasks_IsDefault_Holder->Add(Tasks_IsDefault);
    Tasks_ActionType_Holder->Add(Tasks_ActionType_Text);
    Tasks_ActionType_Holder->Add(Tasks_ActionType, 0, wxEXPAND);
    Tasks_ActionType_Holder->Add(Tasks_ActionType_ComboBox);
    Tasks_ProdResource_Holder->Add(Tasks_ProdResource_Text);
    Tasks_ProdResource_Holder->Add(Tasks_ProdResource, 0, wxEXPAND);
    Tasks_ProdResource_Holder->Add(Tasks_ProdResource_ComboBox);
    Tasks_ClassID_Holder->Add(Tasks_ClassID_Text);
    Tasks_ClassID_Holder->Add(Tasks_ClassID, 0, wxEXPAND);
    Tasks_ClassID_Holder->Add(Units_Class_ComboBox[1]);
    Tasks_UnitID_Holder->Add(Tasks_UnitID_Text);
    Tasks_UnitID_Holder->Add(Tasks_UnitID, 0, wxEXPAND);
    Tasks_UnitID_Holder->Add(Tasks_UnitID_ComboBox);
    Tasks_TerrainID_Holder->Add(Tasks_TerrainID_Text);
    Tasks_TerrainID_Holder->Add(Tasks_TerrainID, 0, wxEXPAND);
    Tasks_TerrainID_Holder->Add(Tasks_TerrainID_ComboBox);
    Tasks_ResourceIn_Holder->Add(Tasks_ResourceIn_Text);
    Tasks_ResourceIn_Holder->Add(Tasks_ResourceIn, 0, wxEXPAND);
    Tasks_ResourceIn_Holder->Add(Tasks_ResourceIn_ComboBox);
    Tasks_ResourceOut_Holder->Add(Tasks_ResourceOut_Text);
    Tasks_ResourceOut_Holder->Add(Tasks_ResourceOut, 0, wxEXPAND);
    Tasks_ResourceOut_Holder->Add(Tasks_ResourceOut_ComboBox);
    Tasks_Resource_Holder->Add(Tasks_Resource_Text);
    Tasks_Resource_Holder->Add(Tasks_Resource, 0, wxEXPAND);
    Tasks_Resource_Holder->Add(Tasks_Resource_ComboBox);
    Tasks_WorkValue1_Holder->Add(Tasks_WorkValue1_Text);
    Tasks_WorkValue1_Holder->Add(Tasks_WorkValue1);
    Tasks_WorkValue2_Holder->Add(Tasks_WorkValue2_Text);
    Tasks_WorkValue2_Holder->Add(Tasks_WorkValue2);
    Tasks_WorkRange_Holder->Add(Tasks_WorkRange_Text);
    Tasks_WorkRange_Holder->Add(Tasks_WorkRange);
    Tasks_AutoSearchTargets_Holder->Add(Tasks_AutoSearchTargets_Text);
    Tasks_AutoSearchTargets_Holder->Add(Tasks_AutoSearchTargets);
    Tasks_SearchWaitTime_Holder->Add(Tasks_SearchWaitTime_Text);
    Tasks_SearchWaitTime_Holder->Add(Tasks_SearchWaitTime);
    Tasks_EnableTargeting_Holder->Add(Tasks_EnableTargeting_Text);
    Tasks_EnableTargeting_Holder->Add(Tasks_EnableTargeting);
    Tasks_CombatLevelFlag_Holder->Add(Tasks_CombatLevelFlag_Text);
    Tasks_CombatLevelFlag_Holder->Add(Tasks_CombatLevelFlag);
    Tasks_GatherType_Holder->Add(Tasks_GatherType_Text);
    Tasks_GatherType_Holder->Add(Tasks_GatherType);
    Tasks_WorkFlag2_Holder->Add(Tasks_WorkFlag2_Text);
    Tasks_WorkFlag2_Holder->Add(Tasks_WorkFlag2);
    Tasks_TargetDiplomacy_Holder->Add(Tasks_TargetDiplomacy_Text);
    Tasks_TargetDiplomacy_Holder->Add(Tasks_TargetDiplomacy);
    Tasks_CarryCheck_Holder->Add(Tasks_CarryCheck_Text);
    Tasks_CarryCheck_Holder->Add(Tasks_CarryCheck);
    Tasks_PickForConstruction_Holder->Add(Tasks_PickForConstruction_Text);
    Tasks_PickForConstruction_Holder->Add(Tasks_PickForConstruction);
    Tasks_Enabled_Holder->Add(Tasks_Enabled_Text);
    Tasks_Enabled_Holder->Add(Tasks_Enabled, 0, wxEXPAND);
    Tasks_Enabled_Holder->Add(Tasks_Enabled_ComboBox);

    Units_TypeArea_Holder->Add(Units_Name_Holder);
    Units_TypeArea_Holder->Add(Units_Name2_Holder, 0, wxLEFT, 5);
    Units_TypeArea_Holder->Add(Units_ID1_Holder, 0, wxLEFT, 5);
    Units_TypeArea_Holder->Add(Units_CopyID_Holder, 0, wxLEFT, 5);
    Units_TypeArea_Holder->Add(Units_BaseID_Holder, 0, wxLEFT, 5);
    Units_TypeArea_Holder->Add(Units_TelemetryID_Holder, 0, wxLEFT, 5);

    Units_LanguageDLLName_Holder->Add(Units_LanguageDLLName_Text);
    Units_LanguageDLLName_Holder->Add(Units_LanguageDLLName, 0, wxEXPAND);
    Units_LanguageDLLName_Holder->Add(Units_DLL_LanguageName);
    Units_LanguageDLLCreation_Holder->Add(Units_LanguageDLLCreation_Text);
    Units_LanguageDLLCreation_Holder->Add(Units_LanguageDLLCreation, 0, wxEXPAND);
    Units_LanguageDLLCreation_Holder->Add(Units_DLL_LanguageCreation);
    Units_LanguageDLLHelp_Holder->Add(Units_LanguageDLLHelp_Text);
    Units_LanguageDLLHelp_Holder->Add(Units_LanguageDLLHelp, 0, wxEXPAND);
    Units_LanguageDLLConverter_Holder[0]->Add(Units_LanguageDLLConverter_Text[0]);
    Units_LanguageDLLConverter_Holder[0]->Add(Units_LanguageDLLConverter[0], 0, wxEXPAND);
    Units_LanguageDLLHotKeyText_Holder->Add(Units_LanguageDLLHotKeyText_Text);
    Units_LanguageDLLHotKeyText_Holder->Add(Units_LanguageDLLHotKeyText, 0, wxEXPAND);
    Units_LanguageDLLConverter_Holder[1]->Add(Units_LanguageDLLConverter_Text[1]);
    Units_LanguageDLLConverter_Holder[1]->Add(Units_LanguageDLLConverter[1], 0, wxEXPAND);

    Units_LangRegular_Holder->Add(Units_LanguageDLLName_Holder);
    Units_LangRegular_Holder->Add(Units_LanguageDLLCreation_Holder, 0, wxLEFT, 5);
    Units_LangHotKey_Holder->Add(Units_LanguageDLLHelp_Holder);
    Units_LangHotKey_Holder->Add(Units_LanguageDLLConverter_Holder[0], 0, wxLEFT, 5);
    Units_LangHotKey_Holder->Add(Units_LanguageDLLHotKeyText_Holder, 0, wxLEFT, 5);
    Units_LangHotKey_Holder->Add(Units_LanguageDLLConverter_Holder[1], 0, wxLEFT, 5);

    Units_LangDLLArea_Holder->Add(Units_LangRegular_Holder);
    Units_LangDLLArea_Holder->Add(Units_LangHotKey_Holder, 0, wxTOP | wxBOTTOM, 5);
    Units_LangDLLArea_Holder->Add(Units_DLL_LanguageHelp, 0, wxEXPAND);
    Units_LangDLLArea_Holder->Add(Units_DLL_LanguageHKText, 0, wxEXPAND);

    Units_StandingGraphic_Grid->Add(Units_StandingGraphic[0], 0, wxEXPAND);
    Units_StandingGraphic_Grid->Add(Units_StandingGraphic[1], 0, wxEXPAND);
    Units_StandingGraphic_Grid->Add(Units_StandingGraphic_ComboBox[0]);
    Units_StandingGraphic_Grid->Add(Units_StandingGraphic_ComboBox[1]);
    Units_StandingGraphic_Holder->Add(Units_StandingGraphic_Text);
    Units_StandingGraphic_Holder->Add(Units_StandingGraphic_Grid);
    Units_GarrisonGraphic_Holder->Add(Units_GarrisonGraphic_Text);
    Units_GarrisonGraphic_Holder->Add(Units_GarrisonGraphic, 0, wxEXPAND);
    Units_GarrisonGraphic_Holder->Add(Units_GarrisonGraphic_ComboBox);
    Units_WalkingGraphic_Grid->Add(Units_WalkingGraphic[0], 0, wxEXPAND);
    Units_WalkingGraphic_Grid->Add(Units_WalkingGraphic[1], 0, wxEXPAND);
    Units_WalkingGraphic_Grid->Add(Units_WalkingGraphic_ComboBox[0]);
    Units_WalkingGraphic_Grid->Add(Units_WalkingGraphic_ComboBox[1]);
    Units_WalkingGraphic_Holder->Add(Units_WalkingGraphic_Text);
    Units_WalkingGraphic_Holder->Add(Units_WalkingGraphic_Grid);
    Units_DyingGraphic_Grid->Add(Units_DyingGraphic[0], 0, wxEXPAND);
    Units_DyingGraphic_Grid->Add(Units_DyingGraphic[1], 0, wxEXPAND);
    Units_DyingGraphic_Grid->Add(Units_DyingGraphic_ComboBox[0]);
    Units_DyingGraphic_Grid->Add(Units_DyingGraphic_ComboBox[1]);
    Units_DyingGraphic_Holder->Add(Units_DyingGraphic_Text);
    Units_DyingGraphic_Holder->Add(Units_DyingGraphic_Grid);

    Units_IconID_Grid->Add(Units_IconID_SLP);
    Units_IconID_Grid->Add(Units_IconID_Holder, 0, wxTOP | wxLEFT, 5);
    Units_IconID_Grid->Add(Units_IconAngle_Holder, 0, wxRIGHT | wxTOP, 5);
    Units_IconID_Grid->Add(Units_ChargingGraphic_Holder);
    Units_GraphicsArea4_Holder->Add(Units_IconID_Grid);
    Units_GraphicsArea4_Holder->Add(Units_StandingGraphic_Holder);
    Units_GraphicsArea4_Holder->Add(Units_DyingGraphic_Holder);
    Units_GraphicsArea4_Holder->Add(Units_WalkingGraphic_Holder);

    Units_GraphicsArea5_Holder->Add(Units_SnowGraphicID_Holder);
    Units_GraphicsArea5_Holder->Add(Units_ConstructionGraphicID_Holder);
    Units_GraphicsArea5_Holder->Add(Units_AttackGraphic_Holder);
    Units_GraphicsArea5_Holder->Add(Units_GarrisonGraphic_Holder);
    Units_GraphicsArea5_Holder->Add(Units_DestructionGraphicID_Holder);
    Units_GraphicsArea5_Holder->Add(Units_DestructionRubbleGraphicID_Holder);
    Units_GraphicsArea5_Holder->Add(Units_AttackGraphic2_Holder, 0, wxALIGN_BOTTOM);
    Units_GraphicsArea5_Holder->Add(Units_IdleAttackGraphic_Holder);
    Units_GraphicsArea5_Holder->Add(Units_SpawningGraphic_Holder);
    Units_GraphicsArea5_Holder->Add(Units_UpgradeGraphic_Holder);
    Units_GraphicsArea5_Holder->Add(Units_HeroGlowGraphic_Holder);
    Units_GraphicsArea5_Holder->AddStretchSpacer(1);
    Units_GraphicsArea5_Holder->Add(Units_ResearchingGraphic_Holder);
    Units_GraphicsArea5_Holder->Add(Units_ResearchCompletedGraphic_Holder);

    DamageGraphics_GraphicID_Holder->Add(DamageGraphics_GraphicID_Text);
    DamageGraphics_GraphicID_Holder->Add(DamageGraphics_GraphicID, 0, wxEXPAND);
    DamageGraphics_GraphicID_Holder->Add(DamageGraphics_GraphicID_ComboBox);
    DamageGraphics_DamagePercent_Holder->Add(DamageGraphics_DamagePercent_Text);
    DamageGraphics_DamagePercent_Holder->Add(DamageGraphics_DamagePercent);
    DamageGraphics_ApplyMode_Holder->Add(DamageGraphics_ApplyMode_Text);
    DamageGraphics_ApplyMode_Holder->Add(DamageGraphics_ApplyMode);
    Units_DamageGraphics_Holder_Data->Add(slp_dmg_unit, 0, wxBOTTOM, 5);
    Units_DamageGraphics_Holder_Data->Add(DamageGraphics_GraphicID_Holder);
    Units_DamageGraphics_Holder_Data->Add(DamageGraphics_DamagePercent_Holder, 0, wxTOP, 5);
    Units_DamageGraphics_Holder_Data->Add(DamageGraphics_ApplyMode_Holder, 0, wxTOP, 5);

    Units_DamageGraphics_Buttons->Add(Units_DamageGraphics_Add, 1, wxEXPAND);
    Units_DamageGraphics_Buttons->Add(Units_DamageGraphics_Delete, 1, wxEXPAND);
    Units_DamageGraphics_Buttons->Add(Units_DamageGraphics_Insert, 1, wxEXPAND);
    Units_DamageGraphics_Buttons->Add(Units_DamageGraphics_Copy, 1, wxEXPAND);
    Units_DamageGraphics_Buttons->Add(Units_DamageGraphics_Paste, 1, wxEXPAND);
    Units_DamageGraphics_Buttons->Add(Units_DamageGraphics_PasteInsert, 1, wxEXPAND);

    Units_DamageGraphics_ListArea->Add(Units_DamageGraphics_Search, 0, wxEXPAND);
    Units_DamageGraphics_ListArea->Add(Units_DamageGraphics_Search_R, 0, wxEXPAND);
    Units_DamageGraphics_ListArea->Add(Units_DamageGraphics_ListV, 1, wxEXPAND | wxBOTTOM | wxTOP, 2);
    Units_DamageGraphics_ListArea->Add(Units_DamageGraphics_Buttons, 0, wxEXPAND);
    Units_DamageGraphics_ListArea->Add(Units_DamageGraphics_CopyToUnits, 0, wxEXPAND | wxTOP, 2);

    Units_DamageGraphics->Add(Units_DamageGraphics_ListArea, 1, wxEXPAND);
    Units_DamageGraphics->Add(Units_DamageGraphics_Holder_Data, 0, wxLEFT, 5);

    Units_GraphicsArea1_Holder->Add(Units_DamageGraphics, 1, wxEXPAND);
    Units_GraphicsArea1_Holder->Add(Units_GraphicsArea4_Holder, 1, wxEXPAND | wxLEFT, 5);

    sizer_slp->Add(slp_radio);
    sizer_slp2->Add(slp_snow, 0, wxTOP, 10);
    sizer_slp2->Add(slp_garrison, 0, wxTOP, 5);
    sizer_slp->Add(sizer_slp2, 0, wxLEFT, 5);
    Units_GraphicsArea_Holder->Add(AutoCopyHelp);
    Units_GraphicsArea_Holder->Add(sizer_slp);
    Units_GraphicsArea_Holder->Add(Units_GraphicsArea1_Holder, 0, wxTOP | wxEXPAND, 5);
    Units_GraphicsArea_Holder->Add(Units_GraphicsArea5_Holder, 0, wxTOP, 5);

    Units_StatsArea1A_Sizer->Add(Units_HitPoints_Holder);
    Units_StatsArea1A_Sizer->Add(Units_Speed_Holder, 0, wxLEFT, 5);
    Units_StatsArea1A_Sizer->Add(Units_RotationSpeed_Holder, 0, wxLEFT, 5);
    Units_StatsArea1B_Sizer->Add(Units_LineOfSight_Holder);
    Units_StatsArea1B_Sizer->Add(Units_SearchRadius_Holder, 0, wxLEFT, 5);
    Units_StatsArea1B_Sizer->Add(Units_MaxRange_Holder, 0, wxLEFT, 5);
    Units_StatsArea1B_Sizer->Add(Units_MinRange_Holder, 0, wxLEFT, 5);
    Units_StatsArea1B_Sizer->Add(Units_DisplayedRange_Holder, 0, wxLEFT, 5);

    Units_Attacks_DataArea->Add(Attacks_Amount_Holder);
    Units_Attacks_DataArea->Add(Attacks_Class_Holder, 0, wxTOP, 5);
    Units_Attacks_Holder_Data->Add(Units_DisplayedAttack_Holder);
    Units_Attacks_Holder_Data->Add(Units_Delay_Holder);
    Units_Attacks_Holder_Data->Add(Units_AccuracyPercent_Holder);
    Units_Attacks_Holder_Data->Add(Units_AccuracyDispersion_Holder);
    Units_Attacks_Holder_Data->Add(Units_ReloadTime_Holder);
    Units_Attacks_Holder_Data->Add(Units_DisplayedReloadTime_Holder);
    Units_Attacks_Holder_Data->Add(Units_BlastWidth_Holder);
    Units_Attacks_Holder_Data->Add(Units_BlastAttackLevel_Holder);
    Units_Attacks_Holder_Data->Add(Units_BlastDamage_Holder);
    Units_Attacks_Holder_Data->Add(Units_FriendlyFire_Holder);
    Units_Attacks_Holder_Data->Add(Units_DamageReflection_Holder);
    Units_Attacks_Holder_Data->Add(Units_InterruptFrame_Holder);

    Units_Armors_DataArea->Add(Armors_Amount_Holder);
    Units_Armors_DataArea->Add(Armors_Class_Holder, 0, wxTOP, 5);
    Units_Defense_Holder->Add(Units_BlastDefenseLevel_Holder);
    Units_Defense_Holder->Add(Units_BonusDamageResistance_Holder);
    Units_Defense_Holder->Add(Units_BaseArmor_Holder);
    Units_Armors_Holder_Data3->Add(Units_Defense_Holder, 0, wxTOP, 5);
    Units_Armors_Holder_Data3->Add(Units_DefenseTerrainBonus_Holder, 0, wxTOP, 5);
    Units_Armors_Holder_Data3->Add(Units_DisplayedMeleeArmour_Holder, 0, wxTOP, 5);
    Units_Armors_Holder_Data3->Add(Units_DisplayedPierceArmour_Holder, 0, wxTOP, 5);

    for (wxCheckBox *CheckBox : Units_GarrisonType_CheckBox)
    {
        Units_GarrisonType_Grid->Add(CheckBox);
    }

    Units_Attacks->Add(Units_Attacks_ListArea, 1, wxEXPAND);
    Units_Attacks->Add(Units_Attacks_DataArea, 0, wxLEFT, 5);
    Units_Armors->Add(Units_Armors_ListArea, 1, wxEXPAND);
    Units_Armors->Add(Units_Armors_DataArea, 0, wxLEFT, 5);
    Units_Attacks_Holder->Add(Units_Attacks, 1, wxEXPAND);
    Units_Attacks_Holder->Add(Units_Attacks_Holder_Data, 1, wxEXPAND | wxLEFT, 5);
    Units_Armors_Holder->Add(Units_Armors, 1, wxEXPAND);
    Units_Armors_Holder->Add(Units_Armors_Holder_Data3, 1, wxEXPAND | wxLEFT, 5);
    Units_Garrison_Grid->Add(Units_GarrisonCapacity_Text);
    Units_Garrison_Grid->Add(Units_GarrisonType_Text);
    Units_Garrison_Grid->Add(Units_GarrisonHealRate_Text);
    Units_Garrison_Grid->Add(Units_GarrisonFirepower_Text);
    Units_Garrison_Grid->Add(Units_GarrisonCapacity);
    Units_Garrison_Grid->Add(Units_GarrisonType, 0, wxEXPAND);
    Units_Garrison_Grid->Add(Units_GarrisonHealRate, 0, wxEXPAND);
    Units_Garrison_Grid->Add(Units_GarrisonFirepower, 0, wxEXPAND);
    Units_Garrison_Grid->AddStretchSpacer(1);
    Units_Garrison_Grid->Add(Units_GarrisonType_Grid);

    Units_Resource_Grid->Add(Units_ResourceCapacity_Text);
    Units_Resource_Grid->Add(Units_ResourceDecay_Text);
    Units_Resource_Grid->Add(Units_WorkRate_Text);
    Units_Resource_Grid->Add(Units_MinConversionTimeMod_Text);
    Units_Resource_Grid->Add(Units_MaxConversionTimeMod_Text);
    Units_Resource_Grid->Add(Units_ConversionChanceMod_Text);
    Units_Resource_Grid->Add(Units_ResourceCapacity);
    Units_Resource_Grid->Add(Units_ResourceDecay);
    Units_Resource_Grid->Add(Units_WorkRate);
    Units_Resource_Grid->Add(Units_MinConversionTimeMod);
    Units_Resource_Grid->Add(Units_MaxConversionTimeMod);
    Units_Resource_Grid->Add(Units_ConversionChanceMod);

    for (wxCheckBox *CheckBox : Units_ChargeTarget_CheckBox)
    {
        Units_ChargeTarget_Grid->Add(CheckBox);
    }
    Units_ChargeTarget_Holder->Add(Units_ChargeTarget, 0, wxEXPAND);
    Units_ChargeTarget_Holder->Add(Units_ChargeTarget_Grid);

    Units_Charge_Grid->Add(Units_MaxCharge_Text);
    Units_Charge_Grid->Add(Units_RechargeRate_Text);
    Units_Charge_Grid->Add(Units_ChargeEvent_Text);
    Units_Charge_Grid->Add(Units_ChargeType_Text);
    Units_Charge_Grid->Add(Units_ChargeTarget_Text);
    Units_Charge_Grid->Add(Units_MaxCharge);
    Units_Charge_Grid->Add(Units_RechargeRate);
    Units_Charge_Grid->Add(Units_ChargeEvent);
    Units_Charge_Grid->Add(Units_ChargeType);
    Units_Charge_Grid->Add(Units_ChargeTarget_Holder);

    Units_StatsArea_Holder->Add(Units_StatsArea1A_Sizer);
    Units_StatsArea_Holder->Add(Units_StatsArea1B_Sizer, 0, wxTOP, 5);
    Units_StatsArea_Holder->Add(Units_Attacks_Holder, 0, wxEXPAND | wxTOP, 5);
    Units_StatsArea_Holder->Add(Units_Armors_Holder, 0, wxEXPAND | wxTOP, 5);
    Units_StatsArea_Holder->Add(Units_Resource_Grid, 0, wxTOP, 5);
    Units_StatsArea_Holder->Add(Units_Garrison_Grid, 0, wxTOP, 5);
    Units_StatsArea_Holder->Add(Units_Charge_Grid, 0, wxTOP, 5);

    Units_ProjectileUnitID_Holder->Add(Units_ProjectileUnitID_Text);
    Units_ProjectileUnitID_Holder->Add(Units_ProjectileUnitID, 0, wxEXPAND);
    Units_ProjectileUnitID_Holder->Add(Units_ProjectileUnitID_ComboBox);
    Units_AttackMissileDuplicationUnit_Holder->Add(Units_AttackMissileDuplicationUnit_Text);
    Units_AttackMissileDuplicationUnit_Holder->Add(Units_AttackMissileDuplicationUnit, 0, wxEXPAND);
    Units_AttackMissileDuplicationUnit_Holder->Add(Units_AttackMissileDuplicationUnit_ComboBox);
    Units_ChargeProjectileUnit_Holder->Add(Units_ChargeProjectileUnit_Text);
    Units_ChargeProjectileUnit_Holder->Add(Units_ChargeProjectileUnit, 0, wxEXPAND);
    Units_ChargeProjectileUnit_Holder->Add(Units_ChargeProjectileUnit_ComboBox);
    Units_ChargingGraphic_Holder->Add(Units_ChargingGraphic_Text);
    Units_ChargingGraphic_Holder->Add(Units_ChargingGraphic, 0, wxEXPAND);
    Units_ChargingGraphic_Holder->Add(Units_ChargingGraphic_ComboBox);

    Units_P1->Add(Units_ProjectileUnitID_Holder, 0, wxRIGHT, 5);
    Units_P1->Add(Units_AttackMissileDuplicationUnit_Holder, 0, wxRIGHT, 5);
    Units_P1->Add(Units_ChargeProjectileUnit_Holder, 0, wxRIGHT, 5);
    Units_P1->Add(Units_MissileCount_Holder, 0, wxRIGHT, 5);
    Units_P1->Add(Units_MissileDuplicationCount_Holder);
    Units_P2->Add(Units_GraphicDisplacement_Holder, 0, wxRIGHT, 5);
    Units_P2->Add(Units_AttackMissileDuplicationSpawning_Holder);

    Units_P3->Add(Units_ProjectileType_Holder, 0, wxRIGHT, 5);
    Units_P3->Add(Units_SmartMode_Holder, 0, wxRIGHT, 5);
    Units_P3->Add(Units_HitMode_Holder, 0, wxRIGHT, 5);
    Units_P3->Add(Units_VanishMode_Holder, 0, wxRIGHT, 5);
    Units_P3->Add(Units_AreaEffectSpecials_Holder);
    Units_ProjectileArea_Holder->Add(Units_P1, 0, wxBOTTOM, 5);
    Units_ProjectileArea_Holder->Add(Units_P2, 0, wxBOTTOM, 5);
    Units_ProjectileArea_Holder->Add(Units_P3, 0, wxBOTTOM, 5);
    Units_ProjectileArea_Holder->Add(Units_ProjectileArc_Holder, 0, wxBOTTOM, 5);

    Units_AB1_Grid->Add(Units_Enabled_Holder);
    Units_AB1_Grid->Add(Units_Disabled_Holder);
    Units_AB1_Grid->Add(Units_UndeadMode_Holder);
    Units_AB1_Grid->Add(Units_CanBeBuiltOn_Holder);
    Units_AB1_Grid->Add(Units_HideInEditor_Holder);
    Units_AB1_Grid->Add(Units_FlyMode_Holder);
    Units_AB1_Grid->Add(Units_Recyclable_Holder);
    Units_AB1_Grid->Add(Units_TrackAsResource_Holder);
    Units_AB1_Grid->Add(Units_HeroMode_Holder);
    Units_AB1_Grid->Add(Units_AdjacentMode_Holder);
    Units_AB1_Grid->Add(Units_BuildAndVanish_Holder);

    Units_AM1_Grid->Add(Units_SortNumber_Holder);
    Units_AM1_Grid->Add(Units_HillMode_Holder);
    Units_AM1_Grid->Add(Units_FogVisibility_Holder);
    Units_AM1_Grid->Add(Units_CombatLevel_Holder);
    Units_AM1_Grid->Add(Units_InteractionMode_Holder);
    Units_AM1_Grid->Add(Units_AttackPriority_Holder);
    Units_AM1_Grid->Add(Units_MinimapMode_Holder);
    Units_AM1_Grid->Add(Units_MinimapColor_Holder);
    Units_AM1_Grid->Add(Units_CreateDoppelgangerOnDeath_Holder);
    Units_AM1_Grid->Add(Units_ResourceGroup_Holder);
    Units_AM1_Grid->Add(Units_TaskSwapGroup_Holder);
    Units_AM1_Grid->Add(Units_InvulnerabilityLevel_Holder);
    Units_AM1_Grid->Add(Units_ChargingMode_Holder);
    Units_AM1_Grid->Add(Units_ButtonIconID_Holder);
    Units_AM1_Grid->Add(Units_ButtonShortTooltipID_Holder);
    Units_AM1_Grid->Add(Units_ButtonExtendedTooltipID_Holder);
    Units_AM1_Grid->Add(Units_ButtonHotkeyAction_Holder);

    DropSites_UnitID_Holder->Add(DropSites_UnitID_Text);
    DropSites_UnitID_Holder->Add(DropSites_UnitID, 0, wxEXPAND);
    DropSites_UnitID_Holder->Add(DropSites_UnitID_ComboBox);

    Units_DropSites_Buttons_Upper->Add(Units_DropSites_Add, 1, wxEXPAND);
    Units_DropSites_Buttons_Upper->Add(Units_DropSites_Delete, 1, wxEXPAND);
    Units_DropSites_Buttons_Upper->Add(Units_DropSites_Insert, 1, wxEXPAND);
    Units_DropSites_Buttons_Lower->Add(Units_DropSites_Copy, 1, wxEXPAND);
    Units_DropSites_Buttons_Lower->Add(Units_DropSites_Paste, 1, wxEXPAND);
    Units_DropSites_Buttons_Lower->Add(Units_DropSites_PasteInsert, 1, wxEXPAND);

    Units_DropSites_ListArea->Add(Units_DropSites_Search, 0, wxEXPAND);
    Units_DropSites_ListArea->Add(Units_DropSites_Search_R, 0, wxEXPAND);
    Units_DropSites_ListArea->Add(Units_DropSites_ListV, 1, wxEXPAND | wxBOTTOM | wxTOP, 2);
    Units_DropSites_ListArea->Add(Units_DropSites_Buttons_Upper, 0, wxEXPAND);
    Units_DropSites_ListArea->Add(Units_DropSites_Buttons_Lower, 0, wxEXPAND);
    Units_DropSites_ListArea->Add(Units_DropSites_CopyToUnits, 0, wxEXPAND | wxTOP, 2);

    Units_DropSites->Add(Units_DropSites_ListArea, 1, wxEXPAND);
    Units_DropSites->Add(DropSites_UnitID_Holder, 0, wxLEFT, 5);

    Units_A2_Grid->Add(Units_Trait_Holder);
    Units_AS_Holder->Add(Units_SizeRadius_Holder);
    Units_AS_Holder->Add(Units_MinCollisionSizeMultiplier_Holder, 0, wxLEFT, 5);
    Units_AS1_Grid->Add(Units_OcclusionMode_Holder, 0, wxRIGHT, 5);
    Units_AS1_Grid->Add(Units_ObstructionType_Holder, 0, wxRIGHT, 5);
    Units_AS1_Grid->Add(Units_ObstructionClass_Holder, 0, wxRIGHT, 5);
    Units_AS1_Grid->Add(Units_SelectionEffect_Holder, 0, wxRIGHT, 5);
    Units_AS1_Grid->Add(Units_EditorSelectionColour_Holder);
    Units_ResourceStorageHeader_Holder->Add(Units_ResourceStorage_Texts);
    for (wxBoxSizer *&sizer : Units_ResourceStorage_Holder)
    {
        Units_ResourceStorageHeader_Holder->Add(sizer, 0, wxLEFT, 5);
    }
    Units_A2_Grid->Add(Units_Civ_Holder, 0, wxLEFT, 5);
    Units_A2_Grid->Add(Units_Nothing_Holder, 0, wxLEFT, 5);
    Units_A1_Grid->Add(Units_DeadUnitID_Holder);
    Units_A1_Grid->Add(Units_BloodUnitID_Holder, 0, wxLEFT, 5);
    Units_A1_Grid->Add(Units_Unitline_Holder, 0, wxLEFT, 5);
    Units_A1_Grid->Add(Units_MinTechLevel_Holder, 0, wxLEFT, 5);
    Units_A4_Grid->Add(Units_PlacementTerrain_Holder, 0, wxRIGHT, 5);
    Units_A4_Grid->Add(Units_PlacementSideTerrain_Holder);
    Units_A5_Grid->Add(Units_TerrainRestriction_Holder);
    Units_Tracking_Grid->Add(Units_TrackingUnit_Holder);
    Units_Tracking_Grid->Add(Units_TrackingUnitMode_Holder, 0, wxLEFT, 5);
    Units_Tracking_Grid->Add(Units_TrackingUnitDensity_Holder, 0, wxLEFT, 5);
    Units_CostHeader_Holder->Add(Unit_Cost_Texts);
    for (wxBoxSizer *&sizer : Unit_Cost_Sizers)
    {
        Units_CostHeader_Holder->Add(sizer, 0, wxLEFT, 5);
    }

    TrainLocations_UnitID_Holder->Add(TrainLocations_UnitID_Text);
    TrainLocations_UnitID_Holder->Add(TrainLocations_UnitID, 0, wxEXPAND);
    TrainLocations_UnitID_Holder->Add(TrainLocations_UnitID_ComboBox);
    TrainLocations_TrainTime_Holder->Add(TrainLocations_TrainTime_Text);
    TrainLocations_TrainTime_Holder->Add(TrainLocations_TrainTime);
    TrainLocations_ButtonID_Holder->Add(TrainLocations_ButtonID_Text);
    TrainLocations_ButtonID_Holder->Add(TrainLocations_ButtonID);
    TrainLocations_HotkeyID_Holder->Add(TrainLocations_HotkeyID_Text);
    TrainLocations_HotkeyID_Holder->Add(TrainLocations_HotkeyID);
    TrainLocations_HotkeyID_Holder->Add(Units_DLL_HotKey4);

    Units_TrainLocations_Buttons->Add(Units_TrainLocations_Add, 1, wxEXPAND);
    Units_TrainLocations_Buttons->Add(Units_TrainLocations_Delete, 1, wxEXPAND);
    Units_TrainLocations_Buttons->Add(Units_TrainLocations_Insert, 1, wxEXPAND);
    Units_TrainLocations_Buttons->Add(Units_TrainLocations_Copy, 1, wxEXPAND);
    Units_TrainLocations_Buttons->Add(Units_TrainLocations_Paste, 1, wxEXPAND);
    Units_TrainLocations_Buttons->Add(Units_TrainLocations_PasteInsert, 1, wxEXPAND);

    Units_TrainLocations_ListArea->Add(Units_TrainLocations_Search, 0, wxEXPAND);
    Units_TrainLocations_ListArea->Add(Units_TrainLocations_Search_R, 0, wxEXPAND);
    Units_TrainLocations_ListArea->Add(Units_TrainLocations_ListV, 1, wxEXPAND | wxBOTTOM | wxTOP, 2);
    Units_TrainLocations_ListArea->Add(Units_TrainLocations_Buttons, 0, wxEXPAND);
    Units_TrainLocations_ListArea->Add(Units_TrainLocations_CopyToUnits, 0, wxEXPAND | wxTOP, 2);

    Units_TrainLocations_DataArea->Add(TrainLocations_UnitID_Holder);
    Units_TrainLocations_DataArea->Add(TrainLocations_TrainTime_Holder, 0, wxTOP, 5);
    Units_TrainLocations_DataArea->Add(TrainLocations_ButtonID_Holder, 0, wxTOP, 5);
    Units_TrainLocations_DataArea->Add(TrainLocations_HotkeyID_Holder, 0, wxTOP, 5);

    Units_TrainLocations->Add(Units_TrainLocations_ListArea, 1, wxEXPAND);
    Units_TrainLocations->Add(Units_TrainLocations_DataArea, 0, wxLEFT, 5);

    Units_Training_Grid->Add(Units_TrainLocations, 0, wxRIGHT, 5);
    Units_Training_Grid->Add(Units_InterfaceKind_Holder);

    Units_A3_Grid->Add(Units_StackUnitID_Holder);
    Units_A5_Grid->Add(Units_TerrainID_Holder);
    Units_A5_Grid->Add(Units_ResearchID_Holder);
    Units_A5_Grid->Add(Units_DefaultTaskID_Holder);
    Units_A3_Grid->Add(Units_HeadUnit_Holder, 0, wxLEFT, 5);
    Units_A3_Grid->Add(Units_TransformUnit_Holder, 0, wxLEFT, 5);
    Units_A3_Grid->Add(Units_PileUnit_Holder, 0, wxLEFT, 5);
    Units_AS2_Holder->Add(Units_SelectionRadius_Holder);
    Units_AS2_Holder->Add(Units_ClearanceSize_Holder, 0, wxLEFT, 5);

    Units_Attributes_Holder->Add(Units_AB1_Grid);
    Units_Attributes_Holder->Add(Units_AM1_Grid, 0, wxTOP, 5);
    Units_Attributes_Holder->Add(Units_A2_Grid, 0, wxTOP, 5);
    Units_Attributes_Holder->Add(Units_A1_Grid, 0, wxTOP, 5);
    Units_Attributes_Holder->Add(Units_A4_Grid, 0, wxTOP, 5);
    Units_Attributes_Holder->Add(Units_A5_Grid, 0, wxTOP, 5);
    Units_Attributes_Holder->Add(Units_DropSites, 0, wxTOP, 5);
    Units_Attributes_Holder->Add(Units_AS_Holder, 0, wxTOP, 5);
    Units_Attributes_Holder->Add(Units_AS2_Holder, 0, wxTOP, 5);
    Units_Attributes_Holder->Add(Units_AS1_Grid, 0, wxTOP, 5);
    Units_Attributes_Holder->Add(Units_Tracking_Grid, 0, wxTOP, 5);
    Units_Attributes_Holder->Add(Units_RotationAngles_Holder, 0, wxTOP, 5);
    Units_Attributes_Holder->Add(Units_Training_Grid, 0, wxTOP, 5);
    Units_Attributes_Holder->Add(Units_ResourceStorageHeader_Holder, 0, wxTOP, 5);
    Units_Attributes_Holder->Add(Units_CostHeader_Holder, 0, wxTOP, 5);
    Units_Attributes_Holder->Add(Units_A3_Grid, 0, wxTOP, 5);
    Units_Attributes_Holder->Add(Units_AnnexUnit1_Holder, 0, wxTOP, 5);
    Units_Attributes_Holder->Add(Units_AnnexUnitMisplacement1_Holder, 0, wxTOP, 5);
    Units_Attributes_Holder->Add(Units_LootSwitch_Holder, 0, wxTOP, 5);

    Units_TrainSound_Holder->Add(Units_TrainSound_Text);
    Units_DamageSound_Holder->Add(Units_DamageSound_Text);
    Units_TrainSound_Holder->Add(Units_WwiseTrainSound, 0, wxEXPAND);
    Units_TrainSound_Holder->Add(Units_TrainSound, 0, wxEXPAND);
    Units_TrainSound_Holder->Add(Units_TrainSound_ComboBox);
    Units_DamageSound_Holder->Add(Units_WwiseDamageSound, 0, wxEXPAND);
    Units_DamageSound_Holder->Add(Units_DamageSound, 0, wxEXPAND);
    Units_DamageSound_Holder->Add(Units_DamageSound_ComboBox);

    Units_SoundsArea1_Holder->Add(Units_SelectionSound_Holder);
    Units_SoundsArea1_Holder->Add(Units_DyingSound_Holder, 0, wxLEFT, 5);
    Units_SoundsArea1_Holder->Add(Units_TrainSound_Holder, 0, wxLEFT, 5);
    Units_SoundsArea1_Holder->Add(Units_DamageSound_Holder, 0, wxLEFT, 5);
    Units_SoundsArea2_Grid->Add(Units_AttackSound_Holder);
    Units_SoundsArea2_Grid->Add(Units_MoveSound_Holder, 0, wxLEFT, 5);
    Units_SoundsArea2_Grid->Add(Units_ConstructionSound_Holder, 0, wxLEFT, 5);
    Units_SoundsArea2_Grid->Add(Units_TransformSound_Holder, 0, wxLEFT, 5);

    Units_SoundsArea_Holder->Add(Units_SoundsArea1_Holder);
    Units_SoundsArea_Holder->Add(Units_SoundsArea2_Grid, 0, wxTOP, 5);

    Units_Obsoletes_Holder->Add(Units_Portrait_Holder);
    Units_Obsoletes_Holder->Add(Units_MultipleAttributeMode_Holder);
    Units_Obsoletes_Holder->Add(Units_AttackReaction_Holder);
    Units_Obsoletes_Holder->Add(Units_ConvertTerrain_Holder);

    Units_Obsoletes_Holder->AddStretchSpacer(1);
    Units_Obsoletes_Holder->Add(Units_SizeClass_Holder);
    Units_Obsoletes_Holder->Add(Units_MoveAlgorithm_Holder);

    Units_Obsoletes_Holder->Add(Units_RunPattern_Holder);

    Units_Obsoletes_Holder->Add(Units_TowerMode_Holder);

    Units_Obsoletes_Holder->Add(Units_OldOverlayID_Holder);
    Units_Obsoletes_Holder->Add(Units_RearAttackModifier_Holder);
    Units_Obsoletes_Holder->Add(Units_FlankAttackModifier_Holder);
    Units_Obsoletes_Holder->Add(Units_CreatableType_Holder);

    Units_Obsoletes_Holder->Add(Units_CanBurn_Holder);
    Units_Obsoletes_Holder->Add(Units_GarrisonRepairRate_Holder);

    Units_Tasks_Buttons->Add(Units_Tasks_Add, 1, wxEXPAND);
    Units_Tasks_Buttons->Add(Units_Tasks_Delete, 1, wxEXPAND);
    Units_Tasks_Buttons->Add(Units_Tasks_Insert, 1, wxEXPAND);
    Units_Tasks_Buttons->Add(Units_Tasks_Copy, 1, wxEXPAND);
    Units_Tasks_Buttons->Add(Units_Tasks_Paste, 1, wxEXPAND);
    Units_Tasks_Buttons->Add(Units_Tasks_PasteInsert, 1, wxEXPAND);

    TaskHolder_Lists->Add(Units_UnitHeads_Name, 0, wxEXPAND | wxBOTTOM, 5);
    TaskHolder_Lists->Add(Units_Tasks_Search, 0, wxEXPAND);
    TaskHolder_Lists->Add(Units_Tasks_Search_R, 0, wxEXPAND);
    TaskHolder_Lists->Add(Units_Tasks_ListV, 0, wxEXPAND | wxBOTTOM | wxTOP, 2);
    TaskHolder_Lists->Add(Units_Tasks_Buttons, 0, wxEXPAND);
    TaskHolder_Lists->Add(Units_Tasks_CopyToUnits, 0, wxEXPAND | wxTOP, 2);
    TaskHolder_Lists->Add(Units_Exists_Holder, 0, wxTOP, 5);
    TaskHolder_Lists->Add(Tasks_Enabled_Holder, 0, wxTOP, 5);
    TaskHolder_Lists->Add(slp_unit_actions, 0, wxTOP, 5);

    Tasks_Known1->Add(Tasks_ActionType_Holder, 0, wxLEFT, 5);
    Tasks_Known1->Add(Tasks_Type_Holder, 0, wxLEFT, 5);
    Tasks_Known1->Add(Tasks_ID_Holder, 0, wxLEFT, 5);
    Tasks_Known1->Add(Tasks_IsDefault_Holder, 0, wxLEFT, 5);
    Tasks_Known2->Add(Tasks_ClassID_Holder);
    Tasks_Known2->Add(Tasks_UnitID_Holder);
    Tasks_Known2->Add(Tasks_TerrainID_Holder);
    Tasks_Known2->Add(Tasks_ResourceIn_Holder);
    Tasks_Known2->Add(Tasks_ProdResource_Holder);
    Tasks_Known2->Add(Tasks_ResourceOut_Holder);
    Tasks_Known3->Add(Tasks_Resource_Holder, 0, wxLEFT, 5);
    Tasks_Known3->Add(Tasks_WorkValue1_Holder, 0, wxLEFT, 5);
    Tasks_Known3->Add(Tasks_WorkValue2_Holder, 0, wxLEFT, 5);
    Tasks_Known3->Add(Tasks_WorkRange_Holder, 0, wxLEFT, 5);

    for (size_t loop = 0; loop < Tasks_Graphics.size(); ++loop)
    {
        Tasks_Graphics_Holder[loop]->Add(Tasks_Graphics_Text[loop]);
        if (loop == 4)
        {
            wxSizer *sizer = new wxBoxSizer(wxHORIZONTAL);
            sizer->Add(Tasks_Graphics[loop], 1, wxEXPAND);
            sizer->Add(Tasks_WwiseResourceGatheringSound, 2, wxEXPAND);
            Tasks_Graphics_Holder[loop]->Add(sizer, 0, wxEXPAND);
        }
        else if (loop == 5)
        {
            wxSizer *sizer = new wxBoxSizer(wxHORIZONTAL);
            sizer->Add(Tasks_Graphics[loop], 1, wxEXPAND);
            sizer->Add(Tasks_WwiseResourceDepositSound, 2, wxEXPAND);
            Tasks_Graphics_Holder[loop]->Add(sizer, 0, wxEXPAND);
        }
        else
        {
            Tasks_Graphics_Holder[loop]->Add(Tasks_Graphics[loop], 0, wxEXPAND);
        }
        Tasks_Graphics_Holder[loop]->Add(Tasks_Graphics_ComboBox[loop]);
        Tasks_Known4->Add(Tasks_Graphics_Holder[loop]);
    }

    Tasks_Known5->Add(Tasks_AutoSearchTargets_Holder);
    Tasks_Known5->Add(Tasks_EnableTargeting_Holder);
    Tasks_Known5->Add(Tasks_TargetDiplomacy_Holder);
    Tasks_Known5->Add(Tasks_CarryCheck_Holder);
    Tasks_Known5->Add(Tasks_PickForConstruction_Holder);
    Tasks_Known5->Add(Tasks_GatherType_Holder);
    Tasks_Known5->Add(Tasks_SearchWaitTime_Holder);
    Tasks_Known5->Add(Tasks_CombatLevelFlag_Holder);
    Tasks_Known5->Add(Tasks_WorkFlag2_Holder);

    TaskHolder_Data->Add(Tasks_Known1);
    TaskHolder_Data->Add(Tasks_Known2, 0, wxTOP | wxLEFT, 5);
    TaskHolder_Data->Add(Tasks_Known3, 0, wxTOP, 5);
    TaskHolder_Data->Add(Tasks_Known4, 0, wxTOP | wxLEFT, 5);
    TaskHolder_Data->Add(Tasks_Known5, 0, wxTOP | wxLEFT, 5);

    TasksArea_Holder->Add(TaskHolder_Lists, 1, wxEXPAND);
    TasksArea_Holder->Add(TaskHolder_Data, 3, wxEXPAND, 5);

    Units_Obsoletes_Area->Add(Units_Obsoletes_Holder);

    Units_ScrollSpace->Add(Units_LangDLLArea_Holder, 0, wxEXPAND);
    Units_ScrollSpace->Add(Units_GraphicsArea_Holder, 0, wxEXPAND | wxTOP, 5);
    Units_ScrollSpace->Add(Units_StatsArea_Holder, 0, wxEXPAND | wxTOP, 5);
    Units_ScrollSpace->Add(Units_ProjectileArea_Holder, 0, wxEXPAND | wxTOP, 5);
    Units_ScrollSpace->Add(Units_Attributes_Holder, 0, wxEXPAND | wxTOP, 5);
    Units_ScrollSpace->Add(Units_SoundsArea_Holder, 0, wxEXPAND | wxTOP, 5);
    Units_ScrollSpace->Add(Units_Obsoletes_Area, 0, wxEXPAND | wxTOP, 5);
    Units_ScrollSpace->Add(TasksArea_Holder, 0, wxEXPAND | wxTOP, 5);

    Units_Scroller->SetSizer(Units_ScrollSpace);

    Units_Top_Holder->Add(Units_AutoCopy);
    Units_Top_Holder->Add(Units_CopyTo);
    Units_Top_Holder->Add(Units_CopyGraphics, 0, wxLEFT, 5);
    Units_Top_Holder->Add(Units_CopyToText);
    Units_Top_Holder->Add(Units_SelectAll);
    Units_Top_Holder->Add(Units_SelectClear);
    Units_Top_Holder->Add(Units_GraphicSetText);
    Units_Top_Holder->Add(Units_GraphicSet);
    Units_Identity_Holder->Add(Units_Type_Holder);
    Units_Identity_Holder->Add(Units_TypeArea_Holder, 0, wxTOP, 5);

    Units_DataArea->Add(Units_Top_Holder, 0, wxEXPAND | wxTOP, 15);
    Units_DataArea->Add(Units_TopGrid_Holder, 0, wxEXPAND);
    Units_DataArea->Add(Units_Identity_Holder, 0, wxEXPAND);
    Units_DataArea->Add(Units_Scroller, 1, wxEXPAND | wxTOP, 5);

    Units_Main->Add(Units_Units, 21, wxEXPAND | wxALL, 5);
    Units_Main->Add(Units_DataArea, 65, wxEXPAND | wxBOTTOM | wxRIGHT, 5);

    Units_ID1->Enable(false);
    Units_CopyID->Enable(false);
    Units_BaseID->Enable(false);
    Tasks_ID->Enable(false);
    Units_TelemetryID_Holder->Show(false);
    Units_BloodUnitID_Holder->Show(false);

    Tab_Units->SetSizer(Units_Main);

    Units_Search->Bind(wxEVT_TEXT, &AGE_Frame::OnUnitsSearch, this);
    Units_Search_R->Bind(wxEVT_TEXT, &AGE_Frame::OnUnitsSearch, this);
    Units_FilterSelector->Bind(wxEVT_COMBOBOX, [this](wxCommandEvent &)
    {
        if (dataset != nullptr)
        {
            ListUnits(UnitCivID, false);
            Units_Search->SetFocus();
        }
    });
    for (size_t loop = 0; loop < 2; ++loop)
    {
        Units_UseAnd[loop]->Bind(wxEVT_CHECKBOX, &AGE_Frame::OnUnitsSearch, this);
        Units_SearchFilters[loop]->Bind(wxEVT_COMBOBOX, [this](wxCommandEvent &)
        {
            ListUnits(UnitCivID, false);
            Units_Search->SetFocus();
        });
    }
    Units_Civs_List->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUnitsSearch, this);
    Units_ListV->Bind(wxEVT_LISTBOX, &AGE_Frame::OnUnitSelect, this);

    Units_Add->Bind(wxEVT_BUTTON, [this](wxCommandEvent &)
    {
        if (!dataset)
        {
            return;
        }

        wxBusyCursor WaitCursor;
        if (GenieVersion >= genie::GV_AoK &&
            (GenieVersion < genie::GV_C15 || GenieVersion > genie::GV_LatestDE2)) // AoK, TC, SWGB or CC
        {
            genie::RGE_Task_List Temp1;
            Temp1.setGameVersion(GenieVersion);
            dataset->tasks.push_back(Temp1);
        }

        genie::RGE_Master_Static_Object Temp2;
        Temp2.setGameVersion(GenieVersion);
        for (size_t loop = 0; loop < dataset->master_players.size(); ++loop)
        {
            dataset->master_players[loop].master_objects.push_back(Temp2);
            dataset->master_players[loop].UnitPointers.push_back(1);
            dataset->master_players[loop].master_objects[dataset->master_players.front().master_objects.size() - 1].id =
                (int16_t)(dataset->master_players.front().master_objects.size() - 1); // ID Fix
            dataset->master_players[loop].master_objects[dataset->master_players.front().master_objects.size() - 1].copy_id =
                (int16_t)(dataset->master_players.front().master_objects.size() - 1);
            if (GenieVersion >= genie::GV_AoK)
            {
                dataset->master_players[loop].master_objects[dataset->master_players.front().master_objects.size() - 1].base_id =
                    (int16_t)(dataset->master_players.front().master_objects.size() - 1);
            }
        }
        How2List = ListMode::ADD;
        ListUnits(UnitCivID);

        if (GenieVersion < genie::GV_SWGB && dataset->master_players.front().master_objects.size() > 900)
        {
            SetStatusText("Units between 900 and 1000 mess up the AI!", 0);
        }
    });

    Units_Insert->Bind(wxEVT_BUTTON, [this](wxCommandEvent &)
    {
        size_t selections = Units_ListV->GetSelectedCount();
        if (!selections)
        {
            return;
        }

        wxBusyCursor WaitCursor;
        if (GenieVersion >= genie::GV_AoK &&
            (GenieVersion < genie::GV_C15 || GenieVersion > genie::GV_LatestDE2)) // AoK, TC, SWGB or CC
        {
            genie::RGE_Task_List Temp1;
            Temp1.setGameVersion(GenieVersion);
            dataset->tasks.insert(dataset->tasks.begin() + UnitIDs.front(), Temp1);
        }

        genie::RGE_Master_Static_Object Temp2;
        Temp2.setGameVersion(GenieVersion);
        for (size_t loop = 0; loop < dataset->master_players.size(); ++loop)
        {
            dataset->master_players[loop].master_objects.insert(dataset->master_players[loop].master_objects.begin() + UnitIDs.front(), Temp2);
            dataset->master_players[loop].UnitPointers.insert(dataset->master_players[loop].UnitPointers.begin() + UnitIDs.front(), 1);
            for (size_t loop2 = UnitIDs.front(); loop2 < dataset->master_players.front().master_objects.size(); ++loop2) // ID Fix
            {
                dataset->master_players[loop].master_objects[loop2].id = loop2;
                dataset->master_players[loop].master_objects[loop2].copy_id = loop2;
                if (GenieVersion >= genie::GV_AoK)
                {
                    dataset->master_players[loop].master_objects[loop2].base_id = loop2;
                }
            }
        }
        How2List = ListMode::INSNEW;
        ListUnits(UnitCivID);
    });

    Units_Delete->Bind(wxEVT_BUTTON, [this](wxCommandEvent &)
    {
        size_t selections = Units_ListV->GetSelectedCount();
        if (!selections)
        {
            return;
        }

        wxBusyCursor WaitCursor;
        if (GenieVersion >= genie::GV_AoK && (GenieVersion < genie::GV_C15 || GenieVersion > genie::GV_LatestDE2))
        {
            DeleteFromList(dataset->tasks, UnitIDs);
        }

        for (size_t civ = 0; civ < dataset->master_players.size(); ++civ)
        {
            size_t baseId = 0;
            for (size_t copyId = 0, rightId = 0, endId = dataset->master_players[civ].master_objects.size(), lastId = UnitIDs.size();
                copyId < endId; ++copyId)
            {
                if (baseId != static_cast<size_t>(UnitIDs[rightId]))
                {
                    if (baseId != copyId)
                    {
                        dataset->master_players[civ].UnitPointers[baseId] = std::move(dataset->master_players[civ].UnitPointers[copyId]);
                        dataset->master_players[civ].master_objects[baseId] = std::move(dataset->master_players[civ].master_objects[copyId]);
                        dataset->master_players[civ].master_objects[baseId].id = baseId;
                        dataset->master_players[civ].master_objects[baseId].copy_id = baseId;
                        dataset->master_players[civ].master_objects[baseId].base_id = baseId;
                    }
                    ++baseId;
                }
                else
                {
                    if (rightId < lastId)
                    {
                        ++rightId;
                    }
                }
            }
            dataset->master_players[civ].UnitPointers.resize(baseId);
            dataset->master_players[civ].master_objects.resize(baseId);
            How2List = ListMode::DEL;
        }
        How2List = ListMode::DEL;
        ListUnits(UnitCivID);
    });

    Units_Copy->Bind(wxEVT_BUTTON, [this](wxCommandEvent &)
    {
        size_t selections = Units_ListV->GetSelectedCount();
        if (!selections)
        {
            return;
        }

        wxBusyCursor WaitCursor;
        if (GenieVersion < genie::GV_AoK || GenieVersion >= genie::GV_C15 && GenieVersion <= genie::GV_LatestDE2)
        {
            copies.Dat.AllCivs |= 0x08;
        }
        else
        {
            copies.Dat.AllCivs &= ~0x08;
            copies.UnitHeader.resize(selections);
            for (size_t loop = 0; loop < selections; ++loop)
            {
                copies.UnitHeader[loop] = dataset->tasks[UnitIDs[loop]];
            }
        }

        size_t CivCount = dataset->master_players.size();
        copies.Dat.UnitExists.resize(CivCount);
        if (Units_SpecialCopy_Civs->GetValue())
        {
            copies.Dat.AllCivs |= 0x01;
        }
        else
        {
            copies.Dat.AllCivs &= ~0x01;
        }
        if (copies.Dat.AllCivs & 0x01)
        {
            copies.Dat.UnitCopies.resize(CivCount);
            for (size_t civ = 0; civ < CivCount; ++civ)
            {
                copies.Dat.UnitExists[civ].resize(selections);
                copies.Dat.UnitCopies[civ].resize(selections);
                for (size_t loop = 0; loop < selections; ++loop)
                {
                    copies.Dat.UnitExists[civ][loop] = (bool)dataset->master_players[civ].UnitPointers[UnitIDs[loop]];
                    copies.Dat.UnitCopies[civ][loop] = dataset->master_players[civ].master_objects[UnitIDs[loop]];
                }
            }
        }
        else
        {
            copies.Dat.UnitGraphics.resize(CivCount);
            for (size_t civ = 0; civ < CivCount; ++civ)
            {
                copies.Dat.UnitExists[civ].resize(selections);
                if (AutoCopy && !CopyGraphics)
                {
                    copies.Dat.UnitGraphics[civ].resize(selections);
                }
                for (size_t loop = 0; loop < selections; ++loop)
                {
                    copies.Dat.UnitExists[civ][loop] = (bool)dataset->master_players[civ].UnitPointers[UnitIDs[loop]];
                    if (AutoCopy && !CopyGraphics)
                    { // Let's copy graphics separately.
                        // Collects only graphic data, not all data again.
                        UnitsGraphicsCopy(copies.Dat.UnitGraphics[civ][loop], civ, UnitIDs[loop]);
                    }
                }
            }
            copies.Dat.UnitCopies.front().resize(selections);
            for (size_t loop = 0; loop < selections; ++loop)
            {
                copies.Dat.UnitCopies.front()[loop] = dataset->master_players[UnitCivID].master_objects[UnitIDs[loop]];
            }
        }
        Units_ListV->SetFocus();
    });

    Units_SpecialCopy->Bind(wxEVT_BUTTON, [this](wxCommandEvent &)
    {
        size_t selections = Units_ListV->GetSelectedCount();
        if (!selections)
        {
            return;
        }

        wxBusyCursor WaitCursor;
        if (Units_SpecialCopy_Civs->GetValue())
        {
            copies.Dat.AllCivs |= 0x02;
        }
        else
        {
            copies.Dat.AllCivs &= ~0x02;
        }
        if (copies.Dat.AllCivs & 0x02)
        {
            size_t CivCount = dataset->master_players.size();
            copies.Dat.UnitGraphics.resize(CivCount);
            for (size_t civ = 0; civ < CivCount; ++civ)
            {
                copies.Dat.UnitGraphics[civ].resize(selections);
                for (size_t loop = 0; loop < selections; ++loop)
                {
                    UnitsGraphicsCopy(copies.Dat.UnitGraphics[civ][loop], civ, UnitIDs[loop]);
                }
            }
        }
        else
        {
            copies.Dat.UnitGraphics.front().resize(selections);
            for (size_t loop = 0; loop < selections; ++loop)
            {
                UnitsGraphicsCopy(copies.Dat.UnitGraphics.front()[loop], UnitCivID, UnitIDs[loop]);
            }
        }
        Units_ListV->SetFocus();
    });

    Units_SpecialPaste->Bind(wxEVT_BUTTON, [this](wxCommandEvent &)
    {
        size_t CopyCount = copies.Dat.UnitGraphics.front().size();
        if (!Units_ListV->GetSelectedCount() || CopyCount == 0)
        {
            return;
        }

        wxBusyCursor WaitCursor;
        if (Paste11)
        {
            if (Paste11Check(UnitIDs.size(), CopyCount))
            {
                if (copies.Dat.AllCivs & 0x02)
                {
                    size_t CivCount = dataset->master_players.size();
                    size_t FillingCiv = (copies.Dat.UnitGraphics.size() > 1) ? 1 : 0;
                    copies.Dat.UnitGraphics.resize(CivCount, copies.Dat.UnitGraphics[FillingCiv]);
                    for (size_t civ = 0; civ < CivCount; ++civ)
                    {
                        for (size_t loop = 0; loop < CopyCount; ++loop)
                        {
                            UnitsGraphicsPaste(copies.Dat.UnitGraphics[civ][loop], civ, UnitIDs[loop]);
                        }
                    }
                }
                else
                {
                    for (size_t loop = 0; loop < CopyCount; ++loop)
                    {
                        UnitsGraphicsPaste(copies.Dat.UnitGraphics.front()[loop], UnitCivID, UnitIDs[loop]);
                    }
                }
            }
        }
        else
        {
            if (copies.Dat.UnitGraphics.front().size() + UnitIDs.front() > dataset->master_players.front().master_objects.size())
            {
                CopyCount -=
                    copies.Dat.UnitGraphics.front().size() + UnitIDs.front() - dataset->master_players.front().master_objects.size();
            }
            if (copies.Dat.AllCivs & 0x02)
            {
                size_t CivCount = dataset->master_players.size();
                size_t FillingCiv = (copies.Dat.UnitGraphics.size() > 1) ? 1 : 0;
                copies.Dat.UnitGraphics.resize(CivCount, copies.Dat.UnitGraphics[FillingCiv]);
                for (size_t civ = 0; civ < CivCount; ++civ)
                {
                    for (size_t loop = 0; loop < CopyCount; ++loop)
                    {
                        UnitsGraphicsPaste(copies.Dat.UnitGraphics[civ][loop], civ, UnitIDs.front() + loop);
                    }
                }
            }
            else
            {
                for (size_t loop = 0; loop < CopyCount; ++loop)
                {
                    UnitsGraphicsPaste(copies.Dat.UnitGraphics.front()[loop], UnitCivID, UnitIDs.front() + loop);
                }
            }
        }
        wxCommandEvent e;
        OnUnitSelect(e);
        Units_ListV->SetFocus();
    });

    Units_Paste->Bind(wxEVT_BUTTON, [this](wxCommandEvent &)
    {
        if (!Units_ListV->GetSelectedCount() || copies.Dat.UnitExists.size() == 0)
        {
            return;
        }

        wxBusyCursor WaitCursor;
        size_t numUnitCopies = copies.Dat.UnitCopies.front().size();
        if (Paste11)
        {
            if (Paste11Check(UnitIDs.size(), copies.Dat.UnitExists.front().size()))
            {
                if (GenieVersion >= genie::GV_AoK &&
                    (GenieVersion < genie::GV_C15 || GenieVersion > genie::GV_LatestDE2))
                {
                    for (size_t loop = 0; loop < copies.UnitHeader.size(); ++loop)
                    {
                        copies.UnitHeader[loop].setGameVersion(GenieVersion);
                        dataset->tasks[UnitIDs[loop]] = copies.UnitHeader[loop];
                    }
                }

                PasteUnits(true);
                for (size_t civ = 0; civ < dataset->master_players.size(); ++civ)
                {
                    for (size_t loop = 0; loop < numUnitCopies; ++loop)
                    {
                        size_t paste_pos = UnitIDs[loop];
                        dataset->master_players[civ].UnitPointers[paste_pos] = copies.Dat.UnitExists[civ][loop];
                        dataset->master_players[civ].master_objects[paste_pos].id = paste_pos;
                        dataset->master_players[civ].master_objects[paste_pos].copy_id = paste_pos;
                        if (GenieVersion >= genie::GV_AoK)
                        {
                            dataset->master_players[civ].master_objects[paste_pos].base_id = paste_pos;
                        }
                    }
                }
            }
            else
            {
                return;
            }
        }
        else
        {
            if (GenieVersion >= genie::GV_AoK && (GenieVersion < genie::GV_C15 || GenieVersion > genie::GV_LatestDE2))
            {
                if (copies.UnitHeader.size() + UnitIDs.front() > dataset->tasks.size())
                {
                    dataset->tasks.resize(copies.UnitHeader.size() + UnitIDs.front());
                }
                for (size_t loop = 0; loop < copies.UnitHeader.size(); ++loop)
                {
                    copies.UnitHeader[loop].setGameVersion(GenieVersion);
                    dataset->tasks[UnitIDs.front() + loop] = copies.UnitHeader[loop];
                }
            }

            if (numUnitCopies + UnitIDs.front() > dataset->master_players.front().master_objects.size())
            {
                for (size_t civ = 0; civ < dataset->master_players.size(); ++civ) // Resize if not enough room.
                {
                    dataset->master_players[civ].master_objects.resize(numUnitCopies + UnitIDs.front());
                    dataset->master_players[civ].UnitPointers.resize(numUnitCopies + UnitIDs.front());
                }
            }
            PasteUnits();
            for (size_t civ = 0; civ < dataset->master_players.size(); ++civ)
            {
                for (size_t loop = 0; loop < numUnitCopies; ++loop)
                {
                    size_t paste_pos = UnitIDs.front() + loop;
                    dataset->master_players[civ].UnitPointers[paste_pos] = copies.Dat.UnitExists[civ][loop];
                    dataset->master_players[civ].master_objects[paste_pos].id = paste_pos;
                    dataset->master_players[civ].master_objects[paste_pos].copy_id = paste_pos;
                    if (GenieVersion >= genie::GV_AoK)
                    {
                        dataset->master_players[civ].master_objects[paste_pos].base_id = paste_pos;
                    }
                }
            }
        }
        How2List = ListMode::PASTE;
        ListUnits(UnitCivID);

        SetStatusText("Unit special paste", 2);
        SetStatusText(std::format("Edits: {} + {}", popUp.unSaved, numUnitCopies), 3);
        popUp.unSaved += numUnitCopies;
    });

    Units_PasteInsert->Bind(wxEVT_BUTTON, [this](wxCommandEvent &)
    {
        if (!Units_ListV->GetSelectedCount() || copies.Dat.UnitExists.size() == 0)
        {
            return;
        }

        wxBusyCursor WaitCursor;
        if (GenieVersion >= genie::GV_AoK && (GenieVersion < genie::GV_C15 || GenieVersion > genie::GV_LatestDE2))
        {
            genie::RGE_Task_List Temp1;
            dataset->tasks.insert(
                dataset->tasks.begin() + UnitIDs.front(), copies.UnitHeader.size(), Temp1);
            for (size_t loop = 0; loop < copies.UnitHeader.size(); ++loop)
            {
                copies.UnitHeader[loop].setGameVersion(GenieVersion);
                dataset->tasks[UnitIDs.front() + loop] = copies.UnitHeader[loop];
            }
        }

        genie::RGE_Master_Static_Object Temp2;
        size_t numUnitCopies = copies.Dat.UnitCopies.front().size();
        for (size_t civ = 0; civ < dataset->master_players.size(); ++civ)
        {
            dataset->master_players[civ].master_objects.insert(dataset->master_players[civ].master_objects.begin() + UnitIDs.front(), numUnitCopies, Temp2);
            dataset->master_players[civ].UnitPointers.insert(
                dataset->master_players[civ].UnitPointers.begin() + UnitIDs.front(), numUnitCopies, 0);
        }
        PasteUnits();
        for (size_t civ = 0; civ < dataset->master_players.size(); ++civ)
        {
            for (size_t loop = 0; loop < numUnitCopies; ++loop)
            {
                dataset->master_players[civ].UnitPointers[UnitIDs.front() + loop] = (int32_t)copies.Dat.UnitExists[civ][loop];
            }
            for (size_t loop = UnitIDs.front(); loop < dataset->master_players.front().master_objects.size(); ++loop)
            {
                dataset->master_players[civ].master_objects[loop].id = loop;
                dataset->master_players[civ].master_objects[loop].copy_id = loop;
                if (GenieVersion >= genie::GV_AoK)
                {
                    dataset->master_players[civ].master_objects[loop].base_id = loop;
                }
            }
        }
        How2List = ListMode::INSPASTE;
        ListUnits(UnitCivID);
    });

    Units_Enable->Bind(wxEVT_BUTTON, [this](wxCommandEvent &)
    {
        size_t selections = Units_ListV->GetSelectedCount();
        if (!selections)
        {
            return;
        }

        wxBusyCursor WaitCursor;
        int UnitCivID = Units_Civs_List->GetSelection();
        for (size_t sel = 0; sel < selections; ++sel)
        {
            // Find the correct sizes for subvectors.
            short UnitType = 10, DamageGraphics = 0, DropSites = 0, Attacks = 0, Armors = 0, Commands = 0;
            for (size_t civ = 0; civ < dataset->master_players.size(); ++civ)
            {
                if (dataset->master_players[civ].UnitPointers[UnitIDs[sel]] != 0)
                {
                    UnitType = dataset->master_players[civ].master_objects[UnitIDs[sel]].master_type;
                    DamageGraphics = dataset->master_players[civ].master_objects[UnitIDs[sel]].damage_sprites.size();
                    Attacks = dataset->master_players[civ].master_objects[UnitIDs[sel]].Combat.weapon.size();
                    Armors = dataset->master_players[civ].master_objects[UnitIDs[sel]].Combat.armor.size();
                    Commands = dataset->master_players[civ].master_objects[UnitIDs[sel]].Action.tasks.size();
                    DropSites = dataset->master_players[civ].master_objects[UnitIDs[sel]].Action.drop_site.size();
                    break;
                }
            }
            // All subvectors need to be resized!
            if (Units_SpecialCopy_Civs->GetValue())
            {
                for (size_t civ = 0; civ < dataset->master_players.size(); ++civ)
                {
                    if (dataset->master_players[civ].UnitPointers[UnitIDs[sel]] == 0)
                    {
                        dataset->master_players[civ].UnitPointers[UnitIDs[sel]] = 1;
                        dataset->master_players[civ].master_objects[UnitIDs[sel]].master_type = UnitType;
                        dataset->master_players[civ].master_objects[UnitIDs[sel]].damage_sprites.resize(DamageGraphics);
                        dataset->master_players[civ].master_objects[UnitIDs[sel]].Combat.weapon.resize(Attacks);
                        dataset->master_players[civ].master_objects[UnitIDs[sel]].Combat.armor.resize(Armors);
                        dataset->master_players[civ].master_objects[UnitIDs[sel]].Action.tasks.resize(Commands);
                        dataset->master_players[civ].master_objects[UnitIDs[sel]].Action.drop_site.resize(DropSites);
                        dataset->master_players[civ].master_objects[UnitIDs[sel]].id = UnitIDs[sel]; // ID Fix
                        dataset->master_players[civ].master_objects[UnitIDs[sel]].copy_id = UnitIDs[sel];
                        if (GenieVersion >= genie::GV_AoKA)
                        {
                            dataset->master_players[civ].master_objects[UnitIDs[sel]].base_id = UnitIDs[sel];
                        }
                    }
                }
            }
            else
            {
                if (dataset->master_players[UnitCivID].UnitPointers[UnitIDs[sel]] == 0)
                {
                    dataset->master_players[UnitCivID].UnitPointers[UnitIDs[sel]] = 1;
                    dataset->master_players[UnitCivID].master_objects[UnitIDs[sel]].master_type = UnitType;
                    dataset->master_players[UnitCivID].master_objects[UnitIDs[sel]].damage_sprites.resize(DamageGraphics);
                    dataset->master_players[UnitCivID].master_objects[UnitIDs[sel]].Combat.weapon.resize(Attacks);
                    dataset->master_players[UnitCivID].master_objects[UnitIDs[sel]].Combat.armor.resize(Armors);
                    dataset->master_players[UnitCivID].master_objects[UnitIDs[sel]].Action.tasks.resize(Commands);
                    dataset->master_players[UnitCivID].master_objects[UnitIDs[sel]].Action.drop_site.resize(DropSites);
                    dataset->master_players[UnitCivID].master_objects[UnitIDs[sel]].id = UnitIDs[sel]; // ID Fix
                    dataset->master_players[UnitCivID].master_objects[UnitIDs[sel]].copy_id = UnitIDs[sel];
                    if (GenieVersion >= genie::GV_AoKA)
                    {
                        dataset->master_players[UnitCivID].master_objects[UnitIDs[sel]].base_id = UnitIDs[sel];
                    }
                }
            }
        }
        How2List = ListMode::ENABLE;
        ListUnits(UnitCivID);
    });

    Units_Disable->Bind(wxEVT_BUTTON, [this](wxCommandEvent &)
    {
        size_t selections = Units_ListV->GetSelectedCount();
        if (!selections)
        {
            return;
        }

        wxBusyCursor WaitCursor;
        int UnitCivID = Units_Civs_List->GetSelection();
        for (size_t sel = 0; sel < selections; ++sel)
        {
            if (Units_SpecialCopy_Civs->GetValue())
            {
                for (size_t civ = 0; civ < dataset->master_players.size(); ++civ)
                {
                    dataset->master_players[civ].UnitPointers[UnitIDs[sel]] = 0;
                }
            }
            else
            {
                dataset->master_players[UnitCivID].UnitPointers[UnitIDs[sel]] = 0;
            }
        }
        How2List = ListMode::ENABLE;
        ListUnits(UnitCivID);
    });

    Units_Tasks_ListV->Bind(wxEVT_LISTBOX, &AGE_Frame::OnUnitCommandSelect, this);
    Units_Tasks_Search->Bind(wxEVT_TEXT, &AGE_Frame::OnUnitCommandsSearch, this);
    Units_Tasks_Search_R->Bind(wxEVT_TEXT, &AGE_Frame::OnUnitCommandsSearch, this);
    Units_Tasks_Add->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitCommandsAdd, this);
    Units_Tasks_Insert->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitCommandsInsert, this);
    Units_Tasks_Delete->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitCommandsDelete, this);
    Units_Tasks_Copy->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitCommandsCopy, this);
    Units_Tasks_Paste->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitCommandsPaste, this);
    Units_Tasks_PasteInsert->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitCommandsPasteInsert, this);
    Units_Tasks_CopyToUnits->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitCommandsCopyToUnits, this);
    Units_DamageGraphics_Search->Bind(wxEVT_TEXT, &AGE_Frame::OnUnitDamageGraphicsSearch, this);
    Units_DamageGraphics_Search_R->Bind(wxEVT_TEXT, &AGE_Frame::OnUnitDamageGraphicsSearch, this);
    Units_DamageGraphics_ListV->Bind(wxEVT_LISTBOX, &AGE_Frame::OnUnitDamageGraphicSelect, this);
    Units_DamageGraphics_Add->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitDamageGraphicsAdd, this);
    Units_DamageGraphics_Insert->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitDamageGraphicsInsert, this);
    Units_DamageGraphics_Delete->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitDamageGraphicsDelete, this);
    Units_DamageGraphics_Copy->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitDamageGraphicsCopy, this);
    Units_DamageGraphics_Paste->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitDamageGraphicsPaste, this);
    Units_DamageGraphics_PasteInsert->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitDamageGraphicsPasteInsert, this);
    Units_DamageGraphics_CopyToUnits->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitDamageGraphicsCopyToUnits, this);
    Units_DropSites_Search->Bind(wxEVT_TEXT, &AGE_Frame::OnUnitDropSitesSearch, this);
    Units_DropSites_Search_R->Bind(wxEVT_TEXT, &AGE_Frame::OnUnitDropSitesSearch, this);
    Units_DropSites_ListV->Bind(wxEVT_LISTBOX, &AGE_Frame::OnUnitDropSiteSelect, this);
    Units_DropSites_Add->Bind(wxEVT_BUTTON, [this](wxCommandEvent &event)
    {
        if (!Units_ListV->GetSelectedCount())
        {
            return;
        }

        wxBusyCursor WaitCursor;
        for (size_t loop = 0; loop < dataset->master_players.size(); ++loop)
        {
            if (dataset->master_players[loop].UnitPointers[UnitIDs.front()] != 0)
            {
                dataset->master_players[loop].master_objects[UnitIDs.front()].Action.drop_site.push_back(-1);
            }
        }
        How2List = ListMode::ADD;
        ListUnitDropSites();
    });
    Units_DropSites_Insert->Bind(wxEVT_BUTTON, [this](wxCommandEvent &event)
    {
        if (!Units_DropSites_ListV->GetSelectedCount())
        {
            return;
        }

        wxBusyCursor WaitCursor;
        for (size_t loop = 0; loop < dataset->master_players.size(); ++loop)
        {
            if (dataset->master_players[loop].UnitPointers[UnitIDs.front()] != 0)
            {
                dataset->master_players[loop].master_objects[UnitIDs.front()].Action.drop_site.insert(
                    dataset->master_players[loop].master_objects[UnitIDs.front()].Action.drop_site.begin() + DropSiteIDs.front(), -1);
            }
        }
        How2List = ListMode::INSNEW;
        ListUnitDropSites();
    });
    Units_DropSites_Delete->Bind(wxEVT_BUTTON, [this](wxCommandEvent &event)
    {
        size_t selections = Units_DropSites_ListV->GetSelectedCount();
        if (!selections)
        {
            return;
        }

        wxBusyCursor WaitCursor;
        for (short civ = 0; civ < dataset->master_players.size(); ++civ)
        {
            if (dataset->master_players[civ].UnitPointers[UnitIDs.front()] != 0)
            {
                if (dataset->master_players[civ].master_objects[UnitIDs.front()].Action.drop_site.size())
                {
                    DeleteFromList(dataset->master_players[civ].master_objects[UnitIDs.front()].Action.drop_site, DropSiteIDs);
                }
            }
        }
        ListUnitDropSites();
    });
    Units_DropSites_Copy->Bind(wxEVT_BUTTON, [this](wxCommandEvent &event)
    {
        if (!Units_DropSites_ListV->GetSelectedCount())
        {
            return;
        }

        wxBusyCursor WaitCursor;
        if (Units_SpecialCopy_Civs->GetValue())
        {
            copies.Dat.AllCivs |= 0x100;
        }
        else
        {
            copies.Dat.AllCivs &= ~0x100;
        }
        if (copies.Dat.AllCivs & 0x100)
        {
            short CivCount = dataset->master_players.size();
            copies.Dat.UnitDropSiteExists.resize(CivCount);
            copies.Dat.UnitDropSites.resize(CivCount);
            for (short civ = 0, copy = 0; civ < dataset->master_players.size(); ++civ)
            {
                if (dataset->master_players[civ].UnitPointers[UnitIDs.front()] == 0)
                {
                    // Graphic set info not usefull.
                    copies.Dat.UnitDropSiteExists[civ] = 255;
                    CivCount--;
                }
                else
                {
                    // Save info of graphic set to intelligently fill possible gaps when pasting.
                    copies.Dat.UnitDropSiteExists[civ] = 256 + dataset->master_players[civ].culture;
                    // Only copy drop sites from civs which have this unit enabled.
                    CopyFromList(dataset->master_players[civ].master_objects[UnitIDs.front()].Action.drop_site, DropSiteIDs,
                        copies.Dat.UnitDropSites[copy]);
                    copy++;
                }
            }
            copies.Dat.UnitDropSites.resize(CivCount);
        }
        else
        {
            CopyFromList(dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Action.drop_site, DropSiteIDs,
                copies.Dat.UnitDropSites.front());
        }
        Units_DropSites_ListV->SetFocus();
    });
    Units_DropSites_Paste->Bind(wxEVT_BUTTON, [this](wxCommandEvent &event)
    {
        if (!Units_DropSites_ListV->GetSelectedCount())
        {
            return;
        }

        wxBusyCursor WaitCursor;
        if (copies.Dat.AllCivs & 0x100)
        {
            for (size_t civ = 0, copy = 0; civ < dataset->master_players.size(); ++civ)
            {
                if (dataset->master_players[civ].UnitPointers[UnitIDs.front()] == 0)
                {
                    // Consume copies.
                    if (copies.Dat.UnitDropSiteExists[civ] > 255)
                    {
                        ++copy;
                    }
                    continue;
                }
                // If the target unit exists then choose from following.
                if (copies.Dat.UnitDropSiteExists[civ] > 255 && copy < copies.Dat.UnitDropSites.size())
                {
                    PasteToList(dataset->master_players[civ].master_objects[UnitIDs.front()].Action.drop_site, DropSiteIDs,
                        copies.Dat.UnitDropSites[copy]);
                    ++copy;
                }
                else
                {
                    PasteToList(dataset->master_players[civ].master_objects[UnitIDs.front()].Action.drop_site, DropSiteIDs,
                        copies.Dat.UnitDropSites.front());
                }
            }
        }
        else
        {
            PasteToList(dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Action.drop_site, DropSiteIDs,
                copies.Dat.UnitDropSites.front());
        }
        ListUnitDropSites();
    });
    Units_DropSites_PasteInsert->Bind(wxEVT_BUTTON, [this](wxCommandEvent &event)
    {
        if (!Units_DropSites_ListV->GetSelectedCount())
        {
            return;
        }

        wxBusyCursor WaitCursor;
        if (copies.Dat.AllCivs & 0x100)
        {
            for (short civ = 0, copy = 0; civ < dataset->master_players.size(); ++civ)
            {
                if (dataset->master_players[civ].UnitPointers[UnitIDs.front()] == 0)
                {
                    // Consume copies.
                    if (copies.Dat.UnitDropSiteExists[civ] > 255)
                    {
                        ++copy;
                    }
                    continue;
                }
                // If the target unit exists then choose from following.
                if (copies.Dat.UnitDropSiteExists[civ] > 255 && copy < copies.Dat.UnitDropSites.size())
                {
                    PasteInsertToList(dataset->master_players[civ].master_objects[UnitIDs.front()].Action.drop_site, DropSiteIDs.front(),
                        copies.Dat.UnitDropSites[copy]);
                    copy++;
                }
                else
                {
                    PasteInsertToList(dataset->master_players[civ].master_objects[UnitIDs.front()].Action.drop_site, DropSiteIDs.front(),
                        copies.Dat.UnitDropSites.front());
                }
            }
        }
        else
        {
            PasteInsertToList(dataset->master_players[UnitCivID].master_objects[UnitIDs.front()].Action.drop_site, DropSiteIDs.front(),
                copies.Dat.UnitDropSites.front());
        }
        ListUnitDropSites();
    });
    Units_DropSites_CopyToUnits->Bind(wxEVT_BUTTON, [this](wxCommandEvent &event)
    {
        for (short civ = 0; civ < dataset->master_players.size(); ++civ)
        {
            for (size_t loop = 1; loop < UnitIDs.size(); ++loop)
            {
                dataset->master_players[civ].master_objects[UnitIDs[loop]].Action.drop_site =
                    dataset->master_players[civ].master_objects[UnitIDs.front()].Action.drop_site;
            }
        }
    });

    Units_TrainLocations_Search->Bind(wxEVT_TEXT, &AGE_Frame::OnUnitTrainLocationsSearch, this);
    Units_TrainLocations_Search_R->Bind(wxEVT_TEXT, &AGE_Frame::OnUnitTrainLocationsSearch, this);
    Units_TrainLocations_ListV->Bind(wxEVT_LISTBOX, &AGE_Frame::OnUnitTrainLocationSelect, this);
    Units_TrainLocations_Add->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitTrainLocationsAdd, this);
    Units_TrainLocations_Insert->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitTrainLocationsInsert, this);
    Units_TrainLocations_Delete->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitTrainLocationsDelete, this);
    Units_TrainLocations_Copy->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitTrainLocationsCopy, this);
    Units_TrainLocations_Paste->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitTrainLocationsPaste, this);
    Units_TrainLocations_PasteInsert->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitTrainLocationsPasteInsert, this);
    Units_TrainLocations_CopyToUnits->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitTrainLocationsCopyToUnits, this);

    Units_Attacks_Search->Bind(wxEVT_TEXT, &AGE_Frame::OnUnitAttacksSearch, this);
    Units_Attacks_Search_R->Bind(wxEVT_TEXT, &AGE_Frame::OnUnitAttacksSearch, this);
    Units_Attacks_ListV->Bind(wxEVT_LISTBOX, &AGE_Frame::OnUnitAttackSelect, this);
    Units_Attacks_Add->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitAttacksAdd, this);
    Units_Attacks_Insert->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitAttacksInsert, this);
    Units_Attacks_Delete->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitAttacksDelete, this);
    Units_Attacks_Copy->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitAttacksCopy, this);
    Units_Attacks_Paste->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitAttacksPaste, this);
    Units_Attacks_PasteInsert->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitAttacksPasteInsert, this);
    Units_Attacks_CopyToUnits->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitAttacksCopyToUnits, this);
    Units_Armors_Search->Bind(wxEVT_TEXT, &AGE_Frame::OnUnitArmorsSearch, this);
    Units_Armors_Search_R->Bind(wxEVT_TEXT, &AGE_Frame::OnUnitArmorsSearch, this);
    Units_Armors_ListV->Bind(wxEVT_LISTBOX, &AGE_Frame::OnUnitArmorSelect, this);
    Units_Armors_Add->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitArmorsAdd, this);
    Units_Armors_Insert->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitArmorsInsert, this);
    Units_Armors_Delete->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitArmorsDelete, this);
    Units_Armors_Copy->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitArmorsCopy, this);
    Units_Armors_Paste->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitArmorsPaste, this);
    Units_Armors_PasteInsert->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitArmorsPasteInsert, this);
    Units_Armors_CopyToUnits->Bind(wxEVT_BUTTON, &AGE_Frame::OnUnitArmorsCopyToUnits, this);
    Units_LanguageDLLConverter[0]->Bind(wxEVT_TEXT_ENTER, &AGE_Frame::UnitLangDLLConverter, this);
    Units_LanguageDLLConverter[1]->Bind(wxEVT_TEXT_ENTER, &AGE_Frame::UnitLangDLLConverter, this);
    slp_radio->Bind(wxEVT_RADIOBOX, &AGE_Frame::OnChooseGraphic, this);
    slp_unit_actions->Bind(wxEVT_RADIOBOX, &AGE_Frame::OnChooseGraphic, this);
    slp_dmg_unit->Bind(wxEVT_CHECKBOX, &AGE_Frame::OnChooseGraphic, this);
    slp_snow->Bind(wxEVT_CHECKBOX, &AGE_Frame::OnChooseGraphic, this);
    slp_garrison->Bind(wxEVT_CHECKBOX, &AGE_Frame::OnChooseGraphic, this);

    Units_DLL_LanguageName->Bind(wxEVT_KILL_FOCUS, &AGE_Frame::OnKillFocus_LangDLL, this);
    Units_DLL_LanguageCreation->Bind(wxEVT_KILL_FOCUS, &AGE_Frame::OnKillFocus_LangDLL, this);
    Units_DLL_HotKey4->Bind(wxEVT_KILL_FOCUS, &AGE_Frame::OnKillFocus_LangDLL, this);
    Units_DLL_LanguageHelp->Bind(wxEVT_KILL_FOCUS, &AGE_Frame::OnKillFocus_LangDLL, this);
    Units_DLL_LanguageHKText->Bind(wxEVT_KILL_FOCUS, &AGE_Frame::OnKillFocus_LangDLL, this);

    //  Listing and Auto-Copy

    auto SaveThenSelectUnit = [this](wxCommandEvent &event)
    {
        static_cast<AGETextCtrl *>(event.GetEventObject())->SaveEdits(true);
        wxCommandEvent e;
        OnUnitSelect(e);
    };
    auto TrySaveThenSelectUnit = [this](wxFocusEvent &event)
    {
        event.Skip();
        if (static_cast<AGETextCtrl *>(event.GetEventObject())->SaveEdits() == 0)
        {
            wxCommandEvent e;
            OnUnitSelect(e);
        }
    };
    Units_Type->Bind(wxEVT_KILL_FOCUS, TrySaveThenSelectUnit);
    Units_Type->Bind(wxEVT_TEXT_ENTER, SaveThenSelectUnit);
    Units_Type_ComboBox->Bind(wxEVT_COMBOBOX, [this](wxCommandEvent &event)
    {
        switch (event.GetSelection())
        {
            case 1:  Units_Type->ChangeValue("10"); break;
            case 2:  Units_Type->ChangeValue("15"); break;
            case 3:  Units_Type->ChangeValue("20"); break;
            case 4:  Units_Type->ChangeValue("25"); break;
            case 5:  Units_Type->ChangeValue("30"); break;
            case 6:  Units_Type->ChangeValue("40"); break;
            case 7:  Units_Type->ChangeValue("50"); break;
            case 8:  Units_Type->ChangeValue("60"); break;
            case 9:  Units_Type->ChangeValue("70"); break;
            case 10: Units_Type->ChangeValue("80"); break;
            case 11: Units_Type->ChangeValue("90"); break;
        }
        Units_Type->SaveEdits();
        wxCommandEvent e;
        OnUnitSelect(e);
    });

    auto SaveThenListUnits = [this](wxCommandEvent &event)
    {
        static_cast<AGETextCtrl *>(event.GetEventObject())->SaveEdits(true);
        ListUnits(UnitCivID);
    };
    auto TrySaveThenListUnits = [this](wxFocusEvent &event)
    {
        event.Skip();
        if (static_cast<AGETextCtrl *>(event.GetEventObject())->SaveEdits() == 0)
        {
            ListUnits(UnitCivID);
        }
    };
    Units_Name->Bind(wxEVT_KILL_FOCUS, TrySaveThenListUnits);
    Units_Name->Bind(wxEVT_TEXT_ENTER, SaveThenListUnits);
    Units_Name2->Bind(wxEVT_KILL_FOCUS, TrySaveThenSelectUnit);
    Units_Name2->Bind(wxEVT_TEXT_ENTER, SaveThenSelectUnit);
    Units_LanguageDLLName->Bind(wxEVT_KILL_FOCUS, TrySaveThenListUnits);
    Units_LanguageDLLName->Bind(wxEVT_TEXT_ENTER, SaveThenListUnits);
    Units_LanguageDLLCreation->Bind(wxEVT_KILL_FOCUS, TrySaveThenSelectUnit);
    Units_LanguageDLLCreation->Bind(wxEVT_TEXT_ENTER, SaveThenSelectUnit);
    Units_LanguageDLLHelp->Bind(wxEVT_KILL_FOCUS, TrySaveThenSelectUnit);
    Units_LanguageDLLHelp->Bind(wxEVT_TEXT_ENTER, SaveThenSelectUnit);
    Units_LanguageDLLHotKeyText->Bind(wxEVT_KILL_FOCUS, TrySaveThenSelectUnit);
    Units_LanguageDLLHotKeyText->Bind(wxEVT_TEXT_ENTER, SaveThenSelectUnit);
    Units_Trait->Bind(wxEVT_KILL_FOCUS, TrySaveThenSelectUnit);
    Units_Trait->Bind(wxEVT_TEXT_ENTER, SaveThenSelectUnit);
    Units_GarrisonType->Bind(wxEVT_KILL_FOCUS, TrySaveThenSelectUnit);
    Units_GarrisonType->Bind(wxEVT_TEXT_ENTER, SaveThenSelectUnit);

    auto SaveThenListDamageGraphics = [this](wxCommandEvent &event)
    {
        static_cast<AGETextCtrl *>(event.GetEventObject())->SaveEdits(true);
        ListUnitDamageGraphics();
    };
    auto TrySaveThenListDamageGraphics = [this](wxFocusEvent &event)
    {
        event.Skip();
        if (static_cast<AGETextCtrl *>(event.GetEventObject())->SaveEdits() == 0)
        {
            ListUnitDamageGraphics();
        }
    };
    DamageGraphics_GraphicID->Bind(wxEVT_KILL_FOCUS, TrySaveThenListDamageGraphics);
    DamageGraphics_GraphicID->Bind(wxEVT_TEXT_ENTER, SaveThenListDamageGraphics);
    DamageGraphics_GraphicID_ComboBox->Bind(wxEVT_COMBOBOX, [this](wxCommandEvent &event)
    {
        static_cast<LinkedComboBox *>(event.GetEventObject())->OnChoose(event);
        ListUnitDamageGraphics();
    });
    DamageGraphics_DamagePercent->Bind(wxEVT_KILL_FOCUS, TrySaveThenListDamageGraphics);
    DamageGraphics_DamagePercent->Bind(wxEVT_TEXT_ENTER, SaveThenListDamageGraphics);
    auto SaveThenRenderUnit = [this](wxCommandEvent &event)
    {
        static_cast<AGETextCtrl *>(event.GetEventObject())->SaveEdits(true);
        wxCommandEvent E;
        OnChooseGraphic(E);
    };
    auto TrySaveThenRenderUnit = [this](wxFocusEvent &event)
    {
        event.Skip();
        if (static_cast<AGETextCtrl *>(event.GetEventObject())->SaveEdits() == 0)
        {
            wxCommandEvent E;
            OnChooseGraphic(E);
        }
    };
    DropSites_UnitID->Bind(wxEVT_KILL_FOCUS, [this](wxFocusEvent &event)
    {
        event.Skip();
        if (static_cast<AGETextCtrl *>(event.GetEventObject())->SaveEdits() == 0)
        {
            ListUnitDropSites();
        }
    });
    DropSites_UnitID->Bind(wxEVT_TEXT_ENTER, [this](wxCommandEvent &event)
    {
        static_cast<AGETextCtrl *>(event.GetEventObject())->SaveEdits(true);
        ListUnitDropSites();
    });
    DropSites_UnitID_ComboBox->Bind(wxEVT_COMBOBOX, [this](wxCommandEvent &event)
    {
        static_cast<LinkedComboBox *>(event.GetEventObject())->OnChoose(event);
        ListUnitDropSites();
    });
    TrainLocations_UnitID->Bind(wxEVT_KILL_FOCUS, [this](wxFocusEvent &event)
    {
        event.Skip();
        if (static_cast<AGETextCtrl *>(event.GetEventObject())->SaveEdits() == 0)
        {
            ListUnitTrainLocations();
        }
    });
    TrainLocations_UnitID->Bind(wxEVT_TEXT_ENTER, [this](wxCommandEvent &event)
    {
        static_cast<AGETextCtrl *>(event.GetEventObject())->SaveEdits(true);
        ListUnitTrainLocations();
    });
    TrainLocations_UnitID_ComboBox->Bind(wxEVT_COMBOBOX, [this](wxCommandEvent &event)
    {
        static_cast<LinkedComboBox *>(event.GetEventObject())->OnChoose(event);
        ListUnitTrainLocations();
    });
    TrainLocations_TrainTime->Bind(wxEVT_KILL_FOCUS, [this](wxFocusEvent &event)
    {
        event.Skip();
        if (static_cast<AGETextCtrl *>(event.GetEventObject())->SaveEdits() == 0)
        {
            ListUnitTrainLocations();
        }
    });
    TrainLocations_TrainTime->Bind(wxEVT_TEXT_ENTER, [this](wxCommandEvent &event)
    {
        static_cast<AGETextCtrl *>(event.GetEventObject())->SaveEdits(true);
        ListUnitTrainLocations();
    });
    TrainLocations_ButtonID->Bind(wxEVT_KILL_FOCUS, [this](wxFocusEvent &event)
    {
        event.Skip();
        if (static_cast<AGETextCtrl *>(event.GetEventObject())->SaveEdits() == 0)
        {
            ListUnitTrainLocations();
        }
    });
    TrainLocations_ButtonID->Bind(wxEVT_TEXT_ENTER, [this](wxCommandEvent &event)
    {
        static_cast<AGETextCtrl *>(event.GetEventObject())->SaveEdits(true);
        ListUnitTrainLocations();
    });
    TrainLocations_HotkeyID->Bind(wxEVT_KILL_FOCUS, [this](wxFocusEvent &event)
    {
        event.Skip();
        if (static_cast<AGETextCtrl *>(event.GetEventObject())->SaveEdits() == 0)
        {
            ListUnitTrainLocations();
        }
    });
    TrainLocations_HotkeyID->Bind(wxEVT_TEXT_ENTER, [this](wxCommandEvent &event)
    {
        static_cast<AGETextCtrl *>(event.GetEventObject())->SaveEdits(true);
        ListUnitTrainLocations();
    });
    auto SaveThenListAttacks = [this](wxCommandEvent &event)
    {
        static_cast<AGETextCtrl *>(event.GetEventObject())->SaveEdits(true);
        ListUnitAttacks();
    };
    auto TrySaveThenListAttacks = [this](wxFocusEvent &event)
    {
        event.Skip();
        if (static_cast<AGETextCtrl *>(event.GetEventObject())->SaveEdits() == 0)
        {
            ListUnitAttacks();
        }
    };
    Attacks_Class->Bind(wxEVT_KILL_FOCUS, TrySaveThenListAttacks);
    Attacks_Class->Bind(wxEVT_TEXT_ENTER, SaveThenListAttacks);
    Attacks_Amount->Bind(wxEVT_KILL_FOCUS, TrySaveThenListAttacks);
    Attacks_Amount->Bind(wxEVT_TEXT_ENTER, SaveThenListAttacks);
    auto SaveThenListArmors = [this](wxCommandEvent &event)
    {
        static_cast<AGETextCtrl *>(event.GetEventObject())->SaveEdits(true);
        ListUnitArmors();
    };
    auto TrySaveThenListArmors = [this](wxFocusEvent &event)
    {
        event.Skip();
        if (static_cast<AGETextCtrl *>(event.GetEventObject())->SaveEdits() == 0)
        {
            ListUnitArmors();
        }
    };
    Armors_Class->Bind(wxEVT_KILL_FOCUS, TrySaveThenListArmors);
    Armors_Class->Bind(wxEVT_TEXT_ENTER, SaveThenListArmors);
    Armors_Amount->Bind(wxEVT_KILL_FOCUS, TrySaveThenListArmors);
    Armors_Amount->Bind(wxEVT_TEXT_ENTER, SaveThenListArmors);
    Attacks_Class_ComboBox[0]->Bind(wxEVT_COMBOBOX, [this](wxCommandEvent &event)
    {
        static_cast<LinkedComboBox *>(event.GetEventObject())->OnChoose(event);
        ListUnitAttacks();
    });
    Attacks_Class_ComboBox[1]->Bind(wxEVT_COMBOBOX, [this](wxCommandEvent &event)
    {
        static_cast<LinkedComboBox *>(event.GetEventObject())->OnChoose(event);
        ListUnitArmors();
    });

    auto SaveThenListTasks = [this](wxCommandEvent &event)
    {
        static_cast<AGETextCtrl *>(event.GetEventObject())->SaveEdits(true);
        ListUnitCommands();
    };
    auto TrySaveThenListTasks = [this](wxFocusEvent &event)
    {
        event.Skip();
        if (static_cast<AGETextCtrl *>(event.GetEventObject())->SaveEdits() == 0)
        {
            ListUnitCommands();
        }
    };
    Tasks_ActionType->Bind(wxEVT_KILL_FOCUS, TrySaveThenListTasks);
    Tasks_ActionType->Bind(wxEVT_TEXT_ENTER, SaveThenListTasks);
    Tasks_ProdResource->Bind(wxEVT_KILL_FOCUS, TrySaveThenListTasks);
    Tasks_ProdResource->Bind(wxEVT_TEXT_ENTER, SaveThenListTasks);
    Tasks_ActionType_ComboBox->Bind(wxEVT_COMBOBOX, [this](wxCommandEvent &event)
    {
        unsigned selection = static_cast<unsigned>(event.GetSelection() - 1);
        if (selection < 15)
        {
            Tasks_ActionType->SetAsText(selection);
        }
        else if (selection < 17)
        {
            Tasks_ActionType->SetAsText(selection + 5);
        }
        else if (selection < 28)
        {
            Tasks_ActionType->SetAsText(selection + 84);
        }
        else if (selection < 34)
        {
            Tasks_ActionType->SetAsText(selection + 92);
        }
        else if (selection < 41)
        {
            Tasks_ActionType->SetAsText(selection + 96);
        }
        else if (selection < 48)
        {
            Tasks_ActionType->SetAsText(selection + 108);
        }
        else
        {
            Tasks_ActionType->ChangeValue("-1");
        }
        Tasks_ActionType->SaveEdits();
        ListUnitCommands();
    });

    for (wxCheckBox *CheckBox : Units_Trait_CheckBox)
    {
        CheckBox->Bind(wxEVT_CHECKBOX, [this](wxCommandEvent &event)
        {
            if (Units_Trait->IsEmpty())
            {
                return;
            }

            uint8_t attribute;
            if (TryParse(Units_Trait->GetValue().ToStdString(), attribute))
            {
                Units_Trait_CheckBox[0]->GetValue() ? attribute |= 0x01 : attribute &= ~0x01;
                Units_Trait_CheckBox[1]->GetValue() ? attribute |= 0x02 : attribute &= ~0x02;
                Units_Trait_CheckBox[2]->GetValue() ? attribute |= 0x04 : attribute &= ~0x04;
                Units_Trait_CheckBox[3]->GetValue() ? attribute |= 0x08 : attribute &= ~0x08;
                Units_Trait_CheckBox[4]->GetValue() ? attribute |= 0x10 : attribute &= ~0x10;
                Units_Trait_CheckBox[5]->GetValue() ? attribute |= 0x20 : attribute &= ~0x20;
                Units_Trait_CheckBox[6]->GetValue() ? attribute |= 0x40 : attribute &= ~0x40;
                Units_Trait_CheckBox[7]->GetValue() ? attribute |= 0x80 : attribute &= ~0x80;
                Units_Trait->ChangeValue(FormatInt(attribute));
                Units_Trait->SaveEdits();
            }
            else
            {
                Units_Trait->clear();
                Units_Trait->ChangeValue("Error");
            }
        });
    }

    for (wxCheckBox *CheckBox : Units_GarrisonType_CheckBox)
    {
        CheckBox->Bind(wxEVT_CHECKBOX, [this](wxCommandEvent &event)
        {
            if (Units_GarrisonType->IsEmpty())
            {
                return;
            }

            uint8_t type;
            if (TryParse(Units_GarrisonType->GetValue().ToStdString(), type))
            {
                Units_GarrisonType_CheckBox[0]->GetValue() ? type |= 0x01 : type &= ~0x01;
                Units_GarrisonType_CheckBox[1]->GetValue() ? type |= 0x02 : type &= ~0x02;
                Units_GarrisonType_CheckBox[2]->GetValue() ? type |= 0x04 : type &= ~0x04;
                Units_GarrisonType_CheckBox[3]->GetValue() ? type |= 0x08 : type &= ~0x08;
                Units_GarrisonType_CheckBox[4]->GetValue() ? type |= 0x10 : type &= ~0x10;
                Units_GarrisonType_CheckBox[5]->GetValue() ? type |= 0x20 : type &= ~0x20;
                Units_GarrisonType_CheckBox[6]->GetValue() ? type |= 0x40 : type &= ~0x40;
                Units_GarrisonType_CheckBox[7]->GetValue() ? type |= 0x80 : type &= ~0x80;
                Units_GarrisonType->ChangeValue(FormatInt(type));
                Units_GarrisonType->SaveEdits();
            }
            else
            {
                Units_GarrisonType->clear();
                Units_GarrisonType->ChangeValue("Error");
            }
        });
    }

    for (wxCheckBox *CheckBox : Units_ChargeTarget_CheckBox)
    {
        CheckBox->Bind(wxEVT_CHECKBOX, [this](wxCommandEvent &event)
        {
            if (Units_ChargeTarget->IsEmpty())
            {
                return;
            }

            uint16_t type;
            if (TryParse(Units_ChargeTarget->GetValue().ToStdString(), type))
            {
                Units_ChargeTarget_CheckBox[0]->GetValue() ? type |= 0x01 : type &= ~0x01;
                Units_ChargeTarget_CheckBox[1]->GetValue() ? type |= 0x02 : type &= ~0x02;
                Units_ChargeTarget_CheckBox[2]->GetValue() ? type |= 0x04 : type &= ~0x04;
                Units_ChargeTarget_CheckBox[3]->GetValue() ? type |= 0x08 : type &= ~0x08;
                Units_ChargeTarget_CheckBox[4]->GetValue() ? type |= 0x10 : type &= ~0x10;
                Units_ChargeTarget_CheckBox[5]->GetValue() ? type |= 0x20 : type &= ~0x20;
                Units_ChargeTarget_CheckBox[6]->GetValue() ? type |= 0x40 : type &= ~0x40;
                Units_ChargeTarget_CheckBox[7]->GetValue() ? type |= 0x80 : type &= ~0x80;
                Units_ChargeTarget_CheckBox[8]->GetValue() ? type |= 0x100 : type &= ~0x100;
                Units_ChargeTarget->ChangeValue(FormatInt(type));
                Units_ChargeTarget->SaveEdits();
            }
            else
            {
                Units_ChargeTarget->clear();
                Units_ChargeTarget->ChangeValue("Error");
            }
        });
    }

    Units_IconID->Bind(wxEVT_KILL_FOCUS, TrySaveThenSelectUnit);
    Units_IconID->Bind(wxEVT_TEXT_ENTER, SaveThenSelectUnit);
    Units_IconAngle->Bind(wxEVT_KILL_FOCUS, TrySaveThenSelectUnit);
    Units_IconAngle->Bind(wxEVT_TEXT_ENTER, SaveThenSelectUnit);
    Units_IconID_SLP->Bind(wxEVT_PAINT, &AGE_Frame::OnDrawIconSLP, this);
    Units_IconID_SLP->Bind(wxEVT_ERASE_BACKGROUND, [](wxEraseEvent &)
    {
    });

    // To make SLP view refresh.
    Units_ConstructionGraphicID->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_ConstructionGraphicID->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_SnowGraphicID->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_SnowGraphicID->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_DestructionGraphicID->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_DestructionGraphicID->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_DestructionRubbleGraphicID->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_DestructionRubbleGraphicID->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_SpawningGraphic->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_SpawningGraphic->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_UpgradeGraphic->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_UpgradeGraphic->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_HeroGlowGraphic->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_HeroGlowGraphic->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_IdleAttackGraphic->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_IdleAttackGraphic->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_ResearchingGraphic->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_ResearchingGraphic->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_ResearchCompletedGraphic->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_ResearchCompletedGraphic->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_GarrisonGraphic->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_GarrisonGraphic->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_ChargingGraphic->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_ChargingGraphic->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_AttackGraphic->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_AttackGraphic->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_AttackGraphic2->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_AttackGraphic2->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_WalkingGraphic[0]->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_WalkingGraphic[0]->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_WalkingGraphic[1]->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_WalkingGraphic[1]->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_StandingGraphic[0]->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_StandingGraphic[0]->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_StandingGraphic[1]->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_StandingGraphic[1]->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_DyingGraphic[0]->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_DyingGraphic[0]->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_DyingGraphic[1]->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_DyingGraphic[1]->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Tasks_Graphics[0]->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Tasks_Graphics[0]->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Tasks_Graphics[1]->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Tasks_Graphics[1]->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Tasks_Graphics[2]->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Tasks_Graphics[2]->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Tasks_Graphics[3]->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Tasks_Graphics[3]->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_ConstructionGraphicID_ComboBox->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUpdateCombo_Units, this);
    Units_SnowGraphicID_ComboBox->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUpdateCombo_Units, this);
    Units_DestructionGraphicID_ComboBox->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUpdateCombo_Units, this);
    Units_DestructionRubbleGraphicID_ComboBox->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUpdateCombo_Units, this);
    Units_SpawningGraphic_ComboBox->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUpdateCombo_Units, this);
    Units_UpgradeGraphic_ComboBox->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUpdateCombo_Units, this);
    Units_HeroGlowGraphic_ComboBox->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUpdateCombo_Units, this);
    Units_IdleAttackGraphic_ComboBox->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUpdateCombo_Units, this);
    Units_ResearchingGraphic_ComboBox->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUpdateCombo_Units, this);
    Units_ResearchCompletedGraphic_ComboBox->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUpdateCombo_Units, this);
    Units_GarrisonGraphic_ComboBox->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUpdateCombo_Units, this);
    Units_ChargingGraphic_ComboBox->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUpdateCombo_Units, this);
    Units_AttackGraphic_ComboBox->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUpdateCombo_Units, this);
    Units_AttackGraphic2_ComboBox->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUpdateCombo_Units, this);
    Units_WalkingGraphic_ComboBox[0]->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUpdateCombo_Units, this);
    Units_WalkingGraphic_ComboBox[1]->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUpdateCombo_Units, this);
    Units_StandingGraphic_ComboBox[0]->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUpdateCombo_Units, this);
    Units_StandingGraphic_ComboBox[1]->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUpdateCombo_Units, this);
    Units_DyingGraphic_ComboBox[0]->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUpdateCombo_Units, this);
    Units_DyingGraphic_ComboBox[1]->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUpdateCombo_Units, this);
    Tasks_Graphics_ComboBox[0]->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUpdateCombo_Units, this);
    Tasks_Graphics_ComboBox[1]->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUpdateCombo_Units, this);
    Tasks_Graphics_ComboBox[2]->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUpdateCombo_Units, this);
    Tasks_Graphics_ComboBox[3]->Bind(wxEVT_COMBOBOX, &AGE_Frame::OnUpdateCombo_Units, this);
    Units_SizeRadius[0]->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_SizeRadius[0]->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_SizeRadius[1]->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_SizeRadius[1]->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_ClearanceSize[0]->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_ClearanceSize[0]->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_ClearanceSize[1]->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_ClearanceSize[1]->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_SelectionRadius[0]->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_SelectionRadius[0]->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    Units_SelectionRadius[1]->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
    Units_SelectionRadius[1]->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    for (size_t loop = 0; loop < 4; ++loop)
    {
        Units_AnnexUnitMisplacement[loop][0]->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
        Units_AnnexUnitMisplacement[loop][0]->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
        Units_AnnexUnitMisplacement[loop][1]->Bind(wxEVT_KILL_FOCUS, TrySaveThenRenderUnit);
        Units_AnnexUnitMisplacement[loop][1]->Bind(wxEVT_TEXT_ENTER, SaveThenRenderUnit);
    }
}

void AGE_Frame::OnUpdateCombo_Units(wxCommandEvent &event)
{
    static_cast<LinkedComboBox *>(event.GetEventObject())->OnChoose(event);
    wxCommandEvent E;
    OnChooseGraphic(E);
}
