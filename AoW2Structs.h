#pragma once
#include "CommonHeader.h"
#include <stdint.h>

#pragma pack(push, 1)

#ifdef SM
struct AoWResources
{
    uint32_t  VirtualTable;                         // +00
    uint32_t  Flags;                                // +04
    uint32_t  VirtualTable2;                        // +08
    uint32_t  Unknown3;                             // +0c
    uint32_t  Unknown4;                             // +10
    uint32_t  Unknown5;                             // +14
    uint32_t  Unknown6;                             // +18
    uint32_t  Unknown7;                             // +1c
    uint32_t  Unknown8;                             // +20
    uint32_t  Unknown9;                             // +24
    uint32_t Unknown10;                             // +28
    uint32_t TX3DTextureList;                       // +2c
    uint32_t Unknown12;                             // +30
    uint32_t TMapObjectResourceList;                // +34
    uint32_t TAoWHexagonControl;                    // +38
    uint32_t TRoadControl;                          // +3c
    uint32_t TReplaceableTerrainControl;            // +40
    uint32_t THMTerrainSegmentTextureControl;       // +44
    uint32_t TX3DRenderDevice;                      // +48
    uint32_t TWizardSkillControl;                   // +4c
    uint32_t TSpellControl;                         // +50
    uint32_t TAbilityControl;                       // +54
    uint32_t TSpiritResourceControl;                // +58
    uint32_t TQuestResourceControl;                 // +5c
    uint32_t TTextControl;                          // +60
    uint32_t TRaceResourceList;                     // +64
    uint32_t TUnitResourceList;                     // +68
    uint32_t THeroResourceList;                     // +6c
    uint32_t TFaceResourceList;                     // +70
    uint32_t TEventImageResourceList;               // +74
    uint32_t TWizardResourceList;                   // +78
    uint32_t TWizardFaceResourceList;               // +7c
    uint32_t TPunishmentResourceControl;            // +80
    uint32_t TRewardResourceControl;                // +84
    uint32_t TImageLibrary1;                        // +88
    uint32_t TImageLibrary2;                        // +8c
    uint32_t TImageLibrary3;                        // +90
    uint32_t TImageLibrary4;                        // +94
    uint32_t TImageSequenceList1;                   // +98
    uint32_t TImageSequenceList2;                   // +9c
    uint32_t TUnitBodyControl;                      // +a0
    uint32_t Unknown41;                             // +a4
    uint32_t Unknown42;                             // +a8
    uint32_t TCFXIDList;                            // +ac
    uint32_t Unknown44;                             // +b0
    uint32_t TCampaignResourceList;                 // +b4
    uint32_t Unknown46;                             // +b8
    uint32_t TEmailGameControl;                     // +bc
    uint32_t THeroLibraryManager;                   // +c0
    uint32_t TWizardLibraryManager;                 // +c4
    uint32_t TItemLibraryManager;                   // +c8
    uint32_t TItemImageList;                        // +cc
    uint32_t TWizardLibrary;                        // +d0
    uint32_t THeroLibrary;                          // +d4
    uint32_t Unknown54;                             // +d8
};

#else
struct AoWResources
{
    uint32_t  VirtualTable;                         // +00
    uint32_t  Flags;                                // +04
    uint32_t  VirtualTable2;                        // +08
    uint32_t  Unknown3;                             // +0c
    uint32_t  Unknown4;                             // +10
    uint32_t  Unknown5;                             // +14
    uint32_t  Unknown6;                             // +18
    uint32_t  Unknown7;                             // +1c
    uint32_t  Unknown8;                             // +20
    uint32_t  Unknown9;                             // +24
    uint32_t Unknown10;                             // +28
    uint32_t TX3DTextureList;                       // +2c
    uint32_t Unknown12;                             // +30
    uint32_t TMapObjectResourceList;                // +34
    uint32_t TAoWHexagonControl;                    // +38
    uint32_t TRoadControl;                          // +3c
    uint32_t TReplaceableTerrainControl;            // +40
    uint32_t THMTerrainSegmentTextureControl;       // +44
    uint32_t TX3DRenderDevice;                      // +48
    uint32_t TSpellControl;                         // +4c
    uint32_t TAbilityControl;                       // +50
    uint32_t TWizardSkillControl;                   // +54
    uint32_t TSpiritResourceControl;                // +58
    uint32_t TQuestResourceControl;                 // +5c
    uint32_t TTextControl;                          // +60
    uint32_t TRaceResourceList;                     // +64
    uint32_t TUnitResourceList;                     // +68
    uint32_t THeroResourceList;                     // +6c
    uint32_t TFaceResourceList;                     // +70
    uint32_t TEventImageResourceList;               // +74
    uint32_t TWizardResourceList;                   // +78
    uint32_t TWizardFaceResourceList;               // +7c
    uint32_t TPunishmentResourceControl;            // +80
    uint32_t TRewardResourceControl;                // +84
    uint32_t TImageLibrary1;                        // +88
    uint32_t TImageLibrary2;                        // +8c
    uint32_t TImageLibrary3;                        // +90
    uint32_t TImageLibrary4;                        // +94
    uint32_t TImageSequenceList1;                   // +98
    uint32_t TImageSequenceList2;                   // +9c
    uint32_t TUnitBodyControl;                      // +a0
    uint32_t Unknown41;                             // +a4
    uint32_t Unknown42;                             // +a8
    uint32_t TCFXIDList;                            // +ac
    uint32_t Unknown44;                             // +b0
    uint32_t TCampaignResourceList;                 // +b4
    uint32_t Unknown46;                             // +b8
    uint32_t TEmailGameControl;                     // +bc
    uint32_t THeroLibraryManager;                   // +c0
    uint32_t TWizardLibraryManager;                 // +c4
    uint32_t TItemLibraryManager;                   // +c8
    uint32_t TItemImageList;                        // +cc
    uint32_t TWizardLibrary;                        // +d0
    uint32_t THeroLibrary;                          // +d4
    uint32_t Unknown54;                             // +d8
};
#endif

