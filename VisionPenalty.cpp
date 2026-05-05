#include "AoW2Structs.h"

__forceinline static uint8_t GetVisionPenalty(AoWMap* map, uint8_t* arr, uint32_t c)
{
    uint32_t day = *(uint32_t*)(uint32_t(map) + 0x118);
    return arr[(day - 1) % c];
}

__forceinline static bool HasNightVision(TUnit_Struct* u)
{
    const uint32_t c = u->TInherentUnitAbilities->Count;
    uint32_t* list = u->TInherentUnitAbilities->List;
    for (uint32_t i = 0; i < c; i++)
    {
        if (reinterpret_cast<Ability*>(list[i])->NameIndex == 0x27)
            return true;
    }
    return false;
}

__forceinline static bool IsNeedSetPenalty(TArmy_Struct* army)
{
    if (army->MapLevel == 1)
        return false;
    const uint32_t c = army->CountInList;
    for (uint32_t i = 0; i < c; i++)
    {
        if (HasNightVision(reinterpret_cast<TUnit_Struct*>(army->List[i])))
            return false;
    }
    return true;
}

__forceinline static bool IsHumanOwner(uint32_t map, TArmy_Struct* army)
{
    AoW2List* playerList = (AoW2List*)(*(uint32_t*)(map + 0x168));
    const uint32_t c = playerList->Count;
    for (uint32_t i = 0; i < c; i++)
    {
        uint32_t player = playerList->List[i];
        if (*(uint8_t*)(player + 0x123) == army->Owner)
        {
            return *(uint8_t*)(player + 0x124) == 0;
        }
    }
    return true;
}

#pragma code_seg(push, ".vphook")
#pragma strict_gs_check(off)

extern "C" __declspec(dllexport)
void __cdecl SetVisionPenalty(uint32_t army, uint32_t& vision, uint8_t* arr, uint32_t c)
{
    AoWMap* map = GetAoWMap();
    //if (!IsHumanOwner(map, (Army*)army))
    //    return;
    if (!IsNeedSetPenalty((TArmy_Struct*)army))
        return;
    vision -= GetVisionPenalty(map, arr, c);
}

#pragma code_seg(pop)
