// JP/World1.dll (x64 Debug DLL) - single-TU PK scenario world-data library (scenarios 4-6).
// Compiled with: /Od /Gy /Gw /MTd /D_DEBUG /D_MBCS /GS /sdl- /EHsc /GR /Zi (NO /RTC)
// Linked with:   /DLL /INCREMENTAL /DEBUG /SUBSYSTEM:WINDOWS,6.00 /MACHINE:X64

#include <assert.h>

#include "world_types.h"

#define WORLD_SCENARIO 1
#include "world_literals.h"

#include "world1_data.inc"

// The source order of these getters also sets the order of their x64 unwind records.
extern "C" {

// FUNCTION: WORLD1 0x180006cb0
const FixFleet* GetFixFleetProc(int eFleet) {
    DK4_ASSERT_AT(fleet, 0 <= eFleet && eFleet < NUM_FLEET, 54);
    return &g_FixFleet[eFleet];
}

// FUNCTION: WORLD1 0x180006de0
const FixPerson* GetFixPersonProc(int ePerson) {
    DK4_ASSERT_AT(person, 0 <= ePerson && ePerson < NUM_PERSON, 94);
    return &g_FixPerson[ePerson];
}

// FUNCTION: WORLD1 0x180006d10
const FixForce* GetFixForceProc(int eForce) {
    DK4_ASSERT_AT(force, 0 <= eForce && eForce < NUM_FORCE, 165);
    return &g_FixForce[eForce];
}

// FUNCTION: WORLD1 0x180006d70
const FixItem* GetFixItemProc(int eItem) {
    DK4_ASSERT_AT(item, 0 <= eItem && eItem < NUM_ITEM, 73);
    return &g_FixItem[eItem];
}

// FUNCTION: WORLD1 0x180006e50
const FixTown* GetFixTownProc(int eTown) {
    DK4_ASSERT_AT(town, 0 <= eTown && eTown < NUM_TOWN, 149);
    return &g_FixTown[eTown];
}

} // extern "C"