struct Template
{
    uint32_t  Unknown0;     // +00
    uint32_t  Unknown1;     // +04
    uint32_t  Unknown2;     // +08
    uint32_t  Unknown3;     // +0c
    uint32_t  Unknown4;     // +10
    uint32_t  Unknown5;     // +14
    uint32_t  Unknown6;     // +18
    uint32_t  Unknown7;     // +1c
    uint32_t  Unknown8;     // +20
    uint32_t  Unknown9;     // +24
    uint32_t Unknown10;     // +28
    uint32_t Unknown11;     // +2c
    uint32_t Unknown12;     // +30
    uint32_t Unknown13;     // +34
    uint32_t Unknown14;     // +38
    uint32_t Unknown15;     // +3c
    uint32_t Unknown16;     // +40
    uint32_t Unknown17;     // +44
    uint32_t Unknown18;     // +48
    uint32_t Unknown19;     // +4c
    uint32_t Unknown20;     // +50
    uint32_t Unknown21;     // +54
    uint32_t Unknown22;     // +58
    uint32_t Unknown23;     // +5c
    uint32_t Unknown24;     // +60
    uint32_t Unknown25;     // +64
    uint32_t Unknown26;     // +68
    uint32_t Unknown27;     // +6c
    uint32_t Unknown28;     // +70
    uint32_t Unknown29;     // +74
    uint32_t Unknown30;     // +78
    uint32_t Unknown31;     // +7c
    uint32_t Unknown32;     // +80
    uint32_t Unknown33;     // +84
    uint32_t Unknown34;     // +88
    uint32_t Unknown35;     // +8c
    uint32_t Unknown36;     // +90
    uint32_t Unknown37;     // +94
    uint32_t Unknown38;     // +98
    uint32_t Unknown39;     // +9c
    uint32_t Unknown40;     // +a0
    uint32_t Unknown41;     // +a4
    uint32_t Unknown42;     // +a8
    uint32_t Unknown43;     // +ac
    uint32_t Unknown44;     // +b0
    uint32_t Unknown45;     // +b4
    uint32_t Unknown46;     // +b8
    uint32_t Unknown47;     // +bc
    uint32_t Unknown48;     // +c0
    uint32_t Unknown49;     // +c4
    uint32_t Unknown50;     // +c8
    uint32_t Unknown51;     // +cc
    uint32_t Unknown52;     // +d0
    uint32_t Unknown53;     // +d4
    uint32_t Unknown54;     // +d8
    uint32_t Unknown55;     // +dc
    uint32_t Unknown56;     // +e0
    uint32_t Unknown57;     // +e4
    uint32_t Unknown58;     // +e8
    uint32_t Unknown59;     // +ec
    uint32_t Unknown60;     // +f0
    uint32_t Unknown61;     // +f4
    uint32_t Unknown62;     // +f8
    uint32_t Unknown63;     // +fc
    uint32_t Unknown64;     // +100
    uint32_t Unknown65;     // +104
    uint32_t Unknown66;     // +108
    uint32_t Unknown67;     // +10c
    uint32_t Unknown68;     // +110
    uint32_t Unknown69;     // +114
    uint32_t Unknown70;     // +118
    uint32_t Unknown71;     // +11c
    uint32_t Unknown72;     // +120
    uint32_t Unknown73;     // +124
    uint32_t Unknown74;     // +128
    uint32_t Unknown75;     // +12c
    uint32_t Unknown76;     // +130
    uint32_t Unknown77;     // +134
    uint32_t Unknown78;     // +138
    uint32_t Unknown79;     // +13c
    uint32_t Unknown80;     // +140
    uint32_t Unknown81;     // +144
    uint32_t Unknown82;     // +148
    uint32_t Unknown83;     // +14c
    uint32_t Unknown84;     // +150
    uint32_t Unknown85;     // +154
    uint32_t Unknown86;     // +158
    uint32_t Unknown87;     // +15c
    uint32_t Unknown88;     // +160
    uint32_t Unknown89;     // +164
    uint32_t Unknown90;     // +168
    uint32_t Unknown91;     // +16c
    uint32_t Unknown92;     // +170
    uint32_t Unknown93;     // +174
    uint32_t Unknown94;     // +178
    uint32_t Unknown95;     // +17c
    uint32_t Unknown96;     // +180
    uint32_t Unknown97;     // +184
    uint32_t Unknown98;     // +188
    uint32_t Unknown99;     // +18c
    uint32_t Unknown100;    // +190
    uint32_t Unknown101;    // +194
    uint32_t Unknown102;    // +198
    uint32_t Unknown103;    // +19c
    uint32_t Unknown104;    // +1a0
    uint32_t Unknown105;    // +1a4
    uint32_t Unknown106;    // +1a8
    uint32_t Unknown107;    // +1ac
    uint32_t Unknown108;    // +1b0
    uint32_t Unknown109;    // +1b4
    uint32_t Unknown110;    // +1b8
    uint32_t Unknown111;    // +1bc
    uint32_t Unknown112;    // +1c0
    uint32_t Unknown113;    // +1c4
    uint32_t Unknown114;    // +1c8
    uint32_t Unknown115;    // +1cc
    uint32_t Unknown116;    // +1d0
    uint32_t Unknown117;    // +1d4
    uint32_t Unknown118;    // +1d8
    uint32_t Unknown119;    // +1dc
    uint32_t Unknown120;    // +1e0
    uint32_t Unknown121;    // +1e4
    uint32_t Unknown122;    // +1e8
    uint32_t Unknown123;    // +1ec
    uint32_t Unknown124;    // +1f0
    uint32_t Unknown125;    // +1f4
    uint32_t Unknown126;    // +1f8
    uint32_t Unknown127;    // +1fc
    uint32_t Unknown128;    // +200
    uint32_t Unknown129;    // +204
    uint32_t Unknown130;    // +208
    uint32_t Unknown131;    // +20c
    uint32_t Unknown132;    // +210
    uint32_t Unknown133;    // +214
    uint32_t Unknown134;    // +218
    uint32_t Unknown135;    // +21c
    uint32_t Unknown136;    // +220
    uint32_t Unknown137;    // +224
    uint32_t Unknown138;    // +228
    uint32_t Unknown139;    // +22c
    uint32_t Unknown140;    // +230
    uint32_t Unknown141;    // +234
    uint32_t Unknown142;    // +238
    uint32_t Unknown143;    // +23c
    uint32_t Unknown144;    // +240
    uint32_t Unknown145;    // +244
    uint32_t Unknown146;    // +248
    uint32_t Unknown147;    // +24c
    uint32_t Unknown148;    // +250
    uint32_t Unknown149;    // +254
    uint32_t Unknown150;    // +258
    uint32_t Unknown151;    // +25c
    uint32_t Unknown152;    // +260
    uint32_t Unknown153;    // +264
    uint32_t Unknown154;    // +268
    uint32_t Unknown155;    // +26c
    uint32_t Unknown156;    // +270
    uint32_t Unknown157;    // +274
    uint32_t Unknown158;    // +278
    uint32_t Unknown159;    // +27c
};

