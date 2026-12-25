#include "Common.h"
#include "../AGE_Frame.h"

// Hides fields that hold pointers, padding or values the game computes itself.
// They still exist and keep their data. Everything is done here to stay out of
// the way of upstream changes. To show a field again, remove its line.

void AGE_Frame::HideUnusedFields()
{
    // Map: only tile width, tile height and elevation height are useful.
    for (wxSizer *sizer : std::initializer_list<wxSizer *>{General_TopRow, General_Variables2_Grid,
             General_TileSizes_Grid, General_Something_Grid1, General_Something_Grid2, MapRowOffset_Sizer,
             MapMinX_Sizer, MapMinY_Sizer, MapMaxX_Sizer, MapMaxY_Sizer, MapMaxXplus1_Sizer, MapMaxYplus1_Sizer,
             MaxTerrain_Sizer, TileHalfHeight_Sizer, TileHalfWidth_Sizer, CurRow_Sizer, CurCol_Sizer, BlockBegRow_Sizer,
             BlockEndRow_Sizer, BlockBegCol_Sizer, BlockEndCol_Sizer, SearchMapPtr_Sizer, SearchMapRowsPtr_Sizer,
             AnyFrameChange_Sizer, MapVisibleFlag_Sizer, FogFlag_Sizer,
             // Random maps
             RMS_Land_Padding1_Holder, RMS_Land_Padding2_Holder, RMS_Unit_Padding1_Holder,
             // Other tabs
             Units_Nothing_Holder, Deltas_Unknowns_Holder, Borders_ShapePtr_Holder, Terrains_ShapePtr_Holder,
             Terrains_Phantom_Holder})
    {
        sizer->Show(false);
    }

    for (wxWindow *window : std::initializer_list<wxWindow *>{General_TileSizes_Text, General_TerrainRendering_Text,
             RMS_MapsPtr_Text, RMS_MapsPtr, RMS_LandsPtr_Text, RMS_LandsPtr, RMS_TerrainsPtr_Text, RMS_TerrainsPtr,
             RMS_UnitsPtr_Text, RMS_UnitsPtr, RMS_ElevationsPtr_Text, RMS_ElevationsPtr, visibleUnitCiv})
    {
        window->Show(false);
    }

    // Only used in Star Wars.
    Units_Civ_Holder->Show(GenieVersion >= genie::GV_SWGB);
}

void AGE_Frame::RemoveUnusedFilters()
{
    auto Remove = [](wxArrayString &filters, const wxString &name)
    {
        if (filters.Index(name) != wxNOT_FOUND)
        {
            filters.Remove(name);
        }
    };

    Remove(unit_filters, "Nothing");
    Remove(terrain_filters, "Shape Pointer");
    Remove(terrain_filters, "Phantom Variable");
}
