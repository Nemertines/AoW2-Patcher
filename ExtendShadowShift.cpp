#include "AoW2Structs.h"
#include "Registers.h"
#include "ShadowShiftErrors.h"

#pragma code_seg(push, ".ExSS")
#pragma strict_gs_check(off)

extern "C" __declspec(dllexport)
void __cdecl ExtendShadowShift(MapPosition* mapPos, Ability* ability)
{
	if (ability->Level == 1)
	{
		if (mapPos->MapLevel == MapLevelEnumClass::ShadowWorld)
		{
			mapPos->MapLevel = MapLevelEnumClass::Surface;
			return;
		}
		if (mapPos->MapLevel == MapLevelEnumClass::Surface)
			mapPos->MapLevel = MapLevelEnumClass::ShadowWorld;
		return;
	}

	TUnit_Struct* owner = (TUnit_Struct*)(*(uint32_t*)(uint32_t(ability->TInherentUnitAbilities) + 0x24));
	uint8_t terrainType = owner->TArmy->TArmyHMO->TAoWMapField->TerrainType;

	if (mapPos->MapLevel == MapLevelEnumClass::Underwater)
	{
		mapPos->MapLevel = MapLevelEnumClass::Surface;
		return;
	}

	if (mapPos->MapLevel == MapLevelEnumClass::Surface)
	{
		if (terrainType != 8)
			return;
		mapPos->MapLevel = MapLevelEnumClass::Underwater;
	}
}

#pragma code_seg(pop)

#pragma code_seg(push, ".sseh")
#pragma strict_gs_check(off)

__forceinline static void SetShadowShiftError(uint32_t ebp, const char** arr, ShadowShiftError e)
{
	uint32_t ep = *(uint32_t*)(ebp - 4);
	*(const char**)ep = arr[(uint32_t)e];
}

extern "C" __declspec(dllexport)
bool __cdecl IsShadowShiftAllowed(REGISTERS r, const char** errorTextArray)
{
	MapField* mapField = reinterpret_cast<MapField*>(r.esi);
	MapLevelEnumClass level = static_cast<MapLevelEnumClass>(mapField->MapLevel);

	// L1: only Surface <-> ShadowWorld
	if (reinterpret_cast<Ability*>(r.edi)->Level == 1)
	{
		if (level == MapLevelEnumClass::Surface || level == MapLevelEnumClass::ShadowWorld)
			return true;
		SetShadowShiftError(r.ebp, errorTextArray, ShadowShiftError::InvalidLevel);
		return false;
	}

	if (level == MapLevelEnumClass::Underwater)
		return true;

	if (level != MapLevelEnumClass::Surface)
	{
		SetShadowShiftError(r.ebp, errorTextArray, ShadowShiftError::InvalidLevel);
		return false;
	}

	if (mapField->TerrainType == 8)
		return true;

	SetShadowShiftError(r.ebp, errorTextArray, ShadowShiftError::NotWaterOnSurface);
	return false;
}

#pragma code_seg(pop)