struct Resource
{
    uint32_t VirtualTable;                      //0 520734
    uint32_t Flags;                             //4 0e
    uint32_t ObjectVirtualTable;                //8
    uint32_t Unknown1;                          //c
    uint32_t Unknown2;                          //10
    uint32_t Unknown3;                          //14 1e
    uint32_t Unknown4;                          //18 05
    uint32_t Unknown5;                          //1c 70
    uint32_t Unknown6;                          //20 0
    const char* name;                           //24 a5
    uint32_t unknown8;                          //28 0
    uint32_t unknown9;                          //2c ff
    uint32_t unknown10;                         //30 -1
    uint32_t unknown11;                         //34 ff
};

struct TUnitResource_Struct
{
    uint32_t VirtualTable;                      // +00
    uint32_t Flags;                             // +04
    uint32_t ObjectVirtualTable;                // +08
    uint32_t  Unknown3;                         // +0c
    uint32_t  Unknown4;                         // +10
    uint32_t  Unknown5;                         // +14
    uint32_t  Unknown6;                         // +18
    const char* Name;                           // +1c
    uint32_t  Unknown8;                         // +20
    uint32_t  Unknown9;                         // +24
    uint8_t value1;                             // +28
    uint8_t Attack;                             // +29
    uint8_t Defence;                            // +2a
    uint8_t Damage;                             // +2b
    uint8_t HealPoints;                         // +2c
    uint8_t MovePoints;                         // +2d
    uint8_t Resistance;                         // +2e
    uint8_t Tier;                               // +2f cost = 3 + Tir * 3; exp = 10 + Tir * 10;
    uint32_t Unknown12;                         // +30 31 - male/female
    uint32_t Unknown13;                         // +34
    uint32_t Unknown14;                         // +38
    uint32_t Unknown15;                         // +3c
    uint32_t Unknown16;                         // +40
    uint32_t Unknown17;                         // +44
    uint32_t Unknown18;                         // +48
    uint32_t Unknown19;                         // +4c
    uint32_t Model;                             // +50
    uint32_t Unknown21;                         // +54
    uint32_t Unknown22;                         // +58
    uint32_t Unknown23;                         // +5c
    uint32_t Unknown24;                         // +60
    uint32_t Unknown25;                         // +64
    uint32_t Unknown26;                         // +68
    uint32_t Unknown27;                         // +6c
    uint32_t Unknown28;                         // +70
    uint32_t Unknown29;                         // +74
    uint32_t Unknown30;                         // +78
    uint32_t Unknown31;                         // +7c
    uint32_t Unknown32;                         // +80
    uint32_t Unknown33;                         // +84
    uint32_t Unknown34;                         // +88
    uint32_t Unknown35;                         // +8c
    uint32_t Unknown36;                         // +90
};

struct AoW2List //InherentUnitAbilities, TArmy
{
    uint32_t VirtualTable;                      //0
    uint32_t Unknown1;                          //4
    uint32_t Unknown2;                          //8
    uint32_t Unknown3;                          //c
    uint32_t* List;                             //10
    uint32_t Unknown6;                          //14
    uint32_t Count;                             //18
    uint32_t Unknown7;                          //1c
    uint32_t Unknown8;                          //20
};

enum class MapLevelEnumClass : uint32_t
{
    Surface,
    Underground,
    Underwater,
    ShadowWorld,
};

//enum class MapLevelEnumClass : uint32_t
//{
//    Surface,
//    Underground,
//    DeepUnderground,
//    ShadowWorld,
//    Underwater,
//};

struct MapPosition
{
    uint32_t X;
    uint32_t Y;
    MapLevelEnumClass MapLevel;
};

struct MapPoint
{
    uint32_t uintCoord;
    float floatCoord;
};

struct MapField
{
    uint32_t VirtualTable;       // 00 498ff0
    uint32_t Flags;              // 04 1
    uint32_t ObjectVirtualTable; // 08
    uint8_t UnknownByte1;        // 0c
    uint8_t UnknownByte2;        // 0d
    uint8_t MapLevel;            // 0e
    uint8_t UnknownByte4;        // 0f
    uint32_t Unknown2;           // 10 c c
    uint32_t TAoWMapLevel;       // 14 0c9319b8 0c9319b8
    uint32_t* MapFieldArray;     // 18 TAowHexagon TCity TAoWFragmentaryRT TUnitLight TTreeResource TRandomItem TItemHMO
    uint8_t ArrayElementsCount;  // 1c
    uint8_t TerrainType;         // 1d
    uint8_t   Unknown4;          // 1e
    uint8_t   Unknown5;          // 1f
    MapField* Unknown6[6];       // 20
    MapPoint points[7];          // 38
    uint32_t Unknown26;          // 70
    uint32_t Unknown27;          // 74
    uint32_t Unknown28;          // 78
    uint32_t ExplorationFlags;   // 7c 8 if not exploration
    uint32_t Unknown30;          // 80
    uint32_t Unknown31;          // 84
    uint32_t Unknown32;          // 88
    uint32_t Unknown33;          // 8c
    uint32_t Unknown34;          // 90
    uint32_t Unknown35;          // 94
    uint32_t Unknown36;          // 98
    uint32_t Unknown37;          // 9c
    uint32_t Unknown38;          // A0
    uint32_t Unknown39;          // A4
    uint8_t  explorationFlags0;  // A8 01 if visible
    uint8_t  explorationFlags1;  // A9
    uint8_t  explorationFlags2;  // Aa
    uint8_t  explorationFlags3;  // Ab 01 if visible
    uint32_t Unknown41;          // Ac
    uint32_t Unknown42;          // B0 
    uint32_t Unknown43;          // B4 
};


struct BaseMapObject //TArmyHMO, TCityHMO, AncientRuins...Camp
{
    uint32_t VirtualTable;
    uint32_t Flags;                             //4 0e
    uint32_t ObjectVirtualTable;                //8
    MapField* TAoWMapField;                     //c
};

struct TArmy_Struct //like list
{
    uint32_t  VT;               // +00
    uint32_t  Flags;            // +04
    uint32_t  VT2;              // +08
    uint32_t  Unknown3;         // +0c null
    uint32_t* List;             // +10
    uint32_t  AllocInList;      // +14
    uint32_t  CountInList;      // +18
    uint8_t   Owner;            // +1c 
    uint8_t   UnkByte1;         // 
    uint8_t   UnkByte2;         // 
    uint8_t   UnkByte3;         // 
    uint32_t  Unknown8;         // +20
    BaseMapObject* TArmyHMO;    // +24
    uint32_t Unknown10;         // +28
    uint32_t X;                 // +2c
    uint32_t Y;                 // +30
    uint32_t MapLevel;          // +34
    uint32_t Unknown14;         // +38
    uint32_t Unknown15;         // +3c
    uint32_t Unknown16;         // +40
    uint32_t Unknown17;         // +44
    uint32_t Unknown18;         // +48
    uint32_t Unknown19;         // +4c
    uint32_t Unknown20;         // +50
    uint32_t Unknown21;         // +54
    uint32_t Unknown22;         // +58
};

struct AoWMap
{
    uint32_t GetTSelectorHMO()
    {
#ifdef SM
        return *(uint32_t*)(uint32_t(this) + 0x110);
#else
        return *(uint32_t*)(uint32_t(this) + 0x108);
#endif
    }
    uint32_t  Unknown0;                         // +00
    uint32_t  Unknown1;                         // +04
    uint32_t  Unknown2;                         // +08
    uint32_t  Unknown3;                         // +0c
    uint32_t  Unknown4;                         // +10
    uint32_t  Unknown5;                         // +14
    uint32_t  Unknown6;                         // +18
    uint32_t  Unknown7;                         // +1c
    uint32_t  THMInputDispatchControl1;         // +20
    uint32_t  Unknown9;                         // +24
    uint32_t Unknown10;                         // +28
    uint32_t TETimer;                           // +2c
    uint32_t TAoWMapMouse;                      // +30
    uint32_t TAoWEngine;                        // +34
    uint32_t Unknown14;                         // +38
    uint32_t Unknown15;                         // +3c
    uint32_t Unknown16;                         // +40
    uint32_t TAoWResources;                     // +44
    uint32_t THeightMapLevelList;               // +48
    uint32_t Unknown19;                         // +4c
    uint32_t Unknown20;                         // +50
    uint32_t Unknown21;                         // +54
    uint32_t Unknown22;                         // +58
    uint32_t Unknown23;                         // +5c
    uint32_t Unknown24;                         // +60
    uint32_t TAoWTerrainSegmentControl;         // +64
    uint32_t THMSelectionControl;               // +68
    uint32_t THMInputDispatchControl2;          // +6c
    uint32_t Unknown28;                         // +70
    uint32_t Unknown29;                         // +74
    uint32_t Unknown30;                         // +78
    uint32_t Unknown31;                         // +7c
    uint32_t Unknown32;                         // +80
    uint32_t THMVisibilityList;                 // +84
    uint32_t TEventList1;                       // +88
    uint32_t Unknown35;                         // +8c
    uint32_t TEventList2;                       // +90
    uint32_t TEventList3;                       // +94
    uint32_t TEventList4;                       // +98
    uint32_t TEventList5;                       // +9c
    uint32_t TEventList6;                       // +a0
    uint32_t TEventList7;                       // +a4
    uint32_t TEventList8;                       // +a8
    uint32_t THMObjectList;                     // +ac
    uint32_t Unknown44;                         // +b0
    uint32_t Unknown45;                         // +b4
    uint32_t Unknown46;                         // +b8
    uint32_t Unknown47;                         // +bc
    uint32_t Unknown48;                         // +c0
    uint32_t Unknown49;                         // +c4
    uint32_t Unknown50;                         // +c8
    uint32_t TAoWCamera;                        // +cc
    uint32_t Unknown52;                         // +d0
    uint32_t TEventList9;                       // +d4
    uint32_t TEventList10;                      // +d8
    uint32_t Unknown55;                         // +dc
    uint32_t Unknown56;                         // +e0
    uint32_t TEventList11;                      // +e4
    uint32_t Unknown58;                         // +e8
    uint32_t TX3DRenderDevice;                  // +ec
    uint32_t TTopOverlayAnimationList;          // +f0
    uint32_t Unknown61;                         // +f4
    uint32_t Unknown62;                         // +f8
    uint32_t Unknown63;                         // +fc
    uint32_t Unknown64;                         // +100
    uint32_t TSelectionOverlayItemList;         // +104
    uint32_t TSelectorHMO;                      // +108
    uint32_t T3dfxParticleManager;              // +10c
    uint32_t Unknown68;                         // +110
    uint32_t Unknown69;                         // +114
    uint32_t Unknown70;                         // +118
    uint32_t Unknown71;                         // +11c
    uint32_t Unknown72;                         // +120
    uint32_t Unknown73;                         // +124
    uint32_t Unknown74;                         // +128
    uint32_t TByteList1;                        // +12c
    uint32_t Unknown76;                         // +130
    uint32_t Unknown77;                         // +134
    uint32_t Unknown78;                         // +138
    uint32_t Unknown79;                         // +13c
    uint32_t Unknown80;                         // +140
    uint32_t Unknown81;                         // +144
    uint32_t Unknown82;                         // +148
    uint32_t TTextControl;                      // +14c
    uint32_t Unknown84;                         // +150
    uint32_t TStructureControl;                 // +154
    uint32_t Unknown86;                         // +158
    uint32_t Unknown87;                         // +15c
    uint32_t Unknown88;                         // +160
    uint32_t Unknown89;                         // +164
    uint32_t TPlayerList;                       // +168
    uint32_t Unknown91;                         // +16c
    uint32_t TTurnPlayerControl;                // +170
    uint32_t Unknown93;                         // +174
    uint32_t Unknown94;                         // +178
    uint32_t Unknown95;                         // +17c
    uint32_t TRaceList;                         // +180
    uint32_t Unknown97;                         // +184
    uint32_t Unknown98;                         // +188
    uint32_t Unknown99;                         // +18c
    uint32_t Unknown100;                        // +190
    uint32_t Unknown101;                        // +194
    uint32_t Unknown102;                        // +198
    uint32_t Unknown103;                        // +19c
    uint32_t Unknown104;                        // +1a0
    uint32_t Unknown105;                        // +1a4
    uint32_t Unknown106;                        // +1a8
    uint32_t TArmySelectionControl;             // +1ac
    uint32_t TMoveControl;                      // +1b0
    uint32_t TSongList;                         // +1b4
    uint32_t Unknown110;                        // +1b8
    uint32_t Unknown111;                        // +1bc
    uint32_t Unknown112;                        // +1c0
    uint32_t Unknown113;                        // +1c4
    uint32_t Unknown114;                        // +1c8
    uint32_t Unknown115;                        // +1cc
    uint32_t Unknown116;                        // +1d0
    uint32_t Unknown117;                        // +1d4
    uint32_t TTokenExecuter;                    // +1d8
    uint32_t TTokenServer;                      // +1dc
    uint32_t Unknown120;                        // +1e0
    uint32_t TEventList12;                      // +1e4
    uint32_t TUnitControl;                      // +1e8
    uint32_t THeroControl;                      // +1ec
    uint32_t TItemControl;                      // +1f0
    uint32_t TQuestControl;                     // +1f4
    uint32_t TEnchantmentControl;               // +1f8
    uint32_t TSpiritControl;                    // +1fc
    uint32_t TPositionMarkControl;              // +200
    uint32_t TEventControl;                     // +204
    uint32_t TDiplomaticActionControl;          // +208
    uint32_t TTradeControl;                     // +20c
    uint32_t Unknown132;                        // +210
    uint32_t Unknown133;                        // +214
    uint32_t TAIExecuter;                       // +218
    uint32_t TAIGroupManager;                   // +21c
    uint32_t TEventList13;                      // +220
    uint32_t TEventList14;                      // +224
    uint32_t TEventList15;                      // +228
    uint32_t TEventList16;                      // +22c
    uint32_t TEventList17;                      // +230
    uint32_t TEventList18;                      // +234
    uint32_t TEventList19;                      // +238
    uint32_t TEventList20;                      // +23c
    uint32_t Unknown144;                        // +240
    uint32_t Unknown145;                        // +244
    uint32_t TByteList2;                        // +248
    uint32_t Unknown147;                        // +24c
    uint32_t Unknown148;                        // +250
    uint32_t Unknown149;                        // +254
    uint32_t Unknown150;                        // +258
    uint32_t Unknown151;                        // +25c
    uint32_t Unknown152;                        // +260
    uint32_t Unknown153;                        // +264
    uint32_t Unknown154;                        // +268
    uint32_t Unknown155;                        // +26c
    uint32_t Unknown156;                        // +270
    uint32_t Unknown157;                        // +274
    uint32_t Unknown158;                        // +278
    uint32_t Unknown159;                        // +27c
};

struct TAbility
{
    uint32_t vt;       // +00
    uint32_t unknown1; // +04
    uint32_t unknown2; // +08
    uint32_t unknown3; // +0c
    uint32_t unknown4; // +10
    uint32_t unknown5; // +14
    uint32_t unknown6; // +18
    uint32_t unknown7; // +1c
    uint32_t unknown8; // +20
    const char* name;
};

struct Ability
{
    uint32_t VirtualTable;                      //00
    uint32_t Unknown1;                          //04
    uint32_t Unknown2;                          //08
    uint32_t Level;                             //0c Vision III
    uint32_t NameIndex;                         //10
    AoW2List* TInherentUnitAbilities;           //14
    uint32_t Unknown6;                          //18
    uint32_t Unknown7;                          //1c
    uint32_t Unknown8;                          //20
};

struct Item
{
    uint32_t VirtualTable;                      //0
    uint32_t Unknown1;                          //4
    uint32_t Unknown2;                          //8
    uint32_t Unknown3;                          //c
    uint32_t Unknown4;                          //10
    uint32_t Unknown5;                          //14
    uint32_t Unknown6;                          //18
    const char* Name;                           //1c
    const char* SystemText;                     //20
    AoW2List* TItemAbilityOwner;                //24
};

struct CombatSpell
{
    uint32_t* main_vt;
    uint32_t flags;
    uint32_t* second_vt;
    uint32_t resourceId; //0
};

struct Spell
{
    uint32_t* main_vt;
    uint32_t flags;
    uint32_t* second_vt;
    uint32_t unknown1; //0
    uint32_t unknown2; //0
    uint32_t unknown3; //0
    uint32_t unknown4; //1
    uint32_t resourceID; //d0
    const char* name;
    uint32_t manacost;
    uint32_t unknown5; //32
    uint32_t unknown6; //0
    uint32_t unknown7; //0100a0 //attack damage school?
};

#ifdef SM
struct TUnit_Struct
{
    uint32_t* main_vt;  //0
    uint32_t flags;     //4 3 selected?
    uint32_t* object_vt; //8
    uint32_t unknown1;  //c 1001
    uint32_t unknown2; //10 0
    uint32_t unknown3; //14 0
    AoW2List* TAbilityOwnerList; //18
    uint32_t unknown4; //1c c6
    TArmy_Struct* TArmy; //20
    AoW2List* TInherentUnitAbilities; //24
    uint32_t unknown5; //28
    uint32_t TGuard; //2c
    uint32_t unknown7; //5a000300 30
    uint32_t unknown8; //5d000000 34
    uint32_t unknown9; //5d000000 38
    uint32_t unknown10; //005d0000 3c
    uint32_t unknown11; //256 40
    uint32_t unknown12; //1028 44
    uint32_t unknown13; //0 48
    uint32_t unknown14; //0 4c
    TUnitResource_Struct* TUnitResource; //50
};
#else
struct TUnit_Struct
{
    uint32_t* main_vt;                      //00
    uint32_t flags;                         //04 3 selected?
    uint32_t* object_vt;                    //08
    uint32_t unknown1;                      //0c 1001
    uint32_t unknown2;                      //10 0
    uint32_t unknown3;                      //14 0
    AoW2List* TAbilityOwnerList;            //18
    uint32_t unknown4;                      //1c c6
    TArmy_Struct* TArmy;                    //20
    AoW2List* TInherentUnitAbilities;       //24
    uint32_t unknown5;                      //28
    uint32_t TGuard;                        //2c
    uint8_t value1;                         //30 5a000300 
    uint8_t value2;                         //31 5a000300 
    uint8_t value3;                         //32 5a000300 
    uint8_t Morale;                         //33 5a000300 4A2B04 = GetUnitMorale(unit) 4CED64 = GetMorale(0xa) defence -= [0064C900 + morale*1]
    uint32_t unknown8;                      //34 5d000000 
    uint32_t unknown9;                      //38 5d000000 
    uint32_t unknown10;                     //3c 005d0000 
    uint32_t unknown11;                     //40 256 
    uint32_t unknown12;                     //44 1028 44
    uint32_t unknown13;                     //48 0 48
    TUnitResource_Struct* TUnitResource;    //4c 0 4c
    uint32_t unknown14;                     //50
};

//005ED3E3 get defence
static_assert(sizeof(TUnit_Struct) == 0x54, "TUnit_Struct incorrect structure");
#endif

struct Hero
{
    uint32_t* main_vt; //0
    uint32_t flags; //4
    uint32_t* object_vt; //8
    uint32_t unknown1; //4001 //c
    uint32_t unknown2; //02000000 //10
    uint32_t unknown3; //1 //14
    AoW2List* TAbilityOwnerList; //18
    uint32_t unknown4; //1a6 //1c
    void* TArmy; //20
    void* TInherentHeroAbilities; //24
    uint32_t unknown5; //-1 28
    uint32_t unknown55; //0 2c
    uint32_t unknown6; //32001303 30
    uint32_t unknown7; //a5000000 34
    uint32_t unknown8; //a5a50000 38
    uint32_t unknown9; //a50000 3c
    uint32_t unknown10; //456 40
    uint32_t unknown11; //141a 44
    const char* name; //48
    const char* className; //4c
    uint32_t unknown14; //1 50
    void* THeroResource; // 54
    uint32_t unknown16;  //23 58
    uint32_t unknown17;  //0 5c
    uint32_t unknown18;  //010000 60
    uint32_t unknown19;  //02000001 64
    uint32_t unknown20;  //46 68
    uint32_t unknown21;  //9 6c
    const char* unknown22;  //System 70
    void* THeroPowerSource;  // 74
    uint32_t unknown24;  //0 78
    uint32_t unknown25;  //-1 7c
    uint32_t unknown26;  //0 80
    uint32_t unknown27;  //0 84
    AoW2List* TSpellOwner;  // 88
    void* TAbstractHeroItems;  //
    void* TAbstractHeroInventory;  //
    void* TAbstractHeroMagicalDomainSource;  //
    uint32_t unknown32;  //0
    uint32_t experience;  //
    uint32_t unknown34;  //0301
    uint32_t unknown35;  //22
};

struct CityStructure
{
    uint32_t VirtualTable;                      //0 520734
    uint32_t Flags;                             //4 0e
    uint32_t ObjectVirtualTable;                //8
    uint32_t Unknown1;                          //c
    uint32_t Unknown2;                          //10
    uint32_t enabled;                           //14 1e
    Resource* resource;                         //18 05
    uint32_t Unknown5;                          //1c 70
    uint32_t Unknown6;                          //20 0
    uint32_t unknown7;                          //24 a5
    uint32_t unknown8;                          //28 0
    uint32_t unknown9;                          //2c ff
    uint32_t unknown10;                         //30 -1
    uint32_t unknown11;                         //34 ff
};

struct City
{
    BaseMapObject MapObject;                    //00
    uint32_t TCityResource;                     //10
    uint32_t Unknown3;                          //14 1e
    uint32_t Unknown4;                          //18 05
    uint32_t Unknown5;                          //1c 70
    uint32_t Unknown6;                          //20 0
    uint32_t unknown7;                          //24 a5
    uint32_t unknown8;                          //28 0
    uint32_t unknown9;                          //2c ff
    uint32_t unknown10;                         //30 -1
    uint32_t unknown11;                         //34 ff
    uint32_t unknown12;                         //34 -1
    uint32_t unknown13;                         //34 3
    uint32_t unknown14;                         //34 20
    uint32_t unknown15;                         //34 0a0303
    uint32_t TCropFieldList;                    //34 
    uint32_t name;                              //34 
    uint32_t unknown18;                         //34 0b02
    uint32_t population;                        //34 032a
    uint32_t TCityProductionControl;            //34 
    uint32_t unknown21;                         //34 4
    uint32_t unknown22;                         //34 -1
    uint32_t unknown23;                         //34 -1
    uint32_t unknown24;                         //34 0
    uint32_t unknown25;                         //34 0
    uint32_t unknown26;                         //34 0
    CityStructure* TPlayerStructurePowerSource;
    CityStructure* TPlayerStructureGoldSource;
    CityStructure* TPlayerStructureManaSource;
    CityStructure* TCityResearchSource;
    CityStructure* TCityPopulationSource;
    CityStructure* TCityWizardsTower;
    CityStructure* TCityWizardsTowerUpgrade1;
    CityStructure* TCityWizardsTowerUpgrade2;
    CityStructure* TCityHallOfEnchantment;
    CityStructure* TCityLibrary;
    CityStructure* TCityFarcaster;
    CityStructure* TCityTowerGuard;
    CityStructure* TCityCastingChamber;
    CityStructure* TCityTeleportationGate;
    CityStructure* TCityEnchantedWalls;
    CityStructure* TCityForcefield;
    CityStructure* TCityMagicalDomainSource;
    CityStructure* TCityUnitProducer;
    CityStructure* TCitySellControl;
    CityStructure* TCityMigrationControl;
    CityStructure* TCityRazeControl;
    CityStructure* TCityLootControl;
    CityStructure* TCityProduceHousingControl;
    CityStructure* TCityProduceMerchandiseControl;
    CityStructure* TCityShipyard;
    CityStructure* TCityBarracks;
    CityStructure* TCityWarHall;
    CityStructure* TCityChampionsHall;
    CityStructure* TCityTempleComplex;
    CityStructure* TCityMonastery;
    CityStructure* TCitySanctuary;
    CityStructure* TCityShrineOfWar;
    CityStructure* TCityShrineOfOrder;
    CityStructure* TCityShrineOfNature;
    CityStructure* TCityShrineOfMagic;
    CityStructure* TCityBuildersHall;
    CityStructure* TCitySiegeworks;
    CityStructure* TCityStoneWall;
    CityStructure* TCityWoodenWall;
    CityStructure* TCityMastersGuild;
    CityStructure* TCityEnchantmentList;
    uint32_t unknown28;                         //00 22
};

#pragma pack(pop)

#define CityStructuresList(m)\
m(TCityWizardsTower)\
m(TCityWizardsTowerUpgrade1)\
m(TCityWizardsTowerUpgrade2)\
m(TCityTempleComplex)\
m(TCityMonastery)\
m(TCitySanctuary)\
m(TCityBarracks)\
m(TCityWarHall)\
m(TCityChampionsHall)\
m(TCityBuildersHall)\
m(TCitySiegeworks)\
m(TCityMastersGuild)\
m(TCityShrineOfWar)\
m(TCityShrineOfOrder)\
m(TCityShrineOfNature)\
m(TCityShrineOfMagic)\
m(TCityStoneWall)\
m(TCityWoodenWall)\
m(TCityHallOfEnchantment)\
m(TCityLibrary)\
m(TCityFarcaster)\
m(TCityTowerGuard)\
m(TCityCastingChamber)\
m(TCityTeleportationGate)\
m(TCityEnchantedWalls)\
m(TCityForcefield)\
m(TCityShipyard)

#define XMacroCityStructure(n) if (city->##n##->enabled == 1) printf("%s\n", city->##n##->resource->name);

#ifdef SM
const uint32_t MapPtr = 0x70B954;
const uint32_t ResourcePtr = 0x70B950;
#else
const uint32_t MapPtr = 0x68C924;
const uint32_t ResourcePtr = 0x68C920;
#endif

__forceinline static AoWMap* GetAoWMap()
{
    return (AoWMap*)(*(uint32_t*)MapPtr);
}

__forceinline static AoWResources* GetAoWAoWResources()
{
    return (AoWResources*)(*(uint32_t*)ResourcePtr);
}
