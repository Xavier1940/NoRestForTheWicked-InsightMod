#define _WIN32_WINNT 0x0601
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <unordered_map>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <algorithm>
#include <random>

// ============================================================
// IL2CPP Reflection Types
// ============================================================
struct Il2CppDomain;
struct Il2CppAssembly;
struct Il2CppImage;
struct Il2CppClass;
struct Il2CppType;
struct FieldInfo;
struct MethodInfo {
    void* methodPointer;
    void* virtualMethodPointer;
    void* invoker_method;
    const char* name;
    Il2CppClass* klass;
    const Il2CppType* return_type;
    const Il2CppType** parameters;
};

struct Il2CppObject {
    Il2CppClass* klass;
    void* monitor;
};

struct Il2CppString {
    Il2CppObject obj;
    int32_t length;
    uint16_t chars[1];
};

struct Il2CppArrayHeader {
    Il2CppObject obj;
    void* bounds;
    uintptr_t max_length;
};

struct Il2CppListHeader {
    Il2CppObject obj;
    Il2CppArrayHeader* items; // +0x10
    int32_t size;             // +0x18
    int32_t version;          // +0x1C
};

typedef Il2CppDomain* (*fn_domain_get)();
typedef const Il2CppAssembly** (*fn_domain_get_assemblies)(const Il2CppDomain*, size_t*);
typedef const Il2CppImage* (*fn_assembly_get_image)(const Il2CppAssembly*);
typedef size_t (*fn_image_get_class_count)(const Il2CppImage*);
typedef const Il2CppClass* (*fn_image_get_class)(const Il2CppImage*, size_t);
typedef const Il2CppClass* (*fn_object_get_class)(void*);
typedef const Il2CppClass* (*fn_class_get_parent)(const Il2CppClass*);
typedef const Il2CppClass* (*fn_class_get_declaring_type)(const Il2CppClass*);
typedef const char* (*fn_class_get_name)(const Il2CppClass*);
typedef const char* (*fn_class_get_namespace)(const Il2CppClass*);
typedef const FieldInfo* (*fn_class_get_fields)(const Il2CppClass*, void**);
typedef const char* (*fn_field_get_name)(const FieldInfo*);
typedef int (*fn_field_get_flags)(const FieldInfo*);
typedef size_t (*fn_field_get_offset)(const FieldInfo*);
typedef const Il2CppType* (*fn_field_get_type)(const FieldInfo*);
typedef void (*fn_field_static_get_value)(const FieldInfo*, void*);
typedef const MethodInfo* (*fn_class_get_methods)(const Il2CppClass*, void**);
typedef const char* (*fn_method_get_name)(const MethodInfo*);
typedef uint32_t (*fn_method_get_param_count)(const MethodInfo*);
typedef const Il2CppType* (*fn_method_get_param)(const MethodInfo*, uint32_t);
typedef char* (*fn_type_get_name)(const Il2CppType*);
typedef const Il2CppClass* (*fn_class_from_type)(const Il2CppType*);
typedef bool (*fn_class_is_valuetype)(const Il2CppClass*);
typedef void (*fn_free)(void*);
typedef void* (*fn_thread_attach)(Il2CppDomain*);
typedef void (*fn_thread_detach)(void*);
typedef void* (*fn_runtime_invoke)(const MethodInfo*, void*, void**, void**);
typedef void* (*fn_object_unbox)(void*);

struct Il2CppApi {
    fn_domain_get domain_get = nullptr;
    fn_domain_get_assemblies domain_get_assemblies = nullptr;
    fn_assembly_get_image assembly_get_image = nullptr;
    fn_image_get_class_count image_get_class_count = nullptr;
    fn_image_get_class image_get_class = nullptr;
    fn_object_get_class object_get_class = nullptr;
    fn_class_get_parent class_get_parent = nullptr;
    fn_class_get_declaring_type class_get_declaring_type = nullptr;
    fn_class_get_name class_get_name = nullptr;
    fn_class_get_namespace class_get_namespace = nullptr;
    fn_class_get_fields class_get_fields = nullptr;
    fn_field_get_name field_get_name = nullptr;
    fn_field_get_flags field_get_flags = nullptr;
    fn_field_get_offset field_get_offset = nullptr;
    fn_field_get_type field_get_type = nullptr;
    fn_field_static_get_value field_static_get_value = nullptr;
    fn_class_get_methods class_get_methods = nullptr;
    fn_method_get_name method_get_name = nullptr;
    fn_method_get_param_count method_get_param_count = nullptr;
    fn_method_get_param method_get_param = nullptr;
    fn_type_get_name type_get_name = nullptr;
    fn_class_from_type class_from_type = nullptr;
    fn_class_is_valuetype class_is_valuetype = nullptr;
    fn_free il2cpp_free = nullptr;
    fn_thread_attach thread_attach = nullptr;
    fn_thread_detach thread_detach = nullptr;
    fn_runtime_invoke runtime_invoke = nullptr;
    fn_object_unbox object_unbox = nullptr;
};
static Il2CppApi g_il2cpp;
static uintptr_t g_gaBase = 0;

// ============================================================
// Game ABI Structs & Function Pointers (verified via dump + objdump)
// ============================================================
#pragma pack(push, 1)
struct QTransferResult {
    int32_t Status;         // +0x00
    int32_t Moved;          // +0x04
    uint64_t LastTargetItem;// +0x08 (ItemRef)
    uint64_t LastBagItem;   // +0x10 (ItemRef)
};

struct QNullableFPVector3 {
    uint8_t HasValue;
    uint8_t Pad[7];
    int64_t X;
    int64_t Y;
    int64_t Z;
};

struct QNullableCreateItemParams {
    uint8_t Raw[64]; // zeroed => HasValue = 0
};

struct QEnchantmentRaw {
    int16_t ExaltStacks; // +0x00
    int16_t Level;       // +0x02
    uint16_t Data;       // +0x04 (SmallRefEnchantmentData)
};

struct QGemEnchantmentRaw {
    QEnchantmentRaw Enchantment; // +0x00
    uint16_t Gem;                // +0x06
};

struct QItemComponentRaw {
    uint8_t CreationLevel; // +0x00
    uint8_t Level;         // +0x01
    uint8_t Rarity;        // +0x02
    uint8_t Pad3;          // +0x03
    int32_t Seed;          // +0x04
    int32_t IsNew;         // +0x08
    uint16_t Count;        // +0x0C
    uint16_t PadE;         // +0x0E
    int64_t ItemDataGuid;  // +0x10
};

struct QItemEnchantmentComponentRaw {
    int32_t ReRollCount;            // +0x00
    uint8_t Potential[8];           // +0x04
    QEnchantmentRaw Enchantments[6];// +0x0C (36 bytes -> +0x30)
    QGemEnchantmentRaw Gems[4];     // +0x30 (32 bytes -> +0x50)
    QEnchantmentRaw Facet;          // +0x50 (6 bytes -> +0x56)
    uint8_t Count;                  // +0x56
    uint8_t GemCount;               // +0x57
    uint8_t ExtraGemSlots;          // +0x58
    uint8_t Pad[3];                 // +0x59
};
#pragma pack(pop)

// Hooked functions
typedef void (*fn_UpdatePendingLoads)(void* thisAssetCtx, void* methodInfo);
typedef void (*fn_CommandSysUpdate)(void* thisCmdSys, void* frame, void* methodInfo);

// Quantum.ScalingMeta (8-byte value type verified via GetEnchantmentScalingData disassembly)
struct QScalingMeta {
    int32_t CustomScaler; // +0x00 (16.16 LFP, 0x10000 = 1.0x)
    int32_t Level;        // +0x04 (16.16 LFP, level << 16)
};

// Called game functions
typedef void* (*fn_FindWrapperImpl)(void* assetCtx, int64_t guid, void* methodInfo);
typedef Il2CppString* (*fn_GetNameLegacy)(void* heroItemAsset, void* methodInfo);
typedef int64_t (*fn_GetEnchantForItemType)(void* gemItemData, int32_t secondaryItemType, void* methodInfo);
typedef int64_t (*fn_GetCoreStat)(void* assetCtx, void* equippableItemData, int32_t itemStatType, int32_t upgradeLevel, uint8_t isExceptional, int64_t intervalRollFP, uint8_t disableScaling, void* methodInfo);
typedef int64_t (*fn_EvalCurve)(void* curve, int64_t xFP, void* methodInfo);
typedef int32_t (*fn_GetExaltPowerBonus)(void* assetCtx, int32_t stacks, void* methodInfo);

typedef uint64_t (*fn_FrameGetPlayerHero)(void* frame, int32_t playerRef, void* methodInfo);
typedef uint64_t (*fn_InstantiatePickup)(void* frame, uint64_t victimHero, QNullableFPVector3* spawnPos, void* methodInfo);
typedef void (*fn_EnsureEntityHasLootContainer)(void* frame, uint64_t container, void* methodInfo);
typedef QTransferResult* (*fn_CreateIntoItemData)(QTransferResult* outRes, void* frame, uint64_t target, void* heroItemData, int32_t count, int32_t source, uint8_t fallback, uint8_t flags, QNullableCreateItemParams* params, void* methodInfo);
typedef void* (*fn_TryGetItemDescriptionWrite)(void* frame, uint64_t itemRef, void* methodInfo);
typedef void (*fn_ClearEnchantments)(void* frame, uint64_t itemRef, void* methodInfo);
typedef void (*fn_AddEnchantment)(void* frame, uint64_t itemRef, int64_t enchGuid, void* methodInfo);
typedef void (*fn_ReplaceEnchantment)(void* frame, uint64_t itemRef, int64_t enchGuid, int32_t slotIndex, uint8_t replaceTrait, void* methodInfo);
typedef void* (*fn_EnsureItemHasEnchantmentComponent)(void* frame, uint64_t itemRef, void* methodInfo);
typedef void (*fn_SetGemSlot)(void* frame, uint64_t itemRef, int64_t gemGuid, int32_t slotIndex, void* methodInfo);
typedef int32_t (*fn_GetGemSlotCount)(void* frame, uint64_t itemRef, void* methodInfo);
typedef void (*fn_ClearGemSlots)(void* frame, uint64_t itemRef, void* methodInfo);
typedef void (*fn_ItemStatsInitialize)(void* frame, uint64_t itemRef, void* methodInfo);

// Direct Class Insight API
typedef void (*fn_AddCurrentClassPoints)(void* frame, uint64_t entity, uint16_t points, void* methodInfo);
typedef void (*fn_AddPointsToClass)(void* frame, uint64_t entity, void* classComp, int32_t characterClass, uint16_t points, uint8_t isCheat, void* methodInfo);
typedef uint8_t (*fn_TryGetClassComp)(uint64_t entity, void* frame, void** outComp, void* methodInfo);
typedef void* (*fn_GetClassData)(void* classComp, int32_t characterClass, void* methodInfo);

// Realm Difficulty API
typedef uint8_t (*fn_CanChangeRealmDifficulty)(void* frame, void* methodInfo);
typedef uint8_t (*fn_IsValidRealmDifficulty)(uint8_t level, void* methodInfo);
typedef void (*fn_SetRealmDifficulty)(void* frame, uint8_t level, void* methodInfo);

// Player Level & Currency API (v1.2.0, 100% dynamically resolved via IL2CPP)
typedef int32_t (*fn_GetPlayerLevelCap)(void* frame, void* methodInfo);
typedef int32_t (*fn_LevelGetLevel)(void* levelComp, void* methodInfo);
typedef int32_t (*fn_InventoryAddGold)(void* frame, uint64_t heroRef, int32_t gold, int32_t source, uint8_t suppressNotification, void* methodInfo);
typedef int32_t (*fn_InventoryRemoveGold)(void* frame, uint64_t heroRef, int32_t gold, void* methodInfo);

// Boss / NPC Summon API (verified PTR 36880 RVAs)
struct QFPVector3Raw {
    int64_t X;
    int64_t Y;
    int64_t Z;
};
struct QViewSidePickupSpawnSiteRaw {
    int64_t PosX;
    int64_t PosY;
    int64_t PosZ;
    uint8_t Rest[40];
};
struct DotNetDictEntryI64I32 {
    uint32_t hashCode; // +0x00
    int32_t next;      // +0x04
    int64_t key;       // +0x08
    int32_t value;     // +0x10
    int32_t pad;       // +0x14
};
typedef QViewSidePickupSpawnSiteRaw* (*fn_GetSpawnSite)(QViewSidePickupSpawnSiteRaw* outSite, void* frame, uint64_t sourceEntity, void* methodInfo);
typedef uint64_t (*fn_SpawnNpcNearPos)(void* frame, int64_t spawnerDataGuid, const QFPVector3Raw* targetPos, int64_t rotationFP, uint64_t spawnerEntity, int32_t dangerLevel, void* methodInfo);
typedef uint8_t (*fn_FrameExists)(uint64_t entity, void* frame);
typedef uint8_t (*fn_FrameDestroy)(void* frame, uint64_t entity, void* methodInfo);
typedef int64_t (*fn_GetStatValue)(void* statsComp, void* frame, uint64_t entity, int32_t statType, void* extraMod, void* methodInfo);
typedef uint8_t (*fn_TryGetComp)(uint64_t entity, void* frame, void** outComp, void* methodInfo);
typedef void* (*fn_ResolveNpcData)(void* assetRefPtr, void* frame);
typedef void* (*fn_GetNpcData)(void* frame, uint64_t entity, void* methodInfo);
typedef void (*fn_MarkStatsDirty)(void* frame, uint64_t entity, void* methodInfo);
typedef void (*fn_HealthSetMaxAmount)(void* healthComp, void* frame, uint64_t entity, int64_t newMaxHpFP, uint8_t keepRatio, void* methodInfo);
typedef void* (*fn_GetPlagueSystemState)(void* frame, void* methodInfo);
typedef void (*fn_RaisePlagueAmplifiersChanged)(void* frame, void* methodInfo);
typedef void* (*fn_EventGlobalPlagueTick)(void* frameEvents, int32_t plagueLevel, void* methodInfo);
typedef uint8_t (*fn_AreAnyPlagueRunsActive)(void* frame, void* methodInfo);
typedef void* (*fn_GetEscalationDirector)(void* frame, void* methodInfo);
typedef uint8_t (*fn_IsEscalationActive)(void* escDir, void* frame, void* methodInfo);
typedef void* (*fn_GetEscalationState)(void* escDir, void* frame, void* methodInfo);
typedef void (*fn_SetEscalationLevel)(void* escDir, void* frame, int32_t level, void* methodInfo);

// BD Loadout / Equipment / Inventory / Runes / ClassTraits / CerimCores API (verified PTR 36880)
struct QSpanHeroRuneSlot {
    uint8_t* Ptr;
    int32_t Length;
    int32_t Pad;
};
struct QInventoryEnumerableRaw {
    uint8_t Raw[24];
};
struct QInventoryEnumeratorRaw {
    uint8_t Raw[0x300]; // actual size 0x2E8, Current ItemRef at +0x2E0
};

typedef void* (*fn_GetCompOnEntity)(uint64_t entity, void* frame, void* methodInfo);
typedef void* (*fn_GetCompOnItemRef)(uint64_t* itemRefPtr, void* frame, void* methodInfo);
typedef uint64_t (*fn_EquipGetItemEntity)(void* equipComp, void* frame, int32_t slot, void* methodInfo);
typedef void (*fn_EquipItem)(void* equipComp, void* frame, uint64_t hero, uint64_t itemRef, int32_t slot, void* methodInfo);
typedef void (*fn_EquipClearSlot)(void* equipComp, void* frame, uint64_t hero, int32_t slot, void* methodInfo);
typedef void (*fn_EquipSetSlotCurrent)(void* equipComp, void* frame, uint64_t hero, int32_t slot, void* methodInfo);
typedef QInventoryEnumerableRaw* (*fn_GetInventoryItems)(QInventoryEnumerableRaw* outEnum, void* frame, uint64_t owner, uint8_t includeRealm, uint8_t includeStorage, void* methodInfo);
typedef QInventoryEnumeratorRaw* (*fn_GetInventoryEnumerator)(QInventoryEnumeratorRaw* outItor, QInventoryEnumerableRaw* inEnum, void* methodInfo);
typedef uint8_t (*fn_InventoryMoveNext)(QInventoryEnumeratorRaw* itor, void* methodInfo);
typedef uint8_t (*fn_ItemIsValid)(uint64_t* itemRefPtr, void* frame);
typedef void* (*fn_TryGetItemDescription)(void* frame, uint64_t itemRef, void* methodInfo);
typedef QSpanHeroRuneSlot* (*fn_WeaponGetRuneSlots)(QSpanHeroRuneSlot* outSpan, void* frame, uint64_t itemRef, void* methodInfo);
typedef int64_t (*fn_WeaponGetRune)(void* frame, uint64_t itemRef, int32_t index, void* methodInfo);
typedef void (*fn_WeaponUnlockSlotItem)(void* frame, uint64_t itemRef, int32_t index, void* methodInfo);
typedef void (*fn_WeaponClearSlot)(void* frame, uint64_t itemRef, int32_t index, void* methodInfo);
typedef void (*fn_WeaponUnlockSlotComp)(void* frame, void* weaponComp, int32_t index, void* methodInfo);
typedef void (*fn_WeaponSetRuneComp)(void* frame, void* weaponComp, int32_t index, int64_t runeGuid, void* methodInfo);
typedef int32_t (*fn_WeaponGetRunesSlotCount)(int32_t handType, void* methodInfo);
typedef int64_t (*fn_UtilityGetRune)(void* frame, uint64_t hero, int32_t index, void* methodInfo);
typedef void (*fn_UtilityUnlockSlot)(void* frame, uint64_t hero, int32_t index, void* methodInfo);
typedef void (*fn_UtilitySetRune)(void* frame, uint64_t hero, int32_t index, int64_t runeGuid, void* methodInfo);
typedef void (*fn_UtilityClearSlot)(void* frame, uint64_t hero, int32_t index, void* methodInfo);
typedef void* (*fn_EventUtilityRuneMod)(void* frameEvents, uint64_t hero, int32_t op, int64_t runeGuid, int32_t slotIndex, void* methodInfo);
typedef void (*fn_ClassApplyTrait)(void* frame, uint64_t hero, int32_t slotIndex, int64_t traitGuid, uint8_t forced, void* methodInfo);
typedef void (*fn_ClassRemoveTrait)(void* frame, uint64_t hero, int32_t slotIndex, uint8_t forced, void* methodInfo);
typedef void (*fn_ClassEnsureTraitUnlocked)(void* frame, void* classComp, int64_t traitGuid, void* methodInfo);
typedef uint8_t (*fn_ClassTryFindTraitParents)(void* assetCtx, int64_t traitGuid, int64_t* outClassRef, int32_t* outTraitIndex, void* methodInfo);
typedef void* (*fn_GetEnchantmentsConfig)(void* assetCtx, void* methodInfo);
typedef int32_t (*fn_CoreGetActiveConfig)(void* frame, uint64_t hero, void* methodInfo);
typedef uint8_t (*fn_CoreTryGetActiveConfig)(void* frame, uint64_t hero, void* outStateBuf64, void* methodInfo);
typedef void (*fn_CoreSelectConfig)(void* frame, uint64_t hero, int32_t configIndex, void* methodInfo);
typedef uint8_t (*fn_CoreSetAtSlot)(void* frame, uint64_t hero, int32_t slotIndex, int64_t coreGuid, void* methodInfo);
typedef void (*fn_CoreSignalChanged)(void* sigObj, uint64_t hero, void* methodInfo);
typedef void (*fn_CoreEventChanged)(void* eventsObj, uint64_t hero, void* methodInfo);
typedef int32_t (*fn_FrameSafeDestroy)(void* frame, uint64_t entity, void* methodInfo);
typedef uint8_t (*fn_FrameDestroyPending)(void* frame, uint64_t entity, void* methodInfo);
typedef Il2CppString* (*fn_FrameFindAssetName)(void* frame, int64_t assetGuid, void* methodInfo);
typedef void (*fn_DebugUnlockAllCores2)(void* frame, uint64_t hero, void* methodInfo);
typedef void (*fn_DebugUnlockAllCores3)(void* frame, uint64_t hero, int32_t arg3, void* methodInfo);
typedef uint8_t (*fn_TryResearchAllIchors2)(void* frame, uint64_t hero, void* methodInfo);
typedef void (*fn_GrantCoreCurrency3)(void* frame, uint64_t hero, int32_t amount, void* methodInfo);
typedef uint8_t (*fn_TryPurchaseCore3)(void* frame, uint64_t hero, int64_t coreGuid, void* methodInfo);
typedef uint8_t (*fn_TryUnlockCoreFromIchor3)(void* frame, uint64_t hero, int64_t coreGuid, void* methodInfo);

struct QZeroStatModifierRaw {
    int64_t A;
    int64_t B;
    int64_t C;
};

static fn_UpdatePendingLoads g_origUpdatePendingLoads = nullptr;
static fn_CommandSysUpdate g_origCommandSysUpdate = nullptr;
static fn_GetStatValue g_origGetStatValue = nullptr;

static fn_FindWrapperImpl g_fnFindWrapperImpl = nullptr;
static fn_GetNameLegacy g_fnGetNameLegacy = nullptr;
static fn_GetEnchantForItemType g_fnGetEnchantForItemType = nullptr;
static fn_GetCoreStat g_fnGetCoreStat = nullptr;
static fn_EvalCurve g_fnEvalCurve = nullptr;
static fn_GetExaltPowerBonus g_fnGetExaltPowerBonus = nullptr;
static const MethodInfo* g_miResolveDescription5 = nullptr;
static const MethodInfo* g_miLocStrToStringForMigration = nullptr;
static const MethodInfo* g_miModifierDataIsExaltable = nullptr;
static int32_t g_exaltPowerBonusLfp[4] = { 0, 0, 0, 0 };
static bool g_exaltPowerBonusLoaded = false;

static fn_FrameGetPlayerHero g_fnFrameGetPlayerHero = nullptr;
static fn_InstantiatePickup g_fnInstantiatePickup = nullptr;
static fn_EnsureEntityHasLootContainer g_fnEnsureEntityHasLootContainer = nullptr;
static fn_CreateIntoItemData g_fnCreateIntoItemData = nullptr;
static fn_TryGetItemDescriptionWrite g_fnTryGetItemDescriptionWrite = nullptr;
static fn_ClearEnchantments g_fnClearEnchantments = nullptr;
static fn_AddEnchantment g_fnAddEnchantment = nullptr;
static fn_ReplaceEnchantment g_fnReplaceEnchantment = nullptr;
static fn_EnsureItemHasEnchantmentComponent g_fnEnsureItemHasEnchantmentComponent = nullptr;
static fn_SetGemSlot g_fnSetGemSlot = nullptr;
static fn_GetGemSlotCount g_fnGetGemSlotCount = nullptr;
static fn_ClearGemSlots g_fnClearGemSlots = nullptr;
static fn_ItemStatsInitialize g_fnItemStatsInitialize = nullptr;

static fn_AddCurrentClassPoints g_fnAddCurrentClassPoints = nullptr;
static fn_AddPointsToClass g_fnAddPointsToClass = nullptr;
static fn_TryGetClassComp g_fnTryGetClassComp = nullptr;
static fn_GetClassData g_fnGetClassData = nullptr;

static fn_CanChangeRealmDifficulty g_fnCanChangeRealmDifficulty = nullptr;
static fn_IsValidRealmDifficulty g_fnIsValidRealmDifficulty = nullptr;
static fn_SetRealmDifficulty g_fnSetRealmDifficulty = nullptr;
static fn_GetSpawnSite g_fnGetSpawnSite = nullptr;
static fn_SpawnNpcNearPos g_fnSpawnNpcNearPos = nullptr;
static fn_FrameExists g_fnFrameExists = nullptr;
static fn_FrameDestroy g_fnFrameDestroy = nullptr;
static fn_FrameSafeDestroy g_fnFrameSafeDestroy = nullptr;
static fn_FrameDestroyPending g_fnFrameDestroyPending = nullptr;
static fn_FrameFindAssetName g_fnFrameFindAssetName = nullptr;
static const MethodInfo* g_miFrameFindAssetName = nullptr;
static fn_GetNpcData g_fnGetNpcData = nullptr;
static fn_TryGetComp g_fnTryGetLevelComp = nullptr;
static fn_TryGetComp g_fnTryGetStatsComp = nullptr;
static fn_TryGetComp g_fnTryGetHealthComp = nullptr;
typedef void (*fn_InitRuntimeMetadata)(void* metadataUsagePtr);
typedef void (*fn_BossStatsViewUpdateHudCore)(void* thisBsv, void* frame, float deltaTime, uint64_t heroEntity, void* methodInfo);
typedef void (*fn_BossStatsViewSetElementsCount)(void* thisBsv, int32_t count, void* methodInfo);
typedef void (*fn_BossStatsViewBlend)(void* thisBsv, uint8_t show, float deltaTime, void* methodInfo);
typedef void (*fn_BossStatsViewSetTrackedBossEntity)(void* thisBsv, void* entityView, void* elemGroup, void* methodInfo);
typedef float (*fn_CanvasGroupGetAlpha)(void* canvasGroup, void* methodInfo);
typedef void (*fn_SliderSetValue)(void* slider, float val, void* methodInfo);
typedef void (*fn_GameObjectSetActive)(void* go, uint8_t active, void* methodInfo);
typedef void* (*fn_GetSessionViewMgr)(void);
typedef void* (*fn_GetViewSync)(void* sessionViewMgr, void* methodInfo);
typedef uint8_t (*fn_TryGetEntityView)(void* viewSync, uint64_t entity, void** outView, void* methodInfo);
typedef uint8_t (*fn_TryGetStaggerComp)(uint64_t entity, void* frame, void** outComp);
typedef int64_t (*fn_GetStaggerRatio)(void* staggerComp, void* methodInfo);

static fn_InitRuntimeMetadata g_fnInitRuntimeMetadata = nullptr;
static void** g_miSlotClassComp = nullptr;
static void** g_miSlotLevelComp = nullptr;
static void** g_miSlotStatsComp = nullptr;
static void** g_miSlotHealthComp = nullptr;
static void** g_miSlotStaggerComp = nullptr;
static void** g_miSlotEquipComp = nullptr;
static void** g_miSlotWeaponComp = nullptr;
static void** g_miSlotTryGetEntityView = nullptr;

// Player Level, Currency & Cerim Core Unlock dynamic IL2CPP globals
static fn_TryGetComp g_fnTryGetHeroInvComp = nullptr;
static void** g_miSlotHeroInvComp = nullptr;
static fn_GetPlayerLevelCap g_fnGetPlayerLevelCap = nullptr;
static fn_LevelGetLevel g_fnLevelGetLevel = nullptr;
static fn_InventoryAddGold g_fnInventoryAddGold = nullptr;
static fn_InventoryRemoveGold g_fnInventoryRemoveGold = nullptr;
static void* g_fnDebugUnlockAllCores = nullptr;
static int g_debugUnlockAllCoresParams = 0;
static fn_TryResearchAllIchors2 g_fnTryResearchAllIchors = nullptr;
static fn_GrantCoreCurrency3 g_fnGrantCoreCurrency = nullptr;
static fn_TryPurchaseCore3 g_fnTryPurchaseCore = nullptr;
static fn_TryUnlockCoreFromIchor3 g_fnTryUnlockCoreFromIchor = nullptr;
static size_t g_offLvlBase = 0x10;
static size_t g_offLvlOffset = 0x14;
static size_t g_offLvlExp = 0x00;
static bool g_hasLvlExpOff = false;
static size_t g_offInvGold = 0x14;
static size_t g_offInvCrucible = 0x10;

// Live player profile snapshot (read-only on verified simulation frames)
static std::atomic<int32_t> g_livePlayerLevel{0};
static std::atomic<int32_t> g_livePlayerLevelCap{30};
static std::atomic<int32_t> g_livePlayerCopper{-1};
static std::atomic<int32_t> g_liveCrucibleCurrency{0};
static uint64_t g_lastProfileSnapTick = 0;

struct PlayerLevelJob {
    int32_t targetLevel = 1;
    bool done = false;
    bool ok = false;
    std::string message;
};
struct PlayerCurrencyJob {
    bool isAdd = false; // false=set exact, true=add/subtract delta
    int64_t copperAmount = 0;
    bool done = false;
    bool ok = false;
    std::string message;
};
struct UnlockAllCoresJob {
    bool done = false;
    bool ok = false;
    int32_t unlockedCount = 0;
    std::string message;
};
static std::mutex g_profileJobMutex;
static std::condition_variable g_profileJobCv;
static std::vector<PlayerLevelJob*> g_levelJobQueue;
static std::vector<PlayerCurrencyJob*> g_currencyJobQueue;
static std::vector<UnlockAllCoresJob*> g_unlockCoresQueue;

static inline void* ReadInitMiSlot(void** slot) {
    if (!slot) return nullptr;
    if (g_fnInitRuntimeMetadata) g_fnInitRuntimeMetadata((void*)slot);
    void* mi = *slot;
    if (!mi || ((uintptr_t)mi & 1ULL)) return nullptr;
    return mi;
}
static fn_BossStatsViewUpdateHudCore g_origBossStatsViewUpdateHudCore = nullptr;
static fn_BossStatsViewSetElementsCount g_fnBossStatsViewSetElementsCount = nullptr;
static fn_BossStatsViewBlend g_fnBossStatsViewBlend = nullptr;
static fn_BossStatsViewSetTrackedBossEntity g_fnBossStatsViewSetTrackedBossEntity = nullptr;
static fn_CanvasGroupGetAlpha g_fnCanvasGroupGetAlpha = nullptr;
static fn_SliderSetValue g_fnSliderSetValue = nullptr;
static fn_GameObjectSetActive g_fnGameObjectSetActive = nullptr;
static fn_GetSessionViewMgr g_fnGetSessionViewMgr = nullptr;
static fn_GetViewSync g_fnGetViewSync = nullptr;
static fn_TryGetEntityView g_fnTryGetEntityView = nullptr;
static fn_TryGetStaggerComp g_fnTryGetStaggerComp = nullptr;
static fn_GetStaggerRatio g_fnGetStaggerRatio = nullptr;

static fn_ResolveNpcData g_fnResolveNpcData = nullptr;
static fn_MarkStatsDirty g_fnMarkStatsDirty = nullptr;
static fn_HealthSetMaxAmount g_fnHealthSetMaxAmount = nullptr;
static fn_GetPlagueSystemState g_fnGetPlagueSystemState = nullptr;
static fn_RaisePlagueAmplifiersChanged g_fnRaisePlagueAmplifiersChanged = nullptr;
static fn_EventGlobalPlagueTick g_fnEventGlobalPlagueTick = nullptr;
static fn_AreAnyPlagueRunsActive g_fnAreAnyPlagueRunsActive = nullptr;
static fn_GetEscalationDirector g_fnGetEscalationDirector = nullptr;
static fn_IsEscalationActive g_fnIsEscalationActive = nullptr;
static fn_GetEscalationState g_fnGetEscalationState = nullptr;
static fn_SetEscalationLevel g_fnSetEscalationLevel = nullptr;

// BD Loadout function pointers
static fn_GetCompOnEntity g_fnGetEquipmentComp = nullptr;
static fn_GetCompOnItemRef g_fnGetWeaponComp = nullptr;
static fn_EquipGetItemEntity g_fnEquipGetItemEntity = nullptr;
static fn_EquipItem g_fnEquipItem = nullptr;
static fn_EquipClearSlot g_fnEquipClearSlot = nullptr;
static fn_EquipSetSlotCurrent g_fnEquipSetSlotCurrent = nullptr;
static fn_GetInventoryItems g_fnGetInventoryItems = nullptr;
static fn_GetInventoryEnumerator g_fnGetInventoryEnumerator = nullptr;
static fn_InventoryMoveNext g_fnInventoryMoveNext = nullptr;
static fn_ItemIsValid g_fnItemIsValid = nullptr;
static fn_TryGetItemDescription g_fnTryGetItemDescription = nullptr;
static fn_WeaponGetRuneSlots g_fnWeaponGetRuneSlots = nullptr;
static fn_WeaponGetRune g_fnWeaponGetRune = nullptr;
static fn_WeaponUnlockSlotItem g_fnWeaponUnlockSlotItem = nullptr;
static fn_WeaponClearSlot g_fnWeaponClearSlot = nullptr;
static fn_WeaponUnlockSlotComp g_fnWeaponUnlockSlotComp = nullptr;
static fn_WeaponSetRuneComp g_fnWeaponSetRuneComp = nullptr;
static fn_WeaponGetRunesSlotCount g_fnWeaponGetRunesSlotCount = nullptr;
static fn_UtilityGetRune g_fnUtilityGetRune = nullptr;
static fn_UtilityUnlockSlot g_fnUtilityUnlockSlot = nullptr;
static fn_UtilitySetRune g_fnUtilitySetRune = nullptr;
static fn_UtilityClearSlot g_fnUtilityClearSlot = nullptr;
static fn_EventUtilityRuneMod g_fnEventUtilityRuneMod = nullptr;
static fn_ClassApplyTrait g_fnClassApplyTrait = nullptr;
static fn_ClassRemoveTrait g_fnClassRemoveTrait = nullptr;
static fn_ClassEnsureTraitUnlocked g_fnClassEnsureTraitUnlocked = nullptr;
static fn_ClassTryFindTraitParents g_fnClassTryFindTraitParents = nullptr;
static fn_GetEnchantmentsConfig g_fnGetEnchantmentsConfig = nullptr;
static fn_CoreGetActiveConfig g_fnCoreGetActiveConfig = nullptr;
static fn_CoreTryGetActiveConfig g_fnCoreTryGetActiveConfig = nullptr;
static fn_CoreSelectConfig g_fnCoreSelectConfig = nullptr;
static fn_CoreSetAtSlot g_fnCoreSetAtSlot = nullptr;
static fn_CoreSignalChanged g_fnCoreSignalChanged = nullptr;
static fn_CoreEventChanged g_fnCoreEventChanged = nullptr;
static std::atomic<bool> g_hookOkAssetLoop{false};
static std::atomic<bool> g_hookOkSimLoop{false};
static std::atomic<bool> g_hookOkStatMult{false};
static std::atomic<bool> g_hookOkBossHud{false};
static std::string g_httpToken;

// Live Plague / Pestilence Level Snapshot & Job Queue
struct PlagueStateSnapshot {
    int32_t escalationLevel = 0;      // RunnableAreaEscalationDirector state + 0x18 (地图显示的爆发规模 1~3)
    int32_t pendingEscalationLevel = 0; // EscalationState + 0x20 (下次爆发预设规模)
    bool escalationActive = false;    // RunnableAreaEscalationDirector.IsActive
    int32_t infectionLevel = 0;       // PlagueSystemStateComponent + 0xBC (献祭强化/感染等级)
    int32_t maxInfectionLevel = 3;    // RunnableAreaConfig.PlagueValueExpPerLevel.Length
    double currentExp = 0.0;          // PlagueSystemStateComponent + 0xA0 (FP)
    bool hasOutbreak = false;         // PlagueSystemStateComponent + 0xC4
    bool anyRunsActive = false;       // RunnableAreaAPI.AreAnyRunsActive
    int32_t globalPlagueLevel = 0;    // Global + 0xB38 (FP >> 16)
    int32_t globalPlagueMin = 0;      // PlagueSystemConfig + 0x20
    int32_t globalPlagueMax = 30;     // PlagueSystemConfig + 0x24
    bool valid = false;
};
struct PlagueLevelJob {
    int32_t setEscalationLevel = -1;  // 1..3 to update active/pending EscalationLevel (world map level!)
    int32_t setInfectionLevel = -1;   // >= 0 to update InfectionLevel (and sync EscalationLevel if not set)
    int32_t setGlobalLevel = -1;      // >= 0 to update GlobalPlagueLevel
    bool done = false;
    bool ok = false;
    std::string message;
};
static std::mutex g_plagueSnapMutex;
static PlagueStateSnapshot g_livePlagueSnap;
static uint64_t g_lastPlagueSnapTick = 0;
static std::mutex g_plagueJobMutex;
static std::condition_variable g_plagueJobCv;
static std::vector<PlagueLevelJob*> g_plagueJobQueue;

static std::vector<std::pair<int32_t, std::string>> g_realmDifficultyLevels;
static std::atomic<int32_t> g_liveRealmDifficulty{-1};
static std::atomic<int32_t> g_liveCanChangeDifficulty{-1};

// Boss & Non-Boss Enemy HP Multiplier (strictly separate, never stacked) + Summoned Tracking
static std::atomic<double> g_bossHpMultiplier{1.0};
static std::atomic<double> g_enemyHpMultiplier{1.0};
static std::atomic<uint64_t> g_bossEnemyTypeMask{0};
static std::atomic<int32_t> g_bossNpcGuidCount{0};
static int64_t g_bossNpcGuidTable[256] = {0};
static std::atomic<uint32_t> g_seenBossRingHead{0};
static std::atomic<uint64_t> g_seenBossRing[64];
static std::atomic<uint32_t> g_seenEnemyRingHead{0};
static std::atomic<uint64_t> g_seenEnemyRing[256];

// ============================================================
// Global State, Paths & Logging
// ============================================================
static volatile double g_multiplier = 20.0;
static char g_gameDir[MAX_PATH] = {0};
static char g_iniPath[MAX_PATH] = {0};
static char g_logPath[MAX_PATH] = {0};
static char g_uiHtmlPath[MAX_PATH] = {0};
static char g_overlayExePath[MAX_PATH] = {0};
static char g_buildsPath[MAX_PATH] = {0};
static CRITICAL_SECTION g_logCs;
static const int TRAINER_HTTP_PORT = 19835;

static std::atomic<void*> g_assetCtx{nullptr};
static std::atomic<uint64_t> g_liveHero{0};
static std::atomic<uint64_t> g_lastVerifiedTick{0};
static std::atomic<bool> g_shutdown{false};
static HANDLE g_overlayProc = nullptr;

// ============================================================
// Input Anti-Passthrough State (Blocks Game Input While Overlay Shown)
// ============================================================
static std::atomic<bool> g_overlayVisible{false};
static std::atomic<uint64_t> g_inputBlockUntilTick{0};
static HWND g_gameHwnd = nullptr;
static WNDPROC g_origGameWndProc = nullptr;

typedef UINT (WINAPI* fn_GetRawInputData)(HRAWINPUT, UINT, LPVOID, PUINT, UINT);
typedef UINT (WINAPI* fn_GetRawInputBuffer)(PRAWINPUT, PUINT, UINT);
typedef SHORT (WINAPI* fn_GetAsyncKeyState)(int);
typedef SHORT (WINAPI* fn_GetKeyState)(int);
typedef BOOL (WINAPI* fn_ClipCursor)(const RECT*);
typedef BOOL (WINAPI* fn_SetCursorPos)(int, int);

static fn_GetRawInputData g_origGetRawInputData = nullptr;
static fn_GetRawInputBuffer g_origGetRawInputBuffer = nullptr;
static fn_GetAsyncKeyState g_origGetAsyncKeyState = nullptr;
static fn_GetKeyState g_origGetKeyState = nullptr;
static fn_ClipCursor g_origClipCursor = nullptr;
static fn_SetCursorPos g_origSetCursorPos = nullptr;

static inline bool ShouldBlockGameInput() {
    if (g_overlayVisible.load(std::memory_order_acquire)) return true;
    uint64_t until = g_inputBlockUntilTick.load(std::memory_order_acquire);
    return (until != 0 && GetTickCount64() < until);
}

static void SetOverlayVisibleState(bool visible) {
    bool prev = g_overlayVisible.exchange(visible, std::memory_order_acq_rel);
    if (visible) {
        g_inputBlockUntilTick.store(0, std::memory_order_release);
        if (g_origClipCursor) g_origClipCursor(nullptr);
        else ClipCursor(nullptr);
    } else if (prev) {
        // 180ms grace window swallows trailing click-up / Esc key-up after closing overlay
        g_inputBlockUntilTick.store(GetTickCount64() + 180, std::memory_order_release);
    }
}

static UINT WINAPI Hook_GetRawInputData(HRAWINPUT hRawInput, UINT uiCommand, LPVOID pData, PUINT pcbSize, UINT cbSizeHeader) {
    UINT ret = g_origGetRawInputData ? g_origGetRawInputData(hRawInput, uiCommand, pData, pcbSize, cbSizeHeader) : (UINT)-1;
    if (ShouldBlockGameInput() && uiCommand == RID_INPUT && pData != nullptr && ret != (UINT)-1 && ret >= sizeof(RAWINPUTHEADER)) {
        RAWINPUT* raw = (RAWINPUT*)pData;
        if (raw->header.dwType == RIM_TYPEMOUSE) {
            raw->data.mouse.usButtonFlags = 0;
            raw->data.mouse.usButtonData = 0;
            raw->data.mouse.ulRawButtons = 0;
            raw->data.mouse.lLastX = 0;
            raw->data.mouse.lLastY = 0;
            return 0;
        }
        if (raw->header.dwType == RIM_TYPEKEYBOARD) {
            raw->data.keyboard.VKey = 0;
            raw->data.keyboard.MakeCode = 0;
            raw->data.keyboard.Message = 0;
            return 0;
        }
    }
    return ret;
}

static UINT WINAPI Hook_GetRawInputBuffer(PRAWINPUT pData, PUINT pcbSize, UINT cbSizeHeader) {
    if (!g_origGetRawInputBuffer) return 0;
    if (ShouldBlockGameInput()) {
        if (pData == nullptr) {
            // Drain nothing on size probe, report 0 buffered events
            if (pcbSize) *pcbSize = 0;
            return 0;
        }
        // Drain OS raw input buffer so clicks made in overlay never replay after closing
        g_origGetRawInputBuffer(pData, pcbSize, cbSizeHeader);
        return 0;
    }
    return g_origGetRawInputBuffer(pData, pcbSize, cbSizeHeader);
}

static SHORT WINAPI Hook_GetAsyncKeyState(int vKey) {
    if (ShouldBlockGameInput()) return 0;
    return g_origGetAsyncKeyState ? g_origGetAsyncKeyState(vKey) : 0;
}

static SHORT WINAPI Hook_GetKeyState(int vKey) {
    if (ShouldBlockGameInput()) return 0;
    return g_origGetKeyState ? g_origGetKeyState(vKey) : 0;
}

static BOOL WINAPI Hook_ClipCursor(const RECT* lpRect) {
    if (ShouldBlockGameInput() && lpRect != nullptr) {
        return TRUE;
    }
    return g_origClipCursor ? g_origClipCursor(lpRect) : TRUE;
}

static BOOL WINAPI Hook_SetCursorPos(int X, int Y) {
    if (ShouldBlockGameInput()) return TRUE;
    return g_origSetCursorPos ? g_origSetCursorPos(X, Y) : TRUE;
}

static LRESULT CALLBACK HookedGameWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (ShouldBlockGameInput()) {
        switch (msg) {
            case WM_INPUT:
                return DefWindowProcW(hwnd, msg, wParam, lParam);
            case WM_LBUTTONDOWN:
            case WM_LBUTTONUP:
            case WM_LBUTTONDBLCLK:
            case WM_RBUTTONDOWN:
            case WM_RBUTTONUP:
            case WM_RBUTTONDBLCLK:
            case WM_MBUTTONDOWN:
            case WM_MBUTTONUP:
            case WM_MBUTTONDBLCLK:
            case WM_XBUTTONDOWN:
            case WM_XBUTTONUP:
            case WM_XBUTTONDBLCLK:
            case WM_MOUSEWHEEL:
            case WM_MOUSEHWHEEL:
            case WM_MOUSEMOVE:
            case WM_NCLBUTTONDOWN:
            case WM_NCRBUTTONDOWN:
            case WM_NCMBUTTONDOWN:
            case WM_KEYDOWN:
            case WM_KEYUP:
            case WM_CHAR:
            case WM_DEADCHAR:
            case WM_SYSKEYDOWN:
            case WM_SYSKEYUP:
            case WM_SYSCHAR:
            case 0x0245: // WM_POINTERUPDATE
            case 0x0246: // WM_POINTERDOWN
            case 0x0247: // WM_POINTERUP
            case 0x024E: // WM_POINTERWHEEL
                return 0;
        }
    }
    return CallWindowProcW(g_origGameWndProc, hwnd, msg, wParam, lParam);
}

static bool PatchIatEntry(HMODULE hMod, const char* targetDll, const char* funcName, void* hookFn, void** outOrig) {
    if (!hMod) return false;
    uintptr_t base = (uintptr_t)hMod;
    auto dos = (IMAGE_DOS_HEADER*)base;
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) return false;
    auto nt = (IMAGE_NT_HEADERS64*)(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) return false;
    auto& dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if (!dir.VirtualAddress || !dir.Size) return false;

    auto imp = (IMAGE_IMPORT_DESCRIPTOR*)(base + dir.VirtualAddress);
    for (; imp->Name != 0; ++imp) {
        const char* dllName = (const char*)(base + imp->Name);
        if (_stricmp(dllName, targetDll) != 0) continue;
        auto ilt = (IMAGE_THUNK_DATA64*)(base + (imp->OriginalFirstThunk ? imp->OriginalFirstThunk : imp->FirstThunk));
        auto iat = (IMAGE_THUNK_DATA64*)(base + imp->FirstThunk);
        for (; ilt->u1.AddressOfData != 0; ++ilt, ++iat) {
            if (ilt->u1.Ordinal & IMAGE_ORDINAL_FLAG64) continue;
            auto ibn = (IMAGE_IMPORT_BY_NAME*)(base + ilt->u1.AddressOfData);
            if (strcmp((const char*)ibn->Name, funcName) == 0) {
                DWORD oldProt = 0;
                if (VirtualProtect(&iat->u1.Function, sizeof(uintptr_t), PAGE_READWRITE, &oldProt)) {
                    if (outOrig && !*outOrig) *outOrig = (void*)(uintptr_t)iat->u1.Function;
                    iat->u1.Function = (uintptr_t)hookFn;
                    VirtualProtect(&iat->u1.Function, sizeof(uintptr_t), oldProt, &oldProt);
                    return true;
                }
            }
        }
    }
    return false;
}

static BOOL CALLBACK FindGameHwndEnum(HWND hwnd, LPARAM) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != GetCurrentProcessId()) return TRUE;
    wchar_t cls[128] = {0};
    GetClassNameW(hwnd, cls, 127);
    if (wcscmp(cls, L"UnityWndClass") == 0) {
        g_gameHwnd = hwnd;
        return FALSE;
    }
    return TRUE;
}

static void EnsureGameWndSubclass() {
    if (g_gameHwnd && IsWindow(g_gameHwnd)) return;
    g_gameHwnd = nullptr;
    EnumWindows(FindGameHwndEnum, 0);
    if (g_gameHwnd) {
        LONG_PTR prev = SetWindowLongPtrW(g_gameHwnd, GWLP_WNDPROC, (LONG_PTR)HookedGameWndProc);
        if (prev && prev != (LONG_PTR)HookedGameWndProc) {
            g_origGameWndProc = (WNDPROC)prev;
            // Log after LogMsg is declared via helper call site
        }
    }
}

static void LogMsg(const char* fmt, ...) {
    EnterCriticalSection(&g_logCs);
    FILE* f = fopen(g_logPath, "a");
    if (f) {
        SYSTEMTIME st;
        GetLocalTime(&st);
        fprintf(f, "[%02d:%02d:%02d] ", st.wHour, st.wMinute, st.wSecond);
        va_list ap;
        va_start(ap, fmt);
        vfprintf(f, fmt, ap);
        va_end(ap);
        fprintf(f, "\n");
        fclose(f);
    }
    LeaveCriticalSection(&g_logCs);
}

static void LoadConfig() {
    char buf[64] = {0};
    GetPrivateProfileStringA("Settings", "InsightMultiplier", "20", buf, sizeof(buf), g_iniPath);
    double v = atof(buf);
    if (v >= 0.1 && v <= 10000.0) g_multiplier = v;
    else g_multiplier = 20.0;

    char hpBuf[64] = {0};
    GetPrivateProfileStringA("Settings", "BossHpMultiplier", "1.0", hpBuf, sizeof(hpBuf), g_iniPath);
    double hv = atof(hpBuf);
    if (hv >= 0.1 && hv <= 100.0) g_bossHpMultiplier.store(hv, std::memory_order_relaxed);
    else g_bossHpMultiplier.store(1.0, std::memory_order_relaxed);

    char enemyHpBuf[64] = {0};
    GetPrivateProfileStringA("Settings", "EnemyHpMultiplier", "1.0", enemyHpBuf, sizeof(enemyHpBuf), g_iniPath);
    double ehv = atof(enemyHpBuf);
    if (ehv >= 0.1 && ehv <= 100.0) g_enemyHpMultiplier.store(ehv, std::memory_order_relaxed);
    else g_enemyHpMultiplier.store(1.0, std::memory_order_relaxed);
}

static void SaveConfig() {
    char buf[64];
    snprintf(buf, sizeof(buf), "%.1f", g_multiplier);
    WritePrivateProfileStringA("Settings", "InsightMultiplier", buf, g_iniPath);
    snprintf(buf, sizeof(buf), "%.2f", g_bossHpMultiplier.load(std::memory_order_relaxed));
    WritePrivateProfileStringA("Settings", "BossHpMultiplier", buf, g_iniPath);
    snprintf(buf, sizeof(buf), "%.2f", g_enemyHpMultiplier.load(std::memory_order_relaxed));
    WritePrivateProfileStringA("Settings", "EnemyHpMultiplier", buf, g_iniPath);
}

// ============================================================
// OSD Toast Overlay (Top-Center Win32 Layered Window)
// ============================================================
static const UINT WM_SHOW_TOAST = WM_APP + 1;
static HWND g_toastHwnd = nullptr;
static CRITICAL_SECTION g_toastCs;
static wchar_t g_toastTitle[160] = L"";
static wchar_t g_toastSub[160] = L"";
static DWORD g_toastHideTick = 0;
static BYTE g_toastAlpha = 0;
static const int TOAST_W = 390;
static const int TOAST_H = 76;

static LRESULT CALLBACK ToastWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_SHOW_TOAST: {
            int screenW = GetSystemMetrics(SM_CXSCREEN);
            int x = (screenW - TOAST_W) / 2;
            int y = 52;
            SetWindowPos(hwnd, HWND_TOPMOST, x, y, TOAST_W, TOAST_H, SWP_NOACTIVATE | SWP_SHOWWINDOW);
            g_toastAlpha = 236;
            SetLayeredWindowAttributes(hwnd, 0, g_toastAlpha, LWA_ALPHA);
            g_toastHideTick = GetTickCount() + 2400;
            InvalidateRect(hwnd, nullptr, TRUE);
            SetTimer(hwnd, 1, 30, nullptr);
            return 0;
        }
        case WM_TIMER: {
            DWORD now = GetTickCount();
            if ((int)(now - g_toastHideTick) >= 0) {
                if (g_toastAlpha > 20) {
                    g_toastAlpha -= 20;
                    SetLayeredWindowAttributes(hwnd, 0, g_toastAlpha, LWA_ALPHA);
                } else {
                    g_toastAlpha = 0;
                    KillTimer(hwnd, 1);
                    ShowWindow(hwnd, SW_HIDE);
                }
            }
            return 0;
        }
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            HBRUSH bgBrush = CreateSolidBrush(RGB(11, 17, 22));
            HPEN outerPen = CreatePen(PS_SOLID, 2, RGB(178, 146, 92));
            HGDIOBJ oldBrush = SelectObject(hdc, bgBrush);
            HGDIOBJ oldPen = SelectObject(hdc, outerPen);
            RoundRect(hdc, 1, 1, TOAST_W - 1, TOAST_H - 1, 8, 8);
            HPEN innerPen = CreatePen(PS_SOLID, 1, RGB(68, 59, 44));
            SelectObject(hdc, innerPen);
            SelectObject(hdc, GetStockObject(NULL_BRUSH));
            RoundRect(hdc, 5, 5, TOAST_W - 5, TOAST_H - 5, 4, 4);
            SelectObject(hdc, oldBrush);
            SelectObject(hdc, oldPen);
            DeleteObject(bgBrush);
            DeleteObject(outerPen);
            DeleteObject(innerPen);

            SetBkMode(hdc, TRANSPARENT);
            wchar_t titleBuf[160], subBuf[160];
            EnterCriticalSection(&g_toastCs);
            wcsncpy(titleBuf, g_toastTitle, 159); titleBuf[159] = 0;
            wcsncpy(subBuf, g_toastSub, 159); subBuf[159] = 0;
            LeaveCriticalSection(&g_toastCs);

            HFONT titleFont = CreateFontW(-20, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_ROMAN, L"Noto Serif SC");
            HFONT subFont = CreateFontW(-13, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Microsoft YaHei UI");

            HGDIOBJ oldFont = SelectObject(hdc, titleFont);
            SetTextColor(hdc, RGB(240, 222, 182));
            RECT rcTitle = {14, 10, TOAST_W - 14, 42};
            DrawTextW(hdc, titleBuf, -1, &rcTitle, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

            SelectObject(hdc, subFont);
            SetTextColor(hdc, RGB(162, 174, 178));
            RECT rcSub = {14, 44, TOAST_W - 14, 68};
            DrawTextW(hdc, subBuf, -1, &rcSub, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

            SelectObject(hdc, oldFont);
            DeleteObject(titleFont);
            DeleteObject(subFont);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_ERASEBKGND: return 1;
        case WM_NCHITTEST: return HTTRANSPARENT;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static DWORD WINAPI ToastUiThread(LPVOID) {
    WNDCLASSEXW wc = {0};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = ToastWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"WickedInsightToastClass";
    RegisterClassExW(&wc);

    int screenW = GetSystemMetrics(SM_CXSCREEN);
    HWND hwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW,
        L"WickedInsightToastClass", L"WickedInsightToast", WS_POPUP,
        (screenW - TOAST_W) / 2, 52, TOAST_W, TOAST_H,
        nullptr, nullptr, wc.hInstance, nullptr);
    if (!hwnd) return 0;

    HRGN rgn = CreateRoundRectRgn(0, 0, TOAST_W + 1, TOAST_H + 1, 16, 16);
    SetWindowRgn(hwnd, rgn, FALSE);
    g_toastHwnd = hwnd;

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return 0;
}

static void ShowToast(const wchar_t* title, const wchar_t* sub) {
    EnterCriticalSection(&g_toastCs);
    wcsncpy(g_toastTitle, title, 159); g_toastTitle[159] = 0;
    wcsncpy(g_toastSub, sub, 159); g_toastSub[159] = 0;
    LeaveCriticalSection(&g_toastCs);
    if (g_toastHwnd) PostMessageW(g_toastHwnd, WM_SHOW_TOAST, 0, 0);
}

static std::wstring Utf8ToWide(const std::string& s) {
    if (s.empty()) return L"";
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0);
    if (n <= 0) return L"";
    std::wstring out(n, 0);
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), &out[0], n);
    return out;
}

static std::string Il2CppStringToUtf8(Il2CppString* str) {
    if (!str) return "";
    // Basic pointer sanity check
    if ((uintptr_t)str < 0x10000) return "";
    int32_t len = str->length;
    if (len <= 0 || len > 8192) return "";
    int n = WideCharToMultiByte(CP_UTF8, 0, (const wchar_t*)str->chars, len, nullptr, 0, nullptr, nullptr);
    if (n <= 0) return "";
    std::string out(n, 0);
    WideCharToMultiByte(CP_UTF8, 0, (const wchar_t*)str->chars, len, &out[0], n, nullptr, nullptr);
    return out;
}

static std::string TrimString(const std::string& s) {
    size_t b = 0;
    while (b < s.size() && (unsigned char)s[b] <= 0x20) ++b;
    size_t e = s.size();
    while (e > b && (unsigned char)s[e - 1] <= 0x20) --e;
    return s.substr(b, e - b);
}

static bool IsPlaceholderLocText(const std::string& s) {
    std::string t = TrimString(s);
    if (t.empty()) return true;
    if (t.rfind("Item name not set", 0) == 0) return true;
    if (t.rfind("No description", 0) == 0) return true;
    if (t == "PLACEHOLDER" || t == "Placeholder" || t == "TODO" || t == "TBD" || t == "MISSING") return true;
    return false;
}

static std::string StripUnityRichText(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    size_t i = 0;
    while (i < s.size()) {
        if (s[i] == '<') {
            size_t close = s.find('>', i + 1);
            if (close != std::string::npos && close - i <= 64) {
                std::string tag = s.substr(i + 1, close - i - 1);
                std::string low = tag;
                for (char& c : low) if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
                bool isRichTag = false;
                if (!low.empty() && (low[0] == '/' ||
                    low.rfind("color", 0) == 0 || low.rfind("style", 0) == 0 ||
                    low.rfind("sprite", 0) == 0 || low.rfind("link", 0) == 0 ||
                    low.rfind("size", 0) == 0 || low.rfind("mark", 0) == 0 ||
                    low.rfind("alpha", 0) == 0 || low.rfind("voffset", 0) == 0 ||
                    low.rfind("cspace", 0) == 0 || low.rfind("align", 0) == 0 ||
                    low == "b" || low == "i" || low == "u" || low == "s" ||
                    low == "nobr" || low == "br" || low == "uppercase" ||
                    low == "lowercase" || low == "smallcaps")) {
                    isRichTag = true;
                }
                if (isRichTag) {
                    if (low == "br") out += " / ";
                    i = close + 1;
                    continue;
                }
            }
        }
        char ch = s[i++];
        if (ch == '\r') continue;
        if (ch == '\n') {
            while (!out.empty() && out.back() == ' ') out.pop_back();
            if (!out.empty() && !(out.size() >= 3 && out.compare(out.size() - 3, 3, " / ") == 0)) {
                out += " / ";
            }
            continue;
        }
        out.push_back(ch);
    }
    return TrimString(out);
}

static std::string ReadLocalizedMessageZh(void* locMsg) {
    if (!locMsg || (uintptr_t)locMsg < 0x10000) return "";
    // LocalizedMessage: +0x60 SimplifiedChinese, +0x58 TraditionalChinese, +0x28 English
    Il2CppString* zh = *(Il2CppString**)((uintptr_t)locMsg + 0x60);
    std::string s = TrimString(Il2CppStringToUtf8(zh));
    if (!IsPlaceholderLocText(s)) return s;
    Il2CppString* tc = *(Il2CppString**)((uintptr_t)locMsg + 0x58);
    s = TrimString(Il2CppStringToUtf8(tc));
    if (!IsPlaceholderLocText(s)) return s;
    Il2CppString* en = *(Il2CppString**)((uintptr_t)locMsg + 0x28);
    s = TrimString(Il2CppStringToUtf8(en));
    return IsPlaceholderLocText(s) ? "" : s;
}

static std::string ReadLocalizedMessageEn(void* locMsg) {
    if (!locMsg || (uintptr_t)locMsg < 0x10000) return "";
    Il2CppString* en = *(Il2CppString**)((uintptr_t)locMsg + 0x28);
    std::string s = TrimString(Il2CppStringToUtf8(en));
    return IsPlaceholderLocText(s) ? "" : s;
}

static std::string JsonEscape(const std::string& s) {
    std::string out;
    out.reserve(s.size() + 16);
    for (unsigned char c : s) {
        switch (c) {
            case '\"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\b': out += "\\b"; break;
            case '\f': out += "\\f"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (c < 0x20) {
                    char buf[8];
                    snprintf(buf, sizeof(buf), "\\u%04x", c);
                    out += buf;
                } else {
                    out.push_back((char)c);
                }
        }
    }
    return out;
}

static std::string BaseNameFromPath(const std::string& path) {
    size_t p = path.find_last_of("/\\");
    std::string s = (p == std::string::npos) ? path : path.substr(p + 1);
    size_t dot = s.find_last_of('.');
    if (dot != std::string::npos) s = s.substr(0, dot);
    return s;
}

// ============================================================
// Catalog Data Structures
// ============================================================
struct ItemRecord {
    int64_t guid = 0;
    void* ptr = nullptr;
    std::string path;
    std::string shortId;
    std::string className;
    std::string category;
    std::string nameZh;
    std::string nameEn;
    std::string descZh;
    std::string flavourZh;

    int32_t filterType = 0;       // SecondaryItemType
    int32_t handType = 0;         // HandType
    int32_t weaponClass = 0;      // WeaponClass
    int32_t damageSchool = 0;     // DamageSchool
    int32_t characterClass = 0;   // CharacterClass
    int32_t armorType = 0;        // Slot: 1=Helm,2=Body,3=Pants,4=Gloves,5=Ring
    int32_t armorMat = 0;         // Quantum.ArmourType: 1=Cloth(布甲),2=Leather(皮甲),3=Mesh(锁甲),4=Plate(板甲)
    int32_t dropLevel = 0;
    int32_t maxStack = 1;
    int32_t baseValue = 0;
    bool canBeDropped = true;
    bool isEquippable = false;
    bool isUnique = false;
    uint8_t uniqueRarity = 0;
    int32_t maxUpgradeLevel = 0;
    int32_t enchantableItemType = 0;
    int64_t enchantableClassBit = 0;
    bool localized = false;

    // For gems: SecondaryItemType -> EnchantmentData guid + resolved concrete slot descriptions
    int32_t gemFamily = 0;
    int32_t gemLevel = 0;
    std::vector<std::pair<int32_t, int64_t>> gemSlotEnchants;
    std::vector<std::pair<int32_t, std::string>> gemSlotDescs;
    // For runes
    bool isCerimRune = false;
    int64_t runeModifierGuid = 0;
    std::vector<int32_t> runeCompatClasses;
    // For uniques
    std::vector<int64_t> uniqueEnchants;
    // Inherent fixed modifiers from EquippableItemData.ItemSetDataRef[] & WeaponStaticData.OffhandBonuses[]
    std::vector<int64_t> setModifierGuids;
    // Evaluated Lv.14 core stats for armor/weapon smart preset ranking
    double statWeight = 0.0;
    double statArmor = 0.0;
    double statPoiseDef = 0.0;
    double statDamage = 0.0;
};

struct SetModifierRecord {
    int64_t modGuid = 0;
    void* modDataPtr = nullptr;
    std::string nameZh;
    std::string descZh;
    std::string descResolved;
    int32_t statType = -1;
    int32_t modType = 0;
    double baseVal = 0.0; // evaluated at level 15 for catalog preview
    bool hasVal = false;
    bool localized = false;
};

struct ClassFactionEntry {
    int32_t classId = 0;
    int32_t factionId = 0;
};

struct EnchantRecord {
    int64_t guid = 0;
    void* ptr = nullptr;
    std::string path;
    std::string shortId;
    std::string nameZh;
    std::string descZh;
    std::string descEn;
    std::string descRange;
    std::string descL0;
    std::string descL5;
    std::string descL10;
    std::string descL10E3;
    int32_t dropLevel = 0;
    int32_t itemTypeMask = 0;     // EnchantableItemType
    int64_t classTypeMask = 0;    // EnchantableClassType
    bool twoHandedDouble = false;
    int32_t groupType = 0;        // EnchantmentGroupType
    int32_t enchType = 0;         // EnchantmentType (0=Blue,1=Purple,2=Tradeoff,3=Gold,4=Trait)
    uint16_t smallRef = 0;        // SmallRefEnchantmentData (+0x58)
    int64_t modifierGuid = 0;
    void* modDataPtr = nullptr;
    int32_t statModType = 0;
    double valMin = 0.0;
    double valMax = 0.0;
    bool hasRange = false;
    bool hasExaltCheck = false;
    bool isExaltable = false;
    bool localized = false;
};

struct StatEnumEntry {
    int32_t value = 0;
    std::string name;
};

struct ClassTraitRecord {
    int64_t guid = 0;
    int64_t modifierGuid = 0;
    void* modDataPtr = nullptr;
    std::string path;
    std::string shortId;
    std::string nameZh;
    std::string descZh;
    int32_t category = 0;
    int32_t classId = 0;
    bool inClassDb = false;
    bool hide = false;
    bool localized = false;
};

struct GemFusionRecord {
    uint32_t familyA = 0;
    uint32_t familyB = 0;
    int64_t modGuid = 0;
    int32_t fusionLevel = 0;
    void* modDataPtr = nullptr;
    std::string nameZh;
    std::string descZh;
    std::string descEn;
    std::string descRange;
    std::string descL0;
    std::string descL5;
    std::string descL10;
    bool localized = false;
};

struct CerimCoreRecord {
    int64_t guid = 0;
    void* modDataPtr = nullptr;
    std::string path;
    std::string shortId;
    std::string nameZh;
    std::string descZh;
    int32_t capacityCost = 1;
    int32_t unlockCost = 0;
    bool hideFromShop = false;
    bool hasUnlockIchor = false;
    bool hasExtraCond = false;
    bool localized = false;
};

static std::mutex g_catalogMutex;
static bool g_catalogScanned = false;
static std::vector<ItemRecord> g_items;
static std::unordered_map<int64_t, size_t> g_itemByGuid;
static std::vector<EnchantRecord> g_enchants;
static std::unordered_map<int64_t, size_t> g_enchantByGuid;
static std::unordered_map<uint16_t, int64_t> g_enchantSmallRefToGuid;
static std::unordered_map<int64_t, uint16_t> g_enchantGuidToSmallRef;
static std::unordered_map<uint16_t, int64_t> g_gemSmallRefToGuid;
static std::unordered_map<uint16_t, int64_t> g_runeSmallRefToGuid;
static std::vector<ClassTraitRecord> g_classTraits;
static std::unordered_map<int64_t, size_t> g_classTraitByGuid;
static std::vector<CerimCoreRecord> g_cerimCores;
static std::unordered_map<int64_t, size_t> g_cerimCoreByGuid;
static std::vector<GemFusionRecord> g_gemFusions;
static std::unordered_map<int64_t, void*> g_allModDataByGuid;
static std::unordered_map<int64_t, int32_t> g_upgradeMaxByGuid;
static std::unordered_map<int64_t, SetModifierRecord> g_setModifiers;
static std::vector<int64_t> g_setModKeys;
static std::vector<ClassFactionEntry> g_classFactions;
static std::vector<StatEnumEntry> g_itemStatTypes;
static std::unordered_map<int32_t, std::string> g_statTypeNames;
static std::unordered_map<int32_t, std::string> g_enemyTypeNames;
static std::unordered_map<uint32_t, std::string> g_gemFamilyNames;

// Boss / NPC Spawner Catalog (discovered live from Frame->InstanceDataStorage)
struct NpcSpawnerRecord {
    int64_t spawnerGuid = 0;
    int64_t npcGuid = 0;
    int64_t entityGuid = 0;
    std::string spawnerPath;
    std::string npcPath;
    std::string entityPath;
    std::string shortId;
    std::string nameZh;
    std::string nameEn;
    std::string variantTag;
    std::string variantDesc;
    int32_t enemyType = 0;
    std::string enemyTypeName;
    bool isBoss = false;
    bool localized = false;
};
struct SummonNpcJob {
    int64_t spawnerGuid = 0;
    int32_t level = 21;
    int32_t count = 1;
    bool done = false;
    bool ok = false;
    std::string message;
    std::vector<uint64_t> spawnedEntities;
};
struct TrackedSummonedBoss {
    uint64_t entity = 0;
    std::string nameZh;
    int32_t level = 21;
    int refreshCountdown = 2;
    bool isBoss = false;
};
struct SummonedBossBarItem {
    uint64_t entity = 0;
    float healthRatio = 1.0f;
    float staggerRatio = 0.0f;
    bool hasStagger = false;
};
struct SummonedBossBarSnapshot {
    int32_t count = 0; // 0..4
    SummonedBossBarItem items[4];
};
static std::mutex g_summonedBarSnapMutex;
static SummonedBossBarSnapshot g_summonedBarSnap;
static std::atomic<int32_t> g_summonedBarCount{0};
struct ClearBossesJob {
    uint64_t targetEntity = 0; // 0 = clear all summoned bosses
    bool done = false;
    bool ok = false;
    int32_t clearedCount = 0;
    int32_t remainingCount = 0;
    std::string message;
};
struct BossHpRefreshJob {
    double newMultiplier = 1.0;
    bool isEnemyScope = false; // false = Boss HP multiplier, true = Non-Boss Enemy HP multiplier
    bool done = false;
    bool ok = false;
    int32_t updatedCount = 0;
    std::string message;
};
static std::mutex g_npcCatalogMutex;
static std::vector<NpcSpawnerRecord> g_spawnerNpcs;
static std::unordered_map<int64_t, size_t> g_spawnerNpcByGuid;
static void* g_lastSpawnerIdsPtr = nullptr;
static int32_t g_lastSpawnerCount = -1;
static size_t g_warmNpcIdx = 0;
static std::mutex g_summonNpcMutex;
static std::condition_variable g_summonNpcCv;
static std::vector<SummonNpcJob*> g_summonNpcQueue;
static std::mutex g_summonedBossMutex;
static std::vector<TrackedSummonedBoss> g_summonedBosses;
static std::atomic<int32_t> g_liveSummonedCount{0};
static uint64_t g_lastSummonedPruneTick = 0;
static std::mutex g_clearBossMutex;
static std::condition_variable g_clearBossCv;
static std::vector<ClearBossesJob*> g_clearBossQueue;
static std::mutex g_bossHpRefreshMutex;
static std::condition_variable g_bossHpRefreshCv;
static std::vector<BossHpRefreshJob*> g_bossHpRefreshQueue;
static size_t g_warmItemIdx = 0;
static size_t g_warmEnchIdx = 0;
static size_t g_warmSetModIdx = 0;
static size_t g_warmTraitIdx = 0;
static size_t g_warmCoreIdx = 0;
static size_t g_warmFusionIdx = 0;
static std::atomic<int> g_localizedDone{0};
static std::atomic<int> g_localizedTotal{0};

// On-demand stat query (runs on Unity main thread)
struct StatQueryJob {
    int64_t itemGuid = 0;
    int32_t upgradeLevel = 0;
    bool done = false;
    std::string jsonResult;
};
static std::mutex g_statJobMutex;
static std::condition_variable g_statJobCv;
static StatQueryJob* g_pendingStatJob = nullptr;

// Spawn job (runs on Quantum Simulation Main Thread!)
struct CustomEnchSpec {
    int64_t guid = 0;
    int32_t qualityPct = 100; // 0..100 -> mapped to legal roll level
    int32_t exaltStacks = 0;  // 0..3
};
struct SpawnJob {
    int64_t itemGuid = 0;
    int32_t count = 1;
    std::string mode = "drop"; // "drop" | "inventory"
    bool customize = false;
    int32_t upgradeLevel = 0;
    int32_t rarity = 0; // 0=White,1=Blue,2=Purple,3=Gold
    int64_t traitGuid = 0; // optional Facet / Trait (EnchantmentType=4)
    int32_t gemSlotCount = 0; // 0 = auto, 1..4 = explicit gem socket count
    int32_t fusionLinks = -1; // -1 = auto, 0..2 = fusion link count (unique auto-links when slots >= 2)
    std::vector<CustomEnchSpec> enchants;
    std::vector<int64_t> gems; // up to 4
    std::vector<int64_t> weaponRunes; // optional cloned weapon runes (up to 8)

    bool done = false;
    bool ok = false;
    std::string message;
    uint64_t itemRef = 0;
    uint64_t pickupRef = 0;
};
static std::mutex g_spawnMutex;
static std::condition_variable g_spawnCv;
static std::vector<SpawnJob*> g_spawnQueue;

// ============================================================
// Helper: Class Hierarchy & Category Classification
// ============================================================
static bool IsSubclassOf(const Il2CppClass* klass, const char* ancName) {
    const Il2CppClass* cur = klass;
    for (int i = 0; cur && i < 12; ++i) {
        const char* n = g_il2cpp.class_get_name(cur);
        if (n && strcmp(n, ancName) == 0) return true;
        cur = g_il2cpp.class_get_parent(cur);
    }
    return false;
}

static int32_t DeriveEnchantableItemType(const ItemRecord& it) {
    // Matches Quantum.EnchantableItemType flags
    if (it.className == "WeaponStaticData") {
        // Check weaponClass / filterType
        if (it.weaponClass == 20 || it.weaponClass == 21 || it.weaponClass == 30 || it.weaponClass == 37 || it.filterType == 5)
            return 4; // Bow
        if (it.weaponClass == 38 || it.weaponClass == 39 || it.weaponClass == 40 || it.handType == 3 || it.filterType == 7)
            return 256; // Shield
        if (it.filterType == 23 || it.handType == 6) return 512; // Quiver
        if (it.weaponClass == 31 || it.filterType == 9) return 1024; // Orb
        if (it.weaponClass == 36) return 2048; // Pipe
        if (it.weaponClass == 35) return 4096; // Tome
        return 2; // Weapon
    }
    if (it.className == "BodyData" || it.className == "BodyStaticData" || it.filterType == 10) return 8; // Body
    if (it.className == "HelmData" || it.className == "HelmStaticData" || it.filterType == 11) return 16; // Helm
    if (it.className == "PantsData" || it.className == "PantsStaticData" || it.filterType == 12) return 32; // Pants
    if (it.className == "GlovesData" || it.className == "GlovesStaticData" || it.filterType == 13) return 64; // Gloves
    if (it.className == "RingsData" || it.className == "RingsStaticData" || it.filterType == 14) return 128; // Ring
    if (it.className == "WateringCanToolItemData") return 131072; // WateringCan
    if (it.className == "FarmPlotToolItemData" || it.className == "ToolItemData" || it.className == "GenericToolItemData") {
        return 1040384; // Tools mask
    }
    return 0;
}

static std::string ClassifyItemCategory(const ItemRecord& it) {
    if (it.className == "WeaponStaticData") return "weapon";
    if (it.className == "HelmData" || it.className == "HelmStaticData" ||
        it.className == "BodyData" || it.className == "BodyStaticData" ||
        it.className == "PantsData" || it.className == "PantsStaticData" ||
        it.className == "GlovesData" || it.className == "GlovesStaticData" ||
        it.className == "ArmourStaticData") return "armor";
    if (it.className == "RingsData" || it.className == "RingsStaticData" || it.filterType == 14 || it.filterType == 15) return "ring";
    if (it.className == "EnchantGemItemData") return "gem";
    if (it.className == "HeroRuneData") return "rune";
    if (it.className == "FoodItemData" || it.className == "QuickItemData" ||
        it.className == "QuickItemDataBase" || it.className == "ThrowableItemData" ||
        it.className == "PlagueCureItemData" || it.className == "EquipmentManipulationItemData") return "consumable";
    if (it.className == "RecipeItemData") return "recipe";
    if (it.className == "ToolItemData" || it.className == "GenericToolItemData" ||
        it.className == "FarmPlotToolItemData" || it.className == "WateringCanToolItemData") return "tool";
    if (it.className == "HouseInventoryItemData") return "housing";
    if (it.className == "GenericItemData" || it.className == "FishItemData" ||
        it.className == "FuelItemData" || it.className == "FertilizerItemData" ||
        it.className == "SeedItemData") return "resource";
    return "misc";
}

static int32_t ReadArmourMaterialFromObject(void* obj) {
    if (!obj || (uintptr_t)obj < 0x10000 || !g_il2cpp.object_get_class || !g_il2cpp.class_get_fields || !g_il2cpp.field_get_offset || !g_il2cpp.field_get_type) {
        return 0;
    }
    struct ArmourMatAccessor {
        bool valid = false;
        bool nested = false;
        bool nestedIsValueType = false;
        size_t off1 = 0;
        size_t off2 = 0;
    };
    static std::unordered_map<const Il2CppClass*, ArmourMatAccessor> s_cache;

    const Il2CppClass* rootKlass = g_il2cpp.object_get_class(obj);
    if (!rootKlass) return 0;

    auto cit = s_cache.find(rootKlass);
    ArmourMatAccessor acc;
    if (cit != s_cache.end()) {
        acc = cit->second;
    } else {
        const Il2CppClass* k = rootKlass;
        for (int up = 0; k && up < 10 && !acc.valid; ++up) {
            void* iter = nullptr;
            while (auto f = g_il2cpp.class_get_fields(k, &iter)) {
                if (g_il2cpp.field_get_flags(f) & 0x10) continue; // static
                const char* fn = g_il2cpp.field_get_name(f);
                const Il2CppType* ft = g_il2cpp.field_get_type(f);
                char* tn = ft ? g_il2cpp.type_get_name(ft) : nullptr;
                bool isDirect = (fn && (strcmp(fn, "ArmourType") == 0 || strcmp(fn, "ArmorType") == 0)) ||
                                (tn && (strstr(tn, "ArmourType") != nullptr));
                if (isDirect) {
                    acc.valid = true;
                    acc.nested = false;
                    acc.off1 = g_il2cpp.field_get_offset(f);
                    if (tn) g_il2cpp.il2cpp_free(tn);
                    break;
                }
                if (ft && g_il2cpp.class_from_type && g_il2cpp.class_is_valuetype && tn &&
                    strstr(tn, "System.") == nullptr && strstr(tn, "UnityEngine.") == nullptr &&
                    strstr(tn, "LocalizedMessage") == nullptr && strstr(tn, "[]") == nullptr) {
                    const Il2CppClass* subK = g_il2cpp.class_from_type(ft);
                    if (subK) {
                        void* iter2 = nullptr;
                        while (auto f2 = g_il2cpp.class_get_fields(subK, &iter2)) {
                            if (g_il2cpp.field_get_flags(f2) & 0x10) continue;
                            const char* fn2 = g_il2cpp.field_get_name(f2);
                            if (fn2 && (strcmp(fn2, "ArmourType") == 0 || strcmp(fn2, "ArmorType") == 0)) {
                                acc.valid = true;
                                acc.nested = true;
                                acc.nestedIsValueType = g_il2cpp.class_is_valuetype(subK);
                                acc.off1 = g_il2cpp.field_get_offset(f);
                                acc.off2 = g_il2cpp.field_get_offset(f2);
                                break;
                            }
                        }
                    }
                }
                if (tn) g_il2cpp.il2cpp_free(tn);
                if (acc.valid) break;
            }
            k = g_il2cpp.class_get_parent(k);
        }
        s_cache[rootKlass] = acc;
    }

    if (!acc.valid) return 0;
    int32_t v = 0;
    if (!acc.nested) {
        v = *(int32_t*)((uintptr_t)obj + acc.off1);
    } else if (acc.nestedIsValueType) {
        size_t inner = (acc.off2 >= 0x10) ? (acc.off2 - 0x10) : acc.off2;
        v = *(int32_t*)((uintptr_t)obj + acc.off1 + inner);
    } else {
        void* sub = *(void**)((uintptr_t)obj + acc.off1);
        if (!sub || (uintptr_t)sub < 0x10000) return 0;
        v = *(int32_t*)((uintptr_t)sub + acc.off2);
    }
    return (v >= 1 && v <= 4) ? v : 0;
}

static int32_t InferArmourMaterialFallback(const ItemRecord& it) {
    if (it.armorMat >= 1 && it.armorMat <= 4) return it.armorMat;
    std::string combined = it.path + " " + it.shortId + " " + it.nameEn + " " + it.nameZh;
    std::string low = combined;
    for (char& ch : low) { if (ch >= 'A' && ch <= 'Z') ch = (char)(ch - 'A' + 'a'); }
    if (low.find("cloth") != std::string::npos || combined.find("布甲") != std::string::npos) return 1;
    if (low.find("leather") != std::string::npos || combined.find("皮甲") != std::string::npos) return 2;
    if (low.find("mesh") != std::string::npos || low.find("chain") != std::string::npos || low.find("mail") != std::string::npos || combined.find("锁甲") != std::string::npos) return 3;
    if (low.find("plate") != std::string::npos || combined.find("板甲") != std::string::npos) return 4;
    if (it.statPoiseDef > 0.0 || it.statWeight > 0.0) {
        if (it.statPoiseDef >= 6.0) return 4;
        if (it.statPoiseDef >= 3.0) return 3;
        if (it.statPoiseDef >= 1.5) return 2;
        return 1;
    }
    return 0;
}

static const Il2CppClass* FindClass(const char* targetNs, const char* targetClass);

// ============================================================
// Catalog Scan & Progressive Chinese Localization (Unity Main Thread)
// ============================================================
static void ScanAllAssetsOnMainThread(void* assetCtx) {
    if (!assetCtx || g_catalogScanned) return;
    Il2CppListHeader* allAssets = *(Il2CppListHeader**)((uintptr_t)assetCtx + 0x10);
    if (!allAssets || !allAssets->items || allAssets->size <= 0) return;

    int32_t count = allAssets->size;
    if (count > 200000) return;
    void** arr = (void**)((uintptr_t)allAssets->items + 0x20);

    // Resolve AttributeCoreMeta field offsets dynamically (verified PTR: CapacityCost=+0x14, UnlockCurrencyCosts=+0x28, HideFromShop=+0x2C, UnlockIchorItem=+0x30, ExtraConditions=+0x38)
    size_t coreCostOff = 0x14;
    size_t coreUnlockCostOff = 0x28;
    size_t coreHideOff = 0x2C;
    size_t coreIchorOff = 0x30;
    size_t coreExtraCondOff = 0x38;
    if (const Il2CppClass* acmKlass = FindClass("Quantum", "AttributeCoreMeta")) {
        void* fiter = nullptr;
        std::string acmDump;
        while (auto f = g_il2cpp.class_get_fields(acmKlass, &fiter)) {
            if (g_il2cpp.field_get_flags(f) & 0x10) continue;
            const char* fn = g_il2cpp.field_get_name(f);
            size_t fo = g_il2cpp.field_get_offset(f);
            if (!fn) continue;
            char fb[64];
            snprintf(fb, sizeof(fb), "%s=0x%zX ", fn, fo);
            if (acmDump.size() < 240) acmDump += fb;
            if (strcmp(fn, "CapacityCost") == 0) coreCostOff = fo;
            else if (strcmp(fn, "UnlockCurrencyCosts") == 0) coreUnlockCostOff = fo;
            else if (strcmp(fn, "HideFromShop") == 0) coreHideOff = fo;
            else if (strcmp(fn, "UnlockIchorItem") == 0) coreIchorOff = fo;
            else if (strstr(fn, "ExtraCondition") != nullptr || strstr(fn, "extraCondition") != nullptr) coreExtraCondOff = fo;
        }
        LogMsg("AttributeCoreMeta fields: %s", acmDump.c_str());
    }

    std::vector<ItemRecord> items;
    std::vector<EnchantRecord> enchants;
    std::vector<ClassTraitRecord> classTraits;
    std::vector<CerimCoreRecord> cerimCores;
    std::unordered_map<uint16_t, int64_t> enchSmallRef;
    std::unordered_map<int64_t, uint16_t> enchGuidToSmallRef;
    std::unordered_map<uint16_t, int64_t> gemSmallRef;
    std::unordered_map<uint16_t, int64_t> runeSmallRef;
    std::unordered_map<int64_t, int32_t> upgradeMax;
    std::unordered_map<int64_t, int64_t> itemSetToMod;
    std::unordered_map<int64_t, void*> modDataByGuid;
    std::unordered_map<int64_t, int32_t> classGuidToClassId;
    std::vector<ClassFactionEntry> classFactions;
    std::vector<GemFusionRecord> gemFusions;
    void* gemFusionListObj = nullptr;
    bool capBetaLevel30 = true;

    // Pass 1: collect ItemUpgradeTemplateData, LootConfigData, ItemSetData, ModifierData, CharacterClassData, GemFusions
    std::unordered_map<const Il2CppClass*, int32_t> gemFusionsFieldCache;
    for (int32_t i = 0; i < count; ++i) {
        void* obj = arr[i];
        if (!obj) continue;
        const Il2CppClass* klass = g_il2cpp.object_get_class(obj);
        if (!klass) continue;
        const char* cname = g_il2cpp.class_get_name(klass);
        if (!cname) continue;
        if (!gemFusionListObj) {
            auto gfit = gemFusionsFieldCache.find(klass);
            int32_t gfOff = -1;
            if (gfit != gemFusionsFieldCache.end()) {
                gfOff = gfit->second;
            } else {
                void* fiter = nullptr;
                while (auto f = g_il2cpp.class_get_fields(klass, &fiter)) {
                    if (g_il2cpp.field_get_flags(f) & 0x10) continue;
                    const char* fn = g_il2cpp.field_get_name(f);
                    if (fn && strcmp(fn, "GemFusions") == 0) {
                        gfOff = (int32_t)g_il2cpp.field_get_offset(f);
                        break;
                    }
                }
                gemFusionsFieldCache[klass] = gfOff;
            }
            if (gfOff >= 0) {
                void* cand = *(void**)((uintptr_t)obj + (size_t)gfOff);
                if (cand && (uintptr_t)cand > 0x10000) gemFusionListObj = cand;
            }
        }
        if (strcmp(cname, "ItemUpgradeTemplateData") == 0) {
            int64_t guid = *(int64_t*)((uintptr_t)obj + 0x18);
            Il2CppArrayHeader* levels = *(Il2CppArrayHeader**)((uintptr_t)obj + 0x20);
            int32_t maxLvl = (levels && levels->max_length <= 64) ? (int32_t)levels->max_length : 0;
            upgradeMax[guid] = maxLvl;
        } else if (strcmp(cname, "LootConfigData") == 0) {
            capBetaLevel30 = (*(uint8_t*)((uintptr_t)obj + 0x20) != 0);
        } else if (strcmp(cname, "ItemSetData") == 0) {
            int64_t setGuid = *(int64_t*)((uintptr_t)obj + 0x18);
            int64_t modGuid = *(int64_t*)((uintptr_t)obj + 0x20);
            if (setGuid != 0 && modGuid != 0) itemSetToMod[setGuid] = modGuid;
        } else if (strcmp(cname, "ModifierData") == 0) {
            int64_t modGuid = *(int64_t*)((uintptr_t)obj + 0x18);
            if (modGuid != 0) {
                modDataByGuid[modGuid] = obj;
                // Detect Cerim Cores via ModifierData.Meta (+0x38 List<ModifierMeta>) containing AttributeCoreMeta
                Il2CppListHeader* metaList = *(Il2CppListHeader**)((uintptr_t)obj + 0x38);
                if (metaList && (uintptr_t)metaList > 0x10000 && metaList->items && (uintptr_t)metaList->items > 0x10000 &&
                    metaList->size > 0 && metaList->size <= 16) {
                    void** metaArr = (void**)((uintptr_t)metaList->items + 0x20);
                    for (int32_t m = 0; m < metaList->size; ++m) {
                        void* mobj = metaArr[m];
                        if (!mobj || (uintptr_t)mobj < 0x10000) continue;
                        const Il2CppClass* mk = g_il2cpp.object_get_class(mobj);
                        const char* mcn = mk ? g_il2cpp.class_get_name(mk) : nullptr;
                        if (mcn && strcmp(mcn, "AttributeCoreMeta") == 0) {
                            int32_t cost = *(int32_t*)((uintptr_t)mobj + coreCostOff);
                            if (cost < 1 || cost > 10) cost = 1;
                            int32_t unlockCost = *(int32_t*)((uintptr_t)mobj + coreUnlockCostOff);
                            bool hideShop = (*(uint8_t*)((uintptr_t)mobj + coreHideOff)) != 0;
                            int64_t ichorGuid = *(int64_t*)((uintptr_t)mobj + coreIchorOff);
                            Il2CppListHeader* extraList = *(Il2CppListHeader**)((uintptr_t)mobj + coreExtraCondOff);
                            bool hasExtra = (extraList && (uintptr_t)extraList > 0x10000 && extraList->size > 0 && extraList->size <= 64);
                            std::string mpath = Il2CppStringToUtf8(*(Il2CppString**)((uintptr_t)obj + 0x10));
                            CerimCoreRecord cr;
                            cr.guid = modGuid;
                            cr.modDataPtr = obj;
                            cr.path = mpath;
                            cr.shortId = BaseNameFromPath(mpath);
                            cr.nameZh = cr.shortId;
                            cr.capacityCost = cost;
                            cr.unlockCost = unlockCost;
                            cr.hideFromShop = hideShop;
                            cr.hasUnlockIchor = (ichorGuid != 0);
                            cr.hasExtraCond = hasExtra;
                            cerimCores.push_back(std::move(cr));
                            break;
                        }
                    }
                }
            }
        } else if (strcmp(cname, "CharacterClassData") == 0) {
            int64_t cguid = *(int64_t*)((uintptr_t)obj + 0x18);
            ClassFactionEntry cfe;
            cfe.classId = *(int32_t*)((uintptr_t)obj + 0x20);
            cfe.factionId = (int32_t)(*(uint8_t*)((uintptr_t)obj + 0x24));
            if (cfe.classId > 0) {
                classFactions.push_back(cfe);
                if (cguid != 0) classGuidToClassId[cguid] = cfe.classId;
            }
        }
    }
    // Extract GemFusions table (PTR 37072: EnchantmentsConfig::GemFusions shifted to +0x78, 24-byte struct!)
    if (!gemFusionListObj && g_fnGetEnchantmentsConfig) {
        void* enchCfg = g_fnGetEnchantmentsConfig(assetCtx, nullptr);
        if (enchCfg && (uintptr_t)enchCfg > 0x10000) {
            void* cand = *(void**)((uintptr_t)enchCfg + 0x78);
            if (cand && (uintptr_t)cand > 0x10000) gemFusionListObj = cand;
        }
    }
    if (gemFusionListObj && (uintptr_t)gemFusionListObj > 0x10000) {
        Il2CppListHeader* flist = *(Il2CppListHeader**)((uintptr_t)gemFusionListObj + 0x10);
        if (flist && (uintptr_t)flist > 0x10000 && flist->items && (uintptr_t)flist->items > 0x10000 &&
            flist->size > 0 && flist->size <= 1024) {
            uint8_t* rawArr = (uint8_t*)((uintptr_t)flist->items + 0x20);
            for (int32_t k = 0; k < flist->size; ++k) {
                uint8_t* elem = rawArr + (size_t)k * 24;
                uint32_t famA = *(uint32_t*)(elem + 0x00);
                uint32_t famB = *(uint32_t*)(elem + 0x04);
                int64_t modGuid = *(int64_t*)(elem + 0x08);
                int32_t fusionLvl = *(int32_t*)(elem + 0x10);
                if (famA == 0 || famB == 0 || modGuid == 0) continue;
                GemFusionRecord gf;
                gf.familyA = famA;
                gf.familyB = famB;
                gf.modGuid = modGuid;
                gf.fusionLevel = (fusionLvl >= 0 && fusionLvl <= 20) ? fusionLvl : 0;
                auto mpit = modDataByGuid.find(modGuid);
                if (mpit != modDataByGuid.end()) gf.modDataPtr = mpit->second;
                gemFusions.push_back(std::move(gf));
            }
        }
    }
    if (capBetaLevel30) {
        for (auto& kv : upgradeMax) {
            if (kv.second > 30) kv.second = 30;
        }
    }

    std::unordered_map<int64_t, SetModifierRecord> setMods;

    // Pass 2: collect HeroItemData subclasses and EnchantmentData
    for (int32_t i = 0; i < count; ++i) {
        void* obj = arr[i];
        if (!obj) continue;
        const Il2CppClass* klass = g_il2cpp.object_get_class(obj);
        if (!klass) continue;
        const char* cname = g_il2cpp.class_get_name(klass);
        if (!cname) continue;

        if (strcmp(cname, "CharacterClassTraitData") == 0) {
            ClassTraitRecord tr;
            tr.guid = *(int64_t*)((uintptr_t)obj + 0x18);
            tr.path = Il2CppStringToUtf8(*(Il2CppString**)((uintptr_t)obj + 0x10));
            tr.shortId = BaseNameFromPath(tr.path);
            tr.modifierGuid = *(int64_t*)((uintptr_t)obj + 0x20);
            tr.category = *(int32_t*)((uintptr_t)obj + 0x28);
            tr.hide = *(uint8_t*)((uintptr_t)obj + 0x30) != 0;
            auto mpit = modDataByGuid.find(tr.modifierGuid);
            if (mpit != modDataByGuid.end()) tr.modDataPtr = mpit->second;
            tr.nameZh = tr.shortId;
            if (tr.guid != 0) {
                if (g_fnClassTryFindTraitParents) {
                    int64_t foundClassGuid = 0;
                    int32_t foundIdx = -1;
                    if (g_fnClassTryFindTraitParents(assetCtx, tr.guid, &foundClassGuid, &foundIdx, nullptr) != 0 && foundIdx >= 0) {
                        tr.inClassDb = true;
                        auto cit = classGuidToClassId.find(foundClassGuid);
                        if (cit != classGuidToClassId.end()) tr.classId = cit->second;
                    }
                } else {
                    tr.inClassDb = true;
                }
                classTraits.push_back(std::move(tr));
            }
            continue;
        }

        if (strcmp(cname, "EnchantmentData") == 0) {
            EnchantRecord er;
            er.ptr = obj;
            er.guid = *(int64_t*)((uintptr_t)obj + 0x18);
            er.path = Il2CppStringToUtf8(*(Il2CppString**)((uintptr_t)obj + 0x10));
            er.shortId = BaseNameFromPath(er.path);
            er.dropLevel = *(int32_t*)((uintptr_t)obj + 0x20);
            er.itemTypeMask = *(int32_t*)((uintptr_t)obj + 0x30);
            er.classTypeMask = *(int64_t*)((uintptr_t)obj + 0x38);
            er.twoHandedDouble = *(uint8_t*)((uintptr_t)obj + 0x40) != 0;
            er.groupType = *(int32_t*)((uintptr_t)obj + 0x44);
            er.enchType = *(int32_t*)((uintptr_t)obj + 0x48);
            er.modifierGuid = *(int64_t*)((uintptr_t)obj + 0x50);
            uint16_t sref = *(uint16_t*)((uintptr_t)obj + 0x58);
            er.smallRef = sref;
            if (sref != 0 && er.guid != 0) {
                enchSmallRef[sref] = er.guid;
                enchGuidToSmallRef[er.guid] = sref;
            }
            auto mpit = modDataByGuid.find(er.modifierGuid);
            if (mpit != modDataByGuid.end()) er.modDataPtr = mpit->second;
            er.nameZh = er.shortId;
            enchants.push_back(std::move(er));
            continue;
        }

        if (IsSubclassOf(klass, "HeroItemData")) {
            ItemRecord it;
            it.ptr = obj;
            it.guid = *(int64_t*)((uintptr_t)obj + 0x18);
            it.path = Il2CppStringToUtf8(*(Il2CppString**)((uintptr_t)obj + 0x10));
            it.shortId = BaseNameFromPath(it.path);
            it.className = cname;
            it.nameZh = it.shortId;

            it.dropLevel = *(int32_t*)((uintptr_t)obj + 0x64);
            it.maxStack = *(int32_t*)((uintptr_t)obj + 0x80);
            if (it.maxStack < 1) it.maxStack = 1;
            it.canBeDropped = *(uint8_t*)((uintptr_t)obj + 0x88) != 0;
            it.baseValue = *(int32_t*)((uintptr_t)obj + 0x8C);

            // UniqueItemConfig at +0xB0: +0x00 IsUnique, +0x01 UniqueRarity, +0x08 UniqueEnchantments*
            it.isUnique = *(uint8_t*)((uintptr_t)obj + 0xB0) != 0;
            it.uniqueRarity = *(uint8_t*)((uintptr_t)obj + 0xB1);
            void* ulist = *(void**)((uintptr_t)obj + 0xB8);
            if (ulist) {
                Il2CppListHeader* inner = *(Il2CppListHeader**)((uintptr_t)ulist + 0x10);
                if (inner && inner->items && inner->size > 0 && inner->size <= 16) {
                    void** entries = (void**)((uintptr_t)inner->items + 0x20);
                    for (int32_t k = 0; k < inner->size; ++k) {
                        if (entries[k] && (uintptr_t)entries[k] > 0x10000) {
                            int64_t eg = *(int64_t*)((uintptr_t)entries[k] + 0x10);
                            if (eg != 0) it.uniqueEnchants.push_back(eg);
                        }
                    }
                }
            }

            it.handType = *(int32_t*)((uintptr_t)obj + 0xC0);
            int64_t upgGuid = *(int64_t*)((uintptr_t)obj + 0xC8);
            auto uit = upgradeMax.find(upgGuid);
            if (uit != upgradeMax.end()) it.maxUpgradeLevel = uit->second;
            it.filterType = *(int32_t*)((uintptr_t)obj + 0x100);

            it.isEquippable = IsSubclassOf(klass, "EquippableItemData");
            if (it.isEquippable) {
                // EquippableItemData + 0x108: AssetRefItemSetData[] ItemSetDataRef
                Il2CppArrayHeader* setArr = *(Il2CppArrayHeader**)((uintptr_t)obj + 0x108);
                if (setArr && setArr->max_length > 0 && setArr->max_length <= 16) {
                    int64_t* sguids = (int64_t*)((uintptr_t)setArr + 0x20);
                    for (size_t k = 0; k < setArr->max_length; ++k) {
                        auto mit = itemSetToMod.find(sguids[k]);
                        if (mit != itemSetToMod.end()) {
                            int64_t mg = mit->second;
                            it.setModifierGuids.push_back(mg);
                            if (setMods.find(mg) == setMods.end()) {
                                SetModifierRecord smr;
                                smr.modGuid = mg;
                                auto mpit = modDataByGuid.find(mg);
                                if (mpit != modDataByGuid.end()) smr.modDataPtr = mpit->second;
                                setMods[mg] = std::move(smr);
                            }
                        }
                    }
                }
            }
            if (strcmp(cname, "WeaponStaticData") == 0) {
                it.damageSchool = *(int32_t*)((uintptr_t)obj + 0x130);
                it.characterClass = *(int32_t*)((uintptr_t)obj + 0x134);
                it.weaponClass = *(int32_t*)((uintptr_t)obj + 0x138);
                // WeaponStaticData + 0x168: AssetRefModifierData[] OffhandBonuses
                Il2CppArrayHeader* offArr = *(Il2CppArrayHeader**)((uintptr_t)obj + 0x168);
                if (offArr && offArr->max_length > 0 && offArr->max_length <= 8) {
                    int64_t* mguids = (int64_t*)((uintptr_t)offArr + 0x20);
                    for (size_t k = 0; k < offArr->max_length; ++k) {
                        int64_t mg = mguids[k];
                        if (mg == 0) continue;
                        it.setModifierGuids.push_back(mg);
                        if (setMods.find(mg) == setMods.end()) {
                            SetModifierRecord smr;
                            smr.modGuid = mg;
                            auto mpit = modDataByGuid.find(mg);
                            if (mpit != modDataByGuid.end()) smr.modDataPtr = mpit->second;
                            setMods[mg] = std::move(smr);
                        }
                    }
                }
            } else if (IsSubclassOf(klass, "ArmourStaticData")) {
                it.characterClass = *(int32_t*)((uintptr_t)obj + 0x118);
                it.armorMat = ReadArmourMaterialFromObject(obj);
                if (strcmp(cname, "HelmData") == 0 || strcmp(cname, "HelmStaticData") == 0) it.armorType = 1;
                else if (strcmp(cname, "BodyData") == 0 || strcmp(cname, "BodyStaticData") == 0) it.armorType = 2;
                else if (strcmp(cname, "PantsData") == 0 || strcmp(cname, "PantsStaticData") == 0) it.armorType = 3;
                else if (strcmp(cname, "GlovesData") == 0 || strcmp(cname, "GlovesStaticData") == 0) it.armorType = 4;
                else if (strcmp(cname, "RingsData") == 0 || strcmp(cname, "RingsStaticData") == 0) it.armorType = 5;
            } else if (strcmp(cname, "EnchantGemItemData") == 0 && g_fnGetEnchantForItemType) {
                it.gemFamily = *(int32_t*)((uintptr_t)obj + 0x108);
                it.gemLevel = (it.dropLevel + 1) / 4;
                if (it.gemLevel < 0) it.gemLevel = 0;
                uint16_t gsref = *(uint16_t*)((uintptr_t)obj + 0x118);
                if (gsref != 0 && it.guid != 0) gemSmallRef[gsref] = it.guid;
                static const int32_t slotTypes[] = {3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 23};
                for (int32_t st : slotTypes) {
                    int64_t eg = g_fnGetEnchantForItemType(obj, st, nullptr);
                    if (eg != 0) it.gemSlotEnchants.push_back({st, eg});
                }
            } else if (strcmp(cname, "HeroRuneData") == 0) {
                it.isCerimRune = *(uint8_t*)((uintptr_t)obj + 0x108) != 0;
                Il2CppArrayHeader* compat = *(Il2CppArrayHeader**)((uintptr_t)obj + 0x110);
                if (compat && compat->max_length <= 64) {
                    int32_t* cls = (int32_t*)((uintptr_t)compat + 0x20);
                    for (size_t k = 0; k < compat->max_length; ++k) it.runeCompatClasses.push_back(cls[k]);
                }
                it.runeModifierGuid = *(int64_t*)((uintptr_t)obj + 0x130);
                uint16_t rsref = *(uint16_t*)((uintptr_t)obj + 0x138);
                if (rsref != 0 && it.guid != 0) runeSmallRef[rsref] = it.guid;
            }

            it.category = ClassifyItemCategory(it);
            it.enchantableItemType = DeriveEnchantableItemType(it);
            if (it.characterClass > 0 && it.characterClass < 62) {
                it.enchantableClassBit = (1LL << it.characterClass);
            }
            if (it.category == "armor" && it.armorType >= 1 && it.armorType <= 4 && g_fnGetCoreStat) {
                int32_t evalLvl = (it.maxUpgradeLevel > 0) ? (it.maxUpgradeLevel < 14 ? it.maxUpgradeLevel : 14) : 0;
                it.statWeight = (double)g_fnGetCoreStat(assetCtx, obj, 0 /*Weight*/, evalLvl, 0, 0x8000, 0, nullptr) / 65536.0;
                it.statArmor = (double)g_fnGetCoreStat(assetCtx, obj, 5 /*Armor*/, evalLvl, 0, 0x8000, 0, nullptr) / 65536.0;
                it.statPoiseDef = (double)g_fnGetCoreStat(assetCtx, obj, 6 /*PoiseDefense*/, evalLvl, 0, 0x8000, 0, nullptr) / 65536.0;
                if (it.armorMat == 0) it.armorMat = InferArmourMaterialFallback(it);
            } else if (it.category == "weapon" && it.filterType != 23 && g_fnGetCoreStat) {
                int32_t evalLvl = (it.maxUpgradeLevel > 0) ? (it.maxUpgradeLevel < 14 ? it.maxUpgradeLevel : 14) : 0;
                it.statDamage = (double)g_fnGetCoreStat(assetCtx, obj, 1 /*Damage*/, evalLvl, 0, 0x8000, 0, nullptr) / 65536.0;
            }

            items.push_back(std::move(it));
        }
    }

    std::lock_guard<std::mutex> lk(g_catalogMutex);
    g_upgradeMaxByGuid = std::move(upgradeMax);
    g_setModifiers = std::move(setMods);
    g_setModKeys.clear();
    for (const auto& kv : g_setModifiers) g_setModKeys.push_back(kv.first);
    g_classFactions = std::move(classFactions);
    g_items = std::move(items);
    g_itemByGuid.clear();
    for (size_t i = 0; i < g_items.size(); ++i) g_itemByGuid[g_items[i].guid] = i;

    g_enchants = std::move(enchants);
    g_enchantByGuid.clear();
    for (size_t i = 0; i < g_enchants.size(); ++i) g_enchantByGuid[g_enchants[i].guid] = i;

    g_enchantSmallRefToGuid = std::move(enchSmallRef);
    g_enchantGuidToSmallRef = std::move(enchGuidToSmallRef);
    g_gemSmallRefToGuid = std::move(gemSmallRef);
    g_runeSmallRefToGuid = std::move(runeSmallRef);
    g_allModDataByGuid = std::move(modDataByGuid);

    g_classTraits = std::move(classTraits);
    g_classTraitByGuid.clear();
    for (size_t i = 0; i < g_classTraits.size(); ++i) g_classTraitByGuid[g_classTraits[i].guid] = i;

    g_cerimCores = std::move(cerimCores);
    g_cerimCoreByGuid.clear();
    for (size_t i = 0; i < g_cerimCores.size(); ++i) g_cerimCoreByGuid[g_cerimCores[i].guid] = i;

    g_gemFusions = std::move(gemFusions);

    int inDbTraits = 0;
    for (const auto& tr : g_classTraits) if (tr.inClassDb) inDbTraits++;

    g_warmItemIdx = 0;
    g_warmEnchIdx = 0;
    g_warmSetModIdx = 0;
    g_warmTraitIdx = 0;
    g_warmCoreIdx = 0;
    g_warmFusionIdx = 0;
    g_localizedDone = 0;
    g_localizedTotal = (int)(g_items.size() + g_enchants.size() + g_setModKeys.size() + g_classTraits.size() + g_cerimCores.size() + g_gemFusions.size());
    g_catalogScanned = true;
    LogMsg("Catalog scanned: %zu items, %zu enchantments, %zu setMods, %zu classTraits (%d inClassDb), %zu cerimCores, %zu gemFusions, %zu classes, %zu upgrade templates (from %d assets)",
           g_items.size(), g_enchants.size(), g_setModKeys.size(), g_classTraits.size(), inDbTraits, g_cerimCores.size(), g_gemFusions.size(), g_classFactions.size(), g_upgradeMaxByGuid.size(), count);
}

static void EnsureExaltPowerBonusLoaded(void* assetCtx) {
    if (g_exaltPowerBonusLoaded || !assetCtx || !g_fnGetExaltPowerBonus) return;
    g_exaltPowerBonusLoaded = true;
    for (int32_t s = 0; s <= 3; ++s) {
        int32_t v = g_fnGetExaltPowerBonus(assetCtx, s, nullptr);
        if (v < -0x100000 || v > 0x100000) v = 0;
        g_exaltPowerBonusLfp[s] = v;
    }
    LogMsg("ExaltPowerBonus LFP loaded: [0]=%d (%.3f), [1]=%d (%.3f), [2]=%d (%.3f), [3]=%d (%.3f)",
           g_exaltPowerBonusLfp[0], g_exaltPowerBonusLfp[0] / 65536.0,
           g_exaltPowerBonusLfp[1], g_exaltPowerBonusLfp[1] / 65536.0,
           g_exaltPowerBonusLfp[2], g_exaltPowerBonusLfp[2] / 65536.0,
           g_exaltPowerBonusLfp[3], g_exaltPowerBonusLfp[3] / 65536.0);
}

static std::string ResolveModifierDescOnMainThread(void* assetCtx, void* modWrapper, int32_t level, int32_t customScalerLfp, bool extractRanges) {
    static std::atomic<int> s_resolveFailCount{0};
    if (!assetCtx || !modWrapper || !g_miResolveDescription5 || !g_miLocStrToStringForMigration ||
        !g_il2cpp.runtime_invoke || !g_il2cpp.object_unbox) return "";
    if (s_resolveFailCount.load(std::memory_order_relaxed) >= 64) return "";

    QScalingMeta meta;
    meta.CustomScaler = customScalerLfp;
    meta.Level = level << 16;
    uint8_t bRanges = extractRanges ? 1 : 0;
    int32_t valueStyle = 0; // DescriptionValueStyle.Normal
    void* params[5] = { modWrapper, assetCtx, &meta, &bRanges, &valueStyle };
    void* exc = nullptr;
    void* boxedLocStr = g_il2cpp.runtime_invoke(g_miResolveDescription5, nullptr, params, &exc);
    if (exc != nullptr) {
        int fc = s_resolveFailCount.fetch_add(1, std::memory_order_relaxed) + 1;
        if (fc <= 5 || fc == 64) {
            const Il2CppClass* ek = g_il2cpp.object_get_class ? g_il2cpp.object_get_class(exc) : nullptr;
            const char* en = (ek && g_il2cpp.class_get_name) ? g_il2cpp.class_get_name(ek) : "UnknownException";
            LogMsg("WARN: ResolveDescription(5) threw %s (count=%d)", en ? en : "?", fc);
        }
        return "";
    }
    if (!boxedLocStr) return "";

    void* unboxedLocStr = g_il2cpp.object_unbox(boxedLocStr);
    if (!unboxedLocStr) return "";

    void* strParams[1] = { unboxedLocStr };
    void* exc2 = nullptr;
    void* strRet = g_il2cpp.runtime_invoke(g_miLocStrToStringForMigration, nullptr, strParams, &exc2);
    if (exc2 != nullptr) {
        int fc = s_resolveFailCount.fetch_add(1, std::memory_order_relaxed) + 1;
        if (fc <= 5 || fc == 64) {
            const Il2CppClass* ek = g_il2cpp.object_get_class ? g_il2cpp.object_get_class(exc2) : nullptr;
            const char* en = (ek && g_il2cpp.class_get_name) ? g_il2cpp.class_get_name(ek) : "UnknownException";
            LogMsg("WARN: ToStringForMigration(LocStr) threw %s (count=%d)", en ? en : "?", fc);
        }
        return "";
    }
    if (!strRet) return "";
    std::string raw = Il2CppStringToUtf8((Il2CppString*)strRet);
    std::string clean = StripUnityRichText(raw);
    if (IsPlaceholderLocText(clean)) return "";
    return clean;
}

static void LocalizeOneItem(void* assetCtx, ItemRecord& it) {
    if (it.localized || !g_fnFindWrapperImpl) return;
    void* wrapper = g_fnFindWrapperImpl(assetCtx, it.guid, nullptr);
    if (wrapper) {
        // HeroItemDataAsset: +0x50 ItemNameMsg, +0x58 ItemFlavourMsg, +0xD8 DescriptionData
        void* nameMsg = *(void**)((uintptr_t)wrapper + 0x50);
        std::string nm = ReadLocalizedMessageZh(nameMsg);
        std::string nmEn = ReadLocalizedMessageEn(nameMsg);
        if (nm.empty() && g_fnGetNameLegacy) {
            Il2CppString* legacy = g_fnGetNameLegacy(wrapper, nullptr);
            std::string leg = TrimString(Il2CppStringToUtf8(legacy));
            if (!IsPlaceholderLocText(leg)) nm = leg;
        }
        if (!nm.empty()) it.nameZh = nm;
        if (!nmEn.empty()) it.nameEn = nmEn;

        void* flavMsg = *(void**)((uintptr_t)wrapper + 0x58);
        it.flavourZh = ReadLocalizedMessageZh(flavMsg);

        if (it.category == "armor" && it.armorType >= 1 && it.armorType <= 4) {
            int32_t wMat = ReadArmourMaterialFromObject(wrapper);
            if (wMat >= 1 && wMat <= 4) it.armorMat = wMat;
            else if (it.armorMat == 0) it.armorMat = InferArmourMaterialFallback(it);
        }
        void* descData = *(void**)((uintptr_t)wrapper + 0xD8);
        if (descData) {
            void* descMsg = *(void**)((uintptr_t)descData + 0x18);
            std::string ds = ReadLocalizedMessageZh(descMsg);
            Il2CppListHeader* addList = *(Il2CppListHeader**)((uintptr_t)descData + 0x20);
            if (addList && addList->items && addList->size > 0 && addList->size <= 12) {
                void** arr = (void**)((uintptr_t)addList->items + 0x20);
                for (int32_t k = 0; k < addList->size; ++k) {
                    std::string extra = ReadLocalizedMessageZh(arr[k]);
                    if (!extra.empty()) {
                        if (!ds.empty()) ds += "\n";
                        ds += extra;
                    }
                }
            }
            it.descZh = ds;
        }
    }
    // For gems: resolve exact concrete slot effect description at this gem's official gemLevel = (dropLevel + 1) / 4
    if (it.className == "EnchantGemItemData" && !it.gemSlotEnchants.empty()) {
        it.gemSlotDescs.clear();
        it.gemSlotDescs.reserve(it.gemSlotEnchants.size());
        for (const auto& kv : it.gemSlotEnchants) {
            auto eit = g_enchantByGuid.find(kv.second);
            if (eit == g_enchantByGuid.end()) continue;
            int64_t modGuid = g_enchants[eit->second].modifierGuid;
            if (modGuid == 0) continue;
            void* modWrapper = g_fnFindWrapperImpl(assetCtx, modGuid, nullptr);
            if (!modWrapper) continue;
            std::string res = ResolveModifierDescOnMainThread(assetCtx, modWrapper, it.gemLevel, 0x10000, false);
            if (!res.empty()) {
                it.gemSlotDescs.push_back({kv.first, res});
            }
        }
    }
    // If rune has EquippedModifier and empty description, pull from ModifierDataAsset
    if (it.className == "HeroRuneData" && it.runeModifierGuid != 0) {
        void* modWrapper = g_fnFindWrapperImpl(assetCtx, it.runeModifierGuid, nullptr);
        if (modWrapper) {
            std::string ms = ResolveModifierDescOnMainThread(assetCtx, modWrapper, 1, 0x10000, false);
            if (ms.empty()) {
                void* dd = *(void**)((uintptr_t)modWrapper + 0x98);
                if (dd) ms = ReadLocalizedMessageZh(*(void**)((uintptr_t)dd + 0x18));
            }
            if (!ms.empty()) {
                if (!it.descZh.empty()) it.descZh += "\n";
                it.descZh += ms;
            }
        }
    }
    it.localized = true;
}

static bool EvaluateModifierStatAtLevel(void* modDataPtr, int32_t level, int32_t& outStatType, int32_t& outModType, double& outVal);

static void LocalizeOneEnchant(void* assetCtx, EnchantRecord& er) {
    if (er.localized || !g_fnFindWrapperImpl) return;
    EnsureExaltPowerBonusLoaded(assetCtx);
    if (er.modifierGuid != 0) {
        void* modWrapper = g_fnFindWrapperImpl(assetCtx, er.modifierGuid, nullptr);
        if (modWrapper) {
            // ModifierDataAsset: +0x90 LocalizedName, +0x98 DescriptionData
            std::string nm = ReadLocalizedMessageZh(*(void**)((uintptr_t)modWrapper + 0x90));
            if (!nm.empty()) er.nameZh = nm;
            void* dd = *(void**)((uintptr_t)modWrapper + 0x98);
            if (dd) {
                std::string ds = ReadLocalizedMessageZh(*(void**)((uintptr_t)dd + 0x18));
                std::string dsEn = ReadLocalizedMessageEn(*(void**)((uintptr_t)dd + 0x18));
                Il2CppListHeader* addList = *(Il2CppListHeader**)((uintptr_t)dd + 0x20);
                if (addList && addList->items && addList->size > 0 && addList->size <= 8) {
                    void** arr = (void**)((uintptr_t)addList->items + 0x20);
                    for (int32_t k = 0; k < addList->size; ++k) {
                        std::string extra = ReadLocalizedMessageZh(arr[k]);
                        if (!extra.empty()) {
                            if (!ds.empty()) ds += " / ";
                            ds += extra;
                        }
                        std::string extraEn = ReadLocalizedMessageEn(arr[k]);
                        if (!extraEn.empty()) {
                            if (!dsEn.empty()) dsEn += " / ";
                            dsEn += extraEn;
                        }
                    }
                }
                er.descZh = ds;
                er.descEn = dsEn;
            }
            // Resolve official formatted range & anchor values via DescriptionDataProviderExtensions::ResolveDescription(5)
            std::string rRange = ResolveModifierDescOnMainThread(assetCtx, modWrapper, 0, 0x10000, true);
            if (!rRange.empty()) er.descRange = rRange;
            std::string rL0 = ResolveModifierDescOnMainThread(assetCtx, modWrapper, 0, 0x10000, false);
            std::string rL10 = ResolveModifierDescOnMainThread(assetCtx, modWrapper, 10, 0x10000, false);
            if (!rL0.empty()) er.descL0 = rL0;
            if (!rL10.empty()) er.descL10 = rL10;
            if (!rL0.empty() && rL0 != rL10) {
                std::string rL5 = ResolveModifierDescOnMainThread(assetCtx, modWrapper, 5, 0x10000, false);
                if (!rL5.empty()) er.descL5 = rL5;
            }
            if (g_exaltPowerBonusLfp[3] != 0) {
                std::string rEx3 = ResolveModifierDescOnMainThread(assetCtx, modWrapper, 10, 0x10000 + g_exaltPowerBonusLfp[3], false);
                if (!rEx3.empty() && rEx3 != er.descL10) er.descL10E3 = rEx3;
            }
        }
    }
    if (er.modDataPtr) {
        if (assetCtx && g_miModifierDataIsExaltable && g_il2cpp.runtime_invoke && g_il2cpp.object_unbox) {
            void* exParams[1] = { assetCtx };
            void* exExc = nullptr;
            void* boxedBool = g_il2cpp.runtime_invoke(g_miModifierDataIsExaltable, er.modDataPtr, exParams, &exExc);
            if (!exExc && boxedBool) {
                uint8_t* pBool = (uint8_t*)g_il2cpp.object_unbox(boxedBool);
                if (pBool) {
                    er.isExaltable = (*pBool != 0);
                    er.hasExaltCheck = true;
                }
            }
        }
        int32_t st1 = -1, mt1 = 0, st2 = -1, mt2 = 0;
        double v1 = 0.0, v2 = 0.0;
        if (EvaluateModifierStatAtLevel(er.modDataPtr, 1, st1, mt1, v1) &&
            EvaluateModifierStatAtLevel(er.modDataPtr, 100, st2, mt2, v2)) {
            er.statModType = mt1;
            er.valMin = v1;
            er.valMax = v2;
            er.hasRange = true;
        }
    }
    er.localized = true;
}

static bool EvaluateModifierStatAtLevel(void* modDataPtr, int32_t level, int32_t& outStatType, int32_t& outModType, double& outVal) {
    if (!modDataPtr || !g_fnEvalCurve) return false;
    Il2CppListHeader* list = *(Il2CppListHeader**)((uintptr_t)modDataPtr + 0x58);
    if (!list || !list->items || list->size <= 0 || list->size > 16) return false;
    void** arr = (void**)((uintptr_t)list->items + 0x20);
    for (int32_t i = 0; i < list->size; ++i) {
        void* mod = arr[i];
        if (!mod) continue;
        const Il2CppClass* mk = g_il2cpp.object_get_class(mod);
        if (!mk || !IsSubclassOf(mk, "StatModifier")) continue;
        void* curve = *(void**)((uintptr_t)mod + 0x30);
        if (!curve) continue;
        outStatType = *(int32_t*)((uintptr_t)mod + 0x38);
        outModType = *(int32_t*)((uintptr_t)mod + 0x3C);
        int64_t xFP = ((int64_t)(level < 1 ? 1 : level)) << 16;
        int64_t resFP = g_fnEvalCurve(curve, xFP, nullptr);
        outVal = (double)resFP / 65536.0;
        return true;
    }
    return false;
}

static void LocalizeOneSetMod(void* assetCtx, SetModifierRecord& smr) {
    if (smr.localized) return;
    if (g_fnFindWrapperImpl && smr.modGuid != 0) {
        void* modWrapper = g_fnFindWrapperImpl(assetCtx, smr.modGuid, nullptr);
        if (modWrapper) {
            smr.nameZh = ReadLocalizedMessageZh(*(void**)((uintptr_t)modWrapper + 0x90));
            void* dd = *(void**)((uintptr_t)modWrapper + 0x98);
            if (dd) {
                smr.descZh = ReadLocalizedMessageZh(*(void**)((uintptr_t)dd + 0x18));
            }
            std::string res = ResolveModifierDescOnMainThread(assetCtx, modWrapper, 1, 0x10000, false);
            if (!res.empty()) smr.descResolved = res;
        }
    }
    int32_t st = -1, mt = 0;
    double val = 0.0;
    // ItemTooltip passes level=1 to ItemSetElement::Setup(modifierData, 1)
    if (EvaluateModifierStatAtLevel(smr.modDataPtr, 1, st, mt, val)) {
        smr.statType = st;
        smr.modType = mt;
        smr.baseVal = val;
        smr.hasVal = true;
    }
    smr.localized = true;
}

static void LocalizeOneClassTrait(void* assetCtx, ClassTraitRecord& tr) {
    if (tr.localized || !g_fnFindWrapperImpl) return;
    if (tr.modifierGuid != 0) {
        void* modWrapper = g_fnFindWrapperImpl(assetCtx, tr.modifierGuid, nullptr);
        if (modWrapper) {
            std::string nm = ReadLocalizedMessageZh(*(void**)((uintptr_t)modWrapper + 0x90));
            if (!nm.empty()) tr.nameZh = nm;
            std::string res = ResolveModifierDescOnMainThread(assetCtx, modWrapper, 1, 0x10000, false);
            if (!res.empty()) {
                tr.descZh = res;
            } else {
                void* dd = *(void**)((uintptr_t)modWrapper + 0x98);
                if (dd) {
                    std::string ds = ReadLocalizedMessageZh(*(void**)((uintptr_t)dd + 0x18));
                    if (!ds.empty()) tr.descZh = ds;
                }
            }
        }
    }
    tr.localized = true;
}

static void LocalizeOneCerimCore(void* assetCtx, CerimCoreRecord& cr) {
    if (cr.localized || !g_fnFindWrapperImpl) return;
    if (cr.guid != 0) {
        void* modWrapper = g_fnFindWrapperImpl(assetCtx, cr.guid, nullptr);
        if (modWrapper) {
            std::string nm = ReadLocalizedMessageZh(*(void**)((uintptr_t)modWrapper + 0x90));
            if (!nm.empty()) cr.nameZh = nm;
            std::string res = ResolveModifierDescOnMainThread(assetCtx, modWrapper, 1, 0x10000, false);
            if (!res.empty()) {
                cr.descZh = res;
            } else {
                void* dd = *(void**)((uintptr_t)modWrapper + 0x98);
                if (dd) {
                    std::string ds = ReadLocalizedMessageZh(*(void**)((uintptr_t)dd + 0x18));
                    if (!ds.empty()) cr.descZh = ds;
                }
            }
        }
    }
    cr.localized = true;
}

static void LocalizeOneGemFusion(void* assetCtx, GemFusionRecord& gf) {
    if (gf.localized || !g_fnFindWrapperImpl) return;
    if (gf.modGuid != 0) {
        void* modWrapper = g_fnFindWrapperImpl(assetCtx, gf.modGuid, nullptr);
        if (modWrapper) {
            std::string nm = ReadLocalizedMessageZh(*(void**)((uintptr_t)modWrapper + 0x90));
            if (!nm.empty()) gf.nameZh = nm;
            void* dd = *(void**)((uintptr_t)modWrapper + 0x98);
            if (dd) {
                std::string ds = ReadLocalizedMessageZh(*(void**)((uintptr_t)dd + 0x18));
                std::string dsEn = ReadLocalizedMessageEn(*(void**)((uintptr_t)dd + 0x18));
                Il2CppListHeader* addList = *(Il2CppListHeader**)((uintptr_t)dd + 0x20);
                if (addList && addList->items && addList->size > 0 && addList->size <= 8) {
                    void** arr = (void**)((uintptr_t)addList->items + 0x20);
                    for (int32_t k = 0; k < addList->size; ++k) {
                        std::string ex = ReadLocalizedMessageZh(arr[k]);
                        if (!ex.empty()) { if (!ds.empty()) ds += " / "; ds += ex; }
                        std::string exEn = ReadLocalizedMessageEn(arr[k]);
                        if (!exEn.empty()) { if (!dsEn.empty()) dsEn += " / "; dsEn += exEn; }
                    }
                }
                if (!ds.empty()) gf.descZh = ds;
                if (!dsEn.empty()) gf.descEn = dsEn;
            }
            // Resolve official concrete fusion descriptions at L0, L5, L10 and range
            std::string rRange = ResolveModifierDescOnMainThread(assetCtx, modWrapper, 0, 0x10000, true);
            if (!rRange.empty()) gf.descRange = rRange;
            std::string rL0 = ResolveModifierDescOnMainThread(assetCtx, modWrapper, 0, 0x10000, false);
            std::string rL10 = ResolveModifierDescOnMainThread(assetCtx, modWrapper, 10, 0x10000, false);
            if (!rL0.empty()) gf.descL0 = rL0;
            if (!rL10.empty()) gf.descL10 = rL10;
            if (!rL0.empty() && rL0 != rL10) {
                std::string rL5 = ResolveModifierDescOnMainThread(assetCtx, modWrapper, 5, 0x10000, false);
                if (!rL5.empty()) gf.descL5 = rL5;
            }
        }
    }
    gf.localized = true;
}

static void ProcessStatQueryOnMainThread(void* assetCtx) {
    StatQueryJob* job = nullptr;
    {
        std::lock_guard<std::mutex> lk(g_statJobMutex);
        job = g_pendingStatJob;
    }
    if (!job) return;

    std::string json = "{\"ok\":false,\"stats\":[],\"inherent\":[]}";
    void* itemPtr = nullptr;
    bool isEquip = false;
    int32_t maxUpg = 0;
    std::vector<int64_t> setModGuids;
    {
        std::lock_guard<std::mutex> lk(g_catalogMutex);
        auto it = g_itemByGuid.find(job->itemGuid);
        if (it != g_itemByGuid.end()) {
            ItemRecord& rec = g_items[it->second];
            if (!rec.localized) LocalizeOneItem(assetCtx, rec);
            itemPtr = rec.ptr;
            isEquip = rec.isEquippable;
            maxUpg = rec.maxUpgradeLevel;
            setModGuids = rec.setModifierGuids;
            for (int64_t mg : setModGuids) {
                auto smit = g_setModifiers.find(mg);
                if (smit != g_setModifiers.end() && !smit->second.localized) {
                    LocalizeOneSetMod(assetCtx, smit->second);
                }
            }
        }
    }

    if (itemPtr && isEquip && g_fnGetCoreStat) {
        int32_t lvl = job->upgradeLevel;
        if (lvl < 0) lvl = 0;
        if (lvl > maxUpg) lvl = maxUpg;
        std::string out = "{\"ok\":true,\"level\":" + std::to_string(lvl) + ",\"maxLevel\":" + std::to_string(maxUpg) + ",\"stats\":[";
        bool first = true;
        for (const auto& se : g_itemStatTypes) {
            if (se.value < 0 || se.value > 128) continue;
            int64_t fp = g_fnGetCoreStat(assetCtx, itemPtr, se.value, lvl, 0, 0x8000 /*0.5*/, 0, nullptr);
            if (fp == 0) continue;
            double val = (double)fp / 65536.0;
            if (fabs(val) < 0.0001) continue;
            if (!first) out += ",";
            first = false;
            char numBuf[64];
            snprintf(numBuf, sizeof(numBuf), "%.2f", val);
            out += "{\"id\":" + std::to_string(se.value) + ",\"name\":\"" + JsonEscape(se.name) + "\",\"value\":" + numBuf + "}";
        }
        out += "],\"inherent\":[";
        bool firstInh = true;
        {
            std::lock_guard<std::mutex> lk(g_catalogMutex);
            for (int64_t mg : setModGuids) {
                auto smit = g_setModifiers.find(mg);
                if (smit == g_setModifiers.end()) continue;
                const auto& sm = smit->second;
                int32_t st = sm.statType, mt = sm.modType;
                double val = sm.baseVal;
                bool hv = EvaluateModifierStatAtLevel(sm.modDataPtr, 1, st, mt, val);
                if (!firstInh) out += ",";
                firstInh = false;
                std::string stName;
                auto stIt = g_statTypeNames.find(st);
                if (stIt != g_statTypeNames.end()) stName = stIt->second;
                char numBuf[64];
                snprintf(numBuf, sizeof(numBuf), "%.4f", val);
                out += "{\"modGuid\":\"" + std::to_string((long long)mg) +
                       "\",\"name\":\"" + JsonEscape(sm.nameZh) +
                       "\",\"desc\":\"" + JsonEscape(!sm.descResolved.empty() ? sm.descResolved : sm.descZh) +
                       "\",\"statType\":" + std::to_string(st) +
                       ",\"statName\":\"" + JsonEscape(stName) +
                       "\",\"modType\":" + std::to_string(mt) +
                       ",\"hasVal\":" + (hv ? "true" : "false") +
                       ",\"value\":" + numBuf + "}";
            }
        }
        out += "]}";
        json = std::move(out);
    }

    {
        std::lock_guard<std::mutex> lk(g_statJobMutex);
        job->jsonResult = std::move(json);
        job->done = true;
        g_pendingStatJob = nullptr;
    }
    g_statJobCv.notify_all();
}

static void ProcessExtraCoreLocalizationOnMainThread(void* assetCtx);

static void Hook_UpdatePendingLoads(void* thisAssetCtx, void* methodInfo) {
    g_origUpdatePendingLoads(thisAssetCtx, methodInfo);
    if (!thisAssetCtx) return;
    g_assetCtx.store(thisAssetCtx, std::memory_order_release);

    if (!g_catalogScanned) {
        ScanAllAssetsOnMainThread(thisAssetCtx);
    }
    if (g_catalogScanned && !g_exaltPowerBonusLoaded) {
        EnsureExaltPowerBonusLoaded(thisAssetCtx);
    }

    // Handle any urgent on-demand stat query & extra Cerim Core localization
    ProcessStatQueryOnMainThread(thisAssetCtx);
    ProcessExtraCoreLocalizationOnMainThread(thisAssetCtx);

    // Progressive background localization (~8ms budget per Unity frame => zero stutter!)
    if (g_catalogScanned && (g_warmItemIdx < g_items.size() || g_warmEnchIdx < g_enchants.size() || g_warmSetModIdx < g_setModKeys.size() || g_warmTraitIdx < g_classTraits.size() || g_warmCoreIdx < g_cerimCores.size() || g_warmFusionIdx < g_gemFusions.size())) {
        DWORD startTick = GetTickCount();
        std::lock_guard<std::mutex> lk(g_catalogMutex);
        int batch = 0;
        while (g_warmSetModIdx < g_setModKeys.size() && batch < 30 && (GetTickCount() - startTick < 8)) {
            int64_t mg = g_setModKeys[g_warmSetModIdx++];
            auto smit = g_setModifiers.find(mg);
            if (smit != g_setModifiers.end()) LocalizeOneSetMod(thisAssetCtx, smit->second);
            g_localizedDone.fetch_add(1, std::memory_order_relaxed);
            batch++;
        }
        while (g_warmItemIdx < g_items.size() && batch < 40 && (GetTickCount() - startTick < 8)) {
            LocalizeOneItem(thisAssetCtx, g_items[g_warmItemIdx++]);
            g_localizedDone.fetch_add(1, std::memory_order_relaxed);
            batch++;
        }
        while (g_warmEnchIdx < g_enchants.size() && batch < 60 && (GetTickCount() - startTick < 8)) {
            LocalizeOneEnchant(thisAssetCtx, g_enchants[g_warmEnchIdx++]);
            g_localizedDone.fetch_add(1, std::memory_order_relaxed);
            batch++;
        }
        while (g_warmTraitIdx < g_classTraits.size() && batch < 60 && (GetTickCount() - startTick < 8)) {
            LocalizeOneClassTrait(thisAssetCtx, g_classTraits[g_warmTraitIdx++]);
            g_localizedDone.fetch_add(1, std::memory_order_relaxed);
            batch++;
        }
        while (g_warmCoreIdx < g_cerimCores.size() && batch < 60 && (GetTickCount() - startTick < 8)) {
            LocalizeOneCerimCore(thisAssetCtx, g_cerimCores[g_warmCoreIdx++]);
            g_localizedDone.fetch_add(1, std::memory_order_relaxed);
            batch++;
        }
        while (g_warmFusionIdx < g_gemFusions.size() && batch < 60 && (GetTickCount() - startTick < 8)) {
            LocalizeOneGemFusion(thisAssetCtx, g_gemFusions[g_warmFusionIdx++]);
            g_localizedDone.fetch_add(1, std::memory_order_relaxed);
            batch++;
        }
        if (g_warmItemIdx >= g_items.size() && g_warmEnchIdx >= g_enchants.size() && g_warmSetModIdx >= g_setModKeys.size() && g_warmTraitIdx >= g_classTraits.size() && g_warmCoreIdx >= g_cerimCores.size() && g_warmFusionIdx >= g_gemFusions.size()) {
            int eRes = 0, gRes = 0, fRes = 0;
            std::string sampleE, sampleG, sampleF;
            for (const auto& er : g_enchants) {
                if (!er.descL0.empty() || !er.descRange.empty()) {
                    eRes++;
                    if (sampleE.empty() && !er.descL0.empty()) sampleE = er.descRange + " | L0=" + er.descL0 + " | L10=" + er.descL10;
                }
            }
            for (const auto& it : g_items) {
                if (!it.gemSlotDescs.empty()) {
                    gRes++;
                    if (sampleG.empty()) sampleG = it.nameZh + " -> " + it.gemSlotDescs[0].second;
                }
            }
            for (const auto& gf : g_gemFusions) {
                if (!gf.descL0.empty() || !gf.descRange.empty()) {
                    fRes++;
                    if (sampleF.empty()) sampleF = !gf.descL10.empty() ? gf.descL10 : gf.descL0;
                }
            }
            LogMsg("Chinese localization warmup complete (%d/%d). Resolved values: ench=%d/%zu gems=%d fusions=%d/%zu",
                   g_localizedDone.load(), g_localizedTotal.load(), eRes, g_enchants.size(), gRes, fRes, g_gemFusions.size());
            LogMsg("  Samples | Ench=[%s] | Gem=[%s] | Fusion=[%s]", sampleE.c_str(), sampleG.c_str(), sampleF.c_str());
        }
    }

    // Progressive localization of discovered Boss / NPC spawners
    if (g_fnFindWrapperImpl && g_il2cpp.field_get_offset && g_il2cpp.field_get_type) {
        std::lock_guard<std::mutex> lk(g_npcCatalogMutex);
        if (g_warmNpcIdx < g_spawnerNpcs.size()) {
            DWORD st = GetTickCount();
            auto tryExtractLocNames = [&](void* obj, std::string& outZh, std::string& outEn, int depth) {
                if (!obj || (uintptr_t)obj < 0x10000 || depth > 1) return;
                const Il2CppClass* k = g_il2cpp.object_get_class(obj);
                for (int up = 0; k && up < 8; ++up) {
                    void* iter = nullptr;
                    while (auto f = g_il2cpp.class_get_fields(k, &iter)) {
                        int flags = g_il2cpp.field_get_flags(f);
                        if (flags & 0x10) continue; // static
                        const char* fn = g_il2cpp.field_get_name(f);
                        const Il2CppType* ft = g_il2cpp.field_get_type(f);
                        char* tn = ft ? g_il2cpp.type_get_name(ft) : nullptr;
                        if (tn) {
                            size_t off = g_il2cpp.field_get_offset(f);
                            if (strstr(tn, "LocalizedMessage") != nullptr) {
                                bool prefer = fn && (strstr(fn, "Name") || strstr(fn, "name") || strstr(fn, "Title"));
                                if (prefer || outZh.empty()) {
                                    void* msgPtr = *(void**)((uintptr_t)obj + off);
                                    std::string zh = ReadLocalizedMessageZh(msgPtr);
                                    std::string en = ReadLocalizedMessageEn(msgPtr);
                                    if (!zh.empty() && (prefer || outZh.empty())) outZh = zh;
                                    if (!en.empty() && (prefer || outEn.empty())) outEn = en;
                                }
                            } else if (depth == 0 && fn && strstr(fn, "InfoData") != nullptr && strstr(tn, "Asset") == nullptr) {
                                void* subObj = *(void**)((uintptr_t)obj + off);
                                if (subObj && (uintptr_t)subObj > 0x10000) {
                                    const Il2CppClass* sk = g_il2cpp.object_get_class(subObj);
                                    void* it2 = nullptr;
                                    while (sk && (f = g_il2cpp.class_get_fields(sk, &it2))) {
                                        if (g_il2cpp.field_get_flags(f) & 0x10) continue;
                                        const Il2CppType* ft2 = g_il2cpp.field_get_type(f);
                                        char* tn2 = ft2 ? g_il2cpp.type_get_name(ft2) : nullptr;
                                        if (tn2 && strstr(tn2, "LocalizedMessage") != nullptr) {
                                            void* msgPtr = *(void**)((uintptr_t)subObj + g_il2cpp.field_get_offset(f));
                                            std::string zh = ReadLocalizedMessageZh(msgPtr);
                                            std::string en = ReadLocalizedMessageEn(msgPtr);
                                            if (!zh.empty() && outZh.empty()) outZh = zh;
                                            if (!en.empty() && outEn.empty()) outEn = en;
                                        }
                                        if (tn2) g_il2cpp.il2cpp_free(tn2);
                                    }
                                }
                            }
                            g_il2cpp.il2cpp_free(tn);
                        }
                    }
                    k = g_il2cpp.class_get_parent(k);
                }
            };
            int cnt = 0;
            auto isRealAssetPath = [](const std::string& s) -> bool {
                return !s.empty() && s[0] != '[';
            };
            // Inspect child AssetRef fields on NpcData/EntityData to recover variant names (e.g. PlagueSystem, Bounty, Uber, Mounted, BerserkBig/Small) even when top-level path is hex!
            auto collectChildAssetHints = [&](void* obj, std::string& outHints) {
                if (!obj || (uintptr_t)obj < 0x10000 || !g_fnFindWrapperImpl) return;
                const Il2CppClass* k = g_il2cpp.object_get_class(obj);
                for (int up = 0; k && up < 6; ++up) {
                    void* iter = nullptr;
                    while (auto f = g_il2cpp.class_get_fields(k, &iter)) {
                        if (g_il2cpp.field_get_flags(f) & 0x10) continue;
                        const Il2CppType* ft = g_il2cpp.field_get_type(f);
                        char* tn = ft ? g_il2cpp.type_get_name(ft) : nullptr;
                        if (!tn) continue;
                        bool isAssetRef = (strstr(tn, "AssetRef") != nullptr && strstr(tn, "List") == nullptr && strstr(tn, "[]") == nullptr);
                        g_il2cpp.il2cpp_free(tn);
                        if (!isAssetRef) continue;
                        int64_t refGuid = *(int64_t*)((uintptr_t)obj + g_il2cpp.field_get_offset(f));
                        if (refGuid == 0) continue;
                        void* rw = g_fnFindWrapperImpl(thisAssetCtx, refGuid, nullptr);
                        if (!rw || (uintptr_t)rw < 0x10000) continue;
                        std::string rp = Il2CppStringToUtf8(*(Il2CppString**)((uintptr_t)rw + 0x10));
                        if (isRealAssetPath(rp)) {
                            std::string bn = BaseNameFromPath(rp);
                            if (!bn.empty() && outHints.find(bn) == std::string::npos && outHints.size() < 420) {
                                if (!outHints.empty()) outHints += " ";
                                outHints += bn;
                            }
                        }
                    }
                    k = g_il2cpp.class_get_parent(k);
                }
            };
            auto classifyBossVariant = [&](NpcSpawnerRecord& r, const std::string& extraHints) {
                std::string raw = r.npcPath + " " + r.spawnerPath + " " + r.entityPath + " " + r.shortId + " " + extraHints;
                std::string low = raw;
                for (char& ch : low) ch = (char)tolower((unsigned char)ch);
                std::vector<std::string> tags;
                std::vector<std::string> notes;
                auto hasAny = [&](std::initializer_list<const char*> kws) -> bool {
                    for (const char* k : kws) {
                        if (low.find(k) != std::string::npos) return true;
                    }
                    return false;
                };
                auto addTag = [&](const char* t, const char* n) {
                    for (const auto& ex : tags) if (ex == t) return;
                    tags.push_back(t);
                    if (n && *n) notes.push_back(n);
                };

                // 1) Specific forms / phases / variants (verified against catalog.bin!)
                if (hasAny({"mounted"})) addTag("骑马形态", "骑乘战马的战斗形态（如回声骑士一阶段）");
                if (hasAny({"mutant"})) addTag("变异形态", "变异后的强化/二阶段形态（如颠覆者达拉克变异体）");
                if (hasAny({"uberboss", "uber_boss", "hardmode", "hard_mode"})) addTag("终极强化版 (Uber)", "高难度终极/困难模式强化首领变体");
                if (hasAny({"berserkbig", "berserk_big"})) addTag("狂暴大型首领", "狂暴化大型首领变体");
                else if (hasAny({"berserksmall", "berserk_small"})) addTag("狂暴小型首领", "狂暴化小型首领变体");
                else if (hasAny({"berserk"})) addTag("狂暴变体", "狂暴强化状态变体");
                if (hasAny({"bloated"})) addTag("膨胀变异版", "膨胀形态的特殊首领变体");
                if (hasAny({"duobossa", "duo_boss_a"})) addTag("双人首领·甲", "双首领遭遇战中的首位首领");
                else if (hasAny({"duobossb", "duo_boss_b"})) addTag("双人首领·乙", "双首领遭遇战中的次位首领");
                else if (hasAny({"duoboss", "duo_boss"})) addTag("双人首领战", "双人联手首领战配置");
                if (hasAny({"chickenboss", "bosschicken"})) addTag("常规首领版", "标准首领形态");
                if (hasAny({"mountaingate", "pastbattle"})) addTag("山门回忆剧情战", "山门回忆/剧情过场专属战斗实体");
                if (hasAny({"outskirts"})) addTag("郊外初遇战", "城郊初遇阶段的首领实体");
                if (hasAny({"plaguedheart", "plagueheart"})) addTag("瘟疫之心版", "瘟疫之心事件关联的染疫首领");
                else if (hasAny({"plaguesystem", "bossps", "bigbossps", "smallbossps", "plague", "pestilence", "infected", "blight", "outbreak", "corrupt"})) {
                    addTag("瘟疫首领版", "瘟疫爆发系统生成的染疫首领变体（常带瘟疫强化/招式）");
                }
                if (hasAny({"crucible", "bossrush", "cerim_trial", "cerimtrial", "trial", "infinitedungeon"})) {
                    addTag("试炼/坩埚版", "塞利姆坩埚试炼专用首领实体");
                }
                if (hasAny({"bounty", "challenge", "daily", "weekly", "contract"})) {
                    addTag("悬赏任务版", "每日/每周悬赏或挑战任务专属目标");
                }
                if (hasAny({"phase2", "_p2", "phase_2", "stage2", "secondform", "form2", "enraged", "transformed", "awakened"})) {
                    addTag("二阶段形态", "战斗二阶段或变身强化形态");
                } else if (hasAny({"phase1", "_p1", "phase_1", "stage1", "firstform", "form1", "intro", "prologue"})) {
                    addTag("一阶段/初遇形态", "一阶段或序章初遇实体");
                }
                if (hasAny({"story", "quest", "campaign", "narrative", "cinematic", "vignette"})) {
                    addTag("主线剧情版", "主线/支线剧情流程中的专属首领");
                }
                if (hasAny({"miniboss", "mini_boss", "subboss", "miniwarrick"})) {
                    addTag("区域小首领", "区域精英或小首领变体");
                }
                if (hasAny({"variant"}) && tags.empty()) {
                    addTag("异变强化版", "同首领的独立招式/数值异变版本");
                }
                // Region/zone hints
                if (hasAny({"sewer", "blacktrench", "black_trench"})) addTag("黑壕下水道", nullptr);
                else if (hasAny({"nameless", "namelesspass"})) addTag("无名山口", nullptr);
                else if (hasAny({"shallows", "marin"})) addTag("马林/浅滩", nullptr);
                else if (hasAny({"orban", "glades", "swamp"})) addTag("奥尔班湿地", nullptr);
                else if (hasAny({"lowland", "meadow"})) addTag("低地草甸", nullptr);
                else if (hasAny({"sacrament"})) addTag("圣城区域", nullptr);
                else if (hasAny({"quarry", "mine"})) addTag("采石场", nullptr);
                else if (hasAny({"prison", "dungeon"})) addTag("监狱/地牢", nullptr);

                // If the asset has a clean base name like npcWarrickBoss / npcEchoKnightBoss / npcCareTakerBoss / npcRivenTwinsBoss with no special suffix -> 主线常规本体!
                if (tags.empty()) {
                    bool isCleanCoreBoss = isRealAssetPath(r.npcPath) &&
                        (low.find("npcwarrickboss") != std::string::npos ||
                         low.find("npcechoknightboss") != std::string::npos ||
                         low.find("npccaretakerboss") != std::string::npos ||
                         low.find("npcriventwinsboss") != std::string::npos ||
                         low.find("npcbrutegoldenknightboss") != std::string::npos ||
                         low.find("npcexecutionerboss") != std::string::npos ||
                         low.find("npcdarak") != std::string::npos ||
                         low.find("npcplaguebearboss") != std::string::npos ||
                         low.find("npcboarmutatedboss") != std::string::npos ||
                         low.find("npcexguardmutantboss") != std::string::npos);
                    if (isCleanCoreBoss) {
                        addTag("常规本体", "该首领的标准原版基础实体");
                    } else if (r.spawnerGuid == r.npcGuid) {
                        addTag("独立首领配置", "世界独立刷怪模板（常对应特定区域/瘟疫/试炼池配置）");
                    } else {
                        addTag("地图刷点实例", "绑定特定地图/剧情/悬赏刷怪点的首领配置");
                    }
                }

                std::string tagOut;
                for (size_t ti = 0; ti < tags.size() && ti < 3; ++ti) {
                    if (ti) tagOut += " · ";
                    tagOut += tags[ti];
                }
                r.variantTag = tagOut;
                if (!notes.empty()) {
                    std::string descOut;
                    for (size_t ni = 0; ni < notes.size(); ++ni) {
                        if (ni) descOut += "；";
                        descOut += notes[ni];
                    }
                    r.variantDesc = descOut;
                } else if (!tagOut.empty()) {
                    r.variantDesc = "归属场景/状态：" + tagOut;
                } else {
                    r.variantDesc.clear();
                }
            };
            while (g_warmNpcIdx < g_spawnerNpcs.size() && cnt < 20 && (GetTickCount() - st < 6)) {
                auto& rec = g_spawnerNpcs[g_warmNpcIdx++];
                if (!rec.localized) {
                    std::string zh, en, childHints;
                    if (rec.entityGuid != 0) {
                        void* ew = g_fnFindWrapperImpl(thisAssetCtx, rec.entityGuid, nullptr);
                        if (ew) {
                            std::string ep = Il2CppStringToUtf8(*(Il2CppString**)((uintptr_t)ew + 0x10));
                            if (isRealAssetPath(ep)) rec.entityPath = ep;
                            tryExtractLocNames(ew, zh, en, 0);
                            if (rec.isBoss) collectChildAssetHints(ew, childHints);
                        }
                    }
                    if (rec.npcGuid != 0) {
                        void* nw = g_fnFindWrapperImpl(thisAssetCtx, rec.npcGuid, nullptr);
                        if (nw) {
                            std::string np = Il2CppStringToUtf8(*(Il2CppString**)((uintptr_t)nw + 0x10));
                            if (isRealAssetPath(np)) rec.npcPath = np;
                            if (zh.empty()) tryExtractLocNames(nw, zh, en, 0);
                            if (rec.isBoss) collectChildAssetHints(nw, childHints);
                        }
                    }
                    if (rec.spawnerGuid != 0 && !isRealAssetPath(rec.spawnerPath)) {
                        void* sw = g_fnFindWrapperImpl(thisAssetCtx, rec.spawnerGuid, nullptr);
                        if (sw) {
                            std::string sp = Il2CppStringToUtf8(*(Il2CppString**)((uintptr_t)sw + 0x10));
                            if (isRealAssetPath(sp)) rec.spawnerPath = sp;
                        }
                    }
                    // Prefer real readable asset name over [hex] or NPC_xxx!
                    std::string bestPath = isRealAssetPath(rec.npcPath) ? rec.npcPath
                        : (isRealAssetPath(rec.spawnerPath) ? rec.spawnerPath
                        : (isRealAssetPath(rec.entityPath) ? rec.entityPath : ""));
                    if (!bestPath.empty()) {
                        std::string realBase = BaseNameFromPath(bestPath);
                        if (!realBase.empty()) rec.shortId = realBase;
                    }
                    if (!zh.empty()) rec.nameZh = zh;
                    if (!en.empty()) rec.nameEn = en;
                    if (rec.spawnerGuid == 3396401964116667469LL || rec.entityPath == "[073142A650291C1F]" || rec.npcPath == "[2F227197699CEC4D]") {
                        rec.nameZh = "回声骑士塞维昂";
                        rec.nameEn = "Cyvion the Echo Knight";
                        rec.variantTag = "隐藏配置变体";
                        rec.variantDesc = "游戏原版未配置显示名的独立回声骑士实体（实测为回声骑士塞维昂）";
                    } else {
                        classifyBossVariant(rec, childHints);
                    }
                    rec.localized = true;
                }
                cnt++;
            }
            if (g_warmNpcIdx >= g_spawnerNpcs.size()) {
                LogMsg("NPC/Boss localization complete (%zu entries).", g_spawnerNpcs.size());
                int logged = 0;
                for (const auto& r : g_spawnerNpcs) {
                    if (r.isBoss && logged < 20) {
                        LogMsg("  Boss[%d]: %s | id=%s | tag=%s | npc=%s | sp=%s | ent=%s",
                               logged, r.nameZh.c_str(), r.shortId.c_str(), r.variantTag.c_str(),
                               r.npcPath.c_str(), r.spawnerPath.c_str(), r.entityPath.c_str());
                        logged++;
                    }
                }
            }
        }
    }
}

// ============================================================
// Legal Enchantment Level Mapping (Verified quantumDatabase.bin PTR 36880)
//   EnchantmentsConfig.ItemLevelToEnchantmentsLevelMin: (1..4 -> 0, 30..40 -> 5)
//   EnchantmentsConfig.ItemLevelToEnchantmentsLevelMax: (1..4 -> 3, 35 -> 10)
//   Every normal Enchantment StatModifier BalanceCurve spans X in [0..10].
// ============================================================
static void GetLegalEnchantLevelRange(int32_t itemLevel, double& outMin, double& outMax) {
    if (itemLevel <= 4) outMin = 0.0;
    else if (itemLevel >= 30) outMin = 5.0;
    else outMin = (double)(itemLevel - 4) * 5.0 / 26.0;

    if (itemLevel <= 4) outMax = 3.0;
    else if (itemLevel >= 35) outMax = 10.0;
    else outMax = 3.0 + (double)(itemLevel - 4) * 7.0 / 31.0;
}

static int16_t ComputeLegalEnchantLevel(int32_t itemLevel, int32_t qualityPct) {
    if (qualityPct < 0) qualityPct = 0;
    if (qualityPct > 100) qualityPct = 100;
    double minLvl = 0.0, maxLvl = 3.0;
    GetLegalEnchantLevelRange(itemLevel, minLvl, maxLvl);
    double val = minLvl + (maxLvl - minLvl) * ((double)qualityPct / 100.0);
    int32_t res = (int32_t)(val + 0.5);
    if (res < 0) res = 0;
    if (res > 10) res = 10;
    return (int16_t)res;
}

static int32_t ComputeQualityPctFromEnchantLevel(int32_t itemLevel, int32_t rawLevel) {
    if (rawLevel > 10) return 999; // Legacy overflowed item (Level=100) -> force clean re-forge on preset apply
    if (rawLevel < 0) rawLevel = 0;
    double minLvl = 0.0, maxLvl = 3.0;
    GetLegalEnchantLevelRange(itemLevel, minLvl, maxLvl);
    if (maxLvl <= minLvl + 0.001) return 100;
    double pct = ((double)rawLevel - minLvl) * 100.0 / (maxLvl - minLvl);
    if (pct < 0.0) pct = 0.0;
    if (pct > 100.0) pct = 100.0;
    return (int32_t)(pct + 0.5);
}

// ============================================================
// Quantum Simulation Main Thread Hook: Live Hero + Safe Spawning
// ============================================================
static void ExecuteSpawnJobOnSimThread(void* frame, uint64_t hero, SpawnJob* job) {
    void* itemPtr = nullptr;
    ItemRecord itemCopy;
    {
        std::lock_guard<std::mutex> lk(g_catalogMutex);
        auto it = g_itemByGuid.find(job->itemGuid);
        if (it == g_itemByGuid.end()) {
            job->ok = false;
            job->message = "未找到对应物品 GUID";
            return;
        }
        itemCopy = g_items[it->second];
        itemPtr = itemCopy.ptr;
    }

    if (!itemPtr || !g_fnCreateIntoItemData) {
        job->ok = false;
        job->message = "物品创建接口尚未就绪";
        return;
    }

    int32_t count = job->count;
    if (count < 1) count = 1;
    if (itemCopy.isEquippable && job->customize) count = 1;
    if (count > 999) count = 999;

    uint64_t targetContainer = hero;
    uint64_t pickupEntity = 0;

    if (job->mode == "drop") {
        if (!g_fnInstantiatePickup || !g_fnEnsureEntityHasLootContainer) {
            job->ok = false;
            job->message = "地面掉落接口未就绪";
            return;
        }
        QNullableFPVector3 nullPos;
        memset(&nullPos, 0, sizeof(nullPos));
        pickupEntity = g_fnInstantiatePickup(frame, hero, &nullPos, nullptr);
        if (pickupEntity == 0) {
            job->ok = false;
            job->message = "无法在角色脚下生成掉落光点（请确认已进入世界场景）";
            return;
        }
        g_fnEnsureEntityHasLootContainer(frame, pickupEntity, nullptr);
        targetContainer = pickupEntity;
    }

    QTransferResult tr;
    memset(&tr, 0, sizeof(tr));
    QNullableCreateItemParams nullParams;
    memset(&nullParams, 0, sizeof(nullParams));

    // source=3 (Loot), fallback=1 (DropBag), flags=0 (None)
    g_fnCreateIntoItemData(&tr, frame, targetContainer, itemPtr, count, 3, 1, 0, &nullParams, nullptr);
    uint64_t createdItem = (tr.LastTargetItem != 0) ? tr.LastTargetItem : tr.LastBagItem;
    job->itemRef = createdItem;
    job->pickupRef = pickupEntity;

    if (tr.Moved <= 0 && createdItem == 0) {
        job->ok = false;
        job->message = "生成失败（背包可能已满或当前场景限制）";
        return;
    }

    // Apply legal-bounds equipment customization
    if (job->customize && itemCopy.isEquippable && createdItem != 0 && g_fnTryGetItemDescriptionWrite) {
        void* descPtr = g_fnTryGetItemDescriptionWrite(frame, createdItem, nullptr);
        if (descPtr) {
            QItemComponentRaw* ic = (QItemComponentRaw*)descPtr;
            int32_t lvl = job->upgradeLevel;
            int32_t minLvl = (itemCopy.maxUpgradeLevel > 0) ? 1 : 0;
            if (lvl < minLvl) lvl = minLvl;
            if (lvl > itemCopy.maxUpgradeLevel) lvl = itemCopy.maxUpgradeLevel;
            ic->Level = (uint8_t)lvl;
            ic->CreationLevel = (uint8_t)lvl;

            uint8_t targetRarity = (uint8_t)job->rarity;
            if (itemCopy.isUnique) {
                targetRarity = itemCopy.uniqueRarity;
            } else {
                if (targetRarity > 2) targetRarity = 2; // non-unique legal max is Purple (2)
            }
            ic->Rarity = targetRarity;

            // Custom enchantments (only for non-unique items; uniques keep their built-in unique affixes)
            if (!itemCopy.isUnique && g_fnClearEnchantments && g_fnAddEnchantment && g_fnEnsureItemHasEnchantmentComponent) {
                g_fnClearEnchantments(frame, createdItem, nullptr);
                if (targetRarity >= 1 && !job->enchants.empty()) {
                    // Legal cap: Blue up to 3-4, Purple up to 4-5 (including 1 PurpleTradeoff)
                    size_t maxSlots = (targetRarity == 1) ? 4 : 5;
                    size_t added = 0;
                    std::vector<CustomEnchSpec> appliedSpecs;
                    for (const auto& es : job->enchants) {
                        if (added >= maxSlots) break;
                        if (es.guid == 0) continue;
                        g_fnAddEnchantment(frame, createdItem, es.guid, nullptr);
                        appliedSpecs.push_back(es);
                        added++;
                    }
                    // Apply quality roll & exalt stacks (0..3) directly on ItemEnchantmentComponent
                    QItemEnchantmentComponentRaw* ec = (QItemEnchantmentComponentRaw*)g_fnEnsureItemHasEnchantmentComponent(frame, createdItem, nullptr);
                    if (ec) {
                        for (size_t i = 0; i < appliedSpecs.size() && i < ec->Count && i < 6; ++i) {
                            int32_t q = appliedSpecs[i].qualityPct;
                            if (q < 0) q = 0;
                            if (q > 100) q = 100;
                            // Map 0..100% quality slider into legal [minLvl..maxLvl] (0..10) for item level
                            ec->Enchantments[i].Level = ComputeLegalEnchantLevel(lvl, q);
                            int32_t ex = appliedSpecs[i].exaltStacks;
                            if (ex < 0) ex = 0;
                            if (ex > 3) ex = 3; // verified IsFullyExaltedEnchantment >= 3
                            ec->Enchantments[i].ExaltStacks = (int16_t)ex;
                        }
                    }
                }
            }

            // Custom trait / facet (EnchantmentType::Trait = 4)
            if (job->traitGuid != 0) {
                if (g_fnReplaceEnchantment) {
                    g_fnReplaceEnchantment(frame, createdItem, job->traitGuid, 0, 1 /*replaceTrait*/, nullptr);
                }
                if (g_fnEnsureItemHasEnchantmentComponent) {
                    QItemEnchantmentComponentRaw* ec = (QItemEnchantmentComponentRaw*)g_fnEnsureItemHasEnchantmentComponent(frame, createdItem, nullptr);
                    if (ec) {
                        if (ec->Facet.Data == 0) {
                            std::lock_guard<std::mutex> lk(g_catalogMutex);
                            auto sit = g_enchantGuidToSmallRef.find(job->traitGuid);
                            if (sit != g_enchantGuidToSmallRef.end() && sit->second != 0) {
                                ec->Facet.Data = sit->second;
                            }
                        }
                        if (ec->Facet.Data != 0) {
                            ec->Facet.Level = ComputeLegalEnchantLevel(lvl, 100);
                        }
                    }
                }
            }

            // Configure gem socket count & fusion links BEFORE socketing gems!
            int minNeededSlots = 0;
            bool hasAnyGem = false;
            for (int s = 0; s < 4 && s < (int)job->gems.size(); ++s) {
                if (job->gems[s] != 0) {
                    minNeededSlots = s + 1;
                    hasAnyGem = true;
                }
            }
            int desiredSlots = job->gemSlotCount;
            if (desiredSlots < minNeededSlots) desiredSlots = minNeededSlots;
            if (desiredSlots > 4) desiredSlots = 4;

            if ((desiredSlots > 0 || job->fusionLinks >= 0) && g_fnEnsureItemHasEnchantmentComponent) {
                QItemEnchantmentComponentRaw* ec = (QItemEnchantmentComponentRaw*)g_fnEnsureItemHasEnchantmentComponent(frame, createdItem, nullptr);
                if (ec) {
                    if (itemCopy.isUnique) {
                        // Unique items: GetGemSlotCount = Clamp(baseRaritySlots + ExtraGemSlots, 0, 4)
                        // GetFusionLinkCount automatically returns 1 whenever GetGemSlotCount >= 2!
                        int curSlots = g_fnGetGemSlotCount ? g_fnGetGemSlotCount(frame, createdItem, nullptr) : 1;
                        if (desiredSlots > 0 && curSlots < desiredSlots) {
                            int nextExtra = (int)ec->ExtraGemSlots + (desiredSlots - curSlots);
                            if (nextExtra > 4) nextExtra = 4;
                            ec->ExtraGemSlots = (uint8_t)nextExtra;
                        } else if (job->gemSlotCount > 0 && curSlots > desiredSlots && ec->ExtraGemSlots > 0) {
                            int reduce = curSlots - desiredSlots;
                            ec->ExtraGemSlots = (reduce >= (int)ec->ExtraGemSlots) ? 0 : (uint8_t)(ec->ExtraGemSlots - reduce);
                        }
                    } else {
                        // Non-unique items (CanUsePotential == true):
                        // Potential[4] (+0x08) = FusionLinkCount, Potential[5] (+0x09) = PotentialGemSlotCount
                        if (desiredSlots > 0) {
                            if (job->gemSlotCount > 0 || ec->Potential[5] < (uint8_t)desiredSlots) {
                                ec->Potential[5] = (uint8_t)desiredSlots;
                            }
                        }
                        int actualSlots = (int)ec->Potential[5];
                        int maxLinks = actualSlots / 2; // 2..3 slots -> 1 link (0+1), 4 slots -> 2 links (0+1, 2+3)
                        if (job->fusionLinks >= 0) {
                            int fl = job->fusionLinks;
                            if (fl > maxLinks) fl = maxLinks;
                            ec->Potential[4] = (uint8_t)fl;
                        } else if (actualSlots >= 2 && ec->Potential[4] == 0) {
                            ec->Potential[4] = (uint8_t)((targetRarity == 0 && actualSlots >= 4) ? 2 : 1);
                        }
                    }
                }
            }

            // Custom gem sockets (slots 0..3)
            if (hasAnyGem && g_fnSetGemSlot) {
                if (g_fnClearGemSlots) g_fnClearGemSlots(frame, createdItem, nullptr);
                int maxGems = (desiredSlots > 0) ? desiredSlots : 4;
                if (maxGems > 4) maxGems = 4;
                for (int s = 0; s < maxGems && s < (int)job->gems.size(); ++s) {
                    if (job->gems[s] != 0) {
                        g_fnSetGemSlot(frame, createdItem, job->gems[s], s, nullptr);
                    }
                }
            }

            // Cloned / custom weapon runes (preserves original weapon runes when cloning equipped/bag weapons!)
            if (!job->weaponRunes.empty() && itemCopy.className == "WeaponStaticData" && itemCopy.filterType != 23 &&
                g_fnWeaponGetRuneSlots && g_fnGetWeaponComp && g_fnWeaponSetRuneComp) {
                QSpanHeroRuneSlot dummySpan = {};
                g_fnWeaponGetRuneSlots(&dummySpan, frame, createdItem, nullptr);
                void* wcMi = ReadInitMiSlot(g_miSlotWeaponComp);
                void* wc = wcMi ? g_fnGetWeaponComp(&createdItem, frame, wcMi) : nullptr;
                if (wc && (uintptr_t)wc > 0x10000) {
                    int hwSlots = g_fnWeaponGetRunesSlotCount ? g_fnWeaponGetRunesSlotCount(itemCopy.handType, nullptr) : 4;
                    if (hwSlots < 1) hwSlots = 4;
                    if (hwSlots > 8) hwSlots = 8;
                    int maxR = (int)job->weaponRunes.size();
                    if (maxR > hwSlots) maxR = hwSlots;
                    for (int r = 0; r < maxR; ++r) {
                        int64_t rg = job->weaponRunes[r];
                        int64_t cur = g_fnWeaponGetRune ? g_fnWeaponGetRune(frame, createdItem, r, nullptr) : 0;
                        if (cur != 0 && cur == rg) {
                            if (g_fnWeaponUnlockSlotComp) g_fnWeaponUnlockSlotComp(frame, wc, r, nullptr);
                            continue;
                        }
                        if (cur != 0 && g_fnWeaponClearSlot) {
                            g_fnWeaponClearSlot(frame, createdItem, r, nullptr);
                        }
                        if (rg != 0) {
                            if (g_fnWeaponUnlockSlotComp) g_fnWeaponUnlockSlotComp(frame, wc, r, nullptr);
                            g_fnWeaponSetRuneComp(frame, wc, r, rg, nullptr);
                        }
                    }
                }
            }

            // Recompute final item stats & durability via game's official ItemStatsAPI
            if (g_fnItemStatsInitialize) {
                g_fnItemStatsInitialize(frame, createdItem, nullptr);
            }
        }
    }

    job->ok = true;
    job->message = (job->mode == "drop")
        ? ("已在角色脚下生成掉落光点: " + itemCopy.nameZh + " x" + std::to_string(count))
        : ("已直接放入背包: " + itemCopy.nameZh + " x" + std::to_string(count));

    std::wstring wtitle = (job->mode == "drop") ? L"地面光点已生成" : L"物品已放入背包";
    std::wstring wsub = Utf8ToWide(itemCopy.nameZh + " x" + std::to_string(count));
    ShowToast(wtitle.c_str(), wsub.c_str());
    LogMsg("Spawn OK: mode=%s guid=%lld name=%s count=%d custom=%d lvl=%d rarity=%d ench=%zu gems=%zu itemRef=0x%llX pickup=0x%llX",
           job->mode.c_str(), (long long)job->itemGuid, itemCopy.nameZh.c_str(), count,
           job->customize ? 1 : 0, job->upgradeLevel, job->rarity, job->enchants.size(), job->gems.size(),
           (unsigned long long)createdItem, (unsigned long long)pickupEntity);
}

// Direct Class Insight Job Queue & Live Snapshot
struct ClassInsightJob {
    int32_t classId = 0; // 0 = current equipped class, -1 = all 24 classes, >0 = specific CharacterClass
    int32_t amount = 0;  // 1..60000
    bool done = false;
    bool ok = false;
    std::string message;
};

static std::mutex g_classInsightMutex;
static std::condition_variable g_classInsightCv;
static std::vector<ClassInsightJob*> g_classInsightQueue;
static std::mutex g_classSnapshotMutex;
static int32_t g_liveCurrentClass = 0;
static std::unordered_map<int32_t, uint16_t> g_liveClassPoints;
static uint64_t g_lastClassSnapshotTick = 0;

static const int32_t ALL_24_CLASSES[24] = {
    4, 31, 37, 12,   // 本源神教团
    24, 22, 21, 1,   // 猎人公会
    17, 11, 30, 27,  // 圣城卫队
    10, 2, 3, 29,    // 赶海人
    15, 34, 25, 16,  // 断手会
    8, 40, 7, 9      // 不言者
};

// Realm Difficulty Job Queue
struct RealmDifficultyJob {
    int32_t targetLevel = -1;
    bool done = false;
    bool ok = false;
    std::string message;
};

static std::mutex g_realmDiffMutex;
static std::condition_variable g_realmDiffCv;
static std::vector<RealmDifficultyJob*> g_realmDiffQueue;

static void* GetHeroClassCompOnSimThread(void* frame, uint64_t hero, bool allowLazyInit) {
    if (!frame || !hero || !g_fnTryGetClassComp || !g_miSlotClassComp) return nullptr;
    void* mi = ReadInitMiSlot(g_miSlotClassComp);
    if (!mi && allowLazyInit && g_fnAddCurrentClassPoints) {
        g_fnAddCurrentClassPoints(frame, hero, 0, nullptr);
        mi = ReadInitMiSlot(g_miSlotClassComp);
    }
    if (!mi) return nullptr;
    void* comp = nullptr;
    if (!g_fnTryGetClassComp(hero, frame, &comp, mi)) return nullptr;
    return comp;
}

static void RefreshClassInsightSnapshotOnSimThread(void* frame, uint64_t hero, bool allowLazyInit = false) {
    void* comp = GetHeroClassCompOnSimThread(frame, hero, allowLazyInit);
    if (!comp) return;
    int32_t curCls = *(int32_t*)((uintptr_t)comp + 0x2E8);
    std::unordered_map<int32_t, uint16_t> pts;
    if (g_fnGetClassData) {
        for (int i = 0; i < 24; ++i) {
            int32_t cid = ALL_24_CLASSES[i];
            void* packed = g_fnGetClassData(comp, cid, nullptr);
            if (packed) {
                pts[cid] = *(uint16_t*)((uintptr_t)packed + 0x08);
            }
        }
    }
    std::lock_guard<std::mutex> lk(g_classSnapshotMutex);
    g_liveCurrentClass = curCls;
    g_liveClassPoints = std::move(pts);
}

static void ExecuteClassInsightJobOnSimThread(void* frame, uint64_t hero, ClassInsightJob* job) {
    if (!g_fnAddPointsToClass) {
        job->ok = false;
        job->message = "职业洞察接口未就绪";
        return;
    }
    void* comp = GetHeroClassCompOnSimThread(frame, hero, true);
    if (!comp) {
        job->ok = false;
        job->message = "未获取到角色职业组件，请确认已进入世界";
        return;
    }
    int32_t amt = job->amount;
    if (amt < 1) amt = 1;
    if (amt > 60000) amt = 60000;
    uint16_t pts = (uint16_t)amt;

    if (job->classId == -1) {
        for (int i = 0; i < 24; ++i) {
            g_fnAddPointsToClass(frame, hero, comp, ALL_24_CLASSES[i], pts, 0, nullptr);
        }
        RefreshClassInsightSnapshotOnSimThread(frame, hero, true);
        job->ok = true;
        job->message = "已为全部 24 个职业各增加 " + std::to_string(amt) + " 点洞察值";
        ShowToast(L"全部 24 职业洞察已到账", Utf8ToWide("+" + std::to_string(amt) + " 职业洞察值").c_str());
        LogMsg("ClassInsight ALL 24 classes +%d OK", amt);
        return;
    }

    int32_t targetCls = job->classId;
    if (targetCls == 0) {
        targetCls = *(int32_t*)((uintptr_t)comp + 0x2E8);
        if (targetCls <= 0) {
            job->ok = false;
            job->message = "当前未装备对应职业武器，请先在下方点选具体职业";
            return;
        }
    }

    g_fnAddPointsToClass(frame, hero, comp, targetCls, pts, 0, nullptr);
    RefreshClassInsightSnapshotOnSimThread(frame, hero, true);

    uint16_t afterPts = 0;
    {
        std::lock_guard<std::mutex> lk(g_classSnapshotMutex);
        auto it = g_liveClassPoints.find(targetCls);
        if (it != g_liveClassPoints.end()) afterPts = it->second;
    }
    job->ok = true;
    job->message = "已增加 " + std::to_string(amt) + " 点洞察值（当前可用：" + std::to_string(afterPts) + "）";
    ShowToast(L"职业洞察已直接到账", Utf8ToWide("+" + std::to_string(amt) + "  (当前可用 " + std::to_string(afterPts) + ")").c_str());
    LogMsg("ClassInsight classId=%d +%d -> now=%u", targetCls, amt, (unsigned)afterPts);
}

static void* SafeGetPlagueSystemState(void* frame) {
    if (!frame || !g_fnGetPlagueSystemState) return nullptr;
    void* p290 = *(void**)((uintptr_t)frame + 0x290);
    if (!p290 || (uintptr_t)p290 < 0x10000) return nullptr;
    void* p70 = *(void**)((uintptr_t)p290 + 0x70);
    if (!p70 || (uintptr_t)p70 < 0x10000) return nullptr;
    return g_fnGetPlagueSystemState(frame, nullptr);
}

static void* SafeGetEscalationDirector(void* frame) {
    if (!frame || !g_fnGetEscalationDirector) return nullptr;
    void* simCfg = *(void**)((uintptr_t)frame + 0x378);
    if (!simCfg || (uintptr_t)simCfg < 0x10000) return nullptr;
    void* runCfg = *(void**)((uintptr_t)simCfg + 0x100);
    if (!runCfg || (uintptr_t)runCfg < 0x10000) return nullptr;
    void* dir = g_fnGetEscalationDirector(frame, nullptr);
    return (dir && (uintptr_t)dir > 0x10000) ? dir : nullptr;
}

static void RefreshPlagueSnapshotOnSimThread(void* frame) {
    if (!frame) return;
    PlagueStateSnapshot snap;
    void* state = SafeGetPlagueSystemState(frame);
    if (state && (uintptr_t)state > 0x10000) {
        snap.infectionLevel = *(int32_t*)((uintptr_t)state + 0xBC);
        snap.currentExp = (double)(*(int64_t*)((uintptr_t)state + 0xA0)) / 65536.0;
        snap.hasOutbreak = (*(uint8_t*)((uintptr_t)state + 0xC4)) != 0;
        snap.valid = true;
    }
    if (g_fnAreAnyPlagueRunsActive) {
        snap.anyRunsActive = g_fnAreAnyPlagueRunsActive(frame, nullptr) != 0;
    }
    if (void* escDir = SafeGetEscalationDirector(frame)) {
        if (g_fnIsEscalationActive) {
            snap.escalationActive = g_fnIsEscalationActive(escDir, frame, nullptr) != 0;
        }
        if (g_fnGetEscalationState) {
            void* escState = g_fnGetEscalationState(escDir, frame, nullptr);
            if (escState && (uintptr_t)escState > 0x10000) {
                snap.escalationLevel = *(int32_t*)((uintptr_t)escState + 0x18);
                snap.pendingEscalationLevel = *(int32_t*)((uintptr_t)escState + 0x20);
                snap.valid = true;
            }
        }
    }
    void* simCfg = *(void**)((uintptr_t)frame + 0x378);
    if (simCfg && (uintptr_t)simCfg > 0x10000) {
        void* runCfg = *(void**)((uintptr_t)simCfg + 0x100);
        if (runCfg && (uintptr_t)runCfg > 0x10000) {
            Il2CppArrayHeader* expArr = *(Il2CppArrayHeader**)((uintptr_t)runCfg + 0x40);
            if (expArr && (uintptr_t)expArr > 0x10000 && expArr->max_length > 0 && expArr->max_length <= 64) {
                snap.maxInfectionLevel = (int32_t)expArr->max_length;
            }
        }
        void* pCfg = *(void**)((uintptr_t)simCfg + 0x138);
        if (pCfg && (uintptr_t)pCfg > 0x10000) {
            snap.globalPlagueMin = *(int32_t*)((uintptr_t)pCfg + 0x20);
            snap.globalPlagueMax = *(int32_t*)((uintptr_t)pCfg + 0x24);
        }
    }
    void* globals = *(void**)((uintptr_t)frame + 0x368);
    if (globals && (uintptr_t)globals > 0x10000) {
        int64_t gFp = *(int64_t*)((uintptr_t)globals + 0xB38);
        snap.globalPlagueLevel = (int32_t)(gFp >> 16);
        snap.valid = true;
    }
    std::lock_guard<std::mutex> lk(g_plagueSnapMutex);
    g_livePlagueSnap = snap;
}

static void ExecutePlagueLevelJobOnSimThread(void* frame, PlagueLevelJob* job) {
    if (!frame) {
        job->ok = false;
        job->message = "未检测到活跃模拟帧";
        return;
    }
    std::string parts;
    bool changed = false;

    // 1. World Map / Active Outbreak Escalation Level (1..3, displayed on the world map as "等级 1/2/3")
    int32_t reqEsc = job->setEscalationLevel;
    if (reqEsc < 0 && job->setInfectionLevel >= 1) {
        // Backward compatibility: if caller sent infectionLevel 1..3+, also sync EscalationLevel (clamped 1..3)
        reqEsc = job->setInfectionLevel;
    }
    if (reqEsc >= 1) {
        int32_t escLvl = (reqEsc > 3) ? 3 : reqEsc; // PTR Escalation max is 3 (等级 1/2/3)
        if (void* escDir = SafeGetEscalationDirector(frame)) {
            void* escState = g_fnGetEscalationState ? g_fnGetEscalationState(escDir, frame, nullptr) : nullptr;
            bool escAct = g_fnIsEscalationActive ? (g_fnIsEscalationActive(escDir, frame, nullptr) != 0) : false;
            if (escState && (uintptr_t)escState > 0x10000) {
                int32_t prevEsc = *(int32_t*)((uintptr_t)escState + 0x18);
                if (g_fnSetEscalationLevel) {
                    g_fnSetEscalationLevel(escDir, frame, escLvl, nullptr); // sets state+0x18 & fires map/UI event!
                } else {
                    *(int32_t*)((uintptr_t)escState + 0x18) = escLvl;
                }
                // Clear pending override when active; pre-seed pending override when inactive so next outbreak starts at escLvl
                *(int32_t*)((uintptr_t)escState + 0x20) = escAct ? 0 : escLvl;
                if (g_fnRaisePlagueAmplifiersChanged) {
                    g_fnRaisePlagueAmplifiersChanged(frame, nullptr);
                }
                changed = true;
                parts += "地图瘟疫规模 " + std::to_string(prevEsc) + " → " + std::to_string(escLvl) + " 级";
                if (!escAct) parts += "（已预设，下次触发瘟疫生效）";
                LogMsg("Plague EscalationLevel changed: %d -> %d (active=%d)", prevEsc, escLvl, escAct ? 1 : 0);
            }
        }
    }

    // 2. Effigy-Offering Infection Level (PlagueSystemStateComponent + 0xBC)
    if (job->setInfectionLevel >= 0) {
        void* state = SafeGetPlagueSystemState(frame);
        if (state && (uintptr_t)state > 0x10000) {
            int32_t lvl = job->setInfectionLevel;
            if (lvl < 0) lvl = 0;
            if (lvl > 3) lvl = 3;
            int32_t prev = *(int32_t*)((uintptr_t)state + 0xBC);
            *(int32_t*)((uintptr_t)state + 0xBC) = lvl;
            *(int64_t*)((uintptr_t)state + 0xA0) = 0; // reset progress bar for clean transition
            if (g_fnRaisePlagueAmplifiersChanged) {
                g_fnRaisePlagueAmplifiersChanged(frame, nullptr);
            }
            changed = true;
            if (!parts.empty()) parts += "；";
            parts += "献祭感染强化 " + std::to_string(prev) + " → " + std::to_string(lvl) + " 级";
            LogMsg("Plague InfectionLevel changed: %d -> %d", prev, lvl);
        } else if (!changed) {
            job->ok = false;
            job->message = "未读取到当前国度的瘟疫状态组件（请先进入国度世界）";
            return;
        }
    }

    // 3. Global Realm Plague Level (Globals + 0xB38)
    if (job->setGlobalLevel >= 0) {
        void* globals = *(void**)((uintptr_t)frame + 0x368);
        if (!globals || (uintptr_t)globals < 0x10000) {
            job->ok = false;
            job->message = "未读取到国度全局数据";
            return;
        }
        int32_t glvl = job->setGlobalLevel;
        if (glvl < 0) glvl = 0;
        if (glvl > 60) glvl = 60;
        int32_t prevG = (int32_t)((*(int64_t*)((uintptr_t)globals + 0xB38)) >> 16);
        *(int64_t*)((uintptr_t)globals + 0xB38) = ((int64_t)glvl) << 16;
        if (g_fnEventGlobalPlagueTick) {
            g_fnEventGlobalPlagueTick((uint8_t*)frame + 0x3B0, glvl, nullptr);
        }
        changed = true;
        if (!parts.empty()) parts += "；";
        parts += "全局瘟疫等级 " + std::to_string(prevG) + " → " + std::to_string(glvl);
        LogMsg("GlobalPlagueLevel changed: %d -> %d", prevG, glvl);
    }

    RefreshPlagueSnapshotOnSimThread(frame);
    if (changed) {
        job->ok = true;
        job->message = "已动态修改：" + parts + "（已实时同步地图与区域强化）";
        ShowToast(L"瘟疫等级已动态修改", Utf8ToWide(parts).c_str());
    } else {
        job->ok = false;
        job->message = "未指定要修改的瘟疫等级参数";
    }
}

static void ExecuteRealmDifficultyJobOnSimThread(void* frame, RealmDifficultyJob* job) {
    if (!frame || !g_fnSetRealmDifficulty) {
        job->ok = false;
        job->message = "国度难度接口未就绪";
        return;
    }
    int32_t lvl = job->targetLevel;
    if (lvl < 0 || lvl > 255) {
        job->ok = false;
        job->message = "无效的难度档位值";
        return;
    }
    if (g_fnIsValidRealmDifficulty && !g_fnIsValidRealmDifficulty((uint8_t)lvl, nullptr)) {
        job->ok = false;
        job->message = "当前版本不认可该难度枚举值：" + std::to_string(lvl);
        return;
    }
    void* globals = *(void**)((uintptr_t)frame + 0x368);
    int32_t prev = globals ? (int32_t)(*(uint8_t*)((uintptr_t)globals + 0xBA0)) : -1;
    // Also clear any PTR RuntimeConfig UseRealmDifficultyOverride flag (0x8000) & sync override byte (+0x34)
    void* rtCfgWrap = *(void**)((uintptr_t)frame + 0x370);
    if (rtCfgWrap && (uintptr_t)rtCfgWrap > 0x10000) {
        void* rtCfg = *(void**)((uintptr_t)rtCfgWrap + 0x10);
        if (rtCfg && (uintptr_t)rtCfg > 0x10000) {
            *(uint32_t*)((uintptr_t)rtCfg + 0x30) &= ~0x8000u;
            *(uint8_t*)((uintptr_t)rtCfg + 0x34) = (uint8_t)lvl;
        }
    }
    g_fnSetRealmDifficulty(frame, (uint8_t)lvl, nullptr);
    int32_t after = globals ? (int32_t)(*(uint8_t*)((uintptr_t)globals + 0xBA0)) : lvl;
    g_liveRealmDifficulty.store(after, std::memory_order_release);

    std::string lvlName = std::to_string(after);
    for (const auto& kv : g_realmDifficultyLevels) {
        if (kv.first == after) { lvlName = kv.second + " (" + std::to_string(after) + ")"; break; }
    }
    job->ok = true;
    job->message = "国度难度已修改为 " + lvlName + "（已解除 PTR 强制回滚，返回主菜单并重进即可生效）";
    ShowToast(L"国度难度已修改", Utf8ToWide(lvlName + " · 返回主菜单即可保存").c_str());
    LogMsg("SetRealmDifficulty: %d -> %d (%s)", prev, after, lvlName.c_str());
}

static bool ContainsCI(const std::string& hay, const char* needle) {
    if (!needle || !*needle) return false;
    size_t nlen = strlen(needle);
    if (hay.size() < nlen) return false;
    for (size_t i = 0; i + nlen <= hay.size(); ++i) {
        size_t j = 0;
        while (j < nlen && tolower((unsigned char)hay[i + j]) == tolower((unsigned char)needle[j])) ++j;
        if (j == nlen) return true;
    }
    return false;
}

static bool ReadEnemyTypeFromNpcObj(void* npcObj, int32_t& outType) {
    if (!npcObj || (uintptr_t)npcObj < 0x10000 || !g_il2cpp.field_get_offset || !g_il2cpp.field_get_type) return false;
    const Il2CppClass* k = g_il2cpp.object_get_class(npcObj);
    for (int up = 0; k && up < 8; ++up) {
        void* iter = nullptr;
        while (auto f = g_il2cpp.class_get_fields(k, &iter)) {
            if (g_il2cpp.field_get_flags(f) & 0x10) continue;
            const Il2CppType* ft = g_il2cpp.field_get_type(f);
            char* tn = ft ? g_il2cpp.type_get_name(ft) : nullptr;
            bool match = (tn && strstr(tn, "EnemyType") != nullptr && strstr(tn, "Filter") == nullptr);
            if (tn) g_il2cpp.il2cpp_free(tn);
            if (match) {
                size_t off = g_il2cpp.field_get_offset(f);
                outType = *(int32_t*)((uintptr_t)npcObj + off);
                return true;
            }
        }
        k = g_il2cpp.class_get_parent(k);
    }
    return false;
}

static void RefreshNpcSpawnersOnSimThread(void* frame) {
    if (!frame) return;
    void* ids = *(void**)((uintptr_t)frame + 0x220);
    if (!ids || (uintptr_t)ids < 0x10000) return;

    void* spStorage = *(void**)((uintptr_t)ids + 0xE8);
    if (!spStorage || (uintptr_t)spStorage < 0x10000) return;
    Il2CppListHeader* spList = *(Il2CppListHeader**)((uintptr_t)spStorage + 0x10);
    void* spDict = *(void**)((uintptr_t)spStorage + 0x18);
    if (!spList || (uintptr_t)spList < 0x10000 || !spList->items || spList->size <= 0 || spList->size > 60000) return;
    if (!spDict || (uintptr_t)spDict < 0x10000) return;

    if (ids == g_lastSpawnerIdsPtr && spList->size == g_lastSpawnerCount) return;
    // Static NPC/Boss catalog only needs scanning once unless spawner count actually grows;
    // prevents re-scanning on realm reload (where InstanceDataStorage gets a new pointer).
    {
        std::lock_guard<std::mutex> lk(g_npcCatalogMutex);
        if (!g_spawnerNpcs.empty() && spList->size == g_lastSpawnerCount) {
            g_lastSpawnerIdsPtr = ids;
            return;
        }
    }
    // Commit cursor upfront so a transient error can NEVER cause a 60 FPS retry loop!
    g_lastSpawnerIdsPtr = ids;
    g_lastSpawnerCount = spList->size;

    void* npcStorage = *(void**)((uintptr_t)ids + 0xC0);
    void* entStorage = *(void**)((uintptr_t)ids + 0xD8);
    Il2CppListHeader* npcList = (npcStorage && (uintptr_t)npcStorage > 0x10000) ? *(Il2CppListHeader**)((uintptr_t)npcStorage + 0x10) : nullptr;
    Il2CppListHeader* entList = (entStorage && (uintptr_t)entStorage > 0x10000) ? *(Il2CppListHeader**)((uintptr_t)entStorage + 0x10) : nullptr;

    Il2CppArrayHeader* bucketsArr = *(Il2CppArrayHeader**)((uintptr_t)spDict + 0x10);
    Il2CppArrayHeader* entriesArr = *(Il2CppArrayHeader**)((uintptr_t)spDict + 0x18);
    if (!bucketsArr || (uintptr_t)bucketsArr < 0x10000 || !entriesArr || (uintptr_t)entriesArr < 0x10000) return;
    size_t bucketCnt = bucketsArr->max_length;
    size_t entryCnt = entriesArr->max_length;
    if (bucketCnt == 0 || bucketCnt > 200000 || entryCnt == 0 || entryCnt > 200000) return;

    int32_t* buckets = (int32_t*)((uintptr_t)bucketsArr + 0x20);
    DotNetDictEntryI64I32* entries = (DotNetDictEntryI64I32*)((uintptr_t)entriesArr + 0x20);
    void** spArr = (void**)((uintptr_t)spList->items + 0x20);
    void** npcArr = (npcList && npcList->items && npcList->size > 0) ? (void**)((uintptr_t)npcList->items + 0x20) : nullptr;
    void** entArr = (entList && entList->items && entList->size > 0) ? (void**)((uintptr_t)entList->items + 0x20) : nullptr;

    std::vector<NpcSpawnerRecord> found;
    std::unordered_map<uint64_t, size_t> dedup;
    int bossCount = 0;

    static const char* kBossKeywords[] = {
        "boss", "warrick", "darak", "riven", "echoknight", "wingedbrood",
        "caretaker", "huntress", "drownedmaw", "torncrusader", "outsider",
        "seline", "themany", "speaker", "miniboss", "plagueboss", "crucibleboss",
        "torn_colossus", "spiderbat", "twins", "adversary", "cyvion"
    };
    static const char* kExcludeKeywords[] = {
        "vendor", "citizen", "villager", "dummy", "cinematic", "prop", "ambient", "critter", "bird", "rat", "fish"
    };

    for (size_t b = 0; b < bucketCnt; ++b) {
        int32_t idx = buckets[b] - 1;
        int guard = 0;
        while (idx >= 0 && (size_t)idx < entryCnt && guard++ < 64) {
            const auto& e = entries[idx];
            idx = e.next;
            int64_t spGuid = e.key;
            int32_t spId = e.value;
            if (spGuid == 0 || spId <= 0 || spId > spList->size) continue;
            void* spObj = spArr[spId - 1];
            if (!spObj || (uintptr_t)spObj < 0x10000) continue;

            int32_t entityId = *(int32_t*)((uintptr_t)spObj + 0x1C);
            int32_t npcDataId = *(int32_t*)((uintptr_t)spObj + 0x20);
            if (npcDataId <= 0) continue;

            void* npcObj = (npcArr && npcDataId > 0 && npcDataId <= npcList->size) ? npcArr[npcDataId - 1] : nullptr;
            void* entObj = (entArr && entityId > 0 && entityId <= entList->size) ? entArr[entityId - 1] : nullptr;
            if (!npcObj || (uintptr_t)npcObj < 0x10000) continue;

            int64_t npcGuid = *(int64_t*)((uintptr_t)npcObj + 0x18);
            int64_t entGuid = (entObj && (uintptr_t)entObj > 0x10000) ? *(int64_t*)((uintptr_t)entObj + 0x18) : 0;
            uint64_t dk = ((uint64_t)npcGuid * 1315423911ULL) ^ (uint64_t)entGuid;
            if (dedup.find(dk) != dedup.end()) continue;

            NpcSpawnerRecord rec;
            rec.spawnerGuid = spGuid;
            rec.npcGuid = npcGuid;
            rec.entityGuid = entGuid;
            // Read native AssetObject.Path (+0x10) directly first (zero C# call, zero exception risk!).
            rec.npcPath = Il2CppStringToUtf8(*(Il2CppString**)((uintptr_t)npcObj + 0x10));
            if (entObj && (uintptr_t)entObj > 0x10000) {
                rec.entityPath = Il2CppStringToUtf8(*(Il2CppString**)((uintptr_t)entObj + 0x10));
            }
            // Only invoke Frame::FindAssetName via exception-safe il2cpp_runtime_invoke so a managed
            // NullReferenceException in RuntimeAssetResolutionContext.FindName can NEVER escape into
            // CommandProcessingSystem and trigger "Unstable environment, too many exceptions"!
            static bool s_findAssetNameSafe = true;
            auto safeFindName = [&](int64_t guid) -> std::string {
                if (!s_findAssetNameSafe || guid == 0 || !g_miFrameFindAssetName || !g_il2cpp.runtime_invoke) return "";
                void* params[1] = { &guid };
                void* exc = nullptr;
                void* ret = g_il2cpp.runtime_invoke(g_miFrameFindAssetName, frame, params, &exc);
                if (exc != nullptr) {
                    s_findAssetNameSafe = false;
                    LogMsg("WARN: Frame::FindAssetName threw managed exception during spawner scan; disabling fallback safely");
                    return "";
                }
                return Il2CppStringToUtf8((Il2CppString*)ret);
            };
            if (rec.spawnerPath.empty() && spGuid != 0) rec.spawnerPath = safeFindName(spGuid);
            if (rec.npcPath.empty() && npcGuid != 0) rec.npcPath = safeFindName(npcGuid);
            if (rec.entityPath.empty() && entGuid != 0) rec.entityPath = safeFindName(entGuid);
            rec.shortId = BaseNameFromPath(!rec.entityPath.empty() ? rec.entityPath : (!rec.npcPath.empty() ? rec.npcPath : rec.spawnerPath));
            if (rec.shortId.empty()) rec.shortId = "NPC_" + std::to_string(npcDataId);
            rec.nameZh = rec.shortId;

            int32_t et = 0;
            if (ReadEnemyTypeFromNpcObj(npcObj, et)) {
                rec.enemyType = et;
                auto eit = g_enemyTypeNames.find(et);
                if (eit != g_enemyTypeNames.end()) rec.enemyTypeName = eit->second;
            }

            std::string combined = rec.npcPath + " " + rec.entityPath + " " + rec.shortId + " " + rec.enemyTypeName;
            bool excluded = false;
            for (const char* ex : kExcludeKeywords) {
                if (ContainsCI(combined, ex)) { excluded = true; break; }
            }
            bool isBoss = ContainsCI(rec.enemyTypeName, "boss");
            if (!isBoss && !excluded) {
                for (const char* bk : kBossKeywords) {
                    if (ContainsCI(combined, bk)) { isBoss = true; break; }
                }
            }
            if (excluded && !ContainsCI(rec.enemyTypeName, "boss")) continue;

            rec.isBoss = isBoss;
            if (isBoss) bossCount++;
            dedup[dk] = found.size();
            found.push_back(std::move(rec));
        }
    }

    std::sort(found.begin(), found.end(), [](const NpcSpawnerRecord& a, const NpcSpawnerRecord& b) {
        if (a.isBoss != b.isBoss) return a.isBoss > b.isBoss;
        return a.shortId < b.shortId;
    });

    {
        std::lock_guard<std::mutex> lk(g_npcCatalogMutex);
        g_spawnerNpcs = std::move(found);
        g_spawnerNpcByGuid.clear();
        int32_t bGuidCnt = 0;
        for (size_t i = 0; i < g_spawnerNpcs.size(); ++i) {
            g_spawnerNpcByGuid[g_spawnerNpcs[i].spawnerGuid] = i;
            if (g_spawnerNpcs[i].isBoss && g_spawnerNpcs[i].npcGuid != 0 && bGuidCnt < 256) {
                bool dup = false;
                for (int32_t j = 0; j < bGuidCnt; ++j) {
                    if (g_bossNpcGuidTable[j] == g_spawnerNpcs[i].npcGuid) { dup = true; break; }
                }
                if (!dup) g_bossNpcGuidTable[bGuidCnt++] = g_spawnerNpcs[i].npcGuid;
            }
        }
        g_bossNpcGuidCount.store(bGuidCnt, std::memory_order_release);
        g_warmNpcIdx = 0;
        g_lastSpawnerIdsPtr = ids;
        g_lastSpawnerCount = spList->size;
    }
    LogMsg("InstanceDataStorage scanned: %zu unique spawnable NPCs (%d bosses) from %d spawners",
           g_spawnerNpcs.size(), bossCount, spList->size);
}

static void RecordSeenBossEntity(uint64_t entity) {
    if (entity == 0) return;
    for (int i = 0; i < 64; ++i) {
        if (g_seenBossRing[i].load(std::memory_order_relaxed) == entity) return;
    }
    uint32_t slot = g_seenBossRingHead.fetch_add(1, std::memory_order_relaxed) & 63u;
    g_seenBossRing[slot].store(entity, std::memory_order_relaxed);
}

static void RecordSeenEnemyEntity(uint64_t entity) {
    if (entity == 0) return;
    for (int i = 0; i < 256; ++i) {
        if (g_seenEnemyRing[i].load(std::memory_order_relaxed) == entity) return;
    }
    uint32_t slot = g_seenEnemyRingHead.fetch_add(1, std::memory_order_relaxed) & 255u;
    g_seenEnemyRing[slot].store(entity, std::memory_order_relaxed);
}

enum class NpcHpCategory { None = 0, Boss = 1, Enemy = 2 };

static NpcHpCategory ClassifyNpcHpCategoryFast(void* frame, uint64_t entity) {
    if (!frame || entity == 0 || !g_fnGetNpcData) return NpcHpCategory::None;
    if (entity == g_liveHero.load(std::memory_order_relaxed)) return NpcHpCategory::None;
    void* npcData = g_fnGetNpcData(frame, entity, nullptr);
    if (!npcData || (uintptr_t)npcData < 0x10000) return NpcHpCategory::None;
    int32_t enemyType = *(int32_t*)((uintptr_t)npcData + 0x30);
    uint64_t mask = g_bossEnemyTypeMask.load(std::memory_order_relaxed);
    if (enemyType >= 0 && enemyType < 64 && ((mask >> enemyType) & 1ULL)) {
        return NpcHpCategory::Boss;
    }
    int64_t npcGuid = *(int64_t*)((uintptr_t)npcData + 0x18);
    int32_t cnt = g_bossNpcGuidCount.load(std::memory_order_acquire);
    for (int32_t i = 0; i < cnt; ++i) {
        if (g_bossNpcGuidTable[i] == npcGuid) return NpcHpCategory::Boss;
    }
    // Non-Boss combat enemies: 0=Normal, 1=Giant, 2=Elite, 5=PlotEnemy (exclude 4=Critters)
    if (enemyType == 0 || enemyType == 1 || enemyType == 2 || enemyType == 5) {
        return NpcHpCategory::Enemy;
    }
    return NpcHpCategory::None;
}

static bool IsBossEntityFast(void* frame, uint64_t entity) {
    return ClassifyNpcHpCategoryFast(frame, entity) == NpcHpCategory::Boss;
}

static int64_t Hook_GetStatValue(void* statsComp, void* frame, uint64_t entity, int32_t statType, void* extraMod, void* methodInfo) {
    int64_t val = g_origGetStatValue(statsComp, frame, entity, statType, extraMod, methodInfo);
    if (statType != 0 /* StatType::MaxHealth */ || val <= 0 || !frame || entity == 0) {
        return val;
    }
    if (entity == g_liveHero.load(std::memory_order_relaxed)) {
        return val;
    }
    NpcHpCategory cat = ClassifyNpcHpCategoryFast(frame, entity);
    if (cat == NpcHpCategory::Boss) {
        RecordSeenBossEntity(entity);
        double mult = g_bossHpMultiplier.load(std::memory_order_relaxed);
        if (mult != 1.0) {
            double scaled = (double)val * mult;
            const double kMinHpFp = 10.0 * 65536.0;
            const double kMaxHpFp = 50000000.0 * 65536.0;
            if (scaled < kMinHpFp) scaled = kMinHpFp;
            if (scaled > kMaxHpFp) scaled = kMaxHpFp;
            return (int64_t)scaled;
        }
    } else if (cat == NpcHpCategory::Enemy) {
        RecordSeenEnemyEntity(entity);
        double mult = g_enemyHpMultiplier.load(std::memory_order_relaxed);
        if (mult != 1.0) {
            double scaled = (double)val * mult;
            const double kMinHpFp = 10.0 * 65536.0;
            const double kMaxHpFp = 50000000.0 * 65536.0;
            if (scaled < kMinHpFp) scaled = kMinHpFp;
            if (scaled > kMaxHpFp) scaled = kMaxHpFp;
            return (int64_t)scaled;
        }
    }
    return val;
}

static bool SyncEntityMaxHealthOnSimThread(void* frame, uint64_t entity) {
    if (!frame || entity == 0 || !g_gaBase || !g_fnFrameExists || !g_fnFrameExists(entity, frame)) return false;
    if (g_fnMarkStatsDirty) {
        g_fnMarkStatsDirty(frame, entity, nullptr);
    }
    if (!g_fnTryGetStatsComp || !g_fnTryGetHealthComp || !g_fnHealthSetMaxAmount || !g_origGetStatValue) return false;
    void* statsMi = ReadInitMiSlot(g_miSlotStatsComp);
    void* healthMi = ReadInitMiSlot(g_miSlotHealthComp);
    if (!statsMi || !healthMi) return false;
    void* statsComp = nullptr;
    void* healthComp = nullptr;
    if (!g_fnTryGetStatsComp(entity, frame, &statsComp, statsMi) || !statsComp) return false;
    if (!g_fnTryGetHealthComp(entity, frame, &healthComp, healthMi) || !healthComp) return false;
    QZeroStatModifierRaw zeroMod = {0, 0, 0};
    int64_t newMaxHp = Hook_GetStatValue(statsComp, frame, entity, 0 /* MaxHealth */, &zeroMod, nullptr);
    if (newMaxHp > 0) {
        g_fnHealthSetMaxAmount(healthComp, frame, entity, newMaxHp, 1 /* keepRatio */, nullptr);
        return true;
    }
    return false;
}

static void ClearSummonedBossBarSnapshot() {
    if (g_summonedBarCount.load(std::memory_order_acquire) == 0) return;
    {
        std::lock_guard<std::mutex> lk(g_summonedBarSnapMutex);
        g_summonedBarSnap.count = 0;
    }
    g_summonedBarCount.store(0, std::memory_order_release);
}

static void MaintainSummonedBossesOnSimThread(void* frame, uint64_t nowTick) {
    if (!frame || !g_fnFrameExists) return;
    bool needPrune = (nowTick - g_lastSummonedPruneTick >= 300);
    std::vector<uint64_t> toSync;
    std::vector<uint64_t> bossEntities;
    {
        std::lock_guard<std::mutex> lk(g_summonedBossMutex);
        if (g_summonedBosses.empty()) {
            g_liveSummonedCount.store(0, std::memory_order_release);
            ClearSummonedBossBarSnapshot();
            return;
        }
        bool anyPending = false;
        for (const auto& b : g_summonedBosses) {
            if (b.refreshCountdown > 0) { anyPending = true; break; }
        }
        if (needPrune || anyPending) {
            if (needPrune) g_lastSummonedPruneTick = nowTick;

            auto it = g_summonedBosses.begin();
            while (it != g_summonedBosses.end()) {
                if (!g_fnFrameExists(it->entity, frame)) {
                    it = g_summonedBosses.erase(it);
                    continue;
                }
                if (it->refreshCountdown > 0) {
                    it->refreshCountdown--;
                    if (it->refreshCountdown == 0) {
                        toSync.push_back(it->entity);
                    }
                }
                ++it;
            }
            g_liveSummonedCount.store((int32_t)g_summonedBosses.size(), std::memory_order_release);
        }
        bossEntities.reserve(4);
        for (const auto& b : g_summonedBosses) {
            if (b.isBoss && b.entity != 0) {
                bossEntities.push_back(b.entity);
                if (bossEntities.size() >= 4) break;
            }
        }
    }
    for (uint64_t ent : toSync) {
        SyncEntityMaxHealthOnSimThread(frame, ent);
    }

    // Publish live HP & Stagger snapshot for up to 4 summoned Bosses so vanilla BossStatsView renders them
    if (bossEntities.empty() || !g_gaBase || !g_fnTryGetHealthComp) {
        ClearSummonedBossBarSnapshot();
        return;
    }
    void* healthMi = ReadInitMiSlot(g_miSlotHealthComp);
    if (!healthMi) {
        ClearSummonedBossBarSnapshot();
        return;
    }
    void* staggerMi = ReadInitMiSlot(g_miSlotStaggerComp);
    bool staggerReady = (g_fnTryGetStaggerComp && g_fnGetStaggerRatio && staggerMi && !((uintptr_t)staggerMi & 1ULL));

    SummonedBossBarSnapshot nextSnap;
    nextSnap.count = 0;
    for (uint64_t ent : bossEntities) {
        if (!g_fnFrameExists(ent, frame)) continue;
        void* healthComp = nullptr;
        if (!g_fnTryGetHealthComp(ent, frame, &healthComp, healthMi) || !healthComp) continue;
        int64_t curHpFp = *(int64_t*)((uintptr_t)healthComp + 0x00);
        int64_t maxHpFp = *(int64_t*)((uintptr_t)healthComp + 0x28);
        if (maxHpFp <= 0 || curHpFp <= 0) continue; // dead Boss -> drop from bar immediately

        float hpRatio = (float)((double)curHpFp / (double)maxHpFp);
        if (hpRatio < 0.0f) hpRatio = 0.0f;
        if (hpRatio > 1.0f) hpRatio = 1.0f;

        float stRatio = 0.0f;
        bool hasStagger = false;
        if (staggerReady) {
            void* stComp = nullptr;
            if (g_fnTryGetStaggerComp(ent, frame, &stComp) && stComp) {
                int64_t stFp = g_fnGetStaggerRatio(stComp, nullptr);
                stRatio = (float)((double)stFp / 65536.0);
                if (stRatio < 0.0f) stRatio = 0.0f;
                if (stRatio > 1.0f) stRatio = 1.0f;
                hasStagger = true;
            }
        }

        SummonedBossBarItem& item = nextSnap.items[nextSnap.count++];
        item.entity = ent;
        item.healthRatio = hpRatio;
        item.staggerRatio = stRatio;
        item.hasStagger = hasStagger;
        if (nextSnap.count >= 4) break;
    }

    {
        std::lock_guard<std::mutex> lk(g_summonedBarSnapMutex);
        g_summonedBarSnap = nextSnap;
    }
    g_summonedBarCount.store(nextSnap.count, std::memory_order_release);
}

// ============================================================
// Hook 4: Vanilla BossStatsView::UpdateHudCore (Unity Main Thread)
// Drives the native Boss Health Bar (UGUI + CheeseUI) for summoned Bosses
// whenever no real vanilla Boss Battle or Duel override is active.
// ============================================================
static bool g_modDrivingBossBar = false;
static int32_t g_lastModBossBarCount = 0;
static uint64_t g_trackedBarEntities[4] = {0, 0, 0, 0};
static bool g_trackedBarBound[4] = {false, false, false, false};

static void ResetModBossBarTracking() {
    g_modDrivingBossBar = false;
    g_lastModBossBarCount = 0;
    for (int i = 0; i < 4; ++i) {
        g_trackedBarEntities[i] = 0;
        g_trackedBarBound[i] = false;
    }
}

static void Hook_BossStatsViewUpdateHudCore(void* thisBsv, void* frame, float deltaTime, uint64_t heroEntity, void* methodInfo) {
    if (!g_origBossStatsViewUpdateHudCore) return;
    if (!thisBsv || (uintptr_t)thisBsv < 0x10000) {
        g_origBossStatsViewUpdateHudCore(thisBsv, frame, deltaTime, heroEntity, methodInfo);
        return;
    }

    // Never interfere with Duel HUD override (+0x60) or an active real vanilla Boss Battle (+0x58)
    uint8_t isDuel = *(uint8_t*)((uintptr_t)thisBsv + 0x60);
    void* activeStrategy = *(void**)((uintptr_t)thisBsv + 0x58);
    if (isDuel != 0 || activeStrategy != nullptr) {
        if (g_modDrivingBossBar) ResetModBossBarTracking();
        g_origBossStatsViewUpdateHudCore(thisBsv, frame, deltaTime, heroEntity, methodInfo);
        return;
    }

    // Fast path: no summoned Bosses active
    if (g_summonedBarCount.load(std::memory_order_acquire) <= 0) {
        if (!g_modDrivingBossBar) {
            g_origBossStatsViewUpdateHudCore(thisBsv, frame, deltaTime, heroEntity, methodInfo);
            return;
        }
        // Let vanilla smoothly fade out alpha -> 0, then reset element count once invisible
        g_origBossStatsViewUpdateHudCore(thisBsv, frame, deltaTime, heroEntity, methodInfo);
        if (*(void**)((uintptr_t)thisBsv + 0x58) == nullptr) {
            void* cg = *(void**)((uintptr_t)thisBsv + 0x30);
            float alpha = (cg && g_fnCanvasGroupGetAlpha) ? g_fnCanvasGroupGetAlpha(cg, nullptr) : 0.0f;
            if (alpha <= 0.001f) {
                if (g_fnBossStatsViewSetElementsCount) {
                    g_fnBossStatsViewSetElementsCount(thisBsv, 0, nullptr);
                }
                ResetModBossBarTracking();
            }
        } else {
            ResetModBossBarTracking();
        }
        return;
    }

    // Snapshot alive summoned Bosses
    SummonedBossBarSnapshot snap;
    {
        std::lock_guard<std::mutex> lk(g_summonedBarSnapMutex);
        snap = g_summonedBarSnap;
    }

    // Filter against the current view frame so scene unload / despawn drops immediately
    SummonedBossBarItem live[4];
    int32_t liveCount = 0;
    for (int32_t i = 0; i < snap.count && i < 4; ++i) {
        if (snap.items[i].entity == 0) continue;
        if (frame && g_fnFrameExists && !g_fnFrameExists(snap.items[i].entity, frame)) continue;
        live[liveCount++] = snap.items[i];
    }

    if (liveCount <= 0) {
        g_origBossStatsViewUpdateHudCore(thisBsv, frame, deltaTime, heroEntity, methodInfo);
        if (g_modDrivingBossBar && *(void**)((uintptr_t)thisBsv + 0x58) == nullptr) {
            void* cg = *(void**)((uintptr_t)thisBsv + 0x30);
            float alpha = (cg && g_fnCanvasGroupGetAlpha) ? g_fnCanvasGroupGetAlpha(cg, nullptr) : 0.0f;
            if (alpha <= 0.001f) {
                if (g_fnBossStatsViewSetElementsCount) {
                    g_fnBossStatsViewSetElementsCount(thisBsv, 0, nullptr);
                }
                ResetModBossBarTracking();
            }
        }
        return;
    }

    // Run vanilla UpdateHudCore with dt=0 so if the player enters a real vanilla Boss arena,
    // vanilla immediately detects BossBattleDirector and takes over (+0x58 != nullptr),
    // while otherwise leaving CanvasGroup alpha untouched.
    g_origBossStatsViewUpdateHudCore(thisBsv, frame, 0.0f, heroEntity, methodInfo);
    if (*(uint8_t*)((uintptr_t)thisBsv + 0x60) != 0 || *(void**)((uintptr_t)thisBsv + 0x58) != nullptr) {
        if (g_modDrivingBossBar) ResetModBossBarTracking();
        return;
    }

    if (!g_fnBossStatsViewSetElementsCount || !g_fnBossStatsViewBlend || !g_fnSliderSetValue) {
        return;
    }

    if (!g_modDrivingBossBar || g_lastModBossBarCount != liveCount) {
        g_fnBossStatsViewSetElementsCount(thisBsv, liveCount, nullptr);
        g_lastModBossBarCount = liveCount;
        g_modDrivingBossBar = true;
    }

    void* listObj = *(void**)((uintptr_t)thisBsv + 0x50);
    if (!listObj || (uintptr_t)listObj < 0x10000) return;
    void* itemsArr = *(void**)((uintptr_t)listObj + 0x10);
    int32_t listSize = *(int32_t*)((uintptr_t)listObj + 0x18);
    if (!itemsArr || (uintptr_t)itemsArr < 0x10000 || listSize <= 0) return;

    void* viewSync = nullptr;
    void* tryGetViewMi = nullptr;
    bool resolvedViewSync = false;

    int32_t renderCount = (liveCount < listSize) ? liveCount : listSize;

    for (int32_t i = 0; i < renderCount; ++i) {
        void* elem = ((void**)((uintptr_t)itemsArr + 0x20))[i];
        if (!elem || (uintptr_t)elem < 0x10000) continue;

        bool needBind = (g_trackedBarEntities[i] != live[i].entity || !g_trackedBarBound[i]);
        if (needBind) {
            g_trackedBarEntities[i] = live[i].entity;
            g_trackedBarBound[i] = false;

            if (!resolvedViewSync) {
                resolvedViewSync = true;
                tryGetViewMi = ReadInitMiSlot(g_miSlotTryGetEntityView);
                if (g_fnGetSessionViewMgr && g_fnGetViewSync) {
                    void* mgr = g_fnGetSessionViewMgr();
                    if (mgr && (uintptr_t)mgr >= 0x10000) {
                        viewSync = g_fnGetViewSync(mgr, nullptr);
                    }
                }
            }

            if (viewSync && tryGetViewMi && !((uintptr_t)tryGetViewMi & 1ULL) && g_fnTryGetEntityView) {
                void* entView = nullptr;
                if (g_fnTryGetEntityView(viewSync, live[i].entity, &entView, tryGetViewMi) && entView && (uintptr_t)entView >= 0x10000) {
                    if (g_fnBossStatsViewSetTrackedBossEntity) {
                        g_fnBossStatsViewSetTrackedBossEntity(thisBsv, entView, elem, nullptr);
                        g_trackedBarBound[i] = true;
                    }
                }
            }
        }

        void* hpSlider = *(void**)((uintptr_t)elem + 0x28);
        if (hpSlider && (uintptr_t)hpSlider >= 0x10000) {
            g_fnSliderSetValue(hpSlider, live[i].healthRatio, nullptr);
        }
        void* stSlider = *(void**)((uintptr_t)elem + 0x38);
        if (stSlider && (uintptr_t)stSlider >= 0x10000) {
            g_fnSliderSetValue(stSlider, live[i].staggerRatio, nullptr);
        }
        void* stRoot = *(void**)((uintptr_t)elem + 0x30);
        if (stRoot && (uintptr_t)stRoot >= 0x10000 && g_fnGameObjectSetActive) {
            g_fnGameObjectSetActive(stRoot, (live[i].hasStagger && live[i].staggerRatio > 0.001f) ? 1 : 0, nullptr);
        }
    }
    for (int32_t i = renderCount; i < 4; ++i) {
        g_trackedBarEntities[i] = 0;
        g_trackedBarBound[i] = false;
    }

    // Smoothly fade in the vanilla Boss Health Bar (BossStatsView::UpdateHud will publish to CheeseUI right after us)
    g_fnBossStatsViewBlend(thisBsv, 1, deltaTime, nullptr);
}

static void ExecuteClearBossesJobOnSimThread(void* frame, ClearBossesJob* job) {
    if (!frame || !g_fnFrameExists || (!g_fnFrameSafeDestroy && !g_fnFrameDestroy)) {
        job->ok = false;
        job->message = "实体安全销毁接口尚未就绪";
        return;
    }
    // Always stop driving the vanilla Boss HUD bar FIRST before queueing entity destruction
    if (job->targetEntity == 0) {
        ClearSummonedBossBarSnapshot();
    }
    int32_t cleared = 0;
    int32_t remaining = 0;
    std::vector<uint64_t> toDestroy;
    {
        std::lock_guard<std::mutex> lk(g_summonedBossMutex);
        auto it = g_summonedBosses.begin();
        while (it != g_summonedBosses.end()) {
            bool match = (job->targetEntity == 0) || (it->entity == job->targetEntity);
            if (!g_fnFrameExists(it->entity, frame)) {
                it = g_summonedBosses.erase(it);
                continue;
            }
            if (match) {
                toDestroy.push_back(it->entity);
                it = g_summonedBosses.erase(it);
            } else {
                ++it;
            }
        }
        remaining = (int32_t)g_summonedBosses.size();
        g_liveSummonedCount.store(remaining, std::memory_order_release);
    }
    if (remaining == 0) {
        ClearSummonedBossBarSnapshot();
    }
    for (uint64_t ent : toDestroy) {
        if (!g_fnFrameExists(ent, frame)) continue;
        if (g_fnFrameDestroyPending && g_fnFrameDestroyPending(frame, ent, nullptr)) {
            cleared++;
            continue;
        }
        if (g_fnFrameSafeDestroy) {
            // Moon Studios's Quantum.Frame::Destroy(EntityRef) safely queues destruction (DestroyResult::DestructionQueued)
            // instead of synchronously tearing down InCombat/CullingConfigComponent mid-tick!
            int32_t res = g_fnFrameSafeDestroy(frame, ent, nullptr);
            LogMsg("ClearSummonedBosses safe queue: ent=0x%llX DestroyResult=%d", (unsigned long long)ent, res);
            cleared++;
        } else {
            LogMsg("ClearSummonedBosses skipped ent=0x%llX: Quantum.Frame::Destroy unavailable (refusing unsafe raw FrameBase::Destroy)",
                   (unsigned long long)ent);
        }
    }
    job->clearedCount = cleared;
    job->remainingCount = remaining;
    job->ok = true;
    if (cleared > 0) {
        job->message = "已安全队列消除 " + std::to_string(cleared) + " 个召唤 Boss/敌人（不影响主线及存档）";
        ShowToast(L"已消除召唤的 Boss", Utf8ToWide("共安全移除 " + std::to_string(cleared) + " 个召唤实体").c_str());
        LogMsg("ClearSummonedBosses OK: cleared=%d remaining=%d target=0x%llX", cleared, remaining, (unsigned long long)job->targetEntity);
    } else if (!g_fnFrameSafeDestroy) {
        job->ok = false;
        job->message = "未解析到安全销毁接口 Quantum.Frame::Destroy（已阻止不安全销毁以防闪退）";
    } else {
        job->message = "当前没有存活的已召唤 Boss（可能已被击败或离场）";
    }
}

static void ExecuteBossHpRefreshJobOnSimThread(void* frame, BossHpRefreshJob* job) {
    double mult = job->newMultiplier;
    if (mult < 0.1) mult = 0.1;
    if (mult > 100.0) mult = 100.0;
    if (job->isEnemyScope) {
        g_enemyHpMultiplier.store(mult, std::memory_order_release);
    } else {
        g_bossHpMultiplier.store(mult, std::memory_order_release);
    }
    SaveConfig();

    std::vector<uint64_t> candidates;
    {
        std::lock_guard<std::mutex> lk(g_summonedBossMutex);
        for (const auto& b : g_summonedBosses) {
            if (b.entity != 0) candidates.push_back(b.entity);
        }
    }
    if (job->isEnemyScope) {
        for (int i = 0; i < 256; ++i) {
            uint64_t ent = g_seenEnemyRing[i].load(std::memory_order_relaxed);
            if (ent != 0) candidates.push_back(ent);
        }
    } else {
        for (int i = 0; i < 64; ++i) {
            uint64_t ent = g_seenBossRing[i].load(std::memory_order_relaxed);
            if (ent != 0) candidates.push_back(ent);
        }
    }
    std::sort(candidates.begin(), candidates.end());
    candidates.erase(std::unique(candidates.begin(), candidates.end()), candidates.end());

    NpcHpCategory wantCat = job->isEnemyScope ? NpcHpCategory::Enemy : NpcHpCategory::Boss;
    int32_t updated = 0;
    if (frame && g_fnFrameExists) {
        for (uint64_t ent : candidates) {
            if (g_fnFrameExists(ent, frame) && ClassifyNpcHpCategoryFast(frame, ent) == wantCat) {
                if (SyncEntityMaxHealthOnSimThread(frame, ent)) {
                    updated++;
                }
            }
        }
    }
    job->updatedCount = updated;
    job->ok = true;
    char mbuf[32];
    snprintf(mbuf, sizeof(mbuf), "%.2gx", mult);
    if (job->isEnemyScope) {
        job->message = std::string("全游戏普通敌人血量倍率已设为 ") + mbuf +
                       (updated > 0 ? ("（已实时更新 " + std::to_string(updated) + " 个在场敌人，与 Boss 独立计算）") : "（对全部非 Boss 敌人独立生效，不与 Boss 叠加）");
        ShowToast(L"普通敌人血量倍率已调整", Utf8ToWide(std::string("当前倍率：") + mbuf + (updated > 0 ? (" · 已实时同步 " + std::to_string(updated) + " 个") : "")).c_str());
        LogMsg("EnemyHpMultiplier set to %.2fx (live updated %d non-boss enemies)", mult, updated);
    } else {
        job->message = std::string("Boss 血量倍率已设为 ") + mbuf + (updated > 0 ? ("（已实时更新 " + std::to_string(updated) + " 只在场 Boss）") : "（对新召唤及后续遭遇 Boss 生效）");
        ShowToast(L"Boss 血量倍率已调整", Utf8ToWide(std::string("当前倍率：") + mbuf + (updated > 0 ? (" · 已实时同步 " + std::to_string(updated) + " 只") : "")).c_str());
        LogMsg("BossHpMultiplier set to %.2fx (live updated %d bosses)", mult, updated);
    }
}

static void ExecuteSummonNpcJobOnSimThread(void* frame, uint64_t hero, SummonNpcJob* job) {
    if (!g_fnGetSpawnSite || !g_fnSpawnNpcNearPos) {
        job->ok = false;
        job->message = "未解析到游戏 Boss 召唤函数";
        return;
    }
    NpcSpawnerRecord recCopy;
    {
        std::lock_guard<std::mutex> lk(g_npcCatalogMutex);
        auto it = g_spawnerNpcByGuid.find(job->spawnerGuid);
        if (it == g_spawnerNpcByGuid.end()) {
            job->ok = false;
            job->message = "未在当前世界注册表中找到该 Boss/NPC（请刷新列表后重试）";
            return;
        }
        recCopy = g_spawnerNpcs[it->second];
    }

    QViewSidePickupSpawnSiteRaw site = {};
    g_fnGetSpawnSite(&site, frame, hero, nullptr);

    int32_t lvl = job->level;
    if (lvl < 1) lvl = 1;
    if (lvl > 60) lvl = 60;
    int32_t cnt = job->count;
    if (cnt < 1) cnt = 1;
    if (cnt > 5) cnt = 5;

    static const int64_t kOffX[5] = { 0, 0x20000, -0x20000, 0, 0 };
    static const int64_t kOffZ[5] = { 0, 0, 0, 0x20000, -0x20000 };

    std::string disp = !recCopy.nameZh.empty() ? recCopy.nameZh : recCopy.shortId;
    int spawned = 0;
    for (int i = 0; i < cnt; ++i) {
        QFPVector3Raw pos;
        pos.X = site.PosX + kOffX[i];
        pos.Y = site.PosY;
        pos.Z = site.PosZ + kOffZ[i];
        uint64_t ent = g_fnSpawnNpcNearPos(frame, job->spawnerGuid, &pos, 0, hero, lvl, nullptr);
        if (ent != 0) {
            // Bypass PTR's internal GetMaxEnemyLevel cap (Lv.30) so Lv.31..60 actually take effect!
            void* lvlMi = ReadInitMiSlot(g_miSlotLevelComp);
            void* lvlComp = nullptr;
            if (g_fnTryGetLevelComp && lvlMi && g_fnTryGetLevelComp(ent, frame, &lvlComp, lvlMi) && lvlComp) {
                int32_t baseLvl = *(int32_t*)((uintptr_t)lvlComp + 0x10);
                int32_t curOff = *(int32_t*)((uintptr_t)lvlComp + 0x14);
                if (baseLvl + curOff != lvl) {
                    *(int32_t*)((uintptr_t)lvlComp + 0x14) = lvl - baseLvl;
                    if (g_fnMarkStatsDirty) g_fnMarkStatsDirty(frame, ent, nullptr);
                }
            }
            if (recCopy.isBoss) {
                RecordSeenBossEntity(ent);
            } else {
                RecordSeenEnemyEntity(ent);
            }
            {
                std::lock_guard<std::mutex> lk(g_summonedBossMutex);
                g_summonedBosses.push_back({ ent, disp, lvl, 2, recCopy.isBoss });
                g_liveSummonedCount.store((int32_t)g_summonedBosses.size(), std::memory_order_release);
            }
            job->spawnedEntities.push_back(ent);
            spawned++;
        }
    }

    if (spawned > 0) {
        job->ok = true;
        double curHpMult = recCopy.isBoss
            ? g_bossHpMultiplier.load(std::memory_order_relaxed)
            : g_enemyHpMultiplier.load(std::memory_order_relaxed);
        char hpSuffix[64] = "";
        if (curHpMult != 1.0) snprintf(hpSuffix, sizeof(hpSuffix), " · 血量 %.2gx", curHpMult);
        job->message = "已在身边召唤：" + disp + " (Lv." + std::to_string(lvl) + hpSuffix + ") ×" + std::to_string(spawned);
        ShowToast(L"Boss / 敌人已召唤", Utf8ToWide(disp + " Lv." + std::to_string(lvl) + hpSuffix + " x" + std::to_string(spawned)).c_str());
        LogMsg("Summon NPC OK: guid=%lld name=%s id=%s lvl=%d hpMult=%.2fx count=%d/%d firstEnt=0x%llX",
               (long long)job->spawnerGuid, disp.c_str(), recCopy.shortId.c_str(), lvl, curHpMult, spawned, cnt,
               (unsigned long long)job->spawnedEntities[0]);
    } else {
        job->ok = false;
        job->message = "召唤未返回有效实体（当前站位附近可能无可用寻路地面，请移步到空地重试）";
        LogMsg("Summon NPC returned 0: guid=%lld id=%s lvl=%d", (long long)job->spawnerGuid, recCopy.shortId.c_str(), lvl);
    }
}

// ============================================================
// BD Loadout Snapshot, Persistence, Lv.14 Presets & One-Click Swap Engine
// ============================================================
struct BuildItemSpec {
    int32_t slot = -1; // EquipmentSlot enum: 0,1,2,3(Armor), 9,10,11(RH1..3), 5,6,7(LH1..3), 12,13,14(Ring1..3)
    int64_t guid = 0;
    int32_t level = 0;
    int32_t rarity = 0; // 0=White, 1=Blue, 2=Purple, 3=Unique
    int64_t traitGuid = 0;
    int32_t gemSlotCount = 0;
    int32_t fusionLinks = 0;
    std::vector<int64_t> gems;           // up to 4
    std::vector<CustomEnchSpec> enchants;// up to 6
    std::vector<int64_t> weaponRunes;    // up to 8 (1H: 4 slots RB+X/Y/B/A; 2H: 6+ slots RB+X/Y/B/A + LB+X/Y)
    bool explicitWeaponRunes = false;    // true => exact overwrite of weaponRunes[0..N-1]
    bool fillEmptyWeaponRunes = false;   // true => keep native runes intact, fill remaining empty slots up to 6 (2H) / 4 (1H)
};

struct BuildLoadout {
    std::string id;
    std::string name;
    std::string desc;
    std::string tags;
    bool isPreset = false;
    int64_t createdAt = 0;
    int32_t activeRightHand = 0; // 0..2
    int32_t activeLeftHand = 0;  // 0..2
    std::vector<BuildItemSpec> equipment;
    std::vector<int64_t> utilityRunes;   // up to 8
    bool applyUtilityRunes = true;
    std::vector<int64_t> classTraits;    // up to 6
    bool applyClassTraits = true;
    int32_t coreConfigIndex = 0;         // 0..2
    std::vector<int64_t> cerimCores;     // up to 6
    bool applyCerimCores = true;
};

struct BuildCaptureJob {
    bool saveToDisk = true;
    std::string name;
    std::string desc;
    std::string tags;
    bool done = false;
    bool ok = false;
    std::string message;
    BuildLoadout captured;
};

struct BuildApplyJob {
    BuildLoadout target;
    bool done = false;
    bool ok = false;
    int32_t equippedCount = 0;
    int32_t reusedCount = 0;
    int32_t forgedCount = 0;
    int32_t runesApplied = 0;
    int32_t traitsApplied = 0;
    int32_t coresApplied = 0;
    std::string message;
};

static const int32_t ALL_EQUIP_SLOTS[13] = { 0, 1, 2, 3, 9, 10, 11, 5, 6, 7, 12, 13, 14 };

static std::mutex g_buildsMutex;
static std::vector<BuildLoadout> g_userBuilds;
static std::vector<BuildLoadout> g_cachedPresets;
static bool g_presetsBuilt = false;
static int g_presetsLocalizedCount = 0;
static BuildLoadout g_liveBuildSnap;
static bool g_liveBuildSnapValid = false;
static uint64_t g_lastLiveBuildSnapTick = 0;

static std::mutex g_buildJobMutex;
static std::condition_variable g_buildJobCv;
static std::vector<BuildCaptureJob*> g_buildCaptureQueue;
static std::vector<BuildApplyJob*> g_buildApplyQueue;

static std::mutex g_extraCoreResolveMutex;
static std::vector<int64_t> g_extraCoreResolveQueue;

static void RequestCoreLocalization(int64_t coreGuid) {
    if (coreGuid == 0) return;
    {
        std::lock_guard<std::mutex> lk(g_catalogMutex);
        if (g_cerimCoreByGuid.find(coreGuid) != g_cerimCoreByGuid.end()) return;
    }
    std::lock_guard<std::mutex> lk(g_extraCoreResolveMutex);
    for (int64_t g : g_extraCoreResolveQueue) if (g == coreGuid) return;
    if (g_extraCoreResolveQueue.size() < 128) g_extraCoreResolveQueue.push_back(coreGuid);
}

static void ProcessExtraCoreLocalizationOnMainThread(void* assetCtx) {
    if (!assetCtx || !g_fnFindWrapperImpl) return;
    std::vector<int64_t> pending;
    {
        std::lock_guard<std::mutex> lk(g_extraCoreResolveMutex);
        if (g_extraCoreResolveQueue.empty()) return;
        pending.swap(g_extraCoreResolveQueue);
    }
    std::lock_guard<std::mutex> lk(g_catalogMutex);
    for (int64_t g : pending) {
        if (g == 0 || g_cerimCoreByGuid.find(g) != g_cerimCoreByGuid.end()) continue;
        CerimCoreRecord cr;
        cr.guid = g;
        auto mit = g_allModDataByGuid.find(g);
        if (mit != g_allModDataByGuid.end()) {
            cr.modDataPtr = mit->second;
            cr.path = Il2CppStringToUtf8(*(Il2CppString**)((uintptr_t)mit->second + 0x10));
            cr.shortId = BaseNameFromPath(cr.path);
            cr.nameZh = cr.shortId;
        } else {
            cr.shortId = "Core_" + std::to_string((long long)g);
            cr.nameZh = cr.shortId;
        }
        LocalizeOneCerimCore(assetCtx, cr);
        g_cerimCoreByGuid[g] = g_cerimCores.size();
        g_cerimCores.push_back(std::move(cr));
    }
}

static const GemFusionRecord* FindGemFusionByFamiliesLocked(uint32_t famA, uint32_t famB) {
    if (famA == 0 || famB == 0) return nullptr;
    for (const auto& gf : g_gemFusions) {
        if (((famA & gf.familyA) != 0 && (famB & gf.familyB) != 0) ||
            ((famB & gf.familyA) != 0 && (famA & gf.familyB) != 0)) {
            return &gf;
        }
    }
    return nullptr;
}

static std::string LookupGemFusionDescLocked(int64_t gemGuidA, int64_t gemGuidB) {
    if (gemGuidA == 0 || gemGuidB == 0) return "";
    auto ia = g_itemByGuid.find(gemGuidA);
    auto ib = g_itemByGuid.find(gemGuidB);
    if (ia == g_itemByGuid.end() || ib == g_itemByGuid.end()) return "";
    const auto& itemA = g_items[ia->second];
    const auto& itemB = g_items[ib->second];
    uint32_t famA = (uint32_t)itemA.gemFamily;
    uint32_t famB = (uint32_t)itemB.gemFamily;
    const GemFusionRecord* gf = FindGemFusionByFamiliesLocked(famA, famB);
    if (!gf) return "";
    int32_t sumLvl = itemA.gemLevel + itemB.gemLevel;
    if (sumLvl >= 8 && !gf->descL10.empty()) return gf->descL10;
    if (sumLvl >= 3 && !gf->descL5.empty()) return gf->descL5;
    if (!gf->descL0.empty()) return gf->descL0;
    if (!gf->descRange.empty()) return gf->descRange;
    if (!gf->descZh.empty()) return gf->descZh;
    if (!gf->nameZh.empty()) return gf->nameZh;
    return gf->descEn;
}

static std::string SerializeBuildItemJson(const BuildItemSpec& it, bool includeFusionDesc = false, uint64_t itemRef = 0, const char* location = nullptr) {
    char buf[320];
    snprintf(buf, sizeof(buf),
             "{\"slot\":%d,\"guid\":\"%lld\",\"level\":%d,\"rarity\":%d,\"traitGuid\":\"%lld\",\"gemSlotCount\":%d,\"fusionLinks\":%d,\"explicitWeaponRunes\":%s,\"fillEmptyWeaponRunes\":%s,\"gems\":[",
             it.slot, (long long)it.guid, it.level, it.rarity, (long long)it.traitGuid,
             it.gemSlotCount, it.fusionLinks, it.explicitWeaponRunes ? "true" : "false",
             it.fillEmptyWeaponRunes ? "true" : "false");
    std::string out = buf;
    for (size_t i = 0; i < it.gems.size(); ++i) {
        if (i) out += ",";
        out += "\"" + std::to_string((long long)it.gems[i]) + "\"";
    }
    out += "],\"enchantments\":[";
    for (size_t i = 0; i < it.enchants.size(); ++i) {
        if (i) out += ",";
        snprintf(buf, sizeof(buf), "{\"guid\":\"%lld\",\"quality\":%d,\"exalt\":%d}",
                 (long long)it.enchants[i].guid, it.enchants[i].qualityPct, it.enchants[i].exaltStacks);
        out += buf;
    }
    out += "],\"weaponRunes\":[";
    for (size_t i = 0; i < it.weaponRunes.size(); ++i) {
        if (i) out += ",";
        out += "\"" + std::to_string((long long)it.weaponRunes[i]) + "\"";
    }
    out += "]";
    if (itemRef != 0) {
        snprintf(buf, sizeof(buf), ",\"itemRef\":\"%llu\"", (unsigned long long)itemRef);
        out += buf;
    }
    if (location && *location) {
        out += ",\"location\":\"";
        out += location;
        out += "\"";
    }
    if (includeFusionDesc && it.fusionLinks > 0 && it.gems.size() >= 2) {
        std::string fdesc = LookupGemFusionDescLocked(it.gems[0], it.gems[1]);
        if (!fdesc.empty()) {
            out += ",\"fusionDesc\":\"" + JsonEscape(fdesc) + "\"";
        }
    }
    if (includeFusionDesc && it.fusionLinks >= 2 && it.gems.size() >= 4) {
        std::string fdesc2 = LookupGemFusionDescLocked(it.gems[2], it.gems[3]);
        if (!fdesc2.empty()) {
            out += ",\"fusionDesc2\":\"" + JsonEscape(fdesc2) + "\"";
        }
    }
    out += "}";
    return out;
}

static std::string SerializeBuildJson(const BuildLoadout& b, bool includeFusionDesc = false) {
    std::string out = "{\"id\":\"" + JsonEscape(b.id) +
                      "\",\"name\":\"" + JsonEscape(b.name) +
                      "\",\"desc\":\"" + JsonEscape(b.desc) +
                      "\",\"tags\":\"" + JsonEscape(b.tags) +
                      "\",\"isPreset\":" + (b.isPreset ? "true" : "false") +
                      ",\"createdAt\":" + std::to_string((long long)b.createdAt) +
                      ",\"activeRightHand\":" + std::to_string(b.activeRightHand) +
                      ",\"activeLeftHand\":" + std::to_string(b.activeLeftHand) +
                      ",\"applyUtilityRunes\":" + (b.applyUtilityRunes ? "true" : "false") +
                      ",\"applyClassTraits\":" + (b.applyClassTraits ? "true" : "false") +
                      ",\"applyCerimCores\":" + (b.applyCerimCores ? "true" : "false") +
                      ",\"coreConfigIndex\":" + std::to_string(b.coreConfigIndex) +
                      ",\"equipment\":[";
    for (size_t i = 0; i < b.equipment.size(); ++i) {
        if (i) out += ",";
        out += SerializeBuildItemJson(b.equipment[i], includeFusionDesc);
    }
    out += "],\"utilityRunes\":[";
    for (size_t i = 0; i < b.utilityRunes.size(); ++i) {
        if (i) out += ",";
        out += "\"" + std::to_string((long long)b.utilityRunes[i]) + "\"";
    }
    out += "],\"classTraits\":[";
    for (size_t i = 0; i < b.classTraits.size(); ++i) {
        if (i) out += ",";
        out += "\"" + std::to_string((long long)b.classTraits[i]) + "\"";
    }
    out += "],\"cerimCores\":[";
    for (size_t i = 0; i < b.cerimCores.size(); ++i) {
        if (i) out += ",";
        out += "\"" + std::to_string((long long)b.cerimCores[i]) + "\"";
    }
    out += "]}";
    return out;
}

// Nested-safe JSON splitter for arrays of objects/int64s
static std::vector<std::string> SplitTopLevelJsonObjects(const std::string& arrSlice) {
    std::vector<std::string> res;
    if (arrSlice.size() < 2) return res;
    bool inStr = false;
    int depth = 0;
    size_t objStart = std::string::npos;
    for (size_t i = 0; i < arrSlice.size(); ++i) {
        char c = arrSlice[i];
        if (inStr) {
            if (c == '\\' && i + 1 < arrSlice.size()) { i++; continue; }
            if (c == '"') inStr = false;
            continue;
        }
        if (c == '"') { inStr = true; continue; }
        if (c == '{') {
            if (depth == 0) objStart = i;
            depth++;
        } else if (c == '}') {
            depth--;
            if (depth == 0 && objStart != std::string::npos) {
                res.push_back(arrSlice.substr(objStart, i - objStart + 1));
                objStart = std::string::npos;
            }
        }
    }
    return res;
}

static std::string ExtractJsonArraySliceSafe(const std::string& body, const std::string& key) {
    std::string pat = "\"" + key + "\"";
    size_t p = body.find(pat);
    if (p == std::string::npos) return "";
    p = body.find('[', p + pat.size());
    if (p == std::string::npos) return "";
    bool inStr = false;
    int depth = 0;
    size_t start = p;
    for (size_t i = p; i < body.size(); ++i) {
        char c = body[i];
        if (inStr) {
            if (c == '\\' && i + 1 < body.size()) { i++; continue; }
            if (c == '"') inStr = false;
            continue;
        }
        if (c == '"') { inStr = true; continue; }
        if (c == '[') depth++;
        else if (c == ']') {
            depth--;
            if (depth == 0) return body.substr(start, i - start + 1);
        }
    }
    return "";
}

static std::vector<int64_t> ParseInt64ArraySafe(const std::string& body, const std::string& key) {
    std::vector<int64_t> res;
    std::string arr = ExtractJsonArraySliceSafe(body, key);
    if (arr.size() < 2) return res;
    size_t i = 1;
    while (i < arr.size() - 1) {
        while (i < arr.size() - 1 && (arr[i] == ' ' || arr[i] == ',' || arr[i] == '\t' || arr[i] == '\r' || arr[i] == '\n' || arr[i] == '"')) i++;
        if (i >= arr.size() - 1) break;
        char* endp = nullptr;
        long long v = strtoll(arr.c_str() + i, &endp, 10);
        if (endp != arr.c_str() + i) {
            res.push_back((int64_t)v);
            i = (size_t)(endp - arr.c_str());
        } else {
            i++;
        }
    }
    return res;
}

static std::string ExtractJsonStringSafe(const std::string& body, const std::string& key) {
    std::string pat = "\"" + key + "\"";
    size_t p = body.find(pat);
    if (p == std::string::npos) return "";
    p = body.find(':', p + pat.size());
    if (p == std::string::npos) return "";
    p++;
    while (p < body.size() && (body[p] == ' ' || body[p] == '\t' || body[p] == '\r' || body[p] == '\n')) p++;
    if (p >= body.size() || body[p] != '"') return "";
    p++;
    std::string out;
    while (p < body.size() && body[p] != '"') {
        if (body[p] == '\\' && p + 1 < body.size()) {
            char n = body[p + 1];
            if (n == 'n') out.push_back('\n');
            else if (n == 'r') out.push_back('\r');
            else if (n == 't') out.push_back('\t');
            else out.push_back(n);
            p += 2;
        } else {
            out.push_back(body[p++]);
        }
    }
    return out;
}

static int64_t ExtractJsonInt64Safe(const std::string& body, const std::string& key, int64_t defVal = 0) {
    std::string pat = "\"" + key + "\"";
    size_t p = body.find(pat);
    if (p == std::string::npos) return defVal;
    p = body.find(':', p + pat.size());
    if (p == std::string::npos) return defVal;
    p++;
    while (p < body.size() && (body[p] == ' ' || body[p] == '\t' || body[p] == '"')) p++;
    if (p >= body.size()) return defVal;
    char* endp = nullptr;
    long long v = strtoll(body.c_str() + p, &endp, 10);
    return (endp != body.c_str() + p) ? (int64_t)v : defVal;
}

static bool ExtractJsonBoolSafe(const std::string& body, const std::string& key, bool defVal = false) {
    std::string pat = "\"" + key + "\"";
    size_t p = body.find(pat);
    if (p == std::string::npos) return defVal;
    p = body.find(':', p + pat.size());
    if (p == std::string::npos) return defVal;
    p++;
    while (p < body.size() && (body[p] == ' ' || body[p] == '\t')) p++;
    if (body.compare(p, 4, "true") == 0) return true;
    if (body.compare(p, 5, "false") == 0) return false;
    return defVal;
}

static BuildItemSpec ParseBuildItemJson(const std::string& obj) {
    BuildItemSpec it;
    it.slot = (int32_t)ExtractJsonInt64Safe(obj, "slot", -1);
    it.guid = ExtractJsonInt64Safe(obj, "guid", 0);
    it.level = (int32_t)ExtractJsonInt64Safe(obj, "level", 0);
    it.rarity = (int32_t)ExtractJsonInt64Safe(obj, "rarity", 0);
    it.traitGuid = ExtractJsonInt64Safe(obj, "traitGuid", 0);
    it.gemSlotCount = (int32_t)ExtractJsonInt64Safe(obj, "gemSlotCount", 0);
    it.fusionLinks = (int32_t)ExtractJsonInt64Safe(obj, "fusionLinks", 0);
    it.explicitWeaponRunes = ExtractJsonBoolSafe(obj, "explicitWeaponRunes", true);
    it.fillEmptyWeaponRunes = ExtractJsonBoolSafe(obj, "fillEmptyWeaponRunes", false);
    it.gems = ParseInt64ArraySafe(obj, "gems");
    it.weaponRunes = ParseInt64ArraySafe(obj, "weaponRunes");
    std::string earr = ExtractJsonArraySliceSafe(obj, "enchantments");
    for (const auto& eo : SplitTopLevelJsonObjects(earr)) {
        CustomEnchSpec es;
        es.guid = ExtractJsonInt64Safe(eo, "guid", 0);
        es.qualityPct = (int32_t)ExtractJsonInt64Safe(eo, "quality", 100);
        es.exaltStacks = (int32_t)ExtractJsonInt64Safe(eo, "exalt", 0);
        if (es.guid != 0) it.enchants.push_back(es);
    }
    return it;
}

static BuildLoadout ParseBuildJson(const std::string& obj) {
    BuildLoadout b;
    b.id = ExtractJsonStringSafe(obj, "id");
    b.name = ExtractJsonStringSafe(obj, "name");
    b.desc = ExtractJsonStringSafe(obj, "desc");
    b.tags = ExtractJsonStringSafe(obj, "tags");
    b.isPreset = false;
    b.createdAt = ExtractJsonInt64Safe(obj, "createdAt", 0);
    b.activeRightHand = (int32_t)ExtractJsonInt64Safe(obj, "activeRightHand", 0);
    b.activeLeftHand = (int32_t)ExtractJsonInt64Safe(obj, "activeLeftHand", 0);
    b.applyUtilityRunes = ExtractJsonBoolSafe(obj, "applyUtilityRunes", true);
    b.applyClassTraits = ExtractJsonBoolSafe(obj, "applyClassTraits", true);
    b.applyCerimCores = ExtractJsonBoolSafe(obj, "applyCerimCores", true);
    b.coreConfigIndex = (int32_t)ExtractJsonInt64Safe(obj, "coreConfigIndex", 0);
    std::string eqArr = ExtractJsonArraySliceSafe(obj, "equipment");
    for (const auto& eo : SplitTopLevelJsonObjects(eqArr)) {
        BuildItemSpec item = ParseBuildItemJson(eo);
        if (item.slot >= 0 && item.guid != 0) b.equipment.push_back(std::move(item));
    }
    b.utilityRunes = ParseInt64ArraySafe(obj, "utilityRunes");
    b.classTraits = ParseInt64ArraySafe(obj, "classTraits");
    b.cerimCores = ParseInt64ArraySafe(obj, "cerimCores");
    return b;
}

static void SaveBuildsToDiskLocked() {
    if (!g_buildsPath[0]) return;
    std::string json = "{\"version\":1,\"builds\":[";
    for (size_t i = 0; i < g_userBuilds.size(); ++i) {
        if (i) json += ",\n";
        json += SerializeBuildJson(g_userBuilds[i]);
    }
    json += "]}";
    std::string tmpPath = std::string(g_buildsPath) + ".tmp";
    FILE* f = fopen(tmpPath.c_str(), "wb");
    if (f) {
        fwrite(json.data(), 1, json.size(), f);
        fclose(f);
        MoveFileExA(tmpPath.c_str(), g_buildsPath, MOVEFILE_REPLACE_EXISTING);
    }
}

static void LoadBuildsFromDisk() {
    if (!g_buildsPath[0]) return;
    FILE* f = fopen(g_buildsPath, "rb");
    if (!f) return;
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (sz <= 0 || sz > 16 * 1024 * 1024) { fclose(f); return; }
    std::string data((size_t)sz, '\0');
    fread(&data[0], 1, (size_t)sz, f);
    fclose(f);

    std::string arr = ExtractJsonArraySliceSafe(data, "builds");
    std::vector<BuildLoadout> loaded;
    for (const auto& obj : SplitTopLevelJsonObjects(arr)) {
        BuildLoadout b = ParseBuildJson(obj);
        if (!b.id.empty() && !b.name.empty()) loaded.push_back(std::move(b));
    }
    std::lock_guard<std::mutex> lk(g_buildsMutex);
    g_userBuilds = std::move(loaded);
    LogMsg("Loaded %zu saved user BD loadouts from %s", g_userBuilds.size(), g_buildsPath);
}

// ============================================================
// Catalog-Driven Synthesis of 5 Lv.14 God-Tier Endgame Presets
// ============================================================
static bool ContainsAnySubstr(const std::string& hay, const std::vector<const char*>& needles) {
    for (const char* n : needles) {
        if (n && *n && hay.find(n) != std::string::npos) return true;
    }
    return false;
}

static const ItemRecord* FindItemByNameLocked(const std::vector<const char*>& nameNeedles,
                                              const char* reqCategory = nullptr,
                                              int32_t reqArmorType = -1,
                                              int reqUnique = -1) {
    // Pass 1: exact Chinese name match
    for (const char* needle : nameNeedles) {
        if (!needle || !*needle) continue;
        for (const auto& it : g_items) {
            if (reqCategory && it.category != reqCategory) continue;
            if (reqArmorType >= 0 && it.armorType != reqArmorType) continue;
            if (reqUnique == 1 && !it.isUnique) continue;
            if (reqUnique == 0 && it.isUnique) continue;
            if (it.nameZh == needle) return &it;
        }
    }
    // Pass 2: substring match in Chinese name, English name, or shortId
    for (const char* needle : nameNeedles) {
        if (!needle || !*needle) continue;
        for (const auto& it : g_items) {
            if (reqCategory && it.category != reqCategory) continue;
            if (reqArmorType >= 0 && it.armorType != reqArmorType) continue;
            if (reqUnique == 1 && !it.isUnique) continue;
            if (reqUnique == 0 && it.isUnique) continue;
            if (it.nameZh.find(needle) != std::string::npos ||
                ContainsCI(it.nameEn, needle) ||
                ContainsCI(it.shortId, needle)) {
                return &it;
            }
        }
    }
    return nullptr;
}

static bool IsEnchantLegalForItem(const EnchantRecord& e, const ItemRecord& it) {
    if (it.enchantableItemType != 0 && e.itemTypeMask != 0) {
        if ((e.itemTypeMask & it.enchantableItemType) == 0) return false;
    }
    if (e.classTypeMask != 0 && it.enchantableClassBit != 0) {
        if ((e.classTypeMask & it.enchantableClassBit) == 0) return false;
    }
    return true;
}

static int64_t FindFacetGuidForItemLocked(const ItemRecord* item, const std::vector<const char*>& needles) {
    auto matchesNeedles = [&](const EnchantRecord& e) -> bool {
        std::string hay = e.nameZh + " " + e.descZh + " " + e.shortId;
        for (const char* n : needles) {
            if (!n || !*n) continue;
            if (hay.find(n) != std::string::npos || ContainsCI(hay, n)) return true;
        }
        return false;
    };
    // Pass 1: exact item-legal Facet (enchType == 4)
    if (item) {
        for (const auto& e : g_enchants) {
            if (e.enchType != 4) continue;
            if (!IsEnchantLegalForItem(e, *item)) continue;
            if (matchesNeedles(e)) return e.guid;
        }
    }
    // Pass 2: any Facet (enchType == 4) matching needles
    for (const auto& e : g_enchants) {
        if (e.enchType != 4) continue;
        if (matchesNeedles(e)) return e.guid;
    }
    return 0;
}

static bool IsCrossClassTraitGrantEnchant(const EnchantRecord& e) {
    std::string nm = e.nameZh + " " + e.descZh;
    if (nm.find("Gain ") != std::string::npos || nm.find("gain ") != std::string::npos) return true;
    if (nm.find("获得特质") != std::string::npos || nm.find("赋予特质") != std::string::npos) return true;
    if (ContainsCI(e.shortId, "ClassTrait") || ContainsCI(e.shortId, "GainTrait") || ContainsCI(e.shortId, "GrantTrait")) return true;
    // PTR cross-class trait grants typically look like "Gain 刺客: 凶兆" and have no numeric stat range
    if (!e.hasRange && (e.descZh.find(": ") != std::string::npos || e.descZh.find("：") != std::string::npos)) return true;
    return false;
}

static bool MatchesAnyNeedleCI(const std::string& hay, const std::vector<const char*>& needles) {
    for (const char* n : needles) {
        if (!n || !*n) continue;
        if (hay.find(n) != std::string::npos || ContainsCI(hay, n)) return true;
    }
    return false;
}

static std::string GetItemFullEffectTextLocked(const ItemRecord& it) {
    std::string txt = it.nameZh + " " + it.nameEn + " " + it.descZh + " " + it.shortId;
    for (int64_t eg : it.uniqueEnchants) {
        auto eit = g_enchantByGuid.find(eg);
        if (eit != g_enchantByGuid.end()) {
            const auto& e = g_enchants[eit->second];
            txt += " " + e.nameZh + " " + e.descZh + " " + e.shortId;
        }
    }
    for (int64_t mg : it.setModifierGuids) {
        auto smit = g_setModifiers.find(mg);
        if (smit != g_setModifiers.end()) {
            txt += " " + smit->second.nameZh + " " + smit->second.descZh;
        }
    }
    return txt;
}

static int64_t PickLegalEnchantLocked(const ItemRecord& it,
                                      const std::vector<const char*>& prefKeywords,
                                      bool wantTradeoff,
                                      const std::vector<int32_t>& usedGroups,
                                      const std::vector<int64_t>& usedGuids,
                                      int32_t& outGroup,
                                      const std::vector<const char*>& blacklist = {},
                                      bool allowPurple = true,
                                      int32_t* outEnchType = nullptr) {
    auto alreadyUsed = [&](const EnchantRecord& e) -> bool {
        for (int64_t g : usedGuids) if (g == e.guid) return true;
        if (e.groupType != 0) {
            for (int32_t gr : usedGroups) if (gr == e.groupType) return true;
        }
        return false;
    };
    auto isGoodPositive = [&](const EnchantRecord& e) -> bool {
        if (IsCrossClassTraitGrantEnchant(e)) return false;
        if (e.descZh.empty() && e.nameZh == e.shortId) return false;
        if (!blacklist.empty()) {
            std::string txt = e.nameZh + " " + e.descZh + " " + e.shortId;
            if (MatchesAnyNeedleCI(txt, blacklist)) return false;
        }
        return true;
    };
    for (const char* kw : prefKeywords) {
        if (!kw || !*kw) continue;
        // Prefer Purple (1) when allowed, otherwise strictly Blue (0)
        for (int pass = 0; pass < 4; ++pass) {
            if (!wantTradeoff && !allowPurple && (pass == 0 || pass == 2)) continue;
            for (const auto& e : g_enchants) {
                if (wantTradeoff) {
                    if (pass > 0 || e.enchType != 2) continue;
                } else {
                    if ((pass == 0 || pass == 2) && e.enchType != 1) continue;
                    if ((pass == 1 || pass == 3) && e.enchType != 0) continue;
                    if (pass < 2 && !e.hasRange) continue;
                    if (!isGoodPositive(e)) continue;
                }
                if (!IsEnchantLegalForItem(e, it)) continue;
                if (alreadyUsed(e)) continue;
                std::string txt = e.nameZh + " " + e.descZh + " " + e.shortId;
                if (txt.find(kw) != std::string::npos || ContainsCI(txt, kw)) {
                    outGroup = e.groupType;
                    if (outEnchType) *outEnchType = e.enchType;
                    return e.guid;
                }
            }
        }
    }
    // Fallback: pick any legal non-conflicting PURE STAT enchant (never junk Gain <Class> enchants!)
    for (int pass = 0; pass < 4; ++pass) {
        if (!wantTradeoff && !allowPurple && (pass == 0 || pass == 2)) continue;
        for (const auto& e : g_enchants) {
            if (wantTradeoff) {
                if (pass > 0 || e.enchType != 2) continue;
                if (e.descZh.find("染疫装备") != std::string::npos) continue;
            } else {
                if ((pass == 0 || pass == 2) && e.enchType != 1) continue;
                if ((pass == 1 || pass == 3) && e.enchType != 0) continue;
                if (pass < 2 && !e.hasRange) continue;
                if (!isGoodPositive(e)) continue;
            }
            if (!IsEnchantLegalForItem(e, it)) continue;
            if (alreadyUsed(e)) continue;
            outGroup = e.groupType;
            if (outEnchType) *outEnchType = e.enchType;
            return e.guid;
        }
    }
    outGroup = 0;
    if (outEnchType) *outEnchType = 0;
    return 0;
}

static std::vector<int64_t> PickWeaponRunesLocked(const ItemRecord& wpn,
                                                  const std::vector<std::vector<const char*>>& prefs,
                                                  int maxCount = 6,
                                                  const std::vector<const char*>& blacklist = {}) {
    std::vector<int64_t> out;
    if (wpn.className != "WeaponStaticData" || wpn.filterType == 23) return out;
    auto isCompat = [&](const ItemRecord& r, bool respectBlacklist) -> bool {
        if (r.category != "rune" || r.isCerimRune) return false;
        if (!r.runeCompatClasses.empty() && wpn.weaponClass > 0) {
            bool ok = false;
            for (int32_t wc : r.runeCompatClasses) if (wc == wpn.weaponClass) { ok = true; break; }
            if (!ok) return false;
        }
        if (respectBlacklist && !blacklist.empty()) {
            std::string txt = r.nameZh + " " + r.nameEn + " " + r.descZh + " " + r.shortId;
            if (MatchesAnyNeedleCI(txt, blacklist)) return false;
        }
        return true;
    };
    auto hasAlready = [&](int64_t g) -> bool {
        for (int64_t x : out) if (x == g) return true;
        return false;
    };
    // Pass 1: build-themed preferred runes
    for (const auto& kwList : prefs) {
        if ((int)out.size() >= maxCount) break;
        int64_t picked = 0;
        for (const char* kw : kwList) {
            if (!kw || !*kw) continue;
            for (const auto& r : g_items) {
                if (!isCompat(r, true) || hasAlready(r.guid)) continue;
                std::string txt = r.nameZh + " " + r.nameEn + " " + r.descZh + " " + r.shortId;
                if (txt.find(kw) != std::string::npos || ContainsCI(txt, kw)) {
                    picked = r.guid;
                    break;
                }
            }
            if (picked != 0) break;
        }
        if (picked != 0) out.push_back(picked);
    }
    // Pass 2: fill up to maxCount with remaining non-blacklisted weaponClass-compatible runes
    for (int pass = 0; pass < 3 && (int)out.size() < maxCount; ++pass) {
        bool respectBl = (pass < 2);
        for (const auto& r : g_items) {
            if ((int)out.size() >= maxCount) break;
            if (!isCompat(r, respectBl) || hasAlready(r.guid)) continue;
            if (pass == 0 && (r.runeCompatClasses.empty() || r.nameZh == r.shortId)) continue;
            out.push_back(r.guid);
        }
    }
    return out;
}

static std::string GetGemEffectTextForItemLocked(const ItemRecord& gem, int32_t itemFilterType) {
    std::string txt = gem.nameZh + " " + gem.nameEn + " " + gem.shortId;
    for (const auto& p : gem.gemSlotEnchants) {
        if (itemFilterType > 0 && p.first != itemFilterType) continue;
        auto eit = g_enchantByGuid.find(p.second);
        if (eit != g_enchantByGuid.end()) {
            const auto& e = g_enchants[eit->second];
            txt += " " + e.nameZh + " " + e.descZh + " " + e.shortId;
        }
    }
    return txt;
}

static int64_t PickLegalGemLocked(const ItemRecord& it,
                                  const std::vector<const char*>& prefGems,
                                  int64_t avoidGuid = 0,
                                  const std::vector<const char*>& gemBlacklist = {}) {
    auto supports = [&](const ItemRecord& gem) -> bool {
        if (gem.category != "gem") return false;
        if (!gemBlacklist.empty() && MatchesAnyNeedleCI(GetGemEffectTextForItemLocked(gem, it.filterType), gemBlacklist)) return false;
        if (it.filterType <= 0) return true;
        for (const auto& p : gem.gemSlotEnchants) {
            if (p.first == it.filterType) return true;
        }
        return false;
    };
    for (const char* kw : prefGems) {
        if (!kw || !*kw) continue;
        for (const auto& gem : g_items) {
            if (!supports(gem)) continue;
            if (avoidGuid != 0 && gem.guid == avoidGuid) continue;
            std::string txt = GetGemEffectTextForItemLocked(gem, it.filterType);
            if (txt.find(kw) != std::string::npos || ContainsCI(txt, kw)) return gem.guid;
        }
    }
    for (const char* kw : prefGems) {
        if (!kw || !*kw) continue;
        for (const auto& gem : g_items) {
            if (!supports(gem)) continue;
            std::string txt = GetGemEffectTextForItemLocked(gem, it.filterType);
            if (txt.find(kw) != std::string::npos || ContainsCI(txt, kw)) return gem.guid;
        }
    }
    for (const auto& gem : g_items) {
        if (supports(gem) && gem.guid != avoidGuid) return gem.guid;
    }
    return 0;
}

// Data-driven Gem Pair + Real Gem Fusion Picker using g_gemFusions & gemSlotEnchants!
static std::pair<int64_t, int64_t> PickGemPairForFusionLocked(const ItemRecord& it,
                                                              const std::vector<const char*>& fusionPrefs,
                                                              const std::vector<const char*>& fusionBlacklist,
                                                              const std::vector<const char*>& gemEffectPrefs,
                                                              const std::vector<const char*>& gemBlacklist,
                                                              const std::vector<const char*>& fallbackGem1,
                                                              const std::vector<const char*>& fallbackGem2) {
    std::vector<const ItemRecord*> legalGems;
    std::vector<std::string> legalTexts;
    for (const auto& gem : g_items) {
        if (gem.category != "gem") continue;
        bool ok = (it.filterType <= 0);
        if (!ok) {
            for (const auto& p : gem.gemSlotEnchants) {
                if (p.first == it.filterType) { ok = true; break; }
            }
        }
        if (!ok) continue;
        std::string gtxt = GetGemEffectTextForItemLocked(gem, it.filterType);
        if (!gemBlacklist.empty() && MatchesAnyNeedleCI(gtxt, gemBlacklist)) continue;
        legalGems.push_back(&gem);
        legalTexts.push_back(std::move(gtxt));
    }

    if (!g_gemFusions.empty() && legalGems.size() >= 2) {
        int bestScore = -999999;
        int64_t bestA = 0, bestB = 0;

        // Pre-score individual gems against gemEffectPrefs
        std::vector<int> gemScores(legalGems.size(), 0);
        for (size_t i = 0; i < legalGems.size(); ++i) {
            int s = 0;
            for (size_t p = 0; p < gemEffectPrefs.size(); ++p) {
                const char* kw = gemEffectPrefs[p];
                if (!kw || !*kw) continue;
                if (legalTexts[i].find(kw) != std::string::npos || ContainsCI(legalTexts[i], kw)) {
                    s += 600 - (int)p * 35;
                    break;
                }
            }
            // Prefer Chipped/Chromatic ("杂色") endgame gems if multiple tiers exist
            if (legalGems[i]->nameZh.find("杂色") != std::string::npos) s += 80;
            gemScores[i] = s;
        }

        for (size_t i = 0; i < legalGems.size(); ++i) {
            for (size_t j = i + 1; j < legalGems.size(); ++j) {
                if (legalGems[i]->guid == legalGems[j]->guid) continue;
                const GemFusionRecord* gf = FindGemFusionByFamiliesLocked((uint32_t)legalGems[i]->gemFamily,
                                                                          (uint32_t)legalGems[j]->gemFamily);
                int score = gemScores[i] + gemScores[j];
                if (gf) {
                    std::string ftxt = gf->nameZh + " " + gf->descZh + " " + gf->descEn;
                    if (!fusionBlacklist.empty() && MatchesAnyNeedleCI(ftxt, fusionBlacklist)) {
                        score -= 50000;
                    } else {
                        score += 500; // bonus for having a valid non-blacklisted fusion
                        for (size_t fp = 0; fp < fusionPrefs.size(); ++fp) {
                            const char* kw = fusionPrefs[fp];
                            if (!kw || !*kw) continue;
                            if (ftxt.find(kw) != std::string::npos || ContainsCI(ftxt, kw)) {
                                score += 20000 - (int)fp * 1200;
                                break;
                            }
                        }
                    }
                }
                if (score > bestScore) {
                    bestScore = score;
                    bestA = legalGems[i]->guid;
                    bestB = legalGems[j]->guid;
                }
            }
        }
        if (bestA != 0 && bestB != 0 && bestScore > -10000) {
            return {bestA, bestB};
        }
    }

    int64_t g1 = PickLegalGemLocked(it, fallbackGem1, 0, gemBlacklist);
    int64_t g2 = PickLegalGemLocked(it, fallbackGem2, g1, gemBlacklist);
    return {g1, g2};
}

static const ItemRecord* PickRingByDescLocked(const std::vector<const char*>& prefNeedles,
                                              const std::vector<const char*>& blacklist,
                                              const std::vector<int64_t>& usedGuids) {
    auto isUsed = [&](int64_t g) -> bool {
        for (int64_t x : usedGuids) if (x == g) return true;
        return false;
    };
    // Pass 1: exact name match (respecting blacklist)
    for (const char* kw : prefNeedles) {
        if (!kw || !*kw) continue;
        for (const auto& it : g_items) {
            if (it.category != "ring" || isUsed(it.guid)) continue;
            std::string full = GetItemFullEffectTextLocked(it);
            if (!blacklist.empty() && MatchesAnyNeedleCI(full, blacklist)) continue;
            if (it.nameZh == kw) return &it;
        }
    }
    // Pass 2: match in full name + localized unique modifier description
    for (const char* kw : prefNeedles) {
        if (!kw || !*kw) continue;
        for (const auto& it : g_items) {
            if (it.category != "ring" || isUsed(it.guid)) continue;
            std::string full = GetItemFullEffectTextLocked(it);
            if (!blacklist.empty() && MatchesAnyNeedleCI(full, blacklist)) continue;
            if (full.find(kw) != std::string::npos || ContainsCI(full, kw)) return &it;
        }
    }
    // Pass 3: any non-blacklisted localized ring
    for (const auto& it : g_items) {
        if (it.category != "ring" || isUsed(it.guid)) continue;
        if (it.nameZh == it.shortId) continue;
        std::string full = GetItemFullEffectTextLocked(it);
        if (!blacklist.empty() && MatchesAnyNeedleCI(full, blacklist)) continue;
        return &it;
    }
    return nullptr;
}

// Pick true heaviest / highest-PoiseDefense Plate armor (for weight-scaling & anti-interrupt tank builds!)
static std::vector<const ItemRecord*> FindHeavyPlateArmorSetLocked(const std::vector<const char*>& blacklist) {
    std::vector<const ItemRecord*> res(4, nullptr); // [0]=Helm, [1]=Body, [2]=Pants, [3]=Gloves
    auto scorePiece = [&](const ItemRecord& it) -> double {
        if (it.category != "armor" || it.isUnique || it.maxUpgradeLevel <= 0) return -1e9;
        if (it.nameZh == it.shortId) return -1e9;
        std::string full = GetItemFullEffectTextLocked(it);
        if (!blacklist.empty() && MatchesAnyNeedleCI(full, blacklist)) return -1e9;
        double s = it.statPoiseDef * 16.0 + it.statWeight * 3.0 + it.statArmor * 0.15;
        if (full.find("板甲") != std::string::npos || full.find("铁板") != std::string::npos ||
            ContainsCI(it.shortId, "Plate") || ContainsCI(it.path, "Plate")) {
            s += 250.0;
        }
        return s;
    };

    // Find top-scoring heavy Plate piece per slot first
    double maxSlotScore[4] = {-1e9, -1e9, -1e9, -1e9};
    const ItemRecord* bestPerSlot[4] = {nullptr, nullptr, nullptr, nullptr};
    for (const auto& it : g_items) {
        if (it.category != "armor" || it.armorType < 1 || it.armorType > 4) continue;
        int idx = it.armorType - 1;
        double s = scorePiece(it);
        if (s > maxSlotScore[idx]) {
            maxSlotScore[idx] = s;
            bestPerSlot[idx] = &it;
        }
    }

    // Try matching a cohesive Full Plate set anchored on the best heavy Body piece if its sibling pieces are also top heavy plate
    const ItemRecord* anchorBody = bestPerSlot[1];
    std::string anchorPrefix;
    if (anchorBody && anchorBody->nameZh.size() >= 6) {
        // First 2 Chinese characters (6 UTF-8 bytes)
        anchorPrefix = anchorBody->nameZh.substr(0, 6);
    }
    for (int idx = 0; idx < 4; ++idx) {
        const ItemRecord* setMatch = nullptr;
        double setMatchScore = -1e9;
        if (!anchorPrefix.empty()) {
            for (const auto& it : g_items) {
                if (it.category != "armor" || it.armorType != idx + 1) continue;
                if (it.nameZh.find(anchorPrefix) == std::string::npos) continue;
                double s = scorePiece(it);
                if (s > setMatchScore) { setMatchScore = s; setMatch = &it; }
            }
        }
        // Use matching set piece if it retains at least 82% of the slot's top Poise+Weight score
        if (setMatch && setMatchScore >= maxSlotScore[idx] * 0.82 && setMatch->statPoiseDef >= bestPerSlot[idx]->statPoiseDef * 0.8) {
            res[idx] = setMatch;
        } else {
            res[idx] = bestPerSlot[idx];
        }
    }
    return res;
}

static const std::vector<const char*> kIndestructibleNeedles = {
    "无坚不摧", "坚不可摧", "不可摧毁", "永不磨损", "耐久度不会", "不会损失耐久", "不会损耗",
    "Indestructible", "Unbreakable", "NoDurability"
};

static const std::vector<const char*> kKillFusionBlacklist = {
    "击杀", "杀敌", "消灭", "杀死", "死亡时", "击败敌人", "OnKill", "Kill"
};

static const std::vector<const char*> kNoWeightReductionBlacklist = {
    "重量减轻", "减轻重量", "装备重量降低", "重量降低", "重量减少", "重量 -", "重量-",
    "轻羽", "羽毛", "Feather", "WeightReduc"
};

static const std::vector<const char*> kNoSelfHarmRingBlacklist = {
    "决心", "消耗生命", "承伤增加", "受到的伤害增加", "最大生命减少", "生命值上限降低"
};

static BuildItemSpec MakePresetGearPieceLocked(int32_t slot,
                                               const ItemRecord* item,
                                               int64_t defaultFacetGuid,
                                               const std::vector<std::vector<const char*>>& enchPrefLists,
                                               const std::vector<const char*>& fusionPrefs,
                                               const std::vector<const char*>& fusionBlacklist,
                                               const std::vector<const char*>& gemEffectPrefs,
                                               const std::vector<const char*>& gemBlacklist,
                                               const std::vector<const char*>& fallbackGem1,
                                               const std::vector<const char*>& fallbackGem2,
                                               const std::vector<std::vector<const char*>>& weaponRunePrefs = {},
                                               bool explicitRunes = false,
                                               const std::vector<const char*>& runeBlacklist = {},
                                               const std::vector<const char*>& enchBlacklist = {}) {
    BuildItemSpec spec;
    if (!item) return spec;
    spec.slot = slot;
    spec.guid = item->guid;
    int32_t targetLvl = 11; // Vanilla PTR 3-star blacksmith cap (Lv.11)
    if (item->maxUpgradeLevel > 0 && targetLvl > item->maxUpgradeLevel) targetLvl = item->maxUpgradeLevel;
    if (item->maxUpgradeLevel == 0) targetLvl = 0;
    int64_t pieceFacet = (item->category != "ring") ? FindFacetGuidForItemLocked(item, kIndestructibleNeedles) : 0;
    if (pieceFacet == 0 && item->category != "ring") pieceFacet = defaultFacetGuid;
    spec.traitGuid = pieceFacet;
    spec.level = targetLvl;
    spec.explicitWeaponRunes = false;
    spec.fillEmptyWeaponRunes = false;

    // For weapons: either replace all 6 slots with curated runes (explicitRunes=true) OR keep native runes & fill empty slots up to 6
    if (item->className == "WeaponStaticData" && item->filterType != 23) {
        spec.weaponRunes = PickWeaponRunesLocked(*item, weaponRunePrefs, 6, runeBlacklist);
        if (!spec.weaponRunes.empty()) {
            if (explicitRunes) spec.explicitWeaponRunes = true;
            else spec.fillEmptyWeaponRunes = true;
        }
    }

    if (item->isUnique) {
        spec.rarity = (int32_t)item->uniqueRarity;
        if (item->category != "ring") {
            spec.gemSlotCount = 2;
            spec.fusionLinks = 1;
        }
    } else {
        // Vanilla PTR Plagued (Purple) gear: 0 gem slots (RemoveGemSlotsForEnchant),
        // at most 1 Purple (type=1) + remaining Blue (type=0) + 1 Curse (type=2), and total <= 4 Sublime Ember exalts!
        spec.rarity = (item->category == "ring") ? 0 : 2;
        if (item->category != "ring") {
            spec.gemSlotCount = 0;
            spec.fusionLinks = 0;
            std::vector<int32_t> usedGroups;
            std::vector<int64_t> usedGuids;
            int purpleUsed = 0;
            for (size_t i = 0; i < enchPrefLists.size() && spec.enchants.size() < 4; ++i) {
                int32_t grp = 0;
                int32_t pickedType = 0;
                int64_t eg = PickLegalEnchantLocked(*item, enchPrefLists[i], false, usedGroups, usedGuids, grp, enchBlacklist, purpleUsed == 0, &pickedType);
                if (eg != 0) {
                    if (pickedType == 1) purpleUsed++;
                    // Vanilla Sublime Ember allows max 4 exalt uses per item -> 1★ per positive enchant (4 total)
                    spec.enchants.push_back({eg, 100, 1});
                    usedGuids.push_back(eg);
                    if (grp != 0) usedGroups.push_back(grp);
                }
            }
            // ONLY pair "无法修复" curse when Indestructible facet is actually resolved!
            int32_t cgrp = 0;
            std::vector<const char*> cursePrefs = (spec.traitGuid != 0)
                ? std::vector<const char*>{"无法修复", "Unrepairable", "耐久", "无法招架", "吃食物"}
                : std::vector<const char*>{"无法招架", "吃食物", "经验", "专注获取"};
            int64_t cg = PickLegalEnchantLocked(*item, cursePrefs, true, usedGroups, usedGuids, cgrp);
            if (cg != 0) {
                spec.enchants.push_back({cg, 100, 0});
            }
        }
    }

    if (spec.gemSlotCount >= 2) {
        auto pair = PickGemPairForFusionLocked(*item, fusionPrefs, fusionBlacklist, gemEffectPrefs, gemBlacklist, fallbackGem1, fallbackGem2);
        if (pair.first != 0) spec.gems.push_back(pair.first);
        if (pair.second != 0) spec.gems.push_back(pair.second);
    } else if (spec.gemSlotCount == 1) {
        int64_t g1 = PickLegalGemLocked(*item, fallbackGem1, 0, gemBlacklist);
        if (g1 != 0) spec.gems.push_back(g1);
    }
    return spec;
}

static std::vector<int64_t> PickUtilityRunesLocked(const std::vector<std::vector<const char*>>& prefs) {
    std::vector<int64_t> out(8, 0);
    int idx = 0;
    for (const auto& p : prefs) {
        if (idx >= 4) break;
        int64_t picked = 0;
        for (const char* kw : p) {
            for (const auto& it : g_items) {
                if (it.category != "rune" || !it.isCerimRune) continue;
                bool dup = false;
                for (int64_t x : out) if (x == it.guid) { dup = true; break; }
                if (dup) continue;
                std::string txt = it.nameZh + " " + it.nameEn + " " + it.descZh + " " + it.shortId;
                if (txt.find(kw) != std::string::npos || ContainsCI(txt, kw)) { picked = it.guid; break; }
            }
            if (picked != 0) break;
        }
        if (picked != 0) out[idx++] = picked;
    }
    return out;
}

// Verified from ClassAPI::GetTraitSlotCategory (RVA 0x3A7F87C) & ClassAPI::TryFindTraitParents (RVA 0x3A81784):
// slot 0 -> Category 1 (进攻1), slot 1 -> Category 2 (防御1), slot 2 -> Category 1 (进攻2),
// slot 3 -> Category 4 (辅助),  slot 4 -> Category 2 (防御2), slot 5 -> Category 3 (升华)
// STRICTLY requires tr.inClassDb == true so ApplyClassTrait + EnsureTraitUnlockStateForDeserialize land 6/6!
static std::vector<int64_t> PickClassTraitsLocked(const std::vector<std::vector<const char*>>& slotPrefs6,
                                                  const std::vector<const char*>& blacklist = {}) {
    static const int32_t kSlotReqCat[6] = { 1, 2, 1, 4, 2, 3 };
    static const std::vector<const char*> kDefFallbacks = {
        "韧性防御", "抗打断", "霸体", "伤害抗性", "减伤", "护盾", "屏障", "护甲", "最大生命", "生命", "治疗", "回复", "吸血", "闪避", "格挡", "Armor", "Shield", "Health", "Resist", "Heal"
    };
    static const std::vector<const char*> kOffFallbacks = {
        "伤害", "暴击", "专注", "符文", "攻速", "穿透", "元素", "硬直", "体力", "Damage", "Crit", "Focus", "Rune"
    };
    std::vector<int64_t> out(6, 0);
    auto alreadyPicked = [&](int64_t g) -> bool {
        for (int64_t x : out) if (x == g) return true;
        return false;
    };
    auto isAllowed = [&](const ClassTraitRecord& tr, int32_t reqCat, bool useBlacklist) -> bool {
        if (!tr.inClassDb || tr.hide || tr.category != reqCat || alreadyPicked(tr.guid)) return false;
        if (useBlacklist && !blacklist.empty()) {
            std::string txt = tr.nameZh + " " + tr.descZh + " " + tr.path + " " + tr.shortId;
            if (MatchesAnyNeedleCI(txt, blacklist)) return false;
        }
        return true;
    };
    auto searchByKws = [&](int32_t reqCat, const std::vector<const char*>& kws) -> int64_t {
        // Pass 1: exact Chinese name match first (avoids false substring hits e.g. 坚不可摧 vs 坚不可摧的...)
        for (const char* kw : kws) {
            if (!kw || !*kw) continue;
            for (const auto& tr : g_classTraits) {
                if (!isAllowed(tr, reqCat, true)) continue;
                if (tr.nameZh == kw) return tr.guid;
            }
        }
        // Pass 2: substring match in name, description, path, or shortId
        for (const char* kw : kws) {
            if (!kw || !*kw) continue;
            for (const auto& tr : g_classTraits) {
                if (!isAllowed(tr, reqCat, true)) continue;
                std::string txt = tr.nameZh + " " + tr.descZh + " " + tr.path + " " + tr.shortId;
                if (txt.find(kw) != std::string::npos || ContainsCI(txt, kw)) return tr.guid;
            }
        }
        return 0;
    };
    for (int s = 0; s < 6; ++s) {
        int32_t reqCat = kSlotReqCat[s];
        int64_t picked = 0;
        if (s < (int)slotPrefs6.size()) {
            picked = searchByKws(reqCat, slotPrefs6[s]);
        }
        if (picked == 0) {
            picked = searchByKws(reqCat, (reqCat == 2) ? kDefFallbacks : kOffFallbacks);
        }
        if (picked == 0) {
            for (const auto& tr : g_classTraits) {
                if (!isAllowed(tr, reqCat, true)) continue;
                if (tr.nameZh != tr.shortId) { picked = tr.guid; break; }
            }
        }
        if (picked == 0) {
            for (const auto& tr : g_classTraits) {
                if (!isAllowed(tr, reqCat, false)) continue;
                picked = tr.guid;
                break;
            }
        }
        out[s] = picked;
    }
    return out;
}

static std::vector<int64_t> PickCerimCoresLocked(const std::vector<std::vector<const char*>>& prefs,
                                                 int32_t maxCapacity = 10,
                                                 const std::vector<const char*>& blacklist = {}) {
    std::vector<int64_t> out(6, 0);
    int idx = 0;
    int32_t usedCap = 0;
    auto alreadyPicked = [&](int64_t g) -> bool {
        for (int64_t x : out) if (x == g) return true;
        return false;
    };
    auto isAllowed = [&](const CerimCoreRecord& cr, int32_t remCap) -> bool {
        if (cr.hideFromShop || alreadyPicked(cr.guid)) return false;
        if (cr.capacityCost <= 0 || cr.capacityCost > remCap) return false;
        if (!blacklist.empty()) {
            std::string txt = cr.nameZh + " " + cr.descZh + " " + cr.shortId + " " + cr.path;
            if (MatchesAnyNeedleCI(txt, blacklist)) return false;
        }
        return true;
    };
    for (const auto& p : prefs) {
        if (idx >= 6 || usedCap >= maxCapacity) break;
        int32_t remCap = maxCapacity - usedCap;
        int64_t picked = 0;
        int32_t pickedCost = 0;
        for (const char* kw : p) {
            if (!kw || !*kw) continue;
            for (const auto& cr : g_cerimCores) {
                if (!isAllowed(cr, remCap)) continue;
                std::string txt = cr.nameZh + " " + cr.descZh + " " + cr.shortId + " " + cr.path;
                if (txt.find(kw) != std::string::npos || ContainsCI(txt, kw)) {
                    picked = cr.guid;
                    pickedCost = cr.capacityCost;
                    break;
                }
            }
            if (picked != 0) break;
        }
        if (picked != 0) {
            out[idx++] = picked;
            usedCap += pickedCost;
        }
    }
    static const std::vector<const char*> kCoreFillOrder = {
        "生命", "Health", "护甲", "Armor", "抗性", "Resist", "韧性", "Poise", "治疗", "Heal",
        "专注", "Focus", "体力", "Stamina", "暴击", "Crit", "伤害", "Damage", "负重上限", "最大负重", "Load"
    };
    while (idx < 6 && usedCap < maxCapacity) {
        int32_t remCap = maxCapacity - usedCap;
        int64_t picked = 0;
        int32_t pickedCost = 0;
        for (int wantExact = 1; wantExact >= 0 && picked == 0; --wantExact) {
            for (const char* kw : kCoreFillOrder) {
                for (const auto& cr : g_cerimCores) {
                    if (!isAllowed(cr, remCap)) continue;
                    if (wantExact && idx == 5 && cr.capacityCost != remCap) continue;
                    std::string txt = cr.nameZh + " " + cr.descZh + " " + cr.shortId + " " + cr.path;
                    if (txt.find(kw) != std::string::npos || ContainsCI(txt, kw)) {
                        picked = cr.guid;
                        pickedCost = cr.capacityCost;
                        break;
                    }
                }
                if (picked != 0) break;
            }
        }
        if (picked == 0) {
            for (const auto& cr : g_cerimCores) {
                if (!isAllowed(cr, remCap)) continue;
                if (picked == 0 || cr.capacityCost > pickedCost) {
                    picked = cr.guid;
                    pickedCost = cr.capacityCost;
                }
            }
        }
        if (picked == 0) break;
        out[idx++] = picked;
        usedCap += pickedCost;
    }
    return out;
}

static std::vector<BuildLoadout> SynthesizeBuiltinPresetsLocked() {
    std::vector<BuildLoadout> presets;
    if (!g_catalogScanned || g_items.empty()) return presets;

    int64_t indestructible = FindFacetGuidForItemLocked(nullptr, kIndestructibleNeedles);
    std::string indName = "(NOT FOUND)";
    if (indestructible != 0) {
        auto it = g_enchantByGuid.find(indestructible);
        if (it != g_enchantByGuid.end()) indName = g_enchants[it->second].nameZh + " / " + g_enchants[it->second].shortId;
    }

    auto addArmorPieces = [&](BuildLoadout& bd,
                              const std::vector<const ItemRecord*>& pieces4,
                              const std::vector<std::vector<const char*>>& helmEnch,
                              const std::vector<std::vector<const char*>>& bodyEnch,
                              const std::vector<std::vector<const char*>>& pantsEnch,
                              const std::vector<std::vector<const char*>>& glovesEnch,
                              const std::vector<const char*>& fusionPrefsA,
                              const std::vector<const char*>& fusionPrefsB,
                              const std::vector<const char*>& fusionBlacklist,
                              const std::vector<const char*>& gemEffectPrefs,
                              const std::vector<const char*>& gemBlacklist,
                              const std::vector<const char*>& fbGem1,
                              const std::vector<const char*>& fbGem2,
                              const std::vector<const char*>& enchBlacklist = {}) {
        const std::vector<std::vector<const char*>>* enchs[4] = { &helmEnch, &bodyEnch, &pantsEnch, &glovesEnch };
        for (int s = 0; s < 4; ++s) {
            if (!pieces4[s]) continue;
            const auto& fprefs = (s < 2) ? fusionPrefsA : fusionPrefsB;
            bd.equipment.push_back(MakePresetGearPieceLocked(
                s, pieces4[s], indestructible, *enchs[s],
                fprefs, fusionBlacklist, gemEffectPrefs, gemBlacklist, fbGem1, fbGem2,
                {}, false, {}, enchBlacklist));
        }
    };

    auto addArmorSet = [&](BuildLoadout& bd,
                           const std::vector<const char*>& setKeywords,
                           const std::vector<std::vector<const char*>>& helmEnch,
                           const std::vector<std::vector<const char*>>& bodyEnch,
                           const std::vector<std::vector<const char*>>& pantsEnch,
                           const std::vector<std::vector<const char*>>& glovesEnch,
                           const std::vector<const char*>& fusionPrefsA,
                           const std::vector<const char*>& fusionPrefsB,
                           const std::vector<const char*>& fusionBlacklist,
                           const std::vector<const char*>& gemEffectPrefs,
                           const std::vector<const char*>& gemBlacklist,
                           const std::vector<const char*>& fbGem1,
                           const std::vector<const char*>& fbGem2,
                           const std::vector<const char*>& enchBlacklist = {}) {
        std::vector<const ItemRecord*> pieces(4, nullptr);
        for (int s = 0; s < 4; ++s) {
            pieces[s] = FindItemByNameLocked(setKeywords, "armor", s + 1, 0);
            if (!pieces[s]) pieces[s] = FindItemByNameLocked({"白骨飞鹰", "潜行杰", "蜂巢投手", "恶种"}, "armor", s + 1, 0);
        }
        addArmorPieces(bd, pieces, helmEnch, bodyEnch, pantsEnch, glovesEnch,
                       fusionPrefsA, fusionPrefsB, fusionBlacklist, gemEffectPrefs, gemBlacklist, fbGem1, fbGem2, enchBlacklist);
    };

    auto addRingsSmart = [&](BuildLoadout& bd,
                             const std::vector<const char*>& r1k,
                             const std::vector<const char*>& r2k,
                             const std::vector<const char*>& r3k,
                             const std::vector<const char*>& ringBlacklist) {
        std::vector<int64_t> used;
        const std::vector<const char*>* keys[3] = { &r1k, &r2k, &r3k };
        for (int i = 0; i < 3; ++i) {
            const ItemRecord* r = PickRingByDescLocked(*keys[i], ringBlacklist, used);
            if (r) {
                used.push_back(r->guid);
                bd.equipment.push_back(MakePresetGearPieceLocked(12 + i, r, 0, {}, {}, {}, {}, {}, {}, {}));
            }
        }
    };

    // 0. 【轮椅神教】黑冰龙龟流 · 蜷伏反击黑冰霸体 (小黑盒攻略 · Lv.11 原版合法档)
    {
        BuildLoadout bd;
        bd.id = "preset_blackice_turtle";
        bd.name = "【轮椅神教】黑冰龙龟流 · 蜷伏反击黑冰霸体";
        bd.desc = "复刻社区「黑冰龙龟流」攻略（Lv.11 原版铁匠上限 · AI 脑测参考，非绝对最强）！双手大剑首槽必带瞬发霸体「蜷伏」（按住获15%血盾+不可打断，挨打松手360%反击核爆破冰）+ 推荐「铁毛熊」（回退「丛林守卫」）4件套：头盔/裤子/手套白装4孔宝石融合（反击流血+受击回专注+脱战护盾）、胸甲蓝装4纯蓝词条+4次崇高余烬升华（0宝石槽、0诅咒）+ 冷静/慰藉/獠牙石三戒 + 6/6指定特质 + 10/10核心！";
        bd.tags = "轮椅神教,黑冰龙龟流,蜷伏反击,Lv.11原版合法";
        bd.isPreset = true;

        // Locate the signature Brute spell rune「蜷伏」(text calls it 蜷缩: 尖刺外壳 / 360% 反击伤害)
        const ItemRecord* curlRune = nullptr;
        for (const auto& r : g_items) {
            if (r.category != "rune" || r.isCerimRune) continue;
            if (r.nameZh == "蜷伏" || r.nameZh == "蜷缩") { curlRune = &r; break; }
        }
        if (!curlRune) {
            for (const auto& r : g_items) {
                if (r.category != "rune" || r.isCerimRune) continue;
                std::string txt = r.nameZh + " " + r.nameEn + " " + r.descZh + " " + r.shortId;
                if (txt.find("尖刺外壳") != std::string::npos ||
                    (txt.find("360%") != std::string::npos && txt.find("反击") != std::string::npos) ||
                    txt.find("蜷伏") != std::string::npos || txt.find("蜷缩") != std::string::npos) {
                    curlRune = &r;
                    break;
                }
            }
        }

        auto isCompatWithCurl = [&](const ItemRecord& w) -> bool {
            if (!curlRune || curlRune->runeCompatClasses.empty()) return true;
            for (int32_t wc : curlRune->runeCompatClasses) if (wc == w.weaponClass) return true;
            return false;
        };

        // Pick highest base-damage Two-Handed weapon compatible with「蜷伏」(prefer Greatsword like Slide 4!)
        const ItemRecord* wpn = nullptr;
        double bestWpnScore = -1e9;
        for (const auto& it : g_items) {
            if (it.category != "weapon" || it.isUnique || it.maxUpgradeLevel <= 0 || it.filterType == 23) continue;
            if (it.nameZh == it.shortId) continue;
            int slotCnt = g_fnWeaponGetRunesSlotCount ? g_fnWeaponGetRunesSlotCount(it.handType, nullptr) : 4;
            if (slotCnt < 6) continue; // require Two-Handed weapon (high base damage + 6 rune slots)
            if (!isCompatWithCurl(it)) continue;
            std::string txt = it.nameZh + " " + it.nameEn + " " + it.shortId + " " + it.path;
            double sc = it.statDamage * 10.0;
            if (txt.find("大剑") != std::string::npos || txt.find("巨剑") != std::string::npos ||
                ContainsCI(txt, "Greatsword") || ContainsCI(txt, "Claymore")) {
                sc += 250.0;
            }
            if (sc > bestWpnScore) { bestWpnScore = sc; wpn = &it; }
        }
        if (!wpn) wpn = FindItemByNameLocked({"大剑", "巨剑", "Greatsword", "Claymore"}, "weapon", -1, 0);
        if (wpn) {
            BuildItemSpec wSpec = MakePresetGearPieceLocked(9, wpn, indestructible,
                {{"最大生命", "生命值"}, {"护甲穿透", "穿透"}, {"威力", "攻击伤害", "符文伤害"}, {"暴击几率", "暴击伤害"}},
                {"反击伤害获得流血", "流血注入", "受到伤害时恢复", "恢复专注", "物理伤害", "反击", "暴击伤害"},
                kKillFusionBlacklist,
                {"反击", "物理", "最大专注", "暴击伤害", "护甲穿透"}, {},
                {"杂色兽牙", "兽牙", "杂色钻石"}, {"杂色金属钉", "金属钉", "杂色宝石"},
                {{"蜷伏", "蜷缩", "尖刺外壳"},
                 {"寒", "冰", "霜", "冻结", "Frost", "Ice"},
                 {"战吼", "铁壁", "坚韧", "护盾", "霸体", "Warcry", "Shield"},
                 {"闪烁", "瞬移", "Blink"},
                 {"治疗", "回复", "治愈", "Heal"},
                 {"旋风", "冲锋", "破甲", "重击", "Whirlwind", "Charge"}},
                true /* explicitWeaponRunes: guarantee 蜷伏 in Slot 0 (RB+X)! */);
            if (curlRune && curlRune->guid != 0) {
                std::vector<int64_t> ordered;
                ordered.push_back(curlRune->guid);
                for (int64_t rg : wSpec.weaponRunes) {
                    if (rg != 0 && rg != curlRune->guid && ordered.size() < 6) ordered.push_back(rg);
                }
                wSpec.weaponRunes = std::move(ordered);
                wSpec.explicitWeaponRunes = true;
            }
            bd.equipment.push_back(std::move(wSpec));
        }

        // Armor Set: Author explicitly recommends「铁毛熊」(max Retaliation + Physical), fallback「丛林守卫」
        const ItemRecord* helm  = FindItemByNameLocked({"铁毛熊", "丛林守卫"}, "armor", 1, 0);
        const ItemRecord* body  = FindItemByNameLocked({"铁毛熊", "丛林守卫"}, "armor", 2, 0);
        const ItemRecord* pants = FindItemByNameLocked({"铁毛熊", "丛林守卫"}, "armor", 3, 0);
        const ItemRecord* gloves= FindItemByNameLocked({"铁毛熊", "丛林守卫"}, "armor", 4, 0);

        auto pickGemAvoidMulti = [&](const ItemRecord& item, const std::vector<const char*>& prefs, const std::vector<int64_t>& avoid) -> int64_t {
            auto isAvoided = [&](int64_t g) -> bool {
                for (int64_t x : avoid) if (x == g) return true;
                return false;
            };
            auto supports = [&](const ItemRecord& gem) -> bool {
                if (gem.category != "gem") return false;
                if (item.filterType <= 0) return true;
                for (const auto& p : gem.gemSlotEnchants) if (p.first == item.filterType) return true;
                return false;
            };
            for (const char* kw : prefs) {
                if (!kw || !*kw) continue;
                // Prefer Chromatic ("杂色") gems first
                for (int pass = 0; pass < 2; ++pass) {
                    for (const auto& gem : g_items) {
                        if (!supports(gem) || isAvoided(gem.guid)) continue;
                        if (pass == 0 && gem.nameZh.find("杂色") == std::string::npos) continue;
                        std::string txt = GetGemEffectTextForItemLocked(gem, item.filterType);
                        if (txt.find(kw) != std::string::npos || ContainsCI(txt, kw)) return gem.guid;
                    }
                }
            }
            for (const auto& gem : g_items) {
                if (supports(gem) && !isAvoided(gem.guid)) return gem.guid;
            }
            return 0;
        };

        auto makeWhite4GemPiece = [&](int32_t slot, const ItemRecord* item,
                                      const std::vector<const char*>& fusionPrefs,
                                      const std::vector<const char*>& pairGemPrefs,
                                      const std::vector<const char*>& fbGem1,
                                      const std::vector<const char*>& fbGem2,
                                      const std::vector<const char*>& slot3Prefs,
                                      const std::vector<const char*>& slot4Prefs) -> BuildItemSpec {
            BuildItemSpec sp;
            if (!item) return sp;
            sp.slot = slot;
            sp.guid = item->guid;
            int32_t lvl = 11; // Vanilla PTR 3-star blacksmith cap (Lv.11)
            if (item->maxUpgradeLevel > 0 && lvl > item->maxUpgradeLevel) lvl = item->maxUpgradeLevel;
            sp.level = lvl;
            sp.rarity = 0; // White 4-gem armor (matches Slides 5, 6, 8!)
            int64_t pf = FindFacetGuidForItemLocked(item, kIndestructibleNeedles);
            sp.traitGuid = (pf != 0) ? pf : indestructible;
            sp.gemSlotCount = 4;
            sp.fusionLinks = 1; // Link slots 0+1 for the exact guide fusion; slots 2+3 hold bonus gems!
            auto fpair = PickGemPairForFusionLocked(*item, fusionPrefs, kKillFusionBlacklist, pairGemPrefs, {}, fbGem1, fbGem2);
            std::vector<int64_t> used;
            if (fpair.first != 0) { sp.gems.push_back(fpair.first); used.push_back(fpair.first); }
            if (fpair.second != 0) { sp.gems.push_back(fpair.second); used.push_back(fpair.second); }
            int64_t g3 = pickGemAvoidMulti(*item, slot3Prefs, used);
            if (g3 != 0) { sp.gems.push_back(g3); used.push_back(g3); }
            int64_t g4 = pickGemAvoidMulti(*item, slot4Prefs, used);
            if (g4 != 0) { sp.gems.push_back(g4); used.push_back(g4); }
            return sp;
        };

        // Helm (Slide 8): White 4-gem -> [兽牙 + 金属钉 = 反击伤害流血注入] + [最大专注] + [重量减少]
        if (helm) {
            bd.equipment.push_back(makeWhite4GemPiece(0, helm,
                {"反击伤害获得流血", "流血注入", "反击", "物理伤害", "Bleed", "Retaliation"},
                {"杂色兽牙", "兽牙", "反击伤害", "杂色金属钉", "金属钉", "物理伤害"},
                {"杂色兽牙", "兽牙"}, {"杂色金属钉", "金属钉"},
                {"最大专注", "专注", "杂色宝石", "Jewel"},
                {"重量减少", "重量减轻", "减轻重量", "杂色羽毛", "羽毛", "Feather"}));
        }

        // Body (Slide 7): Blue 4-enchant (尊贵 3★, zero curse!) -> 威力提高 + 护甲穿透 + 护甲增加 + 最大专注
        if (body) {
            BuildItemSpec bSpec;
            bSpec.slot = 1;
            bSpec.guid = body->guid;
            int32_t lvl = 11; // Vanilla PTR 3-star blacksmith cap (Lv.11)
            if (body->maxUpgradeLevel > 0 && lvl > body->maxUpgradeLevel) lvl = body->maxUpgradeLevel;
            bSpec.level = lvl;
            bSpec.rarity = 1; // Blue (Magic) 4-enchant armor matching Slide 7!
            int64_t pf = FindFacetGuidForItemLocked(body, kIndestructibleNeedles);
            bSpec.traitGuid = (pf != 0) ? pf : indestructible;
            bSpec.gemSlotCount = 0;
            bSpec.fusionLinks = 0;
            std::vector<std::vector<const char*>> bodyPrefs = {
                {"威力提高", "威力", "技能伤害", "攻击伤害", "伤害增加"},
                {"护甲穿透", "穿透"},
                {"护甲增加", "护甲", "伤害抗性"},
                {"最大专注", "专注获取"}
            };
            std::vector<int32_t> usedGrp;
            std::vector<int64_t> usedG;
            for (const auto& kws : bodyPrefs) {
                int32_t grp = 0;
                // Strictly Blue (type=0) enchants + 1★ exalt each (total 4 exalts = vanilla Sublime Ember cap)
                int64_t eg = PickLegalEnchantLocked(*body, kws, false, usedGrp, usedG, grp, {}, false);
                if (eg != 0) {
                    bSpec.enchants.push_back({eg, 100, 1});
                    usedG.push_back(eg);
                    if (grp != 0) usedGrp.push_back(grp);
                }
            }
            bd.equipment.push_back(std::move(bSpec));
        }

        // Pants (Slide 6): White 4-gem -> [最大专注 + 兽牙 = 受到伤害时恢复10%专注] + [最大体力] + [脱离战斗后获得护盾]
        if (pants) {
            bd.equipment.push_back(makeWhite4GemPiece(2, pants,
                {"受到伤害时恢复", "受伤时恢复", "恢复专注", "专注值", "Focus"},
                {"最大专注", "杂色兽牙", "兽牙", "反击伤害", "杂色宝石"},
                {"最大专注", "杂色宝石"}, {"杂色兽牙", "兽牙"},
                {"最大体力", "体力上限", "杂色绿宝石", "绿宝石", "Emerald"},
                {"脱离战斗", "脱战", "护盾", "屏障", "杂色大理石", "最大生命"}));
        }

        // Gloves (Slide 5): White 4-gem -> [兽牙 + 最大专注 = 受到伤害时恢复10%专注] + [脱离战斗后获得护盾] + [重量减少]
        if (gloves) {
            bd.equipment.push_back(makeWhite4GemPiece(3, gloves,
                {"受到伤害时恢复", "受伤时恢复", "恢复专注", "专注值", "Focus"},
                {"杂色兽牙", "兽牙", "反击伤害", "最大专注", "杂色宝石"},
                {"杂色兽牙", "兽牙"}, {"最大专注", "杂色宝石"},
                {"脱离战斗", "脱战", "护盾", "屏障", "杂色大理石", "最大生命"},
                {"重量减少", "重量减轻", "减轻重量", "杂色羽毛", "羽毛", "Feather"}));
        }

        // Rings: 冷静扳指 (Slide 16 mandatory) + 慰藉指环 (scales 蜷伏 15% HP shield & 祝圣锁甲) + 獠牙石指环 (DR + Poise)
        addRingsSmart(bd,
            {"冷静扳指", "Calm", "最大专注"},
            {"慰藉指环", "Solace", "最大生命"},
            {"獠牙石指环", "Fang", "韧性防御", "伤害抗性"},
            kNoSelfHarmRingBlacklist);

        bd.utilityRunes = PickUtilityRunesLocked({{"闪烁", "瞬移", "Blink"}, {"治疗", "回复", "Heal"}, {"战吼", "护盾", "坚韧"}, {"回响", "返程"}});
        bd.applyUtilityRunes = std::any_of(bd.utilityRunes.begin(), bd.utilityRunes.end(), [](int64_t g){ return g != 0; });

        // Exact 6 Class Traits from Slides 9–14:
        // [0] 进攻1: 寒冬无歇 | [1] 防御1: 坚不可摧 | [2] 进攻2: 冰封印记
        // [3] 辅助:  冷峻戒律 | [4] 防御2: 祝圣锁甲 | [5] 升华:  薄冰
        bd.classTraits = PickClassTraitsLocked({
            {"寒冬无歇", "消耗50点或以上专注", "黑冰"},
            {"坚不可摧", "伤害抗性提高10%", "伤害抗性"},
            {"冰封印记", "冻结一名敌人时", "黑冰"},
            {"冷峻戒律", "每75点最大专注", "最大专注"},
            {"祝圣锁甲", "最高10%", "每秒获得相当于你最大生命值", "护盾"},
            {"薄冰", "每层黑冰每秒", "黑冰"}
        });
        bd.applyClassTraits = std::any_of(bd.classTraits.begin(), bd.classTraits.end(), [](int64_t g){ return g != 0; });

        // Exact 6 Cerim Cores from Slide 3 & guide text:
        // 强盗核心 + 团结核心 + 集结核心 (1费核心强度+1) + 3×1费核心 (生命/专注/护甲或专注获取) = 10/10 容量零超载!
        {
            std::vector<int64_t> cores(6, 0);
            int idx = 0, usedCap = 0;
            auto hasCore = [&](int64_t g) -> bool {
                for (int64_t x : cores) if (x == g) return true;
                return false;
            };
            auto addCoreMatching = [&](const std::vector<const char*>& kws, int32_t reqExactCost, int32_t maxAllowedCost, int32_t capBudget) {
                if (idx >= 6 || usedCap >= capBudget) return;
                int32_t rem = capBudget - usedCap;
                if (maxAllowedCost > 0 && rem > maxAllowedCost) rem = maxAllowedCost;
                for (int exactName = 1; exactName >= 0; --exactName) {
                    for (const char* kw : kws) {
                        if (!kw || !*kw) continue;
                        for (const auto& cr : g_cerimCores) {
                            if (cr.hideFromShop || hasCore(cr.guid)) continue;
                            if (cr.capacityCost <= 0 || cr.capacityCost > rem) continue;
                            if (reqExactCost > 0 && cr.capacityCost != reqExactCost) continue;
                            if (exactName) {
                                if (cr.nameZh == kw) { cores[idx++] = cr.guid; usedCap += cr.capacityCost; return; }
                            } else {
                                std::string txt = cr.nameZh + " " + cr.descZh + " " + cr.shortId;
                                if (txt.find(kw) != std::string::npos || ContainsCI(txt, kw)) {
                                    cores[idx++] = cr.guid; usedCap += cr.capacityCost; return;
                                }
                            }
                        }
                    }
                }
            };
            // Reserve 3 capacity so 3×1-cost cores buffed by 集结核心 ALWAYS fit! (First 3 pillars <= 7 total, each <= 3)
            addCoreMatching({"强盗核心", "强盗", "Bandit", "Raider", "Brigand"}, 0, 3, 7);
            addCoreMatching({"团结核心", "团结", "Unity", "Solidarity"}, 0, 3, 7);
            addCoreMatching({"集结核心", "集结", "1费核心强度", "Rally", "Gather"}, 0, 3, 7);
            // Fill 3 slots with 1-cost cores buffed by 集结核心!
            addCoreMatching({"最大生命", "生命值", "生命", "Health"}, 1, 1, 10);
            addCoreMatching({"最大专注", "专注", "Focus"}, 1, 1, 10);
            addCoreMatching({"专注获取", "护甲", "抗性", "专注", "体力", "生命", "Focus", "Armor", "Stamina"}, 1, 1, 10);
            // If any slot still remains and capacity remains, top up with 1-cost cores first then any fitting core (<= 3 cost)
            for (int exact1 = 1; exact1 >= 0 && idx < 6 && usedCap < 10; --exact1) {
                for (const auto& cr : g_cerimCores) {
                    if (idx >= 6 || usedCap >= 10) break;
                    if (cr.hideFromShop || hasCore(cr.guid)) continue;
                    if (exact1 && cr.capacityCost != 1) continue;
                    if (cr.capacityCost <= 0 || cr.capacityCost > 3 || usedCap + cr.capacityCost > 10) continue;
                    cores[idx++] = cr.guid;
                    usedCap += cr.capacityCost;
                }
            }
            bd.cerimCores = std::move(cores);
            bd.applyCerimCores = std::any_of(bd.cerimCores.begin(), bd.cerimCores.end(), [](int64_t g){ return g != 0; });
        }

        presets.push_back(std::move(bd));
    }

    // 1. 【冰法参考】天幕坠落 · 永动冰法 (Lv.11 原版合法档 · AI 脑测参考)
    {
        BuildLoadout bd;
        bd.id = "preset_ice_nuke";
        bd.name = "【冰法参考】天幕坠落 · 高续航永动冰法";
        bd.desc = "Lv.11 原版合法规则（AI 脑测参考，非最强）！金杖「天幕坠落」6/6满冰法符文 + 2槽冰暴/专注融合 + 「白骨飞鹰」紫装4件套（严格遵守单紫词条/0宝石槽/每件4次崇高余烬上限）+ 冷静/慰藉/獠牙石三戒（弃用扣血决心戒）+ 6/6职业特质 + 10/10核心。";
        bd.tags = "冰霜法师,攻防兼备,Lv.11原版合法,AI脑测";
        bd.isPreset = true;
        const ItemRecord* wpn = FindItemByNameLocked({"天幕坠落", "FallenSky", "寒霜", "法杖"}, "weapon", -1, 1);
        if (!wpn) wpn = FindItemByNameLocked({"法杖", "Staff"}, "weapon", -1, 0);
        if (wpn) bd.equipment.push_back(MakePresetGearPieceLocked(9, wpn, indestructible,
            {{"符文伤害", "法术伤害"}, {"暴击几率", "暴击伤害"}, {"专注获取", "最大专注"}, {"寒冷", "伤害增加"}},
            {"冰冻", "冻结", "寒冷", "专注消耗", "最大专注", "暴击伤害", "法术", "Frost", "Cold", "Focus"},
            kKillFusionBlacklist,
            {"寒冷", "暴击伤害", "暴击几率", "专注", "法术", "符文"}, {},
            {"杂色蓝宝石", "杂色钻石"}, {"杂色钻石", "杂色月光石"},
            {{"冰", "霜", "寒", "Frost", "Ice"}, {"暴风雪", "冰环", "冻结", "Blizzard", "Nova"},
             {"冰刺", "冰箭", "寒流", "Shard", "Bolt"}, {"闪", "瞬移", "Blink", "传送"},
             {"治疗", "治愈", "护盾", "屏障", "Heal", "Shield"}, {"专注", "冲击", "爆发", "Arcane"}}));
        addArmorSet(bd, {"白骨飞鹰", "蜂巢投手", "潜行杰"},
            {{"专注获取", "专注消耗", "最大专注"}, {"最大生命", "生命值", "生命"}, {"寒冷", "元素", "符文伤害"}, {"护甲增加", "伤害抗性", "护甲穿透"}},
            {{"伤害抗性", "减伤"}, {"护甲增加", "护甲"}, {"最大生命", "生命值", "生命"}, {"回复生命", "恢复生命", "吸血", "消耗专注"}},
            {{"伤害抗性", "护甲"}, {"体力恢复", "体力消耗", "闪避"}, {"最大生命", "最大专注"}, {"护甲穿透", "暴击伤害"}},
            {{"回复生命", "恢复生命", "吸血", "生命偷取"}, {"暴击几率", "暴击伤害"}, {"护甲穿透", "寒冷"}, {"治疗效果", "专注获取"}},
            {"冰冻", "冻结", "寒冷", "暴击伤害", "专注消耗", "最大专注", "专注", "Focus"},
            {"专注消耗", "最大专注", "专注", "伤害抗性", "最大生命", "护甲", "冰冻", "寒冷"},
            kKillFusionBlacklist,
            {"寒冷", "暴击伤害", "专注", "最大生命", "护甲", "抗性"}, {},
            {"杂色钻石", "杂色月光石"}, {"杂色蓝宝石", "杂色大理石"});
        addRingsSmart(bd, {"冷静扳指", "Calm", "最大专注"}, {"慰藉指环", "Solace", "最大生命"}, {"獠牙石指环", "Fang", "韧性防御", "符文指环"}, kNoSelfHarmRingBlacklist);
        bd.utilityRunes = PickUtilityRunesLocked({{"闪烁", "瞬移", "Blink"}, {"治疗", "回复", "Heal"}, {"护盾", "坚韧", "专注"}, {"回响", "照明", "返程"}});
        bd.applyUtilityRunes = std::any_of(bd.utilityRunes.begin(), bd.utilityRunes.end(), [](int64_t g){ return g != 0; });
        bd.classTraits = PickClassTraitsLocked({
            {"冰霜法师", "冰封", "寒冷", "冻结", "Frost", "Ice"},
            {"护盾", "屏障", "伤害抗性", "减伤", "护甲", "Armor", "Shield"},
            {"暴击", "法术", "符文", "专注", "Crit", "Spell"},
            {"专注", "闪避", "移速", "体力", "Focus", "Blink"},
            {"生命", "治疗", "回复", "吸血", "护甲", "Health", "Heal"},
            {"冰霜法师", "寒冷", "专注", "法术", "暴击", "Frost"}
        });
        bd.applyClassTraits = std::any_of(bd.classTraits.begin(), bd.classTraits.end(), [](int64_t g){ return g != 0; });
        bd.cerimCores = PickCerimCoresLocked({
            {"生命", "Health"}, {"护甲", "抗性", "Armor", "Resist"}, {"专注", "Focus"},
            {"暴击", "Crit"}, {"智力", "法术", "Intelligence", "Spell"}, {"体力", "Stamina"}
        }, 10);
        bd.applyCerimCores = std::any_of(bd.cerimCores.begin(), bd.cerimCores.end(), [](int64_t g){ return g != 0; });
        presets.push_back(std::move(bd));
    }

    // 2. 【重甲战神】腥腐之杵 · 满重板甲抗打断战神 (Lv.11 原版合法档 · AI 脑测参考)
    {
        BuildLoadout bd;
        bd.id = "preset_rotten_club";
        bd.name = "【重甲战神】腥腐之杵 · 满重板甲抗打断战神";
        bd.desc = "Lv.11 原版合法规则（AI 脑测参考，非最强）！高韧高重「真重型板甲」紫装4件套（严格0宝石槽/单紫词条/4次升华上限，零减重吃满腥腐之杵重量增伤）+ 獠牙石/慰藉/高韧三戒 + 6槽快起手/瞬发霸体/踢击/突进符文 + 6/6职业特质 + 10/10高韧血甲核心。";
        bd.tags = "满重真板甲,高韧抗打断,腥腐之杵,Lv.11原版合法";
        bd.isPreset = true;

        std::vector<const char*> clubRingBl = kNoSelfHarmRingBlacklist;
        for (const char* s : kNoWeightReductionBlacklist) clubRingBl.push_back(s);

        const ItemRecord* wpn = FindItemByNameLocked({"腥腐之杵", "Rotten", "尸斑", "巨棒"}, "weapon", -1, 1);
        if (!wpn) wpn = FindItemByNameLocked({"巨棒", "巨锤", "Greatclub"}, "weapon", -1, 0);
        // Replace slow multi-hit windup runes with fast-startup / instant poise-buff / kick / leap / invuln-burst runes!
        static const std::vector<const char*> kClubSlowRuneBlacklist = {
            "长兵乱舞", "粉碎四连", "狂暴突击"
        };
        if (wpn) bd.equipment.push_back(MakePresetGearPieceLocked(9, wpn, indestructible,
            {{"蓄力", "攻击速度", "伤害增加"}, {"韧性防御", "韧性", "硬直"}, {"暴击几率", "暴击伤害"}, {"回复生命", "吸血"}},
            {"韧性防御", "抗打断", "霸体", "不可打断", "蓄力", "硬直", "伤害抗性", "护甲", "物理", "Poise", "Stagger", "Armor"},
            kKillFusionBlacklist,
            {"韧性防御", "硬直", "蓄力", "物理", "护甲", "伤害抗性", "最大生命", "暴击伤害"},
            kNoWeightReductionBlacklist,
            {"杂色花岗岩", "杂色大理石", "杂色钻石"}, {"杂色盾徽", "杂色金属钉", "杂色獠牙"},
            {{"飞踢", "踢击", "翻滚踢", "踢", "冲刺", "突进", "Kick", "Dropkick", "Frontflip", "Dash"},
             {"战吼", "咆哮", "怒吼", "铁壁", "坚韧", "霸体", "护盾", "无畏", "守护", "Warcry", "Roar", "Endure", "Fortify", "Shield", "Poise"},
             {"跃击", "跳劈", "冲锋", "震荡", "破甲", "碎甲", "Leap", "Charge", "Sunder", "Crash", "Seismic"},
             {"喷发", "爆发", "破墙", "上挑", "重挥", "横扫", "Eruption", "WallBreaker", "Uppercut", "Sweep"},
             {"闪烁", "瞬移", "治疗", "回复", "反击", "Blink", "Heal", "Counter"},
             {"旋风", "震波", "冲击", "重击", "猛击", "Whirlwind", "Wave", "Smash", "Slam"}},
            true /* explicitRunes: overwrite sluggish windup runes! */,
            kClubSlowRuneBlacklist,
            kNoWeightReductionBlacklist));

        // Pick TRUE highest-PoiseDefense + highest-Weight Plate armor (ZERO weight reduction!)
        std::vector<const ItemRecord*> plateSet = FindHeavyPlateArmorSetLocked(kNoWeightReductionBlacklist);
        addArmorPieces(bd, plateSet,
            {{"韧性防御", "抗打断", "不可打断", "霸体"}, {"最大生命", "生命值", "护甲增加"}, {"蓄力", "攻击速度", "整体速度", "专注获取"}, {"伤害抗性", "护甲穿透", "暴击几率"}},
            {{"韧性防御", "抗打断", "霸体", "伤害抗性"}, {"护甲增加", "护甲"}, {"最大生命", "蓄力", "生命值"}, {"回复生命", "吸血", "恢复生命"}},
            {{"韧性防御", "抗打断", "伤害抗性", "护甲"}, {"最大负重", "负重上限", "装备负重", "体力恢复"}, {"最大生命", "体力消耗", "蓄力"}, {"护甲穿透", "暴击伤害"}},
            {{"攻击速度", "整体速度", "蓄力", "回复生命"}, {"韧性防御", "硬直", "物理"}, {"暴击几率", "暴击伤害"}, {"回复生命", "吸血", "护甲穿透"}},
            {"韧性防御", "抗打断", "霸体", "伤害抗性", "护甲", "蓄力", "最大生命", "Poise", "Armor", "Resist"},
            {"伤害抗性", "护甲", "韧性防御", "最大生命", "硬直", "最大体力", "体力消耗", "Poise", "Armor"},
            kKillFusionBlacklist,
            {"韧性防御", "护甲", "伤害抗性", "最大生命", "蓄力", "物理", "硬直"},
            kNoWeightReductionBlacklist,
            {"杂色花岗岩", "杂色大理石", "杂色盾徽"}, {"杂色大理石", "杂色钻石", "杂色绿宝石"},
            kNoWeightReductionBlacklist);

        // NO 轻羽指环! NO weight reduction! Maximize PoiseDefense + Survivability + Heavy/AttackSpeed/MaxEquipLoad!
        addRingsSmart(bd,
            {"獠牙石指环", "Fang", "韧性防御", "Poise"},
            {"慰藉指环", "Solace", "可恢复生命", "最大生命"},
            {"韧性防御", "抗打断", "霸体", "战吼指环", "战吼", "最大负重", "负重上限", "护甲", "伤害抗性", "蓄力", "整体速度", "攻击速度", "物理伤害", "吸血", "符文指环"},
            clubRingBl);

        bd.utilityRunes = PickUtilityRunesLocked({
            {"战吼", "铁壁", "坚韧", "护盾", "霸体", "护甲", "Warcry", "Shield", "Endure"},
            {"治疗", "回复", "治愈", "Heal"},
            {"闪烁", "瞬移", "Blink"},
            {"回响", "专注", "返程"}
        });
        bd.applyUtilityRunes = std::any_of(bd.utilityRunes.begin(), bd.utilityRunes.end(), [](int64_t g){ return g != 0; });
        bd.classTraits = PickClassTraitsLocked({
            {"每穿戴", "重量", "野蛮人", "蓄力", "重击", "Charge", "Heavy"},
            {"韧性防御", "抗打断", "不可打断", "霸体", "伤害抗性", "护甲", "减伤", "格挡", "Poise", "Armor"},
            {"硬直", "韧性伤害", "蓄力", "重击", "物理", "暴击", "Stagger", "Poise"},
            {"最大负重", "负重上限", "攻速", "体力", "专注", "Stamina", "Load"},
            {"蓄力", "吸血", "回复生命", "最大生命", "治疗", "护盾", "护甲", "Health", "Heal"},
            {"野蛮人", "重量", "韧性", "蓄力", "重击", "硬直", "力量", "Heavy"}
        }, kNoWeightReductionBlacklist);
        bd.applyClassTraits = std::any_of(bd.classTraits.begin(), bd.classTraits.end(), [](int64_t g){ return g != 0; });
        bd.cerimCores = PickCerimCoresLocked({
            {"韧性", "Poise"}, {"护甲", "抗性", "Armor", "Resist"}, {"生命", "Health"},
            {"最大负重", "负重上限", "EquipLoad", "Load"}, {"力量", "Strength"}, {"体力", "Stamina"}
        }, 10, kNoWeightReductionBlacklist);
        bd.applyCerimCores = std::any_of(bd.cerimCores.begin(), bd.cerimCores.end(), [](int64_t g){ return g != 0; });
        presets.push_back(std::move(bd));
    }

    // 3. 【远程参考】漆木弓 · 低体耗高体上限弓箭手 (Lv.11 原版合法档 · AI 脑测参考)
    {
        BuildLoadout bd;
        bd.id = "preset_bow_oneshot";
        bd.name = "【远程参考】漆木弓 · 低体耗高体上限弓箭手";
        bd.desc = "Lv.11 原版合法规则（AI 脑测参考，非最强）！金装「漆木弓」6/6满元素箭技槽 + 2槽减体耗/增体力融合 + 「潜行杰」紫装4件套（0宝石槽/单紫词条/4次升华上限，定向配减少体力消耗与增加最大体力）+ 冷静/体力/慰藉三戒 + 6/6职业特质 + 10/10核心。";
        bd.tags = "远程弓手,低体耗高体上限,漆木弓,Lv.11原版合法";
        bd.isPreset = true;
        const ItemRecord* wpn = FindItemByNameLocked({"漆木弓", "Lacquered", "长弓"}, "weapon", -1, 1);
        if (!wpn) wpn = FindItemByNameLocked({"长弓", "弓", "Bow"}, "weapon", -1, 0);
        if (wpn) bd.equipment.push_back(MakePresetGearPieceLocked(9, wpn, indestructible,
            {{"附近没有敌人", "攻击伤害", "伤害增加"}, {"暴击几率", "暴击伤害"}, {"体力消耗", "最大体力", "攻速"}, {"专注获取", "物理"}},
            {"体力消耗", "减少体力消耗", "攻击体力", "体力上限", "最大体力", "体力恢复", "StaminaCost", "MaxStamina", "Stamina"},
            kKillFusionBlacklist,
            {"体力消耗", "最大体力", "体力上限", "体力", "暴击伤害", "暴击几率", "物理", "攻速"}, {},
            {"杂色绿宝石", "杂色钻石"}, {"杂色钻石", "杂色羽毛", "杂色石英"},
            {{"火", "爆弹", "爆炸", "灼烧", "Fire", "Explo", "Bomb"},
             {"冰", "霜", "寒", "Frost", "Ice"},
             {"雷", "电", "闪电", "Lightning", "Shock"},
             {"毒", "瘟疫", "腐化", "Plague", "Poison"},
             {"穿刺", "穿针", "多重", "连射", "散射", "Pierce", "Multi", "Barrage"},
             {"后跳", "闪避", "逃脱", "箭雨", "Evade", "Dash", "Rain"}}));
        addArmorSet(bd, {"潜行杰", "白骨飞鹰", "蜂巢投手"},
            {{"体力消耗", "攻击体力", "专注获取"}, {"最大体力", "体力上限", "最大生命"}, {"暴击几率", "物理", "伤害"}, {"护甲增加", "护甲穿透"}},
            {{"最大体力", "体力上限", "伤害抗性"}, {"伤害抗性", "减伤", "护甲增加"}, {"最大生命", "生命值"}, {"回复生命", "吸血", "暴击伤害"}},
            {{"体力消耗", "减少体力消耗", "体力恢复"}, {"最大体力", "体力上限", "移动速度"}, {"伤害抗性", "护甲", "最大生命"}, {"护甲穿透", "暴击几率"}},
            {{"体力消耗", "攻击速度", "暴击几率"}, {"暴击伤害", "暴击几率"}, {"回复生命", "吸血", "治疗效果"}, {"护甲穿透", "专注获取"}},
            {"体力消耗", "减少体力消耗", "攻击体力", "StaminaCost", "最大体力", "体力上限", "MaxStamina", "体力恢复", "Stamina"},
            {"最大体力", "体力上限", "MaxStamina", "体力消耗", "减少体力消耗", "StaminaCost", "体力恢复", "Stamina"},
            kKillFusionBlacklist,
            {"体力消耗", "最大体力", "体力上限", "体力恢复", "暴击伤害", "暴击几率", "最大生命"}, {},
            {"杂色绿宝石", "杂色钻石"}, {"杂色钻石", "杂色翡翠", "杂色大理石"});
        addRingsSmart(bd,
            {"冷静扳指", "Calm", "最大专注"},
            {"体力消耗", "最大体力", "体力上限", "整体速度", "攻击速度", "翡翠", "玉", "Stamina", "Speed"},
            {"慰藉指环", "Solace", "最大生命", "獠牙石指环"},
            kNoSelfHarmRingBlacklist);
        bd.utilityRunes = PickUtilityRunesLocked({{"闪烁", "瞬移", "Blink"}, {"治疗", "回复", "Heal"}, {"护盾", "专注"}, {"返程"}});
        bd.applyUtilityRunes = std::any_of(bd.utilityRunes.begin(), bd.utilityRunes.end(), [](int64_t g){ return g != 0; });
        bd.classTraits = PickClassTraitsLocked({
            {"弓箭手", "爆弹", "弓", "远程", "Bow", "Ranged"},
            {"闪避", "伤害抗性", "减伤", "护盾", "护甲", "Dodge", "Armor"},
            {"暴击", "流血", "穿刺", "物理", "专注", "Crit", "Bleed"},
            {"体力", "移动速度", "闪避", "专注", "Stamina", "Speed", "Focus"},
            {"生命", "治疗", "回复", "吸血", "护甲", "Health", "Heal"},
            {"弓箭手", "爆弹", "暴击", "远程", "Bow", "Crit"}
        });
        bd.applyClassTraits = std::any_of(bd.classTraits.begin(), bd.classTraits.end(), [](int64_t g){ return g != 0; });
        bd.cerimCores = PickCerimCoresLocked({
            {"体力", "Stamina"}, {"生命", "Health"}, {"暴击", "Crit"},
            {"专注", "Focus"}, {"护甲", "抗性", "Armor"}, {"敏捷", "Dexterity"}
        }, 10);
        bd.applyCerimCores = std::any_of(bd.cerimCores.begin(), bd.cerimCores.end(), [](int64_t g){ return g != 0; });
        presets.push_back(std::move(bd));
    }

    // 4. 【火焰参考】余烬熔石 · 火焰符文爆发流 (Lv.11 原版合法档 · AI 脑测参考)
    {
        BuildLoadout bd;
        bd.id = "preset_ember_forge";
        bd.name = "【火焰参考】余烬熔石 · 火焰符文爆发流";
        bd.desc = "Lv.11 原版合法规则（AI 脑测参考，非最强）！金装双手锤「余烬熔石」6/6满火符文槽 + 2槽火焰/专注融合 + 「恶种」紫装4件套（严格0宝石槽/单紫词条/4次升华上限）+ 冷静/慰藉/獠牙石三戒 + 6/6职业特质 + 10/10核心。";
        bd.tags = "火焰爆发,余烬熔石,Lv.11原版合法,AI脑测";
        bd.isPreset = true;
        const ItemRecord* wpn = FindItemByNameLocked({"余烬熔石", "Ember", "熔石"}, "weapon", -1, 1);
        if (!wpn) wpn = FindItemByNameLocked({"双手锤", "巨锤", "Hammer"}, "weapon", -1, 0);
        if (wpn) bd.equipment.push_back(MakePresetGearPieceLocked(9, wpn, indestructible,
            {{"符文伤害", "火焰"}, {"暴击几率", "暴击伤害"}, {"专注获取", "最大专注"}, {"回复生命", "伤害增加"}},
            {"火焰", "灼烧", "点燃", "专注消耗", "最大专注", "暴击伤害", "Fire", "Burn", "Focus"},
            kKillFusionBlacklist,
            {"火焰", "灼烧", "暴击伤害", "专注", "符文", "韧性"}, {},
            {"杂色红宝石", "杂色钻石"}, {"杂色钻石", "杂色月光石"},
            {{"火", "炎", "焰", "熔", "喷发", "Fire", "Flame", "Eruption"}, {"灼烧", "爆裂", "陨石", "Burn", "Meteor"},
             {"战吼", "护盾", "坚韧", "霸体", "Warcry", "Shield"}, {"跃击", "冲锋", "震荡", "Leap", "Charge", "Seismic"},
             {"旋风", "横扫", "Whirlwind", "Sweep"}, {"治疗", "闪烁", "吸血", "Blink", "Heal"}}));
        addArmorSet(bd, {"恶种", "白骨飞鹰", "蜂巢投手"},
            {{"专注获取", "专注消耗", "最大专注"}, {"最大生命", "生命值"}, {"火焰", "元素", "符文"}, {"韧性防御", "护甲增加", "护甲穿透"}},
            {{"伤害抗性", "减伤"}, {"韧性防御", "护甲增加", "护甲"}, {"最大生命", "生命值"}, {"回复生命", "吸血", "消耗专注"}},
            {{"伤害抗性", "护甲"}, {"体力恢复", "体力消耗", "最大专注"}, {"最大生命", "体力"}, {"护甲穿透", "暴击伤害"}},
            {{"回复生命", "吸血", "治疗效果"}, {"暴击几率", "暴击伤害"}, {"火焰", "符文", "攻击速度"}, {"护甲穿透", "专注获取"}},
            {"火焰", "灼烧", "专注消耗", "最大专注", "暴击伤害", "Fire", "Burn", "Focus"},
            {"专注消耗", "最大专注", "伤害抗性", "韧性防御", "护甲", "最大生命", "火焰"},
            kKillFusionBlacklist,
            {"火焰", "暴击伤害", "专注", "护甲", "最大生命", "韧性"}, {},
            {"杂色钻石", "杂色红宝石"}, {"杂色月光石", "杂色大理石"});
        addRingsSmart(bd, {"冷静扳指", "Calm", "最大专注"}, {"慰藉指环", "Solace", "最大生命"}, {"獠牙石指环", "韧性防御", "符文指环", "战吼指环"}, kNoSelfHarmRingBlacklist);
        bd.utilityRunes = PickUtilityRunesLocked({{"闪烁", "瞬移", "Blink"}, {"治疗", "回复", "Heal"}, {"战吼", "护盾", "专注"}, {"返程"}});
        bd.applyUtilityRunes = std::any_of(bd.utilityRunes.begin(), bd.utilityRunes.end(), [](int64_t g){ return g != 0; });
        bd.classTraits = PickClassTraitsLocked({
            {"火焰", "灼烧", "符文", "Fire", "Burn"},
            {"韧性", "护甲", "伤害抗性", "减伤", "护盾", "Armor", "Shield"},
            {"暴击", "专注", "重击", "符文", "Crit", "Focus"},
            {"专注", "体力", "移速", "Focus", "Stamina"},
            {"生命", "治疗", "回复", "吸血", "护甲", "Health", "Heal"},
            {"火焰", "符文", "暴击", "Fire", "Rune"}
        });
        bd.applyClassTraits = std::any_of(bd.classTraits.begin(), bd.classTraits.end(), [](int64_t g){ return g != 0; });
        bd.cerimCores = PickCerimCoresLocked({
            {"生命", "Health"}, {"护甲", "抗性", "Armor"}, {"专注", "Focus"},
            {"暴击", "Crit"}, {"力量", "信仰", "Strength", "Faith"}, {"体力", "Stamina"}
        }, 10);
        bd.applyCerimCores = std::any_of(bd.cerimCores.begin(), bd.cerimCores.end(), [](int64_t g){ return g != 0; });
        presets.push_back(std::move(bd));
    }

    // 5. 【刺客参考】丧殁之翼 · 流血快攻刺客流 (Lv.11 原版合法档 · AI 脑测参考)
    {
        BuildLoadout bd;
        bd.id = "preset_bleed_assassin";
        bd.name = "【刺客参考】丧殁之翼 · 流血快攻刺客流";
        bd.desc = "Lv.11 原版合法规则（AI 脑测参考，非最强）！金装「丧殁之翼」6/6满刺客快攻符文槽 + 2槽流血/体力/暴伤融合 + 「绞肉者」紫装4件套（严格0宝石槽/单紫词条/4次升华上限）+ 冷静/慰藉/速度暴击三戒 + 6/6职业特质 + 10/10核心。";
        bd.tags = "刺客流血,高移速暴击,丧殁之翼,Lv.11原版合法";
        bd.isPreset = true;
        const ItemRecord* wpn = FindItemByNameLocked({"丧殁之翼", "双匕", "匕首", "太刀"}, "weapon", -1, 1);
        if (!wpn) wpn = FindItemByNameLocked({"双匕", "匕首", "太刀", "Dagger", "Katana"}, "weapon", -1, 0);
        if (wpn) bd.equipment.push_back(MakePresetGearPieceLocked(9, wpn, indestructible,
            {{"攻击伤害", "伤害增加"}, {"暴击几率", "暴击伤害"}, {"攻速", "攻击速度"}, {"回复生命", "体力消耗"}},
            {"流血", "暴击伤害", "暴击", "体力消耗", "最大体力", "攻速", "吸血", "Bleed", "Crit", "Stamina"},
            kKillFusionBlacklist,
            {"暴击伤害", "暴击几率", "流血", "体力消耗", "最大体力", "攻速", "物理"}, {},
            {"杂色钻石", "杂色绿宝石"}, {"杂色紫水晶", "杂色金属钉"},
            {{"突刺", "连斩", "疾风", "Flurry", "Slash"}, {"背刺", "暗影", "闪击", "Shadow", "Blink"},
             {"流血", "撕裂", "Bleed", "Rend"}, {"毒", "瘟疫", "Plague", "Poison"},
             {"旋风", "回旋", "Spin", "Whirl"}, {"闪避", "反击", "治疗", "Evade", "Parry"}}));
        addArmorSet(bd, {"绞肉者", "白骨飞鹰", "潜行杰"},
            {{"体力消耗", "专注获取", "最大专注"}, {"最大生命", "生命值"}, {"暴击几率", "物理", "瘟疫"}, {"护甲增加", "护甲穿透"}},
            {{"伤害抗性", "减伤"}, {"护甲增加", "护甲"}, {"最大生命", "最大体力"}, {"回复生命", "吸血", "生命偷取"}},
            {{"伤害抗性", "护甲"}, {"体力消耗", "体力恢复", "移动速度"}, {"最大生命", "闪避"}, {"护甲穿透", "暴击伤害"}},
            {{"回复生命", "吸血", "治疗效果"}, {"暴击几率", "暴击伤害"}, {"攻速", "攻击速度", "流血"}, {"护甲穿透", "专注获取"}},
            {"流血", "暴击伤害", "体力消耗", "最大体力", "暴击", "Crit", "Stamina", "Bleed"},
            {"体力消耗", "最大体力", "伤害抗性", "护甲", "最大生命", "流血", "Stamina"},
            kKillFusionBlacklist,
            {"暴击伤害", "体力消耗", "最大体力", "最大生命", "护甲", "流血"}, {},
            {"杂色钻石", "杂色绿宝石"}, {"杂色大理石", "杂色紫水晶"});
        addRingsSmart(bd,
            {"冷静扳指", "Calm", "最大专注"},
            {"慰藉指环", "Solace", "最大生命"},
            {"整体速度", "攻击速度", "体力消耗", "獠牙石指环", "暴击", "吸血"},
            kNoSelfHarmRingBlacklist);
        bd.utilityRunes = PickUtilityRunesLocked({{"闪烁", "瞬移", "Blink"}, {"治疗", "回复", "Heal"}, {"护盾", "专注"}, {"返程"}});
        bd.applyUtilityRunes = std::any_of(bd.utilityRunes.begin(), bd.utilityRunes.end(), [](int64_t g){ return g != 0; });
        bd.classTraits = PickClassTraitsLocked({
            {"刺客", "流血", "穿针", "暴击", "Assassin", "Bleed"},
            {"闪避", "护盾", "伤害抗性", "减伤", "护甲", "Dodge", "Armor"},
            {"暴击", "攻速", "物理", "专注", "Crit", "Speed"},
            {"移动速度", "体力", "闪避", "专注", "Mobility", "Stamina"},
            {"生命", "吸血", "治疗", "回复", "护甲", "Health", "Heal"},
            {"刺客", "流血", "暴击", "Assassin", "Crit"}
        });
        bd.applyClassTraits = std::any_of(bd.classTraits.begin(), bd.classTraits.end(), [](int64_t g){ return g != 0; });
        bd.cerimCores = PickCerimCoresLocked({
            {"生命", "Health"}, {"护甲", "抗性", "Armor"}, {"暴击", "Crit"},
            {"体力", "Stamina"}, {"敏捷", "Dexterity"}, {"专注", "Focus"}
        }, 10);
        bd.applyCerimCores = std::any_of(bd.cerimCores.begin(), bd.cerimCores.end(), [](int64_t g){ return g != 0; });
        presets.push_back(std::move(bd));
    }

    // Log diagnostic summary of ALL synthesized presets (armor stats, rings, gem fusions, traits, cores)
    LogMsg("Presets synthesized (%zu): IndestructibleFacet=%lld (%s) | gemFusions=%zu",
           presets.size(), (long long)indestructible, indName.c_str(), g_gemFusions.size());
    for (const auto& p : presets) {
        int trCnt = 0, crCnt = 0, crCost = 0, wRuneCnt = 0;
        double sumWeight = 0.0, sumPoise = 0.0;
        std::string wpnFusion, armFusion, ringNames, bodyName;
        for (int64_t g : p.classTraits) if (g != 0) trCnt++;
        for (int64_t g : p.cerimCores) {
            if (g != 0) {
                crCnt++;
                auto it = g_cerimCoreByGuid.find(g);
                if (it != g_cerimCoreByGuid.end()) crCost += g_cerimCores[it->second].capacityCost;
            }
        }
        for (const auto& eq : p.equipment) {
            auto iit = g_itemByGuid.find(eq.guid);
            if (iit == g_itemByGuid.end()) continue;
            const auto& ir = g_items[iit->second];
            if (eq.slot == 9) {
                wRuneCnt = (int)eq.weaponRunes.size();
                if (eq.gems.size() >= 2) wpnFusion = LookupGemFusionDescLocked(eq.gems[0], eq.gems[1]);
            } else if (eq.slot >= 0 && eq.slot <= 3) {
                sumWeight += ir.statWeight;
                sumPoise += ir.statPoiseDef;
                if (eq.slot == 1) {
                    bodyName = ir.nameZh;
                    if (eq.gems.size() >= 2) armFusion = LookupGemFusionDescLocked(eq.gems[0], eq.gems[1]);
                }
            } else if (eq.slot >= 12 && eq.slot <= 14) {
                if (!ringNames.empty()) ringNames += "+";
                ringNames += ir.nameZh;
            }
        }
        LogMsg("  Preset[%s]: body=%s (4pc W=%.1f Poise=%.1f) rings=[%s] wRunes=%d traits=%d/6 cores=%d(%d/10) wFusion=[%s] aFusion=[%s]",
               p.id.c_str(), bodyName.c_str(), sumWeight, sumPoise, ringNames.c_str(),
               wRuneCnt, trCnt, crCnt, crCost, wpnFusion.c_str(), armFusion.c_str());
    }

    return presets;
}

static void EnsurePresetsReady() {
    int locNow = g_localizedDone.load(std::memory_order_relaxed);
    int locTot = g_localizedTotal.load(std::memory_order_relaxed);
    std::lock_guard<std::mutex> blk(g_buildsMutex);
    bool doneNow = (locTot > 0 && locNow >= locTot);
    bool builtWhenDone = (locTot > 0 && g_presetsLocalizedCount >= locTot);
    if (g_presetsBuilt && (builtWhenDone || (!doneNow && locNow - g_presetsLocalizedCount < 200 && g_presetsLocalizedCount > 0))) {
        return;
    }
    std::lock_guard<std::mutex> clk(g_catalogMutex);
    if (!g_catalogScanned || g_items.empty()) return;
    g_cachedPresets = SynthesizeBuiltinPresetsLocked();
    g_presetsBuilt = !g_cachedPresets.empty();
    g_presetsLocalizedCount = locNow;
}

// ============================================================
// Sim-Thread BD Capture & Smart One-Click Apply
// ============================================================
static void* GetHeroEquipCompOnSimThread(void* frame, uint64_t hero) {
    if (!frame || !hero || !g_fnGetEquipmentComp || !g_miSlotEquipComp) return nullptr;
    void* mi = ReadInitMiSlot(g_miSlotEquipComp);
    if (!mi) return nullptr;
    return g_fnGetEquipmentComp(hero, frame, mi);
}

static bool ReadItemSpecOnSimThread(void* frame, uint64_t itemRef, int32_t slot, BuildItemSpec& out) {
    out = BuildItemSpec();
    out.slot = slot;
    if (!frame || itemRef == 0) return false;
    if (g_fnItemIsValid && !g_fnItemIsValid(&itemRef, frame)) return false;

    void* descPtr = g_fnTryGetItemDescription ? g_fnTryGetItemDescription(frame, itemRef, nullptr)
                   : (g_fnTryGetItemDescriptionWrite ? g_fnTryGetItemDescriptionWrite(frame, itemRef, nullptr) : nullptr);
    if (!descPtr || (uintptr_t)descPtr < 0x10000) return false;

    QItemComponentRaw* ic = (QItemComponentRaw*)descPtr;
    if (ic->ItemDataGuid == 0) return false;
    out.guid = ic->ItemDataGuid;
    out.level = (int32_t)ic->Level;
    out.rarity = (int32_t)ic->Rarity;

    ItemRecord itemCopy;
    bool foundCat = false;
    {
        std::lock_guard<std::mutex> lk(g_catalogMutex);
        auto it = g_itemByGuid.find(out.guid);
        if (it != g_itemByGuid.end()) {
            itemCopy = g_items[it->second];
            foundCat = true;
        }
    }

    if (g_fnEnsureItemHasEnchantmentComponent) {
        QItemEnchantmentComponentRaw* ec = (QItemEnchantmentComponentRaw*)g_fnEnsureItemHasEnchantmentComponent(frame, itemRef, nullptr);
        if (ec && (uintptr_t)ec > 0x10000) {
            std::lock_guard<std::mutex> lk(g_catalogMutex);
            // Facet / Trait
            if (ec->Facet.Data != 0) {
                auto fit = g_enchantSmallRefToGuid.find(ec->Facet.Data);
                if (fit != g_enchantSmallRefToGuid.end()) out.traitGuid = fit->second;
            }
            // Enchantments
            int ecnt = (ec->Count > 6) ? 6 : (int)ec->Count;
            for (int i = 0; i < ecnt; ++i) {
                uint16_t sr = ec->Enchantments[i].Data;
                if (sr == 0) continue;
                auto eit = g_enchantSmallRefToGuid.find(sr);
                if (eit != g_enchantSmallRefToGuid.end() && eit->second != 0) {
                    CustomEnchSpec es;
                    es.guid = eit->second;
                    es.qualityPct = ComputeQualityPctFromEnchantLevel(out.level, (int32_t)ec->Enchantments[i].Level);
                    es.exaltStacks = (int32_t)ec->Enchantments[i].ExaltStacks;
                    out.enchants.push_back(es);
                }
            }
            // Gem slots & Fusion links
            int gslots = g_fnGetGemSlotCount ? g_fnGetGemSlotCount(frame, itemRef, nullptr) : 0;
            if (gslots < 0) gslots = 0;
            if (gslots > 4) gslots = 4;
            out.gemSlotCount = gslots;
            if (foundCat && itemCopy.isUnique) {
                out.fusionLinks = (gslots >= 2) ? 1 : 0;
            } else {
                out.fusionLinks = (int32_t)ec->Potential[4];
                if (out.gemSlotCount == 0 && ec->Potential[5] > 0 && ec->Potential[5] <= 4) {
                    out.gemSlotCount = (int32_t)ec->Potential[5];
                }
            }
            // Socketed Gems
            for (int g = 0; g < 4; ++g) {
                uint16_t gsr = ec->Gems[g].Gem;
                if (gsr != 0) {
                    auto git = g_gemSmallRefToGuid.find(gsr);
                    if (git != g_gemSmallRefToGuid.end() && git->second != 0) {
                        while ((int)out.gems.size() < g) out.gems.push_back(0);
                        out.gems.push_back(git->second);
                    }
                }
            }
        }
    }

    // Weapon Runes (for WeaponStaticData items excluding Quivers; 1H has 4 slots, 2H has 8 slots with 0..3=RB and 4..5=LB)
    if (foundCat && itemCopy.className == "WeaponStaticData" && itemCopy.filterType != 23 && g_fnWeaponGetRune) {
        out.explicitWeaponRunes = true;
        int maxR = 4;
        if (g_fnWeaponGetRunesSlotCount) {
            int c = g_fnWeaponGetRunesSlotCount(itemCopy.handType, nullptr);
            if (c > 0 && c <= 8) maxR = c;
        }
        out.weaponRunes.assign(maxR, 0);
        for (int r = 0; r < maxR; ++r) {
            int64_t rg = g_fnWeaponGetRune(frame, itemRef, r, nullptr);
            out.weaponRunes[r] = rg;
        }
    }
    return true;
}

static bool ItemMatchesBuildSpecOnSimThread(void* frame, uint64_t itemRef, const BuildItemSpec& spec) {
    BuildItemSpec actual;
    if (!ReadItemSpecOnSimThread(frame, itemRef, spec.slot, actual)) return false;
    if (actual.guid != spec.guid) return false;
    if (spec.level > 0 && actual.level != spec.level) return false;

    bool isUnique = false;
    int32_t handType = 0;
    {
        std::lock_guard<std::mutex> lk(g_catalogMutex);
        auto it = g_itemByGuid.find(spec.guid);
        if (it != g_itemByGuid.end()) {
            isUnique = g_items[it->second].isUnique;
            handType = g_items[it->second].handType;
        }
    }
    if (!isUnique && actual.rarity != spec.rarity) return false;
    if (spec.traitGuid != 0 && actual.traitGuid != spec.traitGuid) return false;
    if (spec.gemSlotCount > 0 && actual.gemSlotCount < spec.gemSlotCount) return false;
    // Compare non-zero gems
    size_t maxG = (spec.gems.size() > actual.gems.size()) ? spec.gems.size() : actual.gems.size();
    for (size_t i = 0; i < maxG; ++i) {
        int64_t sg = (i < spec.gems.size()) ? spec.gems[i] : 0;
        int64_t ag = (i < actual.gems.size()) ? actual.gems[i] : 0;
        if (sg != ag) return false;
    }
    // Compare enchants for non-uniques
    if (!isUnique) {
        if (actual.enchants.size() != spec.enchants.size()) return false;
        for (size_t i = 0; i < spec.enchants.size(); ++i) {
            if (actual.enchants[i].guid != spec.enchants[i].guid) return false;
            if (actual.enchants[i].exaltStacks != spec.enchants[i].exaltStacks) return false;
            if (actual.enchants[i].qualityPct >= 900) return false; // force clean re-forge of legacy Level=100 items
            int32_t cmpLvl = (spec.level > 0) ? spec.level : actual.level;
            int16_t actualRoll = ComputeLegalEnchantLevel(cmpLvl, actual.enchants[i].qualityPct);
            int16_t targetRoll = ComputeLegalEnchantLevel(cmpLvl, spec.enchants[i].qualityPct);
            if (abs((int)actualRoll - (int)targetRoll) > 1) return false;
        }
    }
    // Compare weapon runes
    if (spec.explicitWeaponRunes && !spec.weaponRunes.empty()) {
        for (size_t i = 0; i < spec.weaponRunes.size(); ++i) {
            int64_t sr = spec.weaponRunes[i];
            int64_t ar = (i < actual.weaponRunes.size()) ? actual.weaponRunes[i] : 0;
            if (sr != ar) return false;
        }
    } else if (spec.fillEmptyWeaponRunes && !spec.weaponRunes.empty()) {
        int slotCount = g_fnWeaponGetRunesSlotCount ? g_fnWeaponGetRunesSlotCount(handType, nullptr) : 4;
        int wantFill = (slotCount >= 6) ? 6 : 4;
        if (wantFill > (int)actual.weaponRunes.size()) return false;
        for (int r = 0; r < wantFill; ++r) {
            if (actual.weaponRunes[r] == 0) return false; // old weapon has empty rune slots -> forge fresh full-rune weapon!
        }
    }
    return true;
}

static bool CaptureCurrentBuildOnSimThread(void* frame, uint64_t hero, BuildLoadout& out) {
    out = BuildLoadout();
    if (!frame || hero == 0) return false;

    void* equipComp = GetHeroEquipCompOnSimThread(frame, hero);
    if (!equipComp || !g_fnEquipGetItemEntity) return false;

    out.activeLeftHand = *(int32_t*)((uintptr_t)equipComp + 0x13C);
    out.activeRightHand = *(int32_t*)((uintptr_t)equipComp + 0x140);
    if (out.activeLeftHand < 0 || out.activeLeftHand > 2) out.activeLeftHand = 0;
    if (out.activeRightHand < 0 || out.activeRightHand > 2) out.activeRightHand = 0;

    for (int i = 0; i < 13; ++i) {
        int32_t slot = ALL_EQUIP_SLOTS[i];
        uint64_t iref = g_fnEquipGetItemEntity(equipComp, frame, slot, nullptr);
        if (iref != 0) {
            BuildItemSpec spec;
            if (ReadItemSpecOnSimThread(frame, iref, slot, spec) && spec.guid != 0) {
                out.equipment.push_back(std::move(spec));
            }
        }
    }

    // Utility / Cerim Runes (8 slots)
    out.utilityRunes.assign(8, 0);
    out.applyUtilityRunes = true;
    if (g_fnUtilityGetRune) {
        for (int i = 0; i < 8; ++i) {
            out.utilityRunes[i] = g_fnUtilityGetRune(frame, hero, i, nullptr);
        }
    }

    // Class Traits (6 slots at classComp + 0x2B0)
    out.classTraits.assign(6, 0);
    out.applyClassTraits = true;
    void* classComp = GetHeroClassCompOnSimThread(frame, hero, false);
    if (classComp && (uintptr_t)classComp > 0x10000) {
        int64_t* tslots = (int64_t*)((uintptr_t)classComp + 0x2B0);
        for (int i = 0; i < 6; ++i) out.classTraits[i] = tslots[i];
    }

    // Cerim Cores (active config 0..2 + 6 slots)
    out.cerimCores.assign(6, 0);
    out.applyCerimCores = true;
    if (g_fnCoreGetActiveConfig) {
        int32_t cfg = g_fnCoreGetActiveConfig(frame, hero, nullptr);
        if (cfg >= 0 && cfg <= 2) out.coreConfigIndex = cfg;
    }
    if (g_fnCoreTryGetActiveConfig) {
        uint8_t stateBuf[0x40] = {0};
        if (g_fnCoreTryGetActiveConfig(frame, hero, stateBuf, nullptr)) {
            int64_t* cslots = *(int64_t**)(stateBuf + 0x20);
            if (cslots && (uintptr_t)cslots > 0x10000) {
                for (int i = 0; i < 6; ++i) {
                    out.cerimCores[i] = cslots[i];
                    if (cslots[i] != 0) RequestCoreLocalization(cslots[i]);
                }
            }
        }
    }
    return true;
}

static uint64_t ForgeBuildItemIntoHeroOnSimThread(void* frame, uint64_t hero, const BuildItemSpec& spec) {
    if (!frame || !hero || spec.guid == 0 || !g_fnCreateIntoItemData) return 0;
    ItemRecord itemCopy;
    {
        std::lock_guard<std::mutex> lk(g_catalogMutex);
        auto it = g_itemByGuid.find(spec.guid);
        if (it == g_itemByGuid.end()) return 0;
        itemCopy = g_items[it->second];
    }
    if (!itemCopy.ptr) return 0;

    QTransferResult tr = {};
    QNullableCreateItemParams nullParams = {};
    g_fnCreateIntoItemData(&tr, frame, hero, itemCopy.ptr, 1, 3, 1, 0, &nullParams, nullptr);
    uint64_t itemRef = (tr.LastTargetItem != 0) ? tr.LastTargetItem : tr.LastBagItem;
    if (itemRef == 0) return 0;

    if (itemCopy.isEquippable && g_fnTryGetItemDescriptionWrite) {
        QItemComponentRaw* ic = (QItemComponentRaw*)g_fnTryGetItemDescriptionWrite(frame, itemRef, nullptr);
        if (ic) {
            int32_t lvl = spec.level;
            int32_t minLvl = (itemCopy.maxUpgradeLevel > 0) ? 1 : 0;
            if (lvl < minLvl) lvl = minLvl;
            if (lvl > itemCopy.maxUpgradeLevel) lvl = itemCopy.maxUpgradeLevel;
            ic->Level = (uint8_t)lvl;
            ic->CreationLevel = (uint8_t)lvl;

            uint8_t targetRarity = itemCopy.isUnique ? itemCopy.uniqueRarity : (uint8_t)(spec.rarity > 2 ? 2 : (spec.rarity < 0 ? 0 : spec.rarity));
            ic->Rarity = targetRarity;

            if (!itemCopy.isUnique && g_fnClearEnchantments && g_fnAddEnchantment && g_fnEnsureItemHasEnchantmentComponent) {
                g_fnClearEnchantments(frame, itemRef, nullptr);
                if (targetRarity >= 1 && !spec.enchants.empty()) {
                    size_t maxSlots = (targetRarity == 1) ? 4 : 5;
                    std::vector<CustomEnchSpec> applied;
                    for (const auto& es : spec.enchants) {
                        if (applied.size() >= maxSlots) break;
                        if (es.guid == 0) continue;
                        g_fnAddEnchantment(frame, itemRef, es.guid, nullptr);
                        applied.push_back(es);
                    }
                    QItemEnchantmentComponentRaw* ec = (QItemEnchantmentComponentRaw*)g_fnEnsureItemHasEnchantmentComponent(frame, itemRef, nullptr);
                    if (ec) {
                        for (size_t i = 0; i < applied.size() && i < ec->Count && i < 6; ++i) {
                            int32_t q = applied[i].qualityPct; if (q < 0) q = 0; if (q > 100) q = 100;
                            int32_t ex = applied[i].exaltStacks; if (ex < 0) ex = 0; if (ex > 3) ex = 3;
                            ec->Enchantments[i].Level = ComputeLegalEnchantLevel(lvl, q);
                            ec->Enchantments[i].ExaltStacks = (int16_t)ex;
                        }
                    }
                }
            }

            if (spec.traitGuid != 0) {
                if (g_fnReplaceEnchantment) {
                    g_fnReplaceEnchantment(frame, itemRef, spec.traitGuid, 0, 1, nullptr);
                }
                if (g_fnEnsureItemHasEnchantmentComponent) {
                    QItemEnchantmentComponentRaw* ec = (QItemEnchantmentComponentRaw*)g_fnEnsureItemHasEnchantmentComponent(frame, itemRef, nullptr);
                    if (ec) {
                        if (ec->Facet.Data == 0) {
                            std::lock_guard<std::mutex> lk(g_catalogMutex);
                            auto sit = g_enchantGuidToSmallRef.find(spec.traitGuid);
                            if (sit != g_enchantGuidToSmallRef.end() && sit->second != 0) {
                                ec->Facet.Data = sit->second;
                            }
                        }
                        if (ec->Facet.Data != 0) {
                            ec->Facet.Level = ComputeLegalEnchantLevel(lvl, 100);
                        }
                    }
                }
            }

            int minSlots = 0;
            bool hasGem = false;
            for (int s = 0; s < 4 && s < (int)spec.gems.size(); ++s) {
                if (spec.gems[s] != 0) { minSlots = s + 1; hasGem = true; }
            }
            int desiredSlots = spec.gemSlotCount;
            if (desiredSlots < minSlots) desiredSlots = minSlots;
            if (desiredSlots > 4) desiredSlots = 4;

            if ((desiredSlots > 0 || spec.fusionLinks > 0) && g_fnEnsureItemHasEnchantmentComponent) {
                QItemEnchantmentComponentRaw* ec = (QItemEnchantmentComponentRaw*)g_fnEnsureItemHasEnchantmentComponent(frame, itemRef, nullptr);
                if (ec) {
                    if (itemCopy.isUnique) {
                        int curSlots = g_fnGetGemSlotCount ? g_fnGetGemSlotCount(frame, itemRef, nullptr) : 1;
                        if (desiredSlots > curSlots) {
                            int nextExtra = (int)ec->ExtraGemSlots + (desiredSlots - curSlots);
                            if (nextExtra > 4) nextExtra = 4;
                            ec->ExtraGemSlots = (uint8_t)nextExtra;
                        }
                    } else {
                        if (desiredSlots > 0) ec->Potential[5] = (uint8_t)desiredSlots;
                        int actualSlots = (int)ec->Potential[5];
                        int maxLinks = actualSlots / 2;
                        int fl = spec.fusionLinks;
                        if (fl > maxLinks) fl = maxLinks;
                        if (fl < 0) fl = 0;
                        ec->Potential[4] = (uint8_t)fl;
                    }
                }
            }

            if (hasGem && g_fnSetGemSlot) {
                if (g_fnClearGemSlots) g_fnClearGemSlots(frame, itemRef, nullptr);
                for (int s = 0; s < desiredSlots && s < (int)spec.gems.size(); ++s) {
                    if (spec.gems[s] != 0) g_fnSetGemSlot(frame, itemRef, spec.gems[s], s, nullptr);
                }
                // Roll socketed gems to 100% quality + vanilla-legal 1★ Exalted (4 slots x 1 = 4 total Sublime Embers)
                if (g_fnEnsureItemHasEnchantmentComponent) {
                    QItemEnchantmentComponentRaw* ec = (QItemEnchantmentComponentRaw*)g_fnEnsureItemHasEnchantmentComponent(frame, itemRef, nullptr);
                    if (ec) {
                        for (int s = 0; s < 4; ++s) {
                            if (ec->Gems[s].Gem != 0) {
                                ec->Gems[s].Enchantment.Level = ComputeLegalEnchantLevel(lvl, 100);
                                ec->Gems[s].Enchantment.ExaltStacks = 1;
                            }
                        }
                    }
                }
            }

            // Weapon Runes: supports up to 8 slots (2H weapons have RB+X/Y/B/A = 0..3 and LB+X/Y = 4..5!)
            if ((spec.explicitWeaponRunes || spec.fillEmptyWeaponRunes) && !spec.weaponRunes.empty() &&
                itemCopy.className == "WeaponStaticData" && itemCopy.filterType != 23 &&
                g_fnWeaponGetRuneSlots && g_fnGetWeaponComp && g_fnWeaponSetRuneComp) {
                QSpanHeroRuneSlot dummySpan = {};
                g_fnWeaponGetRuneSlots(&dummySpan, frame, itemRef, nullptr);
                void* wcMi = ReadInitMiSlot(g_miSlotWeaponComp);
                void* wc = wcMi ? g_fnGetWeaponComp(&itemRef, frame, wcMi) : nullptr;
                if (wc && (uintptr_t)wc > 0x10000) {
                    int hwSlots = g_fnWeaponGetRunesSlotCount ? g_fnWeaponGetRunesSlotCount(itemCopy.handType, nullptr) : 4;
                    if (hwSlots < 1) hwSlots = 4;
                    if (hwSlots > 8) hwSlots = 8;
                    if (spec.explicitWeaponRunes) {
                        int maxR = (int)spec.weaponRunes.size();
                        if (maxR > hwSlots) maxR = hwSlots;
                        for (int r = 0; r < maxR; ++r) {
                            int64_t rg = spec.weaponRunes[r];
                            int64_t cur = g_fnWeaponGetRune ? g_fnWeaponGetRune(frame, itemRef, r, nullptr) : 0;
                            if (cur != 0 && cur == rg) {
                                if (g_fnWeaponUnlockSlotComp) g_fnWeaponUnlockSlotComp(frame, wc, r, nullptr);
                                continue;
                            }
                            if (cur != 0 && g_fnWeaponClearSlot) {
                                g_fnWeaponClearSlot(frame, itemRef, r, nullptr);
                            }
                            if (rg != 0) {
                                if (g_fnWeaponUnlockSlotComp) g_fnWeaponUnlockSlotComp(frame, wc, r, nullptr);
                                g_fnWeaponSetRuneComp(frame, wc, r, rg, nullptr);
                            }
                        }
                    } else if (spec.fillEmptyWeaponRunes) {
                        // Keep native runes untouched, fill all remaining empty slots up to 6 (2H) or 4 (1H)!
                        int targetFill = (hwSlots >= 6) ? 6 : 4;
                        std::vector<int64_t> existing;
                        for (int r = 0; r < targetFill; ++r) {
                            int64_t cur = g_fnWeaponGetRune ? g_fnWeaponGetRune(frame, itemRef, r, nullptr) : 0;
                            if (cur != 0) existing.push_back(cur);
                        }
                        size_t candIdx = 0;
                        for (int r = 0; r < targetFill; ++r) {
                            int64_t cur = g_fnWeaponGetRune ? g_fnWeaponGetRune(frame, itemRef, r, nullptr) : 0;
                            if (cur != 0) continue; // keep native rune intact
                            int64_t pick = 0;
                            while (candIdx < spec.weaponRunes.size()) {
                                int64_t c = spec.weaponRunes[candIdx++];
                                if (c == 0) continue;
                                bool dup = false;
                                for (int64_t ex : existing) if (ex == c) { dup = true; break; }
                                if (!dup) { pick = c; break; }
                            }
                            if (pick != 0) {
                                if (g_fnWeaponUnlockSlotComp) g_fnWeaponUnlockSlotComp(frame, wc, r, nullptr);
                                g_fnWeaponSetRuneComp(frame, wc, r, pick, nullptr);
                                existing.push_back(pick);
                            }
                        }
                    }
                }
            }

            if (g_fnItemStatsInitialize) {
                g_fnItemStatsInitialize(frame, itemRef, nullptr);
            }
        }
    }
    return itemRef;
}

static uint64_t FindMatchingInventoryItemOnSimThread(void* frame, uint64_t hero, const BuildItemSpec& spec, const std::vector<uint64_t>& reservedRefs) {
    if (!frame || !hero || !g_fnGetInventoryItems || !g_fnGetInventoryEnumerator || !g_fnInventoryMoveNext) return 0;
    QInventoryEnumerableRaw en = {};
    g_fnGetInventoryItems(&en, frame, hero, 0, 0, nullptr);
    QInventoryEnumeratorRaw itor = {};
    g_fnGetInventoryEnumerator(&itor, &en, nullptr);
    int guard = 0;
    while (guard++ < 1024 && g_fnInventoryMoveNext(&itor, nullptr)) {
        uint64_t iref = *(uint64_t*)(itor.Raw + 0x2E0);
        if (iref == 0) continue;
        bool isRes = false;
        for (uint64_t r : reservedRefs) if (r == iref) { isRes = true; break; }
        if (isRes) continue;
        if (ItemMatchesBuildSpecOnSimThread(frame, iref, spec)) return iref;
    }
    return 0;
}

static void ExecuteBuildApplyJobOnSimThread(void* frame, uint64_t hero, BuildApplyJob* job) {
    if (!frame || hero == 0) {
        job->ok = false;
        job->message = "未检测到活跃角色，请先进入游戏世界";
        return;
    }
    void* equipComp = GetHeroEquipCompOnSimThread(frame, hero);
    if (!equipComp || !g_fnEquipGetItemEntity || !g_fnEquipItem || !g_fnEquipClearSlot) {
        job->ok = false;
        job->message = "装备组件接口未就绪";
        return;
    }

    const BuildLoadout& bd = job->target;
    std::unordered_map<int32_t, const BuildItemSpec*> slotMap;
    int maxRh = 1, maxLh = 1, maxRing = 1;
    for (const auto& eq : bd.equipment) {
        if (eq.slot < 0 || eq.guid == 0) continue;
        slotMap[eq.slot] = &eq;
        if (eq.slot >= 9 && eq.slot <= 11) { int n = eq.slot - 8; if (n > maxRh) maxRh = n; }
        if (eq.slot >= 5 && eq.slot <= 7) { int n = eq.slot - 4; if (n > maxLh) maxLh = n; }
        if (eq.slot >= 12 && eq.slot <= 14) { int n = eq.slot - 11; if (n > maxRing) maxRing = n; }
    }

    // Ensure enough mainhand/offhand/ring slots are unlocked so presets with 3 rings equip cleanly
    int32_t* pUnlRh = (int32_t*)((uintptr_t)equipComp + 0x148);
    int32_t* pUnlLh = (int32_t*)((uintptr_t)equipComp + 0x14C);
    int32_t* pUnlRing = (int32_t*)((uintptr_t)equipComp + 0x150);
    if (*pUnlRh < maxRh) *pUnlRh = maxRh;
    if (*pUnlLh < maxLh) *pUnlLh = maxLh;
    if (*pUnlRing < maxRing) *pUnlRing = maxRing;

    std::vector<uint64_t> reservedRefs;
    // Pass 1: reserve slots already wearing exact match, clear slots that should be empty
    for (int i = 0; i < 13; ++i) {
        int32_t slot = ALL_EQUIP_SLOTS[i];
        uint64_t curRef = g_fnEquipGetItemEntity(equipComp, frame, slot, nullptr);
        auto it = slotMap.find(slot);
        if (it == slotMap.end()) {
            if (curRef != 0) {
                g_fnEquipClearSlot(equipComp, frame, hero, slot, nullptr);
            }
            continue;
        }
        if (curRef != 0 && ItemMatchesBuildSpecOnSimThread(frame, curRef, *(it->second))) {
            reservedRefs.push_back(curRef);
            job->equippedCount++;
            job->reusedCount++;
        }
    }

    // Pass 2: equip remaining target slots (reuse from inventory first, forge only if missing)
    for (int i = 0; i < 13; ++i) {
        int32_t slot = ALL_EQUIP_SLOTS[i];
        auto it = slotMap.find(slot);
        if (it == slotMap.end()) continue;
        const BuildItemSpec& spec = *(it->second);
        uint64_t curRef = g_fnEquipGetItemEntity(equipComp, frame, slot, nullptr);
        if (curRef != 0 && ItemMatchesBuildSpecOnSimThread(frame, curRef, spec)) {
            continue; // already handled in Pass 1
        }
        uint64_t targetRef = FindMatchingInventoryItemOnSimThread(frame, hero, spec, reservedRefs);
        if (targetRef != 0) {
            g_fnEquipItem(equipComp, frame, hero, targetRef, slot, nullptr);
            reservedRefs.push_back(targetRef);
            job->equippedCount++;
            job->reusedCount++;
        } else {
            uint64_t forged = ForgeBuildItemIntoHeroOnSimThread(frame, hero, spec);
            if (forged != 0) {
                g_fnEquipItem(equipComp, frame, hero, forged, slot, nullptr);
                reservedRefs.push_back(forged);
                job->equippedCount++;
                job->forgedCount++;
            }
        }
    }

    // Restore active hand indices
    if (g_fnEquipSetSlotCurrent) {
        if (bd.activeRightHand >= 0 && bd.activeRightHand <= 2) {
            int32_t rhSlot = 9 + bd.activeRightHand;
            if (g_fnEquipGetItemEntity(equipComp, frame, rhSlot, nullptr) != 0) {
                g_fnEquipSetSlotCurrent(equipComp, frame, hero, rhSlot, nullptr);
            }
        }
        if (bd.activeLeftHand >= 0 && bd.activeLeftHand <= 2) {
            int32_t lhSlot = 5 + bd.activeLeftHand;
            if (g_fnEquipGetItemEntity(equipComp, frame, lhSlot, nullptr) != 0) {
                g_fnEquipSetSlotCurrent(equipComp, frame, hero, lhSlot, nullptr);
            }
        }
    }

    // Restore Utility / Cerim Runes (clear before setting to satisfy SetUtilityRune assertion + fire UI event)
    if (bd.applyUtilityRunes && g_fnUtilitySetRune) {
        for (int i = 0; i < 8; ++i) {
            int64_t rg = (i < (int)bd.utilityRunes.size()) ? bd.utilityRunes[i] : 0;
            if (g_fnUtilityClearSlot) {
                g_fnUtilityClearSlot(frame, hero, i, nullptr);
            }
            if (rg != 0) {
                if (g_fnUtilityUnlockSlot) g_fnUtilityUnlockSlot(frame, hero, i, nullptr);
                g_fnUtilitySetRune(frame, hero, i, rg, nullptr);
                if (g_fnEventUtilityRuneMod) {
                    g_fnEventUtilityRuneMod((uint8_t*)frame + 0x3B0, hero, 0 /*Set*/, rg, i, nullptr);
                }
                job->runesApplied++;
            }
        }
    }

    // Restore Character Class Traits (auto-unlock + apply cleanly respecting exact slot categories, with 6/6 fallback guarantee)
    if (bd.applyClassTraits && g_fnClassApplyTrait && g_fnClassRemoveTrait) {
        static const int32_t kSlotReqCat[6] = { 1, 2, 1, 4, 2, 3 };
        void* classComp = GetHeroClassCompOnSimThread(frame, hero, true);
        if (classComp) {
            for (int i = 0; i < 6; ++i) {
                g_fnClassRemoveTrait(frame, hero, i, 1, nullptr);
            }
            for (int i = 0; i < 6 && i < (int)bd.classTraits.size(); ++i) {
                int64_t tg = bd.classTraits[i];
                if (tg == 0) continue;
                if (g_fnClassEnsureTraitUnlocked) {
                    g_fnClassEnsureTraitUnlocked(frame, classComp, tg, nullptr);
                }
                g_fnClassApplyTrait(frame, hero, i, tg, 1, nullptr);
            }
            int64_t* tslots = (int64_t*)((uintptr_t)classComp + 0x2B0);
            // Fallback guarantee: if any requested preset/build slot still failed to land, slot a verified inClassDb trait for that exact category!
            for (int i = 0; i < 6; ++i) {
                if (tslots[i] != 0) continue;
                int64_t reqGuid = (i < (int)bd.classTraits.size()) ? bd.classTraits[i] : 0;
                if (reqGuid == 0 && !bd.isPreset) continue; // respect intentionally empty user build slots
                LogMsg("Trait slot %d empty after apply (req=%lld, reqCat=%d) -> trying verified inClassDb fallback",
                       i, (long long)reqGuid, kSlotReqCat[i]);
                std::vector<int64_t> cands;
                {
                    std::lock_guard<std::mutex> lk(g_catalogMutex);
                    for (const auto& tr : g_classTraits) {
                        if (!tr.inClassDb || tr.hide || tr.category != kSlotReqCat[i]) continue;
                        if (tr.guid == 0 || tr.guid == reqGuid) continue;
                        bool dup = false;
                        for (int j = 0; j < 6; ++j) if (tslots[j] == tr.guid) { dup = true; break; }
                        if (!dup) cands.push_back(tr.guid);
                        if (cands.size() >= 12) break;
                    }
                }
                for (int64_t fg : cands) {
                    if (g_fnClassEnsureTraitUnlocked) g_fnClassEnsureTraitUnlocked(frame, classComp, fg, nullptr);
                    g_fnClassApplyTrait(frame, hero, i, fg, 1, nullptr);
                    if (tslots[i] != 0) {
                        LogMsg("Trait slot %d filled via fallback guid=%lld", i, (long long)fg);
                        break;
                    }
                }
            }
            for (int i = 0; i < 6; ++i) {
                if (tslots[i] != 0) job->traitsApplied++;
            }
        }
    }

    // Restore Cerim Cores (config index + 6 slots): clear ALL 6 slots FIRST so capacity (10/10) never rejects!
    if (bd.applyCerimCores && g_fnCoreSetAtSlot) {
        if (g_fnCoreSelectConfig && bd.coreConfigIndex >= 0 && bd.coreConfigIndex <= 2) {
            g_fnCoreSelectConfig(frame, hero, bd.coreConfigIndex, nullptr);
        }
        uint8_t stateBuf[0x40] = {0};
        int64_t* rawSlots = nullptr;
        if (g_fnCoreTryGetActiveConfig && g_fnCoreTryGetActiveConfig(frame, hero, stateBuf, nullptr)) {
            rawSlots = *(int64_t**)(stateBuf + 0x20);
        }
        // Step 1: Clear all 6 slots to 0 so capacity drops to 0/10
        for (int i = 0; i < 6; ++i) {
            uint8_t okClr = g_fnCoreSetAtSlot(frame, hero, i, 0, nullptr);
            if (!okClr && rawSlots && (uintptr_t)rawSlots > 0x10000) {
                rawSlots[i] = 0;
            }
        }
        // Step 2: Slot target cores cleanly
        bool needManualSignal = false;
        for (int i = 0; i < 6; ++i) {
            int64_t cg = (i < (int)bd.cerimCores.size()) ? bd.cerimCores[i] : 0;
            if (cg == 0) continue;
            uint8_t okSet = g_fnCoreSetAtSlot(frame, hero, i, cg, nullptr);
            if (!okSet && rawSlots && (uintptr_t)rawSlots > 0x10000) {
                rawSlots[i] = cg;
                needManualSignal = true;
            }
            if (okSet || (rawSlots && rawSlots[i] == cg)) job->coresApplied++;
        }
        if (needManualSignal) {
            void* sigObj = *(void**)((uintptr_t)frame + 0x3A8);
            if (sigObj && g_fnCoreSignalChanged) g_fnCoreSignalChanged(sigObj, hero, nullptr);
            if (g_fnCoreEventChanged) g_fnCoreEventChanged((uint8_t*)frame + 0x3B0, hero, nullptr);
        }
    }

    if (g_fnMarkStatsDirty) g_fnMarkStatsDirty(frame, hero, nullptr);

    // Refresh live BD snapshot immediately
    BuildLoadout freshSnap;
    if (CaptureCurrentBuildOnSimThread(frame, hero, freshSnap)) {
        std::lock_guard<std::mutex> lk(g_buildsMutex);
        g_liveBuildSnap = std::move(freshSnap);
        g_liveBuildSnapValid = true;
    }

    job->ok = true;
    char msgBuf[256];
    snprintf(msgBuf, sizeof(msgBuf),
             "一键换装完成「%s」：装备 %d 件（复用 %d / 新锻 %d），符文 %d，特质 %d，核心 %d",
             bd.name.c_str(), job->equippedCount, job->reusedCount, job->forgedCount,
             job->runesApplied, job->traitsApplied, job->coresApplied);
    job->message = msgBuf;
    ShowToast(L"BD 一键换装完成", Utf8ToWide(bd.name).c_str());
    LogMsg("BD Apply OK: id=%s name=%s eq=%d (reused=%d forged=%d) runes=%d traits=%d cores=%d",
           bd.id.c_str(), bd.name.c_str(), job->equippedCount, job->reusedCount, job->forgedCount,
           job->runesApplied, job->traitsApplied, job->coresApplied);
}

// ============================================================
// Live Equipped & Backpack Equippable Gear Snapshot (/api/inventory)
// ============================================================
struct InventorySnapshotJob {
    bool done = false;
    bool ok = false;
    std::string json;
};
static std::mutex g_invSnapMutex;
static std::condition_variable g_invSnapCv;
static std::vector<InventorySnapshotJob*> g_invSnapQueue;

static void ExecuteInventorySnapshotOnSimThread(void* frame, uint64_t hero, InventorySnapshotJob* job) {
    if (!frame || hero == 0) {
        job->ok = false;
        job->json = "{\"ok\":false,\"inWorld\":false,\"equipped\":[],\"bag\":[],\"message\":\"未检测到活跃角色，请先进入游戏世界\"}";
        return;
    }

    struct CapturedGearEntry {
        uint64_t itemRef = 0;
        BuildItemSpec spec;
    };
    std::vector<CapturedGearEntry> equippedList;
    std::vector<CapturedGearEntry> bagList;
    std::vector<uint64_t> seenRefs;

    auto sanitizeClonedSpec = [](BuildItemSpec& spec) {
        for (auto& es : spec.enchants) {
            if (es.qualityPct > 100) es.qualityPct = 100;
            if (es.qualityPct < 0) es.qualityPct = 0;
            if (es.exaltStacks < 0) es.exaltStacks = 0;
            if (es.exaltStacks > 3) es.exaltStacks = 3;
        }
    };

    // 1) Equipped gear (13 slots)
    void* equipComp = GetHeroEquipCompOnSimThread(frame, hero);
    if (equipComp && g_fnEquipGetItemEntity) {
        for (int i = 0; i < 13; ++i) {
            int32_t slot = ALL_EQUIP_SLOTS[i];
            uint64_t iref = g_fnEquipGetItemEntity(equipComp, frame, slot, nullptr);
            if (iref == 0) continue;
            seenRefs.push_back(iref);
            BuildItemSpec spec;
            if (ReadItemSpecOnSimThread(frame, iref, slot, spec) && spec.guid != 0) {
                sanitizeClonedSpec(spec);
                equippedList.push_back({ iref, std::move(spec) });
            }
        }
    }

    // 2) Backpack equippable gear (exclude already-equipped refs)
    if (g_fnGetInventoryItems && g_fnGetInventoryEnumerator && g_fnInventoryMoveNext) {
        QInventoryEnumerableRaw en = {};
        g_fnGetInventoryItems(&en, frame, hero, 0, 0, nullptr);
        QInventoryEnumeratorRaw itor = {};
        g_fnGetInventoryEnumerator(&itor, &en, nullptr);
        int guard = 0;
        while (guard++ < 1024 && g_fnInventoryMoveNext(&itor, nullptr)) {
            uint64_t iref = *(uint64_t*)(itor.Raw + 0x2E0);
            if (iref == 0) continue;
            bool dup = false;
            for (uint64_t r : seenRefs) if (r == iref) { dup = true; break; }
            if (dup) continue;
            seenRefs.push_back(iref);

            BuildItemSpec spec;
            if (!ReadItemSpecOnSimThread(frame, iref, -1, spec) || spec.guid == 0) continue;

            bool isEquip = false;
            {
                std::lock_guard<std::mutex> lk(g_catalogMutex);
                auto it = g_itemByGuid.find(spec.guid);
                if (it != g_itemByGuid.end()) isEquip = g_items[it->second].isEquippable;
            }
            if (!isEquip) continue;
            sanitizeClonedSpec(spec);
            bagList.push_back({ iref, std::move(spec) });
        }
    }

    std::string out;
    out.reserve((equippedList.size() + bagList.size()) * 256 + 128);
    {
        std::lock_guard<std::mutex> lk(g_catalogMutex);
        out += "{\"ok\":true,\"inWorld\":true,\"equipped\":[";
        for (size_t i = 0; i < equippedList.size(); ++i) {
            if (i) out += ",";
            out += SerializeBuildItemJson(equippedList[i].spec, true, equippedList[i].itemRef, "equipped");
        }
        out += "],\"bag\":[";
        for (size_t i = 0; i < bagList.size(); ++i) {
            if (i) out += ",";
            out += SerializeBuildItemJson(bagList[i].spec, true, bagList[i].itemRef, "bag");
        }
        out += "]}";
    }
    job->ok = true;
    job->json = std::move(out);
}

// ============================================================
// Read-Only Hero Stats & Equipment Diagnostic Endpoint (/api/debug/hero-stats)
// ============================================================
struct HeroStatsDebugJob {
    bool done = false;
    bool ok = false;
    std::string json;
};
static std::mutex g_heroDbgMutex;
static std::condition_variable g_heroDbgCv;
static std::vector<HeroStatsDebugJob*> g_heroDbgQueue;

static void ExecuteHeroStatsDebugOnSimThread(void* frame, uint64_t hero, HeroStatsDebugJob* job) {
    if (!frame || hero == 0 || !g_gaBase) {
        job->ok = false;
        job->json = "{\"ok\":false,\"error\":\"hero_not_ready\"}";
        return;
    }
    std::string out = "{\"ok\":true,\"heroRef\":\"";
    char buf[128];
    snprintf(buf, sizeof(buf), "0x%llX", (unsigned long long)hero);
    out += buf;
    out += "\",\"stats\":{";

    void* statsMi = ReadInitMiSlot(g_miSlotStatsComp);
    void* healthMi = ReadInitMiSlot(g_miSlotHealthComp);
    void* statsComp = nullptr;
    if (g_fnTryGetStatsComp && statsMi && g_origGetStatValue &&
        g_fnTryGetStatsComp(hero, frame, &statsComp, statsMi) && statsComp) {
        static const struct { int32_t id; const char* name; } kDbgStats[] = {
            {0, "MaxHealth"}, {89, "HealthCap"}, {32, "HealthRegen"}, {133, "OutOfCombatHealthRegen"},
            {1, "MaxStamina"}, {90, "StaminaCap"}, {41, "StaminaRegen"},
            {2, "MaxFocus"}, {91, "FocusCap"}, {46, "FocusRegen"}, {134, "OutOfCombatFocusRegenThreshold"},
            {108, "Armor"}, {55, "PoiseDefense"}, {53, "EquippedWeight"}, {6, "EquipmentLoad"},
            {23, "CriticalDamageChance"}, {21, "CriticalDamage"}, {110, "ArmorPenetration"},
            {11, "Damage"}, {61, "PhysicalDamage"}, {35, "IceDamage"}, {34, "FireDamage"},
            {58, "LightningDamage"}, {59, "PlagueDamage"}, {65, "StaggerDamage"},
            {33, "DamageTaken"}, {132, "EnchantmentPower"}
        };
        QZeroStatModifierRaw zeroMod = {0, 0, 0};
        for (size_t i = 0; i < sizeof(kDbgStats) / sizeof(kDbgStats[0]); ++i) {
            if (i > 0) out += ",";
            int64_t fp = g_origGetStatValue(statsComp, frame, hero, kDbgStats[i].id, &zeroMod, nullptr);
            snprintf(buf, sizeof(buf), "\"%s\":%.4f", kDbgStats[i].name, (double)fp / 65536.0);
            out += buf;
        }
    }
    out += "},\"health\":{";
    void* healthComp = nullptr;
    if (g_fnTryGetHealthComp && healthMi && g_fnTryGetHealthComp(hero, frame, &healthComp, healthMi) && healthComp) {
        int64_t curFp = *(int64_t*)((uintptr_t)healthComp + 0x00);
        int64_t maxFp = *(int64_t*)((uintptr_t)healthComp + 0x08);
        snprintf(buf, sizeof(buf), "\"current\":%.2f,\"max\":%.2f", (double)curFp / 65536.0, (double)maxFp / 65536.0);
        out += buf;
    }
    out += "},\"equipment\":[";
    void* equipComp = GetHeroEquipCompOnSimThread(frame, hero);
    bool firstEq = true;
    if (equipComp && g_fnEquipGetItemEntity && g_fnTryGetItemDescription) {
        for (int i = 0; i < 13; ++i) {
            int32_t slot = ALL_EQUIP_SLOTS[i];
            uint64_t iref = g_fnEquipGetItemEntity(equipComp, frame, slot, nullptr);
            if (iref == 0) continue;
            QItemComponentRaw* ic = (QItemComponentRaw*)g_fnTryGetItemDescription(frame, iref, nullptr);
            if (!ic) continue;
            if (!firstEq) out += ",";
            firstEq = false;
            std::string nm;
            {
                std::lock_guard<std::mutex> lk(g_catalogMutex);
                auto it = g_itemByGuid.find(ic->ItemDataGuid);
                if (it != g_itemByGuid.end()) nm = g_items[it->second].nameZh;
            }
            snprintf(buf, sizeof(buf), "{\"slot\":%d,\"guid\":\"%lld\",\"name\":\"", slot, (long long)ic->ItemDataGuid);
            out += buf;
            out += JsonEscape(nm);
            snprintf(buf, sizeof(buf), "\",\"level\":%d,\"rarity\":%d", (int)ic->Level, (int)ic->Rarity);
            out += buf;
            if (g_fnEnsureItemHasEnchantmentComponent) {
                QItemEnchantmentComponentRaw* ec = (QItemEnchantmentComponentRaw*)g_fnEnsureItemHasEnchantmentComponent(frame, iref, nullptr);
                if (ec && (uintptr_t)ec > 0x10000) {
                    int gslots = g_fnGetGemSlotCount ? g_fnGetGemSlotCount(frame, iref, nullptr) : 0;
                    snprintf(buf, sizeof(buf), ",\"gemSlots\":%d,\"pot4_fusion\":%d,\"pot5_slots\":%d,\"extraGemSlots\":%d,\"facetLevel\":%d,\"enchants\":[",
                             gslots, (int)ec->Potential[4], (int)ec->Potential[5], (int)ec->ExtraGemSlots, (int)ec->Facet.Level);
                    out += buf;
                    std::lock_guard<std::mutex> lk(g_catalogMutex);
                    int ecnt = (ec->Count > 6) ? 6 : (int)ec->Count;
                    bool firstE = true;
                    for (int e = 0; e < ecnt; ++e) {
                        if (ec->Enchantments[e].Data == 0) continue;
                        if (!firstE) out += ",";
                        firstE = false;
                        int64_t eg = 0;
                        auto eit = g_enchantSmallRefToGuid.find(ec->Enchantments[e].Data);
                        if (eit != g_enchantSmallRefToGuid.end()) eg = eit->second;
                        snprintf(buf, sizeof(buf), "{\"guid\":\"%lld\",\"level\":%d,\"exalt\":%d}",
                                 (long long)eg, (int)ec->Enchantments[e].Level, (int)ec->Enchantments[e].ExaltStacks);
                        out += buf;
                    }
                    out += "],\"gems\":[";
                    bool firstG = true;
                    for (int g = 0; g < 4; ++g) {
                        if (ec->Gems[g].Gem == 0) continue;
                        if (!firstG) out += ",";
                        firstG = false;
                        int64_t gg = 0;
                        auto git = g_gemSmallRefToGuid.find(ec->Gems[g].Gem);
                        if (git != g_gemSmallRefToGuid.end()) gg = git->second;
                        snprintf(buf, sizeof(buf), "{\"slot\":%d,\"guid\":\"%lld\",\"level\":%d,\"exalt\":%d}",
                                 g, (long long)gg, (int)ec->Gems[g].Enchantment.Level, (int)ec->Gems[g].Enchantment.ExaltStacks);
                        out += buf;
                    }
                    out += "]";
                }
            }
            out += "}";
        }
    }
    out += "]}";
    job->ok = true;
    job->json = std::move(out);
}

// ============================================================
// Player Level & Currency Simulation-Thread Helpers (v1.2.0)
// ============================================================
static void RefreshPlayerProfileOnSimThread(void* frame, uint64_t hero) {
    if (!frame || hero == 0) return;

    int32_t cap = 30;
    if (g_fnGetPlayerLevelCap) {
        int32_t c = g_fnGetPlayerLevelCap(frame, nullptr);
        if (c >= 1 && c <= 100) cap = c;
    }
    g_livePlayerLevelCap.store(cap, std::memory_order_release);

    void* lvlMi = ReadInitMiSlot(g_miSlotLevelComp);
    void* lvlComp = nullptr;
    if (g_fnTryGetLevelComp && lvlMi && g_fnTryGetLevelComp(hero, frame, &lvlComp, lvlMi) && lvlComp) {
        int32_t curLvl = 0;
        if (g_fnLevelGetLevel) {
            curLvl = g_fnLevelGetLevel(lvlComp, nullptr);
        } else {
            int32_t b = *(int32_t*)((uintptr_t)lvlComp + g_offLvlBase);
            int32_t o = *(int32_t*)((uintptr_t)lvlComp + g_offLvlOffset);
            curLvl = b + o;
        }
        if (curLvl >= 1 && curLvl <= 200) {
            g_livePlayerLevel.store(curLvl, std::memory_order_release);
        }
    }

    void* invMi = ReadInitMiSlot(g_miSlotHeroInvComp);
    void* invComp = nullptr;
    if (g_fnTryGetHeroInvComp && invMi && g_fnTryGetHeroInvComp(hero, frame, &invComp, invMi) && invComp) {
        int32_t copper = *(int32_t*)((uintptr_t)invComp + g_offInvGold);
        int32_t cruc = *(int32_t*)((uintptr_t)invComp + g_offInvCrucible);
        if (copper >= 0) g_livePlayerCopper.store(copper, std::memory_order_release);
        if (cruc >= 0) g_liveCrucibleCurrency.store(cruc, std::memory_order_release);
    }
}

static void ProcessPlayerProfileJobsOnSimThread(void* frame, uint64_t hero) {
    std::vector<PlayerLevelJob*> lvlJobs;
    std::vector<PlayerCurrencyJob*> curJobs;
    {
        std::lock_guard<std::mutex> lk(g_profileJobMutex);
        if (!g_levelJobQueue.empty()) lvlJobs.swap(g_levelJobQueue);
        if (!g_currencyJobQueue.empty()) curJobs.swap(g_currencyJobQueue);
    }

    for (PlayerLevelJob* job : lvlJobs) {
        int32_t cap = g_livePlayerLevelCap.load(std::memory_order_acquire);
        if (cap < 1) cap = 30;
        int32_t tgt = job->targetLevel;
        if (tgt < 1) tgt = 1;
        if (tgt > cap) tgt = cap;

        if (hero == 0) {
            job->ok = false;
            job->message = "未检测到活跃角色，请先进入游戏世界";
        } else {
            void* lvlMi = ReadInitMiSlot(g_miSlotLevelComp);
            void* lvlComp = nullptr;
            if (g_fnTryGetLevelComp && lvlMi && g_fnTryGetLevelComp(hero, frame, &lvlComp, lvlMi) && lvlComp) {
                int32_t oldLvl = g_fnLevelGetLevel ? g_fnLevelGetLevel(lvlComp, nullptr)
                                                   : (*(int32_t*)((uintptr_t)lvlComp + g_offLvlBase) + *(int32_t*)((uintptr_t)lvlComp + g_offLvlOffset));
                // Write base level cleanly & reset offset + experience so both leveling UP and DOWN take effect immediately!
                *(int32_t*)((uintptr_t)lvlComp + g_offLvlBase) = tgt;
                *(int32_t*)((uintptr_t)lvlComp + g_offLvlOffset) = 0;
                if (g_hasLvlExpOff) {
                    *(int32_t*)((uintptr_t)lvlComp + g_offLvlExp) = 0;
                }
                if (g_fnMarkStatsDirty) g_fnMarkStatsDirty(frame, hero, nullptr);
                RefreshPlayerProfileOnSimThread(frame, hero);
                int32_t verifyLvl = g_livePlayerLevel.load(std::memory_order_acquire);
                job->ok = true;
                char msgBuf[192];
                snprintf(msgBuf, sizeof(msgBuf), "角色等级已修改：Lv.%d → Lv.%d（当前上限 Lv.%d）", oldLvl, verifyLvl > 0 ? verifyLvl : tgt, cap);
                job->message = msgBuf;
                ShowToast(L"角色等级已修改", Utf8ToWide(job->message).c_str());
                LogMsg("PlayerLevel changed: %d -> %d (verify=%d, cap=%d)", oldLvl, tgt, verifyLvl, cap);
            } else {
                job->ok = false;
                job->message = "无法定位角色 LevelComponent，请确认已完全进入游戏世界";
            }
        }
        {
            std::lock_guard<std::mutex> lk(g_profileJobMutex);
            job->done = true;
        }
    }
    if (!lvlJobs.empty()) g_profileJobCv.notify_all();

    for (PlayerCurrencyJob* job : curJobs) {
        if (hero == 0) {
            job->ok = false;
            job->message = "未检测到活跃角色，请先进入游戏世界";
        } else {
            int64_t val = job->copperAmount;
            if (val > 999999999LL) val = 999999999LL;
            if (val < -999999999LL) val = -999999999LL;

            void* invMi = ReadInitMiSlot(g_miSlotHeroInvComp);
            void* invComp = nullptr;
            bool hasInv = (g_fnTryGetHeroInvComp && invMi && g_fnTryGetHeroInvComp(hero, frame, &invComp, invMi) && invComp);

            if (job->isAdd) {
                if (val > 0 && g_fnInventoryAddGold) {
                    g_fnInventoryAddGold(frame, hero, (int32_t)val, 0, 0, nullptr);
                    job->ok = true;
                } else if (val < 0 && g_fnInventoryRemoveGold) {
                    g_fnInventoryRemoveGold(frame, hero, (int32_t)(-val), nullptr);
                    job->ok = true;
                } else if (hasInv) {
                    int64_t cur = *(int32_t*)((uintptr_t)invComp + g_offInvGold);
                    int64_t nv = cur + val;
                    if (nv < 0) nv = 0;
                    if (nv > 999999999LL) nv = 999999999LL;
                    *(int32_t*)((uintptr_t)invComp + g_offInvGold) = (int32_t)nv;
                    job->ok = true;
                } else {
                    job->ok = false;
                    job->message = "未解析到货币写入接口";
                }
            } else {
                if (val < 0) val = 0;
                if (hasInv) {
                    int32_t cur = *(int32_t*)((uintptr_t)invComp + g_offInvGold);
                    int64_t delta = val - (int64_t)cur;
                    if (delta > 0 && g_fnInventoryAddGold) {
                        g_fnInventoryAddGold(frame, hero, (int32_t)delta, 0, 0, nullptr);
                    } else if (delta < 0 && g_fnInventoryRemoveGold) {
                        g_fnInventoryRemoveGold(frame, hero, (int32_t)(-delta), nullptr);
                    }
                    // Ensure exact target value even if AddGold/RemoveGold clamped internally
                    *(int32_t*)((uintptr_t)invComp + g_offInvGold) = (int32_t)val;
                    job->ok = true;
                } else if (g_fnInventoryAddGold && g_fnInventoryRemoveGold) {
                    // Fallback if HeroInventoryComponent pointer couldn't be read: clear & add exact
                    g_fnInventoryRemoveGold(frame, hero, 999999999, nullptr);
                    if (val > 0) g_fnInventoryAddGold(frame, hero, (int32_t)val, 0, 0, nullptr);
                    job->ok = true;
                } else {
                    job->ok = false;
                    job->message = "未解析到货币修改接口";
                }
            }

            if (job->ok) {
                RefreshPlayerProfileOnSimThread(frame, hero);
                int32_t nowC = g_livePlayerCopper.load(std::memory_order_acquire);
                int32_t dispC = (nowC >= 0) ? nowC : (int32_t)(val >= 0 ? val : 0);
                int32_t g = dispC / 10000;
                int32_t s = (dispC / 100) % 100;
                int32_t c = dispC % 100;
                char msgBuf[192];
                snprintf(msgBuf, sizeof(msgBuf), "货币已更新：%d 金 %d 银 %d 铜", g, s, c);
                job->message = msgBuf;
                ShowToast(L"角色货币已更新", Utf8ToWide(job->message).c_str());
                LogMsg("PlayerCurrency updated: mode=%s val=%lld now=%d (%dg %ds %dc)", job->isAdd ? "add" : "set", (long long)val, nowC, g, s, c);
            }
        }
        {
            std::lock_guard<std::mutex> lk(g_profileJobMutex);
            job->done = true;
        }
    }
    if (!curJobs.empty()) g_profileJobCv.notify_all();

    // 3) One-Click Unlock All Cerim Cores (AttributesAPI::DebugUnlockAllCores + TryUnlockCoreFromIchor for Boss Ichor / ExtraCond skull cores!)
    std::vector<UnlockAllCoresJob*> coreJobs;
    {
        std::lock_guard<std::mutex> lk(g_profileJobMutex);
        if (!g_unlockCoresQueue.empty()) coreJobs.swap(g_unlockCoresQueue);
    }
    for (UnlockAllCoresJob* job : coreJobs) {
        if (!frame || hero == 0) {
            job->ok = false;
            job->message = "请先进入游戏世界（未检测到当前角色）";
        } else {
            std::vector<int64_t> allVisibleGuids;
            std::vector<int64_t> specialCoreGuids;
            int32_t shopCnt = 0, ichorCnt = 0, extraCnt = 0;
            {
                std::lock_guard<std::mutex> lk(g_catalogMutex);
                for (const auto& cr : g_cerimCores) {
                    if (cr.guid == 0) continue;
                    bool isVisible = (!cr.hideFromShop || cr.hasUnlockIchor || cr.hasExtraCond || cr.unlockCost > 0);
                    if (!cr.hideFromShop) shopCnt++;
                    if (cr.hasUnlockIchor) ichorCnt++;
                    if (cr.hasExtraCond) extraCnt++;
                    if (isVisible) allVisibleGuids.push_back(cr.guid);
                    // DebugUnlockAllCores explicitly skips cores with UnlockIchorItem > 0 or HasExtraConditions;
                    // TryUnlockCoreFromIchor unlocks them safely via PurchasedCores.Add (idempotent via IsPurchasedCore)!
                    if (cr.hasUnlockIchor || cr.hasExtraCond || cr.unlockCost <= 0) {
                        specialCoreGuids.push_back(cr.guid);
                    }
                }
            }
            bool usedDebugApi = false;
            int32_t ichorUnlocked = 0;
            int32_t purchased = 0;
            if (g_fnDebugUnlockAllCores && g_debugUnlockAllCoresParams == 2) {
                ((fn_DebugUnlockAllCores2)g_fnDebugUnlockAllCores)(frame, hero, nullptr);
                usedDebugApi = true;
            } else if (g_fnDebugUnlockAllCores && g_debugUnlockAllCoresParams == 3) {
                ((fn_DebugUnlockAllCores3)g_fnDebugUnlockAllCores)(frame, hero, 1, nullptr);
                usedDebugApi = true;
            }
            if (g_fnTryUnlockCoreFromIchor) {
                // Unlock the remaining Boss Ichor (skull icon) & ExtraCondition cores skipped by DebugUnlockAllCores!
                const auto& targetList = usedDebugApi ? specialCoreGuids : allVisibleGuids;
                for (int64_t cg : targetList) {
                    if (g_fnTryUnlockCoreFromIchor(frame, hero, cg, nullptr)) ichorUnlocked++;
                }
            } else if (!usedDebugApi && g_fnTryPurchaseCore) {
                if (g_fnGrantCoreCurrency) g_fnGrantCoreCurrency(frame, hero, 99999, nullptr);
                for (int64_t cg : allVisibleGuids) {
                    if (g_fnTryPurchaseCore(frame, hero, cg, nullptr)) purchased++;
                }
            }
            if (usedDebugApi || ichorUnlocked > 0 || purchased > 0) {
                void* sigObj = *(void**)((uintptr_t)frame + 0x3A8);
                if (sigObj && g_fnCoreSignalChanged) g_fnCoreSignalChanged(sigObj, hero, nullptr);
                if (g_fnCoreEventChanged) g_fnCoreEventChanged((uint8_t*)frame + 0x3B0, hero, nullptr);
                if (g_fnMarkStatsDirty) g_fnMarkStatsDirty(frame, hero, nullptr);
                job->ok = true;
                job->unlockedCount = (int32_t)allVisibleGuids.size();
                job->message = "已一键解锁全部塞利姆核心（含商店与 Boss 灵液骷髅核心，共 " + std::to_string(job->unlockedCount) + " 个，不影响商店正常流程；返回主菜单即可保存）";
                ShowToast(L"已解锁全部塞利姆核心", Utf8ToWide("已全解锁（含灵液核心 · 共 " + std::to_string(job->unlockedCount) + " 个）").c_str());
                LogMsg("UnlockAllCerimCores OK: debugApi=%d specialUnlocked=%d purch=%d | visible=%zu (shop=%d ichor=%d extra=%d totalMeta=%zu)",
                       usedDebugApi ? 1 : 0, ichorUnlocked, purchased, allVisibleGuids.size(), shopCnt, ichorCnt, extraCnt, g_cerimCores.size());
            } else {
                job->ok = false;
                job->message = "未解析到 AttributesAPI 核心解锁接口（请查看 WickedInsight.log）";
                LogMsg("UnlockAllCerimCores FAILED: debug=%p(p=%d) ichorUnlock=%p tryPurch=%p",
                       g_fnDebugUnlockAllCores, g_debugUnlockAllCoresParams, g_fnTryUnlockCoreFromIchor, g_fnTryPurchaseCore);
            }
        }
        {
            std::lock_guard<std::mutex> lk(g_profileJobMutex);
            job->done = true;
        }
    }
    if (!coreJobs.empty()) g_profileJobCv.notify_all();
}

static void Hook_CommandSysUpdate(void* thisCmdSys, void* frame, void* methodInfo) {
    g_origCommandSysUpdate(thisCmdSys, frame, methodInfo);
    if (!frame) return;

    // Only touch verified frames! FrameBase+0x18 == IsVerified (confirmed via CheatSpawnLoot disassembly)
    uint8_t isVerified = *(uint8_t*)((uintptr_t)frame + 0x18);
    if (!isVerified) return;

    uint64_t hero = 0;
    if (g_fnFrameGetPlayerHero) {
        for (int32_t p = 1; p <= 8; ++p) {
            uint64_t h = g_fnFrameGetPlayerHero(frame, p, nullptr);
            if (h != 0) { hero = h; break; }
        }
    }
    g_liveHero.store(hero, std::memory_order_release);
    uint64_t nowTick = GetTickCount64();
    g_lastVerifiedTick.store(nowTick, std::memory_order_release);

    // Pure read-only snapshot of RealmDifficultyLevel
    void* globals = *(void**)((uintptr_t)frame + 0x368);
    if (globals) {
        g_liveRealmDifficulty.store((int32_t)(*(uint8_t*)((uintptr_t)globals + 0xBA0)), std::memory_order_release);
    }
    if (g_fnCanChangeRealmDifficulty) {
        g_liveCanChangeDifficulty.store(g_fnCanChangeRealmDifficulty(frame, nullptr) ? 1 : 0, std::memory_order_release);
    }

    // Pure read-only class insight & player profile snapshot (NEVER triggers lazy mutation passively!)
    if (hero != 0 && (nowTick - g_lastClassSnapshotTick >= 500)) {
        g_lastClassSnapshotTick = nowTick;
        RefreshClassInsightSnapshotOnSimThread(frame, hero, false);
    }
    if (hero != 0 && (nowTick - g_lastProfileSnapTick >= 500)) {
        g_lastProfileSnapTick = nowTick;
        RefreshPlayerProfileOnSimThread(frame, hero);
    }
    if (hero != 0) {
        ProcessPlayerProfileJobsOnSimThread(frame, hero);
        RefreshNpcSpawnersOnSimThread(frame);
        MaintainSummonedBossesOnSimThread(frame, nowTick);
        if (nowTick - g_lastPlagueSnapTick >= 500) {
            g_lastPlagueSnapTick = nowTick;
            RefreshPlagueSnapshotOnSimThread(frame);
        }
        if (nowTick - g_lastLiveBuildSnapTick >= 1000) {
            g_lastLiveBuildSnapTick = nowTick;
            BuildLoadout snap;
            if (CaptureCurrentBuildOnSimThread(frame, hero, snap)) {
                std::lock_guard<std::mutex> lk(g_buildsMutex);
                g_liveBuildSnap = std::move(snap);
                g_liveBuildSnapValid = true;
            }
        }
    }

    std::vector<BuildCaptureJob*> bcJobs;
    std::vector<BuildApplyJob*> baJobs;
    {
        std::lock_guard<std::mutex> lk(g_buildJobMutex);
        if (!g_buildCaptureQueue.empty()) bcJobs.swap(g_buildCaptureQueue);
        if (!g_buildApplyQueue.empty()) baJobs.swap(g_buildApplyQueue);
    }
    if (!bcJobs.empty()) {
        for (BuildCaptureJob* job : bcJobs) {
            if (hero == 0) {
                job->ok = false;
                job->message = "未检测到活跃角色，请先进入游戏世界";
            } else if (CaptureCurrentBuildOnSimThread(frame, hero, job->captured)) {
                job->captured.name = job->name.empty() ? "未命名 BD" : job->name;
                job->captured.desc = job->desc;
                job->captured.tags = job->tags;
                job->captured.isPreset = false;
                FILETIME ft; GetSystemTimeAsFileTime(&ft);
                ULARGE_INTEGER ui; ui.LowPart = ft.dwLowDateTime; ui.HighPart = ft.dwHighDateTime;
                int64_t epochSec = (int64_t)((ui.QuadPart - 116444736000000000ULL) / 10000000ULL);
                job->captured.createdAt = epochSec;
                char idBuf[64];
                snprintf(idBuf, sizeof(idBuf), "bd_%lld_%lu", (long long)epochSec, (unsigned long)(GetTickCount() & 0xFFFF));
                job->captured.id = idBuf;
                if (job->saveToDisk) {
                    std::lock_guard<std::mutex> lk(g_buildsMutex);
                    g_liveBuildSnap = job->captured;
                    g_liveBuildSnapValid = true;
                    g_userBuilds.insert(g_userBuilds.begin(), job->captured);
                    SaveBuildsToDiskLocked();
                }
                job->ok = true;
                job->message = "已完整保存当前 BD「" + job->captured.name + "」（装备 " + std::to_string(job->captured.equipment.size()) + " 件）";
                ShowToast(L"BD 快照已保存", Utf8ToWide(job->captured.name).c_str());
                LogMsg("BD Captured & Saved: id=%s name=%s eq=%zu", job->captured.id.c_str(), job->captured.name.c_str(), job->captured.equipment.size());
            } else {
                job->ok = false;
                job->message = "读取当前角色装备与核心数据失败";
            }
            {
                std::lock_guard<std::mutex> lk(g_buildJobMutex);
                job->done = true;
            }
        }
        g_buildJobCv.notify_all();
    }
    if (!baJobs.empty()) {
        for (BuildApplyJob* job : baJobs) {
            ExecuteBuildApplyJobOnSimThread(frame, hero, job);
            {
                std::lock_guard<std::mutex> lk(g_buildJobMutex);
                job->done = true;
            }
        }
        g_buildJobCv.notify_all();
    }

    std::vector<InventorySnapshotJob*> invJobs;
    {
        std::lock_guard<std::mutex> lk(g_invSnapMutex);
        if (!g_invSnapQueue.empty()) invJobs.swap(g_invSnapQueue);
    }
    if (!invJobs.empty()) {
        for (InventorySnapshotJob* job : invJobs) {
            ExecuteInventorySnapshotOnSimThread(frame, hero, job);
            {
                std::lock_guard<std::mutex> lk(g_invSnapMutex);
                job->done = true;
            }
        }
        g_invSnapCv.notify_all();
    }

    std::vector<HeroStatsDebugJob*> hdJobs;
    {
        std::lock_guard<std::mutex> lk(g_heroDbgMutex);
        if (!g_heroDbgQueue.empty()) hdJobs.swap(g_heroDbgQueue);
    }
    if (!hdJobs.empty()) {
        for (HeroStatsDebugJob* job : hdJobs) {
            ExecuteHeroStatsDebugOnSimThread(frame, hero, job);
            {
                std::lock_guard<std::mutex> lk(g_heroDbgMutex);
                job->done = true;
            }
        }
        g_heroDbgCv.notify_all();
    }

    std::vector<PlagueLevelJob*> plJobs;
    {
        std::lock_guard<std::mutex> lk(g_plagueJobMutex);
        if (!g_plagueJobQueue.empty()) plJobs.swap(g_plagueJobQueue);
    }
    if (!plJobs.empty()) {
        for (PlagueLevelJob* job : plJobs) {
            if (hero == 0) {
                job->ok = false;
                job->message = "未检测到活跃角色，请先进入游戏世界";
            } else {
                ExecutePlagueLevelJobOnSimThread(frame, job);
            }
            {
                std::lock_guard<std::mutex> lk(g_plagueJobMutex);
                job->done = true;
            }
        }
        g_plagueJobCv.notify_all();
    }

    std::vector<ClearBossesJob*> cbJobs;
    {
        std::lock_guard<std::mutex> lk(g_clearBossMutex);
        if (!g_clearBossQueue.empty()) cbJobs.swap(g_clearBossQueue);
    }
    if (!cbJobs.empty()) {
        for (ClearBossesJob* job : cbJobs) {
            if (hero == 0) {
                job->ok = false;
                job->message = "未检测到活跃角色，请先进入游戏世界";
            } else {
                ExecuteClearBossesJobOnSimThread(frame, job);
            }
            {
                std::lock_guard<std::mutex> lk(g_clearBossMutex);
                job->done = true;
            }
        }
        g_clearBossCv.notify_all();
    }

    std::vector<BossHpRefreshJob*> hpJobs;
    {
        std::lock_guard<std::mutex> lk(g_bossHpRefreshMutex);
        if (!g_bossHpRefreshQueue.empty()) hpJobs.swap(g_bossHpRefreshQueue);
    }
    if (!hpJobs.empty()) {
        for (BossHpRefreshJob* job : hpJobs) {
            ExecuteBossHpRefreshJobOnSimThread(frame, job);
            {
                std::lock_guard<std::mutex> lk(g_bossHpRefreshMutex);
                job->done = true;
            }
        }
        g_bossHpRefreshCv.notify_all();
    }

    std::vector<SummonNpcJob*> snJobs;
    {
        std::lock_guard<std::mutex> lk(g_summonNpcMutex);
        if (!g_summonNpcQueue.empty()) snJobs.swap(g_summonNpcQueue);
    }
    if (!snJobs.empty()) {
        for (SummonNpcJob* job : snJobs) {
            if (hero == 0) {
                job->ok = false;
                job->message = "未检测到活跃角色，请先进入游戏世界";
            } else {
                ExecuteSummonNpcJobOnSimThread(frame, hero, job);
            }
            {
                std::lock_guard<std::mutex> lk(g_summonNpcMutex);
                job->done = true;
            }
        }
        g_summonNpcCv.notify_all();
    }

    std::vector<RealmDifficultyJob*> rdJobs;
    {
        std::lock_guard<std::mutex> lk(g_realmDiffMutex);
        if (!g_realmDiffQueue.empty()) rdJobs.swap(g_realmDiffQueue);
    }
    if (!rdJobs.empty()) {
        for (RealmDifficultyJob* job : rdJobs) {
            if (hero == 0) {
                job->ok = false;
                job->message = "未检测到活跃角色，请先进入需要修改难度的国度";
            } else {
                ExecuteRealmDifficultyJobOnSimThread(frame, job);
            }
            {
                std::lock_guard<std::mutex> lk(g_realmDiffMutex);
                job->done = true;
            }
        }
        g_realmDiffCv.notify_all();
    }

    std::vector<ClassInsightJob*> ciJobs;
    {
        std::lock_guard<std::mutex> lk(g_classInsightMutex);
        if (!g_classInsightQueue.empty()) ciJobs.swap(g_classInsightQueue);
    }
    if (!ciJobs.empty()) {
        for (ClassInsightJob* job : ciJobs) {
            if (hero == 0) {
                job->ok = false;
                job->message = "未检测到活跃角色，请先进入游戏世界";
            } else {
                ExecuteClassInsightJobOnSimThread(frame, hero, job);
            }
            {
                std::lock_guard<std::mutex> lk(g_classInsightMutex);
                job->done = true;
            }
        }
        g_classInsightCv.notify_all();
    }

    std::vector<SpawnJob*> jobs;
    {
        std::lock_guard<std::mutex> lk(g_spawnMutex);
        if (!g_spawnQueue.empty()) {
            jobs.swap(g_spawnQueue);
        }
    }
    if (!jobs.empty()) {
        for (SpawnJob* job : jobs) {
            if (hero == 0) {
                job->ok = false;
                job->message = "未检测到活跃角色，请先进入游戏世界";
            } else {
                ExecuteSpawnJobOnSimThread(frame, hero, job);
            }
            {
                std::lock_guard<std::mutex> lk(g_spawnMutex);
                job->done = true;
            }
        }
        g_spawnCv.notify_all();
    }
}

// ============================================================
// Overlay Launcher & Toggle Helper
// ============================================================
static void InstallInputBlockerHooks() {
    HMODULE u32 = GetModuleHandleA("user32.dll");
    if (u32) {
        if (!g_origGetRawInputData) g_origGetRawInputData = (fn_GetRawInputData)GetProcAddress(u32, "GetRawInputData");
        if (!g_origGetRawInputBuffer) g_origGetRawInputBuffer = (fn_GetRawInputBuffer)GetProcAddress(u32, "GetRawInputBuffer");
        if (!g_origGetAsyncKeyState) g_origGetAsyncKeyState = (fn_GetAsyncKeyState)GetProcAddress(u32, "GetAsyncKeyState");
        if (!g_origGetKeyState) g_origGetKeyState = (fn_GetKeyState)GetProcAddress(u32, "GetKeyState");
        if (!g_origClipCursor) g_origClipCursor = (fn_ClipCursor)GetProcAddress(u32, "ClipCursor");
        if (!g_origSetCursorPos) g_origSetCursorPos = (fn_SetCursorPos)GetProcAddress(u32, "SetCursorPos");
    }

    const char* mods[] = {"UnityPlayer.dll", "GameAssembly.dll"};
    int patched = 0;
    for (int i = 0; i < 2; ++i) {
        HMODULE h = GetModuleHandleA(mods[i]);
        if (!h) continue;
        if (PatchIatEntry(h, "USER32.dll", "GetRawInputData", (void*)Hook_GetRawInputData, (void**)&g_origGetRawInputData)) patched++;
        if (PatchIatEntry(h, "USER32.dll", "GetRawInputBuffer", (void*)Hook_GetRawInputBuffer, (void**)&g_origGetRawInputBuffer)) patched++;
        if (PatchIatEntry(h, "USER32.dll", "GetAsyncKeyState", (void*)Hook_GetAsyncKeyState, (void**)&g_origGetAsyncKeyState)) patched++;
        if (PatchIatEntry(h, "USER32.dll", "GetKeyState", (void*)Hook_GetKeyState, (void**)&g_origGetKeyState)) patched++;
        if (PatchIatEntry(h, "USER32.dll", "ClipCursor", (void*)Hook_ClipCursor, (void**)&g_origClipCursor)) patched++;
        if (PatchIatEntry(h, "USER32.dll", "SetCursorPos", (void*)Hook_SetCursorPos, (void**)&g_origSetCursorPos)) patched++;
    }
    EnsureGameWndSubclass();
    LogMsg("Input anti-passthrough installed: %d IAT hooks, gameHwnd=%p, origWndProc=%p", patched, g_gameHwnd, g_origGameWndProc);
}

static void ToggleOverlayWindow() {
    HWND ov = FindWindowW(nullptr, L"WickedTrainerOverlayWindow");
    if (ov) {
        bool willShow = (IsWindowVisible(ov) == FALSE);
        SetOverlayVisibleState(willShow);
        if (willShow) {
            DWORD ovPid = 0;
            GetWindowThreadProcessId(ov, &ovPid);
            if (ovPid) AllowSetForegroundWindow(ovPid);
        }
        PostMessageW(ov, WM_APP + 100, 0, 0);
        return;
    }
    // Launch overlay process if executable exists
    if (GetFileAttributesA(g_overlayExePath) != INVALID_FILE_ATTRIBUTES) {
        SetOverlayVisibleState(true);
        STARTUPINFOA si = {0};
        si.cb = sizeof(si);
        PROCESS_INFORMATION pi = {0};
        char cmdLine[MAX_PATH + 64];
        snprintf(cmdLine, sizeof(cmdLine), "\"%s\" --pid %lu --show", g_overlayExePath, (unsigned long)GetCurrentProcessId());
        if (CreateProcessA(nullptr, cmdLine, nullptr, nullptr, FALSE, 0, nullptr, g_gameDir, &si, &pi)) {
            if (g_overlayProc) CloseHandle(g_overlayProc);
            g_overlayProc = pi.hProcess;
            AllowSetForegroundWindow(pi.dwProcessId);
            CloseHandle(pi.hThread);
            LogMsg("Launched WickedTrainerOverlay.exe PID=%lu", (unsigned long)pi.dwProcessId);
        } else {
            SetOverlayVisibleState(false);
            LogMsg("Failed to launch WickedTrainerOverlay.exe err=%lu", (unsigned long)GetLastError());
        }
    } else {
        ShowToast(L"修改器界面已就绪", L"浏览器访问 http://127.0.0.1:19835");
    }
}

static void PrelaunchOverlayHidden() {
    if (GetFileAttributesA(g_overlayExePath) == INVALID_FILE_ATTRIBUTES) return;
    if (FindWindowW(nullptr, L"WickedTrainerOverlayWindow")) return;
    STARTUPINFOA si = {0};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi = {0};
    char cmdLine[MAX_PATH + 64];
    snprintf(cmdLine, sizeof(cmdLine), "\"%s\" --pid %lu", g_overlayExePath, (unsigned long)GetCurrentProcessId());
    if (CreateProcessA(nullptr, cmdLine, nullptr, nullptr, FALSE, 0, nullptr, g_gameDir, &si, &pi)) {
        g_overlayProc = pi.hProcess;
        CloseHandle(pi.hThread);
        LogMsg("Prelaunched WickedTrainerOverlay.exe (hidden) PID=%lu", (unsigned long)pi.dwProcessId);
    }
}

// ============================================================
// Minimal JSON Parser Helpers (for POST /api/spawn & /api/insight)
// ============================================================
static std::string ExtractJsonString(const std::string& body, const std::string& key) {
    std::string pat = "\"" + key + "\"";
    size_t p = body.find(pat);
    if (p == std::string::npos) return "";
    p = body.find(':', p + pat.size());
    if (p == std::string::npos) return "";
    p++;
    while (p < body.size() && (body[p] == ' ' || body[p] == '\t' || body[p] == '\r' || body[p] == '\n')) p++;
    if (p >= body.size() || body[p] != '"') return "";
    p++;
    std::string out;
    while (p < body.size() && body[p] != '"') {
        if (body[p] == '\\' && p + 1 < body.size()) { out.push_back(body[p + 1]); p += 2; }
        else { out.push_back(body[p++]); }
    }
    return out;
}

static int64_t ExtractJsonInt64(const std::string& body, const std::string& key, int64_t defVal = 0) {
    std::string pat = "\"" + key + "\"";
    size_t p = body.find(pat);
    if (p == std::string::npos) return defVal;
    p = body.find(':', p + pat.size());
    if (p == std::string::npos) return defVal;
    p++;
    while (p < body.size() && (body[p] == ' ' || body[p] == '\t' || body[p] == '\"')) p++;
    if (p >= body.size()) return defVal;
    char* endp = nullptr;
    long long v = strtoll(body.c_str() + p, &endp, 10);
    return (endp != body.c_str() + p) ? (int64_t)v : defVal;
}

static double ExtractJsonDouble(const std::string& body, const std::string& key, double defVal = 0.0) {
    std::string pat = "\"" + key + "\"";
    size_t p = body.find(pat);
    if (p == std::string::npos) return defVal;
    p = body.find(':', p + pat.size());
    if (p == std::string::npos) return defVal;
    p++;
    while (p < body.size() && (body[p] == ' ' || body[p] == '\t' || body[p] == '\"')) p++;
    if (p >= body.size()) return defVal;
    char* endp = nullptr;
    double v = strtod(body.c_str() + p, &endp);
    return (endp != body.c_str() + p) ? v : defVal;
}

static bool ExtractJsonBool(const std::string& body, const std::string& key, bool defVal = false) {
    std::string pat = "\"" + key + "\"";
    size_t p = body.find(pat);
    if (p == std::string::npos) return defVal;
    p = body.find(':', p + pat.size());
    if (p == std::string::npos) return defVal;
    p++;
    while (p < body.size() && (body[p] == ' ' || body[p] == '\t')) p++;
    if (body.compare(p, 4, "true") == 0) return true;
    if (body.compare(p, 5, "false") == 0) return false;
    return defVal;
}

static std::string ExtractJsonArraySlice(const std::string& body, const std::string& key) {
    std::string pat = "\"" + key + "\"";
    size_t p = body.find(pat);
    if (p == std::string::npos) return "";
    p = body.find('[', p + pat.size());
    if (p == std::string::npos) return "";
    int depth = 0;
    size_t start = p;
    for (size_t i = p; i < body.size(); ++i) {
        if (body[i] == '[') depth++;
        else if (body[i] == ']') {
            depth--;
            if (depth == 0) return body.substr(start, i - start + 1);
        }
    }
    return "";
}

static std::vector<CustomEnchSpec> ParseEnchantsArray(const std::string& body) {
    std::vector<CustomEnchSpec> res;
    std::string arr = ExtractJsonArraySlice(body, "enchantments");
    if (arr.empty()) return res;
    size_t pos = 0;
    while ((pos = arr.find('{', pos)) != std::string::npos) {
        size_t end = arr.find('}', pos);
        if (end == std::string::npos) break;
        std::string obj = arr.substr(pos, end - pos + 1);
        CustomEnchSpec spec;
        spec.guid = ExtractJsonInt64(obj, "guid", 0);
        spec.qualityPct = (int32_t)ExtractJsonInt64(obj, "quality", 100);
        spec.exaltStacks = (int32_t)ExtractJsonInt64(obj, "exalt", 0);
        if (spec.guid != 0) res.push_back(spec);
        pos = end + 1;
    }
    return res;
}

static std::vector<int64_t> ParseGemsArray(const std::string& body) {
    std::vector<int64_t> res;
    std::string arr = ExtractJsonArraySlice(body, "gems");
    if (arr.size() < 2) return res;
    size_t i = 1;
    while (i < arr.size() - 1) {
        while (i < arr.size() - 1 && (arr[i] == ' ' || arr[i] == ',' || arr[i] == '\t' || arr[i] == '\"')) i++;
        if (i >= arr.size() - 1) break;
        char* endp = nullptr;
        long long v = strtoll(arr.c_str() + i, &endp, 10);
        if (endp != arr.c_str() + i) {
            res.push_back((int64_t)v);
            i = (size_t)(endp - arr.c_str());
        } else {
            i++;
        }
    }
    return res;
}

// ============================================================
// JSON Builders for HTTP Endpoints
// ============================================================
static std::string BuildBuildsJson() {
    EnsurePresetsReady();
    uint64_t hero = g_liveHero.load(std::memory_order_acquire);
    uint64_t lastTick = g_lastVerifiedTick.load(std::memory_order_acquire);
    bool inWorld = (hero != 0) && (GetTickCount64() - lastTick < 5000);

    BuildLoadout liveCopy;
    bool hasLive = false;
    std::vector<BuildLoadout> customCopy;
    std::vector<BuildLoadout> presetsCopy;
    {
        std::lock_guard<std::mutex> lk(g_buildsMutex);
        hasLive = g_liveBuildSnapValid && inWorld;
        if (hasLive) liveCopy = g_liveBuildSnap;
        customCopy = g_userBuilds;
        presetsCopy = g_cachedPresets;
    }

    std::string out;
    out.reserve(65536);
    {
        std::lock_guard<std::mutex> lk(g_catalogMutex);
        out += "{\"ok\":true,\"inWorld\":";
        out += (inWorld ? "true" : "false");
        out += ",\"live\":";
        out += (hasLive ? SerializeBuildJson(liveCopy, true) : "null");
        out += ",\"custom\":[";
        for (size_t i = 0; i < customCopy.size(); ++i) {
            if (i) out += ",";
            out += SerializeBuildJson(customCopy[i], true);
        }
        out += "],\"presets\":[";
        for (size_t i = 0; i < presetsCopy.size(); ++i) {
            if (i) out += ",";
            out += SerializeBuildJson(presetsCopy[i], true);
        }
        out += "],\"classTraits\":{";
        bool first = true;
        for (const auto& tr : g_classTraits) {
            if (!first) out += ",";
            first = false;
            out += "\"" + std::to_string((long long)tr.guid) + "\":{\"name\":\"" + JsonEscape(tr.nameZh) +
                   "\",\"desc\":\"" + JsonEscape(tr.descZh) + "\",\"cat\":" + std::to_string(tr.category) +
                   ",\"inDb\":" + (tr.inClassDb ? "true" : "false") + "}";
        }
        out += "},\"cerimCores\":{";
        first = true;
        for (const auto& cr : g_cerimCores) {
            if (!first) out += ",";
            first = false;
            out += "\"" + std::to_string((long long)cr.guid) + "\":{\"name\":\"" + JsonEscape(cr.nameZh) +
                   "\",\"desc\":\"" + JsonEscape(cr.descZh) + "\",\"cost\":" + std::to_string(cr.capacityCost) + "}";
        }
    }
    out += "}}";
    return out;
}

static std::string BuildPlagueLevelJson() {
    uint64_t hero = g_liveHero.load(std::memory_order_acquire);
    uint64_t lastTick = g_lastVerifiedTick.load(std::memory_order_acquire);
    bool inWorld = (hero != 0) && (GetTickCount64() - lastTick < 5000);
    PlagueStateSnapshot s;
    {
        std::lock_guard<std::mutex> lk(g_plagueSnapMutex);
        s = g_livePlagueSnap;
    }
    char buf[640];
    snprintf(buf, sizeof(buf),
        "{\"ok\":true,\"inWorld\":%s,\"valid\":%s,\"escalationActive\":%s,\"escalationLevel\":%d,\"pendingEscalationLevel\":%d,"
        "\"infectionLevel\":%d,\"maxInfectionLevel\":%d,"
        "\"currentExp\":%.1f,\"hasOutbreak\":%s,\"anyRunsActive\":%s,"
        "\"globalPlagueLevel\":%d,\"globalPlagueMin\":%d,\"globalPlagueMax\":%d}",
        inWorld ? "true" : "false",
        s.valid ? "true" : "false",
        s.escalationActive ? "true" : "false",
        s.escalationLevel, s.pendingEscalationLevel,
        s.infectionLevel, s.maxInfectionLevel,
        s.currentExp,
        s.hasOutbreak ? "true" : "false",
        s.anyRunsActive ? "true" : "false",
        s.globalPlagueLevel, s.globalPlagueMin, s.globalPlagueMax);
    return buf;
}

static std::string BuildRealmDifficultyJson() {
    uint64_t hero = g_liveHero.load(std::memory_order_acquire);
    uint64_t lastTick = g_lastVerifiedTick.load(std::memory_order_acquire);
    bool inWorld = (hero != 0) && (GetTickCount64() - lastTick < 5000);
    int32_t cur = g_liveRealmDifficulty.load(std::memory_order_acquire);
    int32_t canChg = g_liveCanChangeDifficulty.load(std::memory_order_acquire);
    std::string out = "{\"ok\":true,\"inWorld\":" + std::string(inWorld ? "true" : "false") +
                      ",\"current\":" + std::to_string(cur) +
                      ",\"canChange\":" + std::string(canChg == 1 ? "true" : "false") +
                      ",\"levels\":[";
    for (size_t i = 0; i < g_realmDifficultyLevels.size(); ++i) {
        if (i) out += ",";
        out += "{\"val\":" + std::to_string(g_realmDifficultyLevels[i].first) +
               ",\"name\":\"" + JsonEscape(g_realmDifficultyLevels[i].second) + "\"}";
    }
    out += "]}";
    return out;
}

static std::string BuildClassInsightJson() {
    uint64_t hero = g_liveHero.load(std::memory_order_acquire);
    uint64_t lastTick = g_lastVerifiedTick.load(std::memory_order_acquire);
    bool inWorld = (hero != 0) && (GetTickCount64() - lastTick < 5000);
    int32_t curCls = 0;
    std::unordered_map<int32_t, uint16_t> pts;
    {
        std::lock_guard<std::mutex> lk(g_classSnapshotMutex);
        curCls = g_liveCurrentClass;
        pts = g_liveClassPoints;
    }
    std::string out = "{\"ok\":true,\"inWorld\":" + std::string(inWorld ? "true" : "false") +
                      ",\"currentClass\":" + std::to_string(curCls) + ",\"points\":{";
    bool first = true;
    for (int i = 0; i < 24; ++i) {
        int32_t cid = ALL_24_CLASSES[i];
        if (!first) out += ",";
        first = false;
        auto it = pts.find(cid);
        uint16_t v = (it != pts.end()) ? it->second : 0;
        out += "\"" + std::to_string(cid) + "\":" + std::to_string((unsigned)v);
    }
    out += "}}";
    return out;
}

static std::string BuildStatusJson() {
    uint64_t hero = g_liveHero.load(std::memory_order_acquire);
    uint64_t lastTick = g_lastVerifiedTick.load(std::memory_order_acquire);
    bool inWorld = (hero != 0) && (GetTickCount64() - lastTick < 5000);
    size_t ic = 0, ec = 0;
    {
        std::lock_guard<std::mutex> lk(g_catalogMutex);
        ic = g_items.size();
        ec = g_enchants.size();
    }
    char buf[960];
    snprintf(buf, sizeof(buf),
        "{\"ready\":%s,\"inWorld\":%s,\"heroEntity\":\"%llu\",\"insightMultiplier\":%.1f,"
        "\"bossHpMultiplier\":%.2f,\"enemyHpMultiplier\":%.2f,\"summonedCount\":%d,"
        "\"itemCount\":%zu,\"enchantCount\":%zu,\"localizedDone\":%d,\"localizedTotal\":%d,"
        "\"hooks\":{\"assetLoop\":%s,\"simLoop\":%s,\"statMult\":%s,\"bossHud\":%s},"
        "\"version\":\"1.3.1\",\"repo\":\"Xavier1940/NoRestForTheWicked-InsightMod\"}",
        g_catalogScanned ? "true" : "false",
        inWorld ? "true" : "false",
        (unsigned long long)hero,
        g_multiplier,
        g_bossHpMultiplier.load(std::memory_order_relaxed),
        g_enemyHpMultiplier.load(std::memory_order_relaxed),
        g_liveSummonedCount.load(std::memory_order_acquire),
        ic, ec,
        g_localizedDone.load(), g_localizedTotal.load(),
        g_hookOkAssetLoop.load() ? "true" : "false",
        g_hookOkSimLoop.load() ? "true" : "false",
        g_hookOkStatMult.load() ? "true" : "false",
        g_hookOkBossHud.load() ? "true" : "false");
    return buf;
}

static std::string BuildBossesJson() {
    uint64_t hero = g_liveHero.load(std::memory_order_acquire);
    uint64_t lastTick = g_lastVerifiedTick.load(std::memory_order_acquire);
    bool inWorld = (hero != 0) && (GetTickCount64() - lastTick < 5000);
    double hpMult = g_bossHpMultiplier.load(std::memory_order_relaxed);
    double enemyHpMult = g_enemyHpMultiplier.load(std::memory_order_relaxed);
    std::vector<TrackedSummonedBoss> summonedCopy;
    {
        std::lock_guard<std::mutex> lk(g_summonedBossMutex);
        summonedCopy = g_summonedBosses;
    }
    std::lock_guard<std::mutex> lk(g_npcCatalogMutex);
    std::string out;
    out.reserve(g_spawnerNpcs.size() * 180 + 256);
    char hdr[256];
    snprintf(hdr, sizeof(hdr), "{\"ok\":true,\"inWorld\":%s,\"bossHpMultiplier\":%.2f,\"enemyHpMultiplier\":%.2f,\"summonedCount\":%zu,\"summoned\":[",
             inWorld ? "true" : "false", hpMult, enemyHpMult, summonedCopy.size());
    out += hdr;
    for (size_t i = 0; i < summonedCopy.size(); ++i) {
        if (i) out += ",";
        char eb[64];
        snprintf(eb, sizeof(eb), "%llu", (unsigned long long)summonedCopy[i].entity);
        out += "{\"entity\":\""; out += eb;
        out += "\",\"name\":\""; out += JsonEscape(summonedCopy[i].nameZh);
        out += "\",\"level\":" + std::to_string(summonedCopy[i].level) + "}";
    }
    out += "],\"npcs\":[";
    std::unordered_map<std::string, int32_t> nameCounts;
    for (const auto& r : g_spawnerNpcs) {
        std::string key = !r.nameZh.empty() ? r.nameZh : r.shortId;
        nameCounts[key]++;
    }
    std::unordered_map<std::string, int32_t> nameSeen;
    for (size_t i = 0; i < g_spawnerNpcs.size(); ++i) {
        const auto& r = g_spawnerNpcs[i];
        if (i) out += ",";
        std::string key = !r.nameZh.empty() ? r.nameZh : r.shortId;
        int32_t dupCnt = nameCounts[key];
        int32_t dupIdx = ++nameSeen[key];
        char num[64];
        snprintf(num, sizeof(num), "%lld", (long long)r.spawnerGuid);
        out += "{\"spawnerGuid\":\""; out += num;
        snprintf(num, sizeof(num), "%lld", (long long)r.npcGuid);
        out += "\",\"npcGuid\":\""; out += num;
        out += "\",\"id\":\""; out += JsonEscape(r.shortId);
        out += "\",\"name\":\""; out += JsonEscape(r.nameZh);
        if (!r.nameEn.empty()) {
            out += "\",\"enName\":\""; out += JsonEscape(r.nameEn);
        }
        out += "\",\"path\":\""; out += JsonEscape(!r.npcPath.empty() && r.npcPath[0] != '[' ? r.npcPath : (!r.spawnerPath.empty() && r.spawnerPath[0] != '[' ? r.spawnerPath : r.entityPath));
        if (!r.npcPath.empty()) {
            out += "\",\"npcPath\":\""; out += JsonEscape(r.npcPath);
        }
        if (!r.spawnerPath.empty()) {
            out += "\",\"spawnerPath\":\""; out += JsonEscape(r.spawnerPath);
        }
        if (!r.variantTag.empty()) {
            out += "\",\"variantTag\":\""; out += JsonEscape(r.variantTag);
        }
        if (!r.variantDesc.empty()) {
            out += "\",\"variantDesc\":\""; out += JsonEscape(r.variantDesc);
        }
        out += "\",\"dupCount\":" + std::to_string(dupCnt);
        out += ",\"dupIndex\":" + std::to_string(dupIdx);
        out += ",\"enemyType\":" + std::to_string(r.enemyType);
        out += ",\"enemyTypeName\":\"" + JsonEscape(r.enemyTypeName);
        out += "\",\"isBoss\":" + std::string(r.isBoss ? "true" : "false") + "}";
    }
    out += "]}";
    return out;
}

static std::string BuildCatalogJson() {
    std::lock_guard<std::mutex> lk(g_catalogMutex);
    std::string out;
    out.reserve(g_items.size() * 240 + 64);
    out += "{\"items\":[";
    for (size_t i = 0; i < g_items.size(); ++i) {
        const auto& it = g_items[i];
        if (i) out += ",";
        char num[64];
        snprintf(num, sizeof(num), "%lld", (long long)it.guid);
        out += "{\"guid\":\""; out += num;
        out += "\",\"id\":\""; out += JsonEscape(it.shortId);
        out += "\",\"cls\":\""; out += JsonEscape(it.className);
        out += "\",\"cat\":\""; out += it.category;
        out += "\",\"name\":\""; out += JsonEscape(it.nameZh);
        if (!it.nameEn.empty()) {
            out += "\",\"enName\":\""; out += JsonEscape(it.nameEn);
        }
        out += "\",\"desc\":\""; out += JsonEscape(it.descZh);
        out += "\",\"flavour\":\""; out += JsonEscape(it.flavourZh);
        out += "\",\"filter\":" + std::to_string(it.filterType);
        out += ",\"hand\":" + std::to_string(it.handType);
        out += ",\"wcls\":" + std::to_string(it.weaponClass);
        out += ",\"dmg\":" + std::to_string(it.damageSchool);
        out += ",\"ccls\":" + std::to_string(it.characterClass);
        out += ",\"armor\":" + std::to_string(it.armorType);
        if (it.armorMat > 0) out += ",\"armorMat\":" + std::to_string(it.armorMat);
        out += ",\"dropLvl\":" + std::to_string(it.dropLevel);
        out += ",\"maxStack\":" + std::to_string(it.maxStack);
        out += ",\"val\":" + std::to_string(it.baseValue);
        out += ",\"equip\":" + std::string(it.isEquippable ? "true" : "false");
        out += ",\"uniq\":" + std::string(it.isUnique ? "true" : "false");
        out += ",\"uniqRar\":" + std::to_string(it.uniqueRarity);
        out += ",\"maxUpg\":" + std::to_string(it.maxUpgradeLevel);
        out += ",\"eType\":" + std::to_string(it.enchantableItemType);
        snprintf(num, sizeof(num), "%lld", (long long)it.enchantableClassBit);
        out += ",\"eCls\":\""; out += num; out += "\"";
        if (!it.gemSlotEnchants.empty()) {
            out += ",\"gemFam\":" + std::to_string(it.gemFamily);
            out += ",\"gemLvl\":" + std::to_string(it.gemLevel);
            out += ",\"gemSlots\":{";
            for (size_t g = 0; g < it.gemSlotEnchants.size(); ++g) {
                if (g) out += ",";
                snprintf(num, sizeof(num), "%lld", (long long)it.gemSlotEnchants[g].second);
                out += "\"" + std::to_string(it.gemSlotEnchants[g].first) + "\":\"" + num + "\"";
            }
            out += "}";
            if (!it.gemSlotDescs.empty()) {
                out += ",\"gemSlotDescs\":{";
                for (size_t g = 0; g < it.gemSlotDescs.size(); ++g) {
                    if (g) out += ",";
                    out += "\"" + std::to_string(it.gemSlotDescs[g].first) + "\":\"" + JsonEscape(it.gemSlotDescs[g].second) + "\"";
                }
                out += "}";
            }
        }
        if (!it.uniqueEnchants.empty()) {
            out += ",\"uEnch\":[";
            for (size_t u = 0; u < it.uniqueEnchants.size(); ++u) {
                if (u) out += ",";
                snprintf(num, sizeof(num), "%lld", (long long)it.uniqueEnchants[u]);
                out += "\""; out += num; out += "\"";
            }
            out += "]";
        }
        if (!it.setModifierGuids.empty()) {
            out += ",\"setMods\":[";
            for (size_t sm = 0; sm < it.setModifierGuids.size(); ++sm) {
                if (sm) out += ",";
                snprintf(num, sizeof(num), "%lld", (long long)it.setModifierGuids[sm]);
                out += "\""; out += num; out += "\"";
            }
            out += "]";
        }
        if (it.className == "HeroRuneData") {
            out += ",\"cerim\":" + std::string(it.isCerimRune ? "true" : "false");
        }
        out += "}";
    }
    out += "],\"setModMap\":{";
    bool firstSm = true;
    for (const auto& kv : g_setModifiers) {
        if (!firstSm) out += ",";
        firstSm = false;
        const auto& sm = kv.second;
        char num[64];
        snprintf(num, sizeof(num), "%lld", (long long)kv.first);
        std::string stName;
        auto sit = g_statTypeNames.find(sm.statType);
        if (sit != g_statTypeNames.end()) stName = sit->second;
        char vbuf[64];
        snprintf(vbuf, sizeof(vbuf), "%.4f", sm.baseVal);
        out += "\""; out += num; out += "\":{\"name\":\""; out += JsonEscape(sm.nameZh);
        out += "\",\"desc\":\""; out += JsonEscape(!sm.descResolved.empty() ? sm.descResolved : sm.descZh);
        out += "\",\"statType\":" + std::to_string(sm.statType);
        out += ",\"statName\":\"" + JsonEscape(stName);
        out += "\",\"modType\":" + std::to_string(sm.modType);
        out += ",\"hasVal\":" + std::string(sm.hasVal ? "true" : "false");
        out += ",\"val\":" + std::string(vbuf) + "}";
    }
    out += "},\"classes\":[";
    for (size_t c = 0; c < g_classFactions.size(); ++c) {
        if (c) out += ",";
        out += "{\"id\":" + std::to_string(g_classFactions[c].classId) + ",\"faction\":" + std::to_string(g_classFactions[c].factionId) + "}";
    }
    out += "]}";
    return out;
}

static std::string BuildModifiersJson() {
    std::lock_guard<std::mutex> lk(g_catalogMutex);
    std::string out;
    out.reserve(g_enchants.size() * 260 + g_gemFusions.size() * 220 + 1024);
    out += "{\"enchantments\":[";
    for (size_t i = 0; i < g_enchants.size(); ++i) {
        const auto& er = g_enchants[i];
        if (i) out += ",";
        char num[64];
        snprintf(num, sizeof(num), "%lld", (long long)er.guid);
        out += "{\"guid\":\""; out += num;
        out += "\",\"id\":\""; out += JsonEscape(er.shortId);
        out += "\",\"name\":\""; out += JsonEscape(er.nameZh);
        out += "\",\"desc\":\""; out += JsonEscape(er.descZh);
        if (!er.descEn.empty() && er.descEn != er.descZh) {
            out += "\",\"enDesc\":\""; out += JsonEscape(er.descEn);
        }
        if (!er.descRange.empty()) {
            out += "\",\"descRange\":\""; out += JsonEscape(er.descRange);
        }
        if (!er.descL0.empty()) {
            out += "\",\"descL0\":\""; out += JsonEscape(er.descL0);
        }
        if (!er.descL5.empty()) {
            out += "\",\"descL5\":\""; out += JsonEscape(er.descL5);
        }
        if (!er.descL10.empty() && er.descL10 != er.descL0) {
            out += "\",\"descL10\":\""; out += JsonEscape(er.descL10);
        }
        if (!er.descL10E3.empty()) {
            out += "\",\"descL10E3\":\""; out += JsonEscape(er.descL10E3);
        }
        out += "\",\"dropLvl\":" + std::to_string(er.dropLevel);
        out += ",\"itemMask\":" + std::to_string(er.itemTypeMask);
        snprintf(num, sizeof(num), "%lld", (long long)er.classTypeMask);
        out += ",\"clsMask\":\""; out += num;
        out += "\",\"grp\":" + std::to_string(er.groupType);
        out += ",\"type\":" + std::to_string(er.enchType);
        out += ",\"dbl2h\":" + std::string(er.twoHandedDouble ? "true" : "false");
        bool canQ = (!er.descL10.empty() && er.descL10 != er.descL0) ||
                    (er.hasRange && std::abs(er.valMax - er.valMin) > 1e-4);
        bool canEx = (er.enchType != 2) &&
                     (er.hasExaltCheck ? (er.isExaltable && !er.descL10E3.empty()) : !er.descL10E3.empty());
        out += ",\"canQ\":" + std::string(canQ ? "true" : "false");
        out += ",\"canEx\":" + std::string(canEx ? "true" : "false");
        if (er.hasExaltCheck) {
            out += ",\"exOk\":" + std::string(er.isExaltable ? "true" : "false");
        }
        if (er.hasRange) {
            char vbuf[96];
            snprintf(vbuf, sizeof(vbuf), ",\"mt\":%d,\"vmin\":%.4f,\"vmax\":%.4f", er.statModType, er.valMin, er.valMax);
            out += vbuf;
        }
        out += "}";
    }
    char exBuf[128];
    snprintf(exBuf, sizeof(exBuf), "],\"exaltBonus\":[%.4f,%.4f,%.4f,%.4f],\"gemFamilies\":{",
             g_exaltPowerBonusLfp[0] / 65536.0,
             g_exaltPowerBonusLfp[1] / 65536.0,
             g_exaltPowerBonusLfp[2] / 65536.0,
             g_exaltPowerBonusLfp[3] / 65536.0);
    out += exBuf;
    bool firstFam = true;
    for (const auto& kv : g_gemFamilyNames) {
        if (!firstFam) out += ",";
        firstFam = false;
        out += "\"" + std::to_string(kv.first) + "\":\"" + JsonEscape(kv.second) + "\"";
    }
    out += "},\"gemFusions\":[";
    for (size_t i = 0; i < g_gemFusions.size(); ++i) {
        const auto& gf = g_gemFusions[i];
        if (i) out += ",";
        char num[64];
        snprintf(num, sizeof(num), "%lld", (long long)gf.modGuid);
        out += "{\"famA\":" + std::to_string(gf.familyA);
        out += ",\"famB\":" + std::to_string(gf.familyB);
        out += ",\"modGuid\":\""; out += num;
        out += "\",\"level\":" + std::to_string(gf.fusionLevel);
        out += ",\"name\":\""; out += JsonEscape(gf.nameZh);
        out += "\",\"desc\":\""; out += JsonEscape(gf.descZh);
        if (!gf.descEn.empty() && gf.descEn != gf.descZh) {
            out += "\",\"enDesc\":\""; out += JsonEscape(gf.descEn);
        }
        if (!gf.descRange.empty()) {
            out += "\",\"descRange\":\""; out += JsonEscape(gf.descRange);
        }
        if (!gf.descL0.empty()) {
            out += "\",\"descL0\":\""; out += JsonEscape(gf.descL0);
        }
        if (!gf.descL5.empty()) {
            out += "\",\"descL5\":\""; out += JsonEscape(gf.descL5);
        }
        if (!gf.descL10.empty() && gf.descL10 != gf.descL0) {
            out += "\",\"descL10\":\""; out += JsonEscape(gf.descL10);
        }
        out += "\"}";
    }
    out += "]}";
    return out;
}

// ============================================================
// Local HTTP Server (127.0.0.1:19835)
// ============================================================
static void SendHttpResponse(SOCKET sock, int code, const char* contentType, const std::string& body) {
    char header[512];
    const char* statusText = "Bad Request";
    if (code == 200) statusText = "OK";
    else if (code == 403) statusText = "Forbidden";
    else if (code == 404) statusText = "Not Found";
    else if (code == 413) statusText = "Payload Too Large";
    int hlen = snprintf(header, sizeof(header),
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %zu\r\n"
        "X-Content-Type-Options: nosniff\r\n"
        "Cache-Control: no-cache\r\n"
        "Connection: close\r\n\r\n",
        code, statusText, contentType, body.size());
    send(sock, header, hlen, 0);
    size_t sent = 0;
    while (sent < body.size()) {
        int n = send(sock, body.data() + sent, (int)std::min<size_t>(body.size() - sent, 65536), 0);
        if (n <= 0) break;
        sent += (size_t)n;
    }
}

static std::string ToLowerAscii(const std::string& s) {
    std::string out = s;
    for (char& ch : out) {
        if (ch >= 'A' && ch <= 'Z') ch = (char)(ch - 'A' + 'a');
    }
    return out;
}

static std::string GetHttpHeaderCI(const std::string& rawHeaders, const char* targetName) {
    std::string want = ToLowerAscii(targetName);
    size_t pos = 0;
    // Skip request line
    size_t firstCrlf = rawHeaders.find("\r\n");
    if (firstCrlf == std::string::npos) return "";
    pos = firstCrlf + 2;
    while (pos < rawHeaders.size()) {
        size_t eol = rawHeaders.find("\r\n", pos);
        size_t lineEnd = (eol == std::string::npos) ? rawHeaders.size() : eol;
        size_t colon = rawHeaders.find(':', pos);
        if (colon != std::string::npos && colon < lineEnd) {
            std::string key = ToLowerAscii(rawHeaders.substr(pos, colon - pos));
            if (key == want) {
                size_t valStart = colon + 1;
                while (valStart < lineEnd && (rawHeaders[valStart] == ' ' || rawHeaders[valStart] == '\t')) valStart++;
                size_t valEnd = lineEnd;
                while (valEnd > valStart && (rawHeaders[valEnd - 1] == ' ' || rawHeaders[valEnd - 1] == '\t')) valEnd--;
                return rawHeaders.substr(valStart, valEnd - valStart);
            }
        }
        if (eol == std::string::npos) break;
        pos = eol + 2;
    }
    return "";
}

static std::string GenerateSessionToken() {
    std::random_device rd;
    LARGE_INTEGER qpc = {};
    QueryPerformanceCounter(&qpc);
    uint64_t s1 = ((uint64_t)rd() << 32) ^ (uint64_t)rd() ^ (uint64_t)qpc.QuadPart ^ ((uint64_t)GetCurrentProcessId() << 16);
    uint64_t s2 = ((uint64_t)rd() << 32) ^ (uint64_t)rd() ^ (uint64_t)GetTickCount64() ^ ((uint64_t)GetCurrentThreadId() << 8);
    std::mt19937_64 rng(s1 ^ (s2 * 0x9E3779B97F4A7C15ULL));
    uint64_t a = rng(), b = rng();
    char hex[33];
    snprintf(hex, sizeof(hex), "%016llx%016llx", (unsigned long long)a, (unsigned long long)b);
    return std::string(hex);
}

static std::string ReadFileAll(const char* path) {
    FILE* f = fopen(path, "rb");
    if (!f) return "";
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    if (sz <= 0 || sz > 16 * 1024 * 1024) { fclose(f); return ""; }
    fseek(f, 0, SEEK_SET);
    std::string out((size_t)sz, '\0');
    fread(&out[0], 1, (size_t)sz, f);
    fclose(f);
    return out;
}

static void HandleHttpClient(SOCKET sock) {
    DWORD timeout = 3000;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeout, sizeof(timeout));

    static constexpr size_t MAX_HTTP_BODY = 256 * 1024;
    std::string req;
    char buf[4096];
    size_t headerEnd = std::string::npos;
    size_t contentLen = 0;
    while (req.size() < MAX_HTTP_BODY + 16384) {
        int n = recv(sock, buf, sizeof(buf), 0);
        if (n <= 0) break;
        req.append(buf, n);
        if (headerEnd == std::string::npos) {
            headerEnd = req.find("\r\n\r\n");
            if (headerEnd != std::string::npos) {
                std::string hdr = req.substr(0, headerEnd);
                std::string clStr = GetHttpHeaderCI(hdr, "Content-Length");
                if (!clStr.empty()) {
                    contentLen = (size_t)strtoull(clStr.c_str(), nullptr, 10);
                    if (contentLen > MAX_HTTP_BODY) {
                        SendHttpResponse(sock, 413, "application/json; charset=utf-8", "{\"ok\":false,\"message\":\"Payload too large\"}");
                        closesocket(sock);
                        return;
                    }
                }
            }
        }
        if (headerEnd != std::string::npos && req.size() >= headerEnd + 4 + contentLen) break;
    }
    if (headerEnd == std::string::npos) { closesocket(sock); return; }

    std::string rawHeaders = req.substr(0, headerEnd);
    std::string firstLine = req.substr(0, req.find("\r\n"));
    size_t sp1 = firstLine.find(' ');
    size_t sp2 = (sp1 != std::string::npos) ? firstLine.find(' ', sp1 + 1) : std::string::npos;
    if (sp1 == std::string::npos || sp2 == std::string::npos) { closesocket(sock); return; }

    std::string method = firstLine.substr(0, sp1);
    std::string fullPath = firstLine.substr(sp1 + 1, sp2 - sp1 - 1);
    std::string body = req.substr(headerEnd + 4);

    // P0-1 Security: Validate Host header (blocks DNS rebinding)
    std::string hostHdr = ToLowerAscii(GetHttpHeaderCI(rawHeaders, "Host"));
    char expectedHostIp[64], expectedHostLocal[64];
    snprintf(expectedHostIp, sizeof(expectedHostIp), "127.0.0.1:%d", TRAINER_HTTP_PORT);
    snprintf(expectedHostLocal, sizeof(expectedHostLocal), "localhost:%d", TRAINER_HTTP_PORT);
    if (hostHdr != expectedHostIp && hostHdr != expectedHostLocal) {
        SendHttpResponse(sock, 403, "application/json; charset=utf-8", "{\"ok\":false,\"message\":\"Forbidden host\"}");
        closesocket(sock);
        return;
    }

    // Disallow cross-origin CORS preflight
    if (method == "OPTIONS") {
        SendHttpResponse(sock, 403, "text/plain", "Forbidden");
        closesocket(sock);
        return;
    }

    // P0-1 Security: Protect all state-mutating POST requests against arbitrary web pages / CSRF
    if (method == "POST") {
        std::string originHdr = ToLowerAscii(GetHttpHeaderCI(rawHeaders, "Origin"));
        std::string allowedOrigIp = std::string("http://") + expectedHostIp;
        std::string allowedOrigLocal = std::string("http://") + expectedHostLocal;
        if (!originHdr.empty() && originHdr != allowedOrigIp && originHdr != allowedOrigLocal) {
            SendHttpResponse(sock, 403, "application/json; charset=utf-8", "{\"ok\":false,\"message\":\"Cross-origin request blocked\"}");
            closesocket(sock);
            return;
        }
        std::string fetchSite = ToLowerAscii(GetHttpHeaderCI(rawHeaders, "Sec-Fetch-Site"));
        if (!fetchSite.empty() && fetchSite != "same-origin" && fetchSite != "none") {
            SendHttpResponse(sock, 403, "application/json; charset=utf-8", "{\"ok\":false,\"message\":\"Cross-site request blocked\"}");
            closesocket(sock);
            return;
        }
        std::string tokHdr = GetHttpHeaderCI(rawHeaders, "X-Wicked-Token");
        bool isNativeOverlayState = (fullPath == "/api/overlay-state" && originHdr.empty() && GetHttpHeaderCI(rawHeaders, "X-Wicked-Overlay") == "1");
        if (!isNativeOverlayState && (g_httpToken.empty() || tokHdr != g_httpToken)) {
            SendHttpResponse(sock, 403, "application/json; charset=utf-8", "{\"ok\":false,\"message\":\"Invalid session token\"}");
            closesocket(sock);
            return;
        }
    }

    if (method == "GET" && (fullPath == "/" || fullPath == "/index.html")) {
        std::string html = ReadFileAll(g_uiHtmlPath);
        if (html.empty()) {
            SendHttpResponse(sock, 404, "text/plain; charset=utf-8", "WickedTrainerUI.html not found in game folder.");
        } else {
            const std::string marker = "<meta name=\"wicked-token\" content=\"\">";
            size_t mpos = html.find(marker);
            if (mpos != std::string::npos && !g_httpToken.empty()) {
                html.replace(mpos, marker.size(), "<meta name=\"wicked-token\" content=\"" + g_httpToken + "\">");
            }
            SendHttpResponse(sock, 200, "text/html; charset=utf-8", html);
        }
    } else if (method == "GET" && fullPath == "/api/status") {
        SendHttpResponse(sock, 200, "application/json; charset=utf-8", BuildStatusJson());
    } else if (method == "GET" && fullPath == "/api/catalog") {
        SendHttpResponse(sock, 200, "application/json; charset=utf-8", BuildCatalogJson());
    } else if (method == "GET" && fullPath == "/api/modifiers") {
        SendHttpResponse(sock, 200, "application/json; charset=utf-8", BuildModifiersJson());
    } else if (method == "GET" && fullPath == "/api/inventory") {
        InventorySnapshotJob job;
        {
            std::unique_lock<std::mutex> lk(g_invSnapMutex);
            g_invSnapQueue.push_back(&job);
            g_invSnapCv.wait_for(lk, std::chrono::milliseconds(2500), [&] { return job.done; });
            if (!job.done) {
                g_invSnapQueue.erase(std::remove(g_invSnapQueue.begin(), g_invSnapQueue.end(), &job), g_invSnapQueue.end());
                job.json = "{\"ok\":false,\"inWorld\":false,\"equipped\":[],\"bag\":[],\"message\":\"等待游戏模拟帧超时，请确认已进入游戏世界\"}";
            }
        }
        SendHttpResponse(sock, 200, "application/json; charset=utf-8", job.json);
    } else if (method == "GET" && fullPath.rfind("/api/item-stats?", 0) == 0) {
        int64_t guid = 0;
        int32_t lvl = 0;
        size_t gp = fullPath.find("guid=");
        if (gp != std::string::npos) guid = strtoll(fullPath.c_str() + gp + 5, nullptr, 10);
        size_t lp = fullPath.find("level=");
        if (lp != std::string::npos) lvl = (int32_t)strtol(fullPath.c_str() + lp + 6, nullptr, 10);

        StatQueryJob job;
        job.itemGuid = guid;
        job.upgradeLevel = lvl;
        {
            std::unique_lock<std::mutex> lk(g_statJobMutex);
            g_pendingStatJob = &job;
            g_statJobCv.wait_for(lk, std::chrono::milliseconds(1500), [&] { return job.done; });
            if (!job.done && g_pendingStatJob == &job) g_pendingStatJob = nullptr;
        }
        SendHttpResponse(sock, 200, "application/json; charset=utf-8", job.done ? job.jsonResult : "{\"ok\":false,\"stats\":[]}");
    } else if (method == "POST" && fullPath == "/api/spawn") {
        SpawnJob job;
        job.itemGuid = ExtractJsonInt64(body, "guid", 0);
        job.count = (int32_t)ExtractJsonInt64(body, "count", 1);
        std::string m = ExtractJsonString(body, "mode");
        job.mode = (m == "inventory") ? "inventory" : "drop";
        job.customize = ExtractJsonBool(body, "customize", false);
        job.upgradeLevel = (int32_t)ExtractJsonInt64(body, "upgradeLevel", 0);
        job.rarity = (int32_t)ExtractJsonInt64(body, "rarity", 0);
        job.traitGuid = ExtractJsonInt64(body, "traitGuid", 0);
        job.gemSlotCount = (int32_t)ExtractJsonInt64(body, "gemSlotCount", 0);
        job.fusionLinks = (int32_t)ExtractJsonInt64(body, "fusionLinks", -1);
        job.enchants = ParseEnchantsArray(body);
        job.gems = ParseGemsArray(body);
        job.weaponRunes = ParseInt64ArraySafe(body, "weaponRunes");

        if (job.itemGuid == 0) {
            SendHttpResponse(sock, 400, "application/json; charset=utf-8", "{\"ok\":false,\"message\":\"无效的物品 GUID\"}");
        } else {
            {
                std::unique_lock<std::mutex> lk(g_spawnMutex);
                g_spawnQueue.push_back(&job);
                g_spawnCv.wait_for(lk, std::chrono::milliseconds(3000), [&] { return job.done; });
                if (!job.done) {
                    g_spawnQueue.erase(std::remove(g_spawnQueue.begin(), g_spawnQueue.end(), &job), g_spawnQueue.end());
                    job.ok = false;
                    job.message = "等待游戏模拟帧超时，请确认已进入世界（未在主菜单）";
                }
            }
            char resp[512];
            snprintf(resp, sizeof(resp), "{\"ok\":%s,\"message\":\"%s\",\"itemRef\":\"%llu\",\"pickupRef\":\"%llu\"}",
                     job.ok ? "true" : "false",
                     JsonEscape(job.message).c_str(),
                     (unsigned long long)job.itemRef,
                     (unsigned long long)job.pickupRef);
            SendHttpResponse(sock, 200, "application/json; charset=utf-8", resp);
        }
    } else if (method == "GET" && fullPath == "/api/bosses") {
        SendHttpResponse(sock, 200, "application/json; charset=utf-8", BuildBossesJson());
    } else if (method == "POST" && fullPath == "/api/summon-boss") {
        SummonNpcJob job;
        job.spawnerGuid = ExtractJsonInt64(body, "spawnerGuid", 0);
        job.level = (int32_t)ExtractJsonInt64(body, "level", 21);
        job.count = (int32_t)ExtractJsonInt64(body, "count", 1);
        if (job.spawnerGuid == 0) {
            SendHttpResponse(sock, 400, "application/json; charset=utf-8", "{\"ok\":false,\"message\":\"缺少 spawnerGuid\"}");
        } else {
            {
                std::unique_lock<std::mutex> lk(g_summonNpcMutex);
                g_summonNpcQueue.push_back(&job);
                g_summonNpcCv.wait_for(lk, std::chrono::milliseconds(3000), [&] { return job.done; });
                if (!job.done) {
                    g_summonNpcQueue.erase(std::remove(g_summonNpcQueue.begin(), g_summonNpcQueue.end(), &job), g_summonNpcQueue.end());
                    job.ok = false;
                    job.message = "等待游戏模拟帧超时，请确认已进入世界（未在主菜单）";
                }
            }
            char resp[512];
            snprintf(resp, sizeof(resp), "{\"ok\":%s,\"message\":\"%s\",\"spawned\":%zu,\"summonedCount\":%d}",
                     job.ok ? "true" : "false",
                     JsonEscape(job.message).c_str(),
                     job.spawnedEntities.size(),
                     g_liveSummonedCount.load(std::memory_order_acquire));
            SendHttpResponse(sock, 200, "application/json; charset=utf-8", resp);
        }
    } else if (method == "POST" && fullPath == "/api/clear-bosses") {
        ClearBossesJob job;
        std::string entStr = ExtractJsonString(body, "entity");
        if (!entStr.empty()) {
            job.targetEntity = strtoull(entStr.c_str(), nullptr, 10);
        }
        {
            std::unique_lock<std::mutex> lk(g_clearBossMutex);
            g_clearBossQueue.push_back(&job);
            g_clearBossCv.wait_for(lk, std::chrono::milliseconds(3000), [&] { return job.done; });
            if (!job.done) {
                g_clearBossQueue.erase(std::remove(g_clearBossQueue.begin(), g_clearBossQueue.end(), &job), g_clearBossQueue.end());
                job.ok = false;
                job.message = "等待游戏模拟帧超时，请确认已进入世界（未在主菜单）";
            }
        }
        char resp[512];
        snprintf(resp, sizeof(resp), "{\"ok\":%s,\"message\":\"%s\",\"cleared\":%d,\"remaining\":%d}",
                 job.ok ? "true" : "false",
                 JsonEscape(job.message).c_str(),
                 job.clearedCount,
                 job.remainingCount);
        SendHttpResponse(sock, 200, "application/json; charset=utf-8", resp);
    } else if (method == "GET" && fullPath == "/api/boss-hp-multiplier") {
        char resp[128];
        snprintf(resp, sizeof(resp), "{\"ok\":true,\"multiplier\":%.2f}", g_bossHpMultiplier.load(std::memory_order_relaxed));
        SendHttpResponse(sock, 200, "application/json; charset=utf-8", resp);
    } else if (method == "POST" && fullPath == "/api/boss-hp-multiplier") {
        double mult = ExtractJsonDouble(body, "multiplier", -1.0);
        if (mult < 0.1 || mult > 100.0) {
            SendHttpResponse(sock, 400, "application/json; charset=utf-8", "{\"ok\":false,\"message\":\"血量倍率范围需在 0.1x ~ 100x 之间\"}");
        } else {
            uint64_t hero = g_liveHero.load(std::memory_order_acquire);
            uint64_t lastTick = g_lastVerifiedTick.load(std::memory_order_acquire);
            bool inWorld = (hero != 0) && (GetTickCount64() - lastTick < 5000);
            if (!inWorld) {
                g_bossHpMultiplier.store(mult, std::memory_order_release);
                SaveConfig();
                char resp[256];
                snprintf(resp, sizeof(resp), "{\"ok\":true,\"multiplier\":%.2f,\"updated\":0,\"message\":\"Boss 血量倍率已设为 %.2gx（进入世界后自动生效）\"}", mult, mult);
                SendHttpResponse(sock, 200, "application/json; charset=utf-8", resp);
            } else {
                BossHpRefreshJob job;
                job.newMultiplier = mult;
                {
                    std::unique_lock<std::mutex> lk(g_bossHpRefreshMutex);
                    g_bossHpRefreshQueue.push_back(&job);
                    g_bossHpRefreshCv.wait_for(lk, std::chrono::milliseconds(3000), [&] { return job.done; });
                    if (!job.done) {
                        g_bossHpRefreshQueue.erase(std::remove(g_bossHpRefreshQueue.begin(), g_bossHpRefreshQueue.end(), &job), g_bossHpRefreshQueue.end());
                        g_bossHpMultiplier.store(mult, std::memory_order_release);
                        SaveConfig();
                        job.ok = true;
                        char mbuf[32];
                        snprintf(mbuf, sizeof(mbuf), "%.2gx", mult);
                        job.message = std::string("Boss 血量倍率已设为 ") + mbuf;
                    }
                }
                char resp[512];
                snprintf(resp, sizeof(resp), "{\"ok\":%s,\"multiplier\":%.2f,\"updated\":%d,\"message\":\"%s\"}",
                         job.ok ? "true" : "false",
                         g_bossHpMultiplier.load(std::memory_order_relaxed),
                         job.updatedCount,
                         JsonEscape(job.message).c_str());
                SendHttpResponse(sock, 200, "application/json; charset=utf-8", resp);
            }
        }
    } else if (method == "GET" && fullPath == "/api/enemy-hp-multiplier") {
        char resp[128];
        snprintf(resp, sizeof(resp), "{\"ok\":true,\"multiplier\":%.2f}", g_enemyHpMultiplier.load(std::memory_order_relaxed));
        SendHttpResponse(sock, 200, "application/json; charset=utf-8", resp);
    } else if (method == "POST" && fullPath == "/api/enemy-hp-multiplier") {
        double mult = ExtractJsonDouble(body, "multiplier", -1.0);
        if (mult < 0.1 || mult > 100.0) {
            SendHttpResponse(sock, 400, "application/json; charset=utf-8", "{\"ok\":false,\"message\":\"血量倍率范围需在 0.1x ~ 100x 之间\"}");
        } else {
            uint64_t hero = g_liveHero.load(std::memory_order_acquire);
            uint64_t lastTick = g_lastVerifiedTick.load(std::memory_order_acquire);
            bool inWorld = (hero != 0) && (GetTickCount64() - lastTick < 5000);
            if (!inWorld) {
                g_enemyHpMultiplier.store(mult, std::memory_order_release);
                SaveConfig();
                char resp[256];
                snprintf(resp, sizeof(resp), "{\"ok\":true,\"multiplier\":%.2f,\"updated\":0,\"message\":\"全游戏普通敌人血量倍率已设为 %.2gx（进入世界后自动生效）\"}", mult, mult);
                SendHttpResponse(sock, 200, "application/json; charset=utf-8", resp);
            } else {
                BossHpRefreshJob job;
                job.newMultiplier = mult;
                job.isEnemyScope = true;
                {
                    std::unique_lock<std::mutex> lk(g_bossHpRefreshMutex);
                    g_bossHpRefreshQueue.push_back(&job);
                    g_bossHpRefreshCv.wait_for(lk, std::chrono::milliseconds(3000), [&] { return job.done; });
                    if (!job.done) {
                        g_bossHpRefreshQueue.erase(std::remove(g_bossHpRefreshQueue.begin(), g_bossHpRefreshQueue.end(), &job), g_bossHpRefreshQueue.end());
                        g_enemyHpMultiplier.store(mult, std::memory_order_release);
                        SaveConfig();
                        job.ok = true;
                        char mbuf[32];
                        snprintf(mbuf, sizeof(mbuf), "%.2gx", mult);
                        job.message = std::string("全游戏普通敌人血量倍率已设为 ") + mbuf;
                    }
                }
                char resp[512];
                snprintf(resp, sizeof(resp), "{\"ok\":%s,\"multiplier\":%.2f,\"updated\":%d,\"message\":\"%s\"}",
                         job.ok ? "true" : "false",
                         g_enemyHpMultiplier.load(std::memory_order_relaxed),
                         job.updatedCount,
                         JsonEscape(job.message).c_str());
                SendHttpResponse(sock, 200, "application/json; charset=utf-8", resp);
            }
        }
    } else if (method == "GET" && fullPath == "/api/plague-level") {
        SendHttpResponse(sock, 200, "application/json; charset=utf-8", BuildPlagueLevelJson());
    } else if (method == "POST" && fullPath == "/api/plague-level") {
        PlagueLevelJob job;
        job.setEscalationLevel = (int32_t)ExtractJsonInt64(body, "escalationLevel", -1);
        job.setInfectionLevel = (int32_t)ExtractJsonInt64(body, "infectionLevel", -1);
        job.setGlobalLevel = (int32_t)ExtractJsonInt64(body, "globalPlagueLevel", -1);
        if (job.setEscalationLevel < 0 && job.setInfectionLevel < 0 && job.setGlobalLevel < 0) {
            SendHttpResponse(sock, 400, "application/json; charset=utf-8", "{\"ok\":false,\"message\":\"请提供 escalationLevel、infectionLevel 或 globalPlagueLevel\"}");
        } else {
            {
                std::unique_lock<std::mutex> lk(g_plagueJobMutex);
                g_plagueJobQueue.push_back(&job);
                g_plagueJobCv.wait_for(lk, std::chrono::milliseconds(3000), [&] { return job.done; });
                if (!job.done) {
                    g_plagueJobQueue.erase(std::remove(g_plagueJobQueue.begin(), g_plagueJobQueue.end(), &job), g_plagueJobQueue.end());
                    job.ok = false;
                    job.message = "等待游戏模拟帧超时，请确认已进入世界（未在主菜单）";
                }
            }
            std::string snap = BuildPlagueLevelJson();
            std::string resp = "{\"ok\":" + std::string(job.ok ? "true" : "false") +
                               ",\"message\":\"" + JsonEscape(job.message) +
                               "\",\"state\":" + snap + "}";
            SendHttpResponse(sock, 200, "application/json; charset=utf-8", resp);
        }
    } else if (method == "GET" && fullPath == "/api/realm-difficulty") {
        SendHttpResponse(sock, 200, "application/json; charset=utf-8", BuildRealmDifficultyJson());
    } else if (method == "POST" && fullPath == "/api/realm-difficulty") {
        RealmDifficultyJob job;
        job.targetLevel = (int32_t)ExtractJsonInt64(body, "level", -1);
        if (job.targetLevel < 0) {
            SendHttpResponse(sock, 400, "application/json; charset=utf-8", "{\"ok\":false,\"message\":\"缺少难度档位 level\"}");
        } else {
            {
                std::unique_lock<std::mutex> lk(g_realmDiffMutex);
                g_realmDiffQueue.push_back(&job);
                g_realmDiffCv.wait_for(lk, std::chrono::milliseconds(3000), [&] { return job.done; });
                if (!job.done) {
                    g_realmDiffQueue.erase(std::remove(g_realmDiffQueue.begin(), g_realmDiffQueue.end(), &job), g_realmDiffQueue.end());
                    job.ok = false;
                    job.message = "等待游戏模拟帧超时，请确认已进入国度";
                }
            }
            std::string snap = BuildRealmDifficultyJson();
            std::string resp = "{\"ok\":" + std::string(job.ok ? "true" : "false") +
                               ",\"message\":\"" + JsonEscape(job.message) +
                               "\",\"state\":" + snap + "}";
            SendHttpResponse(sock, 200, "application/json; charset=utf-8", resp);
        }
    } else if (method == "GET" && fullPath == "/api/class-insight") {
        SendHttpResponse(sock, 200, "application/json; charset=utf-8", BuildClassInsightJson());
    } else if (method == "POST" && fullPath == "/api/class-insight") {
        ClassInsightJob job;
        job.classId = (int32_t)ExtractJsonInt64(body, "classId", 0);
        job.amount = (int32_t)ExtractJsonInt64(body, "amount", 0);
        if (job.amount <= 0) {
            SendHttpResponse(sock, 400, "application/json; charset=utf-8", "{\"ok\":false,\"message\":\"请输入大于 0 的洞察值\"}");
        } else {
            {
                std::unique_lock<std::mutex> lk(g_classInsightMutex);
                g_classInsightQueue.push_back(&job);
                g_classInsightCv.wait_for(lk, std::chrono::milliseconds(3000), [&] { return job.done; });
                if (!job.done) {
                    g_classInsightQueue.erase(std::remove(g_classInsightQueue.begin(), g_classInsightQueue.end(), &job), g_classInsightQueue.end());
                    job.ok = false;
                    job.message = "等待游戏模拟帧超时，请确认已进入世界（未在主菜单）";
                }
            }
            std::string snap = BuildClassInsightJson();
            std::string resp = "{\"ok\":" + std::string(job.ok ? "true" : "false") +
                               ",\"message\":\"" + JsonEscape(job.message) +
                               "\",\"state\":" + snap + "}";
            SendHttpResponse(sock, 200, "application/json; charset=utf-8", resp);
        }
    } else if (method == "GET" && fullPath == "/api/builds") {
        SendHttpResponse(sock, 200, "application/json; charset=utf-8", BuildBuildsJson());
    } else if (method == "POST" && fullPath == "/api/builds/capture") {
        BuildCaptureJob job;
        job.saveToDisk = true;
        job.name = ExtractJsonStringSafe(body, "name");
        job.desc = ExtractJsonStringSafe(body, "desc");
        job.tags = ExtractJsonStringSafe(body, "tags");
        {
            std::unique_lock<std::mutex> lk(g_buildJobMutex);
            g_buildCaptureQueue.push_back(&job);
            g_buildJobCv.wait_for(lk, std::chrono::milliseconds(3000), [&] { return job.done; });
            if (!job.done) {
                g_buildCaptureQueue.erase(std::remove(g_buildCaptureQueue.begin(), g_buildCaptureQueue.end(), &job), g_buildCaptureQueue.end());
                job.ok = false;
                job.message = "等待游戏模拟帧超时，请确认已进入世界（未在主菜单）";
            }
        }
        std::string resp = "{\"ok\":" + std::string(job.ok ? "true" : "false") +
                           ",\"message\":\"" + JsonEscape(job.message) + "\"";
        if (job.ok) resp += ",\"build\":" + SerializeBuildJson(job.captured);
        resp += "}";
        SendHttpResponse(sock, 200, "application/json; charset=utf-8", resp);
    } else if (method == "POST" && fullPath == "/api/builds/apply") {
        std::string id = ExtractJsonStringSafe(body, "id");
        EnsurePresetsReady();
        BuildLoadout found;
        bool hasFound = false;
        {
            std::lock_guard<std::mutex> lk(g_buildsMutex);
            for (const auto& b : g_userBuilds) {
                if (b.id == id) { found = b; hasFound = true; break; }
            }
            if (!hasFound) {
                for (const auto& b : g_cachedPresets) {
                    if (b.id == id) { found = b; hasFound = true; break; }
                }
            }
        }
        if (!hasFound) {
            SendHttpResponse(sock, 404, "application/json; charset=utf-8", "{\"ok\":false,\"message\":\"未找到对应的 BD 配装方案\"}");
        } else {
            BuildApplyJob job;
            job.target = std::move(found);
            {
                std::unique_lock<std::mutex> lk(g_buildJobMutex);
                g_buildApplyQueue.push_back(&job);
                g_buildJobCv.wait_for(lk, std::chrono::milliseconds(5000), [&] { return job.done; });
                if (!job.done) {
                    g_buildApplyQueue.erase(std::remove(g_buildApplyQueue.begin(), g_buildApplyQueue.end(), &job), g_buildApplyQueue.end());
                    job.ok = false;
                    job.message = "等待游戏模拟帧超时，请确认已进入世界（未在主菜单）";
                }
            }
            char resp[768];
            snprintf(resp, sizeof(resp),
                     "{\"ok\":%s,\"message\":\"%s\",\"equipped\":%d,\"reused\":%d,\"forged\":%d,\"runes\":%d,\"traits\":%d,\"cores\":%d}",
                     job.ok ? "true" : "false", JsonEscape(job.message).c_str(),
                     job.equippedCount, job.reusedCount, job.forgedCount,
                     job.runesApplied, job.traitsApplied, job.coresApplied);
            SendHttpResponse(sock, 200, "application/json; charset=utf-8", resp);
        }
    } else if (method == "POST" && fullPath == "/api/builds/rename") {
        std::string id = ExtractJsonStringSafe(body, "id");
        std::string newName = ExtractJsonStringSafe(body, "name");
        std::string newDesc = ExtractJsonStringSafe(body, "desc");
        std::string newTags = ExtractJsonStringSafe(body, "tags");
        bool ok = false;
        {
            std::lock_guard<std::mutex> lk(g_buildsMutex);
            for (auto& b : g_userBuilds) {
                if (b.id == id) {
                    if (!newName.empty()) b.name = newName;
                    b.desc = newDesc;
                    b.tags = newTags;
                    SaveBuildsToDiskLocked();
                    ok = true;
                    break;
                }
            }
        }
        SendHttpResponse(sock, 200, "application/json; charset=utf-8",
                         ok ? "{\"ok\":true,\"message\":\"已更新 BD 名称与备注\"}" : "{\"ok\":false,\"message\":\"未找到可修改的自定义 BD\"}");
    } else if (method == "POST" && fullPath == "/api/builds/delete") {
        std::string id = ExtractJsonStringSafe(body, "id");
        bool ok = false;
        {
            std::lock_guard<std::mutex> lk(g_buildsMutex);
            auto it = std::remove_if(g_userBuilds.begin(), g_userBuilds.end(), [&](const BuildLoadout& b) { return b.id == id; });
            if (it != g_userBuilds.end()) {
                g_userBuilds.erase(it, g_userBuilds.end());
                SaveBuildsToDiskLocked();
                ok = true;
            }
        }
        SendHttpResponse(sock, 200, "application/json; charset=utf-8",
                         ok ? "{\"ok\":true,\"message\":\"已删除该自定义 BD\"}" : "{\"ok\":false,\"message\":\"未找到可删除的自定义 BD\"}");
    } else if (method == "POST" && fullPath == "/api/builds/duplicate") {
        std::string id = ExtractJsonStringSafe(body, "id");
        std::string newName = ExtractJsonStringSafe(body, "name");
        EnsurePresetsReady();
        BuildLoadout copy;
        bool found = false;
        {
            std::lock_guard<std::mutex> lk(g_buildsMutex);
            for (const auto& b : g_userBuilds) if (b.id == id) { copy = b; found = true; break; }
            if (!found) for (const auto& b : g_cachedPresets) if (b.id == id) { copy = b; found = true; break; }
            if (found) {
                FILETIME ft; GetSystemTimeAsFileTime(&ft);
                ULARGE_INTEGER ui; ui.LowPart = ft.dwLowDateTime; ui.HighPart = ft.dwHighDateTime;
                int64_t epochSec = (int64_t)((ui.QuadPart - 116444736000000000ULL) / 10000000ULL);
                char idBuf[64];
                snprintf(idBuf, sizeof(idBuf), "bd_%lld_%lu", (long long)epochSec, (unsigned long)(GetTickCount() & 0xFFFF));
                copy.id = idBuf;
                copy.isPreset = false;
                copy.createdAt = epochSec;
                copy.name = newName.empty() ? (copy.name + " (副本)") : newName;
                g_userBuilds.insert(g_userBuilds.begin(), copy);
                SaveBuildsToDiskLocked();
            }
        }
        SendHttpResponse(sock, 200, "application/json; charset=utf-8",
                         found ? ("{\"ok\":true,\"message\":\"已复制到我的 BD 库\",\"id\":\"" + JsonEscape(copy.id) + "\"}")
                               : "{\"ok\":false,\"message\":\"未找到要复制的 BD\"}");
    } else if (method == "GET" && fullPath == "/api/debug/hero-stats") {
        HeroStatsDebugJob job;
        {
            std::lock_guard<std::mutex> lk(g_heroDbgMutex);
            g_heroDbgQueue.push_back(&job);
        }
        {
            std::unique_lock<std::mutex> lk(g_heroDbgMutex);
            g_heroDbgCv.wait_for(lk, std::chrono::milliseconds(3000), [&]() { return job.done; });
        }
        if (!job.done) {
            std::lock_guard<std::mutex> lk(g_heroDbgMutex);
            auto it = std::find(g_heroDbgQueue.begin(), g_heroDbgQueue.end(), &job);
            if (it != g_heroDbgQueue.end()) g_heroDbgQueue.erase(it);
            SendHttpResponse(sock, 200, "application/json; charset=utf-8", "{\"ok\":false,\"error\":\"timeout_not_in_world\"}");
        } else {
            SendHttpResponse(sock, 200, "application/json; charset=utf-8", job.json);
        }
    } else if (method == "GET" && fullPath == "/api/player-profile") {
        uint64_t hero = g_liveHero.load(std::memory_order_acquire);
        uint64_t lastTick = g_lastVerifiedTick.load(std::memory_order_acquire);
        bool inWorld = (hero != 0) && (GetTickCount64() - lastTick < 5000);
        int32_t lvl = g_livePlayerLevel.load(std::memory_order_acquire);
        int32_t cap = g_livePlayerLevelCap.load(std::memory_order_acquire);
        int32_t tot = g_livePlayerCopper.load(std::memory_order_acquire);
        int32_t cruc = g_liveCrucibleCurrency.load(std::memory_order_acquire);
        int32_t g = (tot >= 0) ? (tot / 10000) : 0;
        int32_t s = (tot >= 0) ? ((tot / 100) % 100) : 0;
        int32_t c = (tot >= 0) ? (tot % 100) : 0;
        int32_t coreCnt = 0;
        {
            std::lock_guard<std::mutex> lk(g_catalogMutex);
            for (const auto& cr : g_cerimCores) {
                if (!cr.hideFromShop || cr.hasUnlockIchor || cr.hasExtraCond || cr.unlockCost > 0) coreCnt++;
            }
            if (coreCnt == 0) coreCnt = (int32_t)g_cerimCores.size();
        }
        char profBuf[640];
        snprintf(profBuf, sizeof(profBuf),
            "{\"ok\":true,\"inWorld\":%s,\"level\":%d,\"levelCap\":%d,"
            "\"totalCopper\":%d,\"gold\":%d,\"silver\":%d,\"copper\":%d,\"crucibleCurrency\":%d,"
            "\"cerimCoreCount\":%d,\"canUnlockAllCores\":%s,"
            "\"canReadGold\":%s,\"canModifyGold\":%s,\"canModifyLevel\":%s}",
            inWorld ? "true" : "false", lvl, cap,
            tot, g, s, c, cruc,
            coreCnt, (g_fnDebugUnlockAllCores || g_fnTryPurchaseCore) ? "true" : "false",
            (tot >= 0) ? "true" : "false",
            (g_fnInventoryAddGold || g_fnTryGetHeroInvComp) ? "true" : "false",
            (g_fnTryGetLevelComp != nullptr) ? "true" : "false");
        SendHttpResponse(sock, 200, "application/json; charset=utf-8", profBuf);
    } else if (method == "POST" && fullPath == "/api/cerim-cores/unlock-all") {
        UnlockAllCoresJob job;
        {
            std::unique_lock<std::mutex> lk(g_profileJobMutex);
            g_unlockCoresQueue.push_back(&job);
            g_profileJobCv.wait_for(lk, std::chrono::milliseconds(3000), [&] { return job.done; });
            if (!job.done) {
                g_unlockCoresQueue.erase(std::remove(g_unlockCoresQueue.begin(), g_unlockCoresQueue.end(), &job), g_unlockCoresQueue.end());
                job.ok = false;
                job.message = "等待游戏模拟帧超时，请确认已进入游戏世界";
            }
        }
        std::string resp = std::string("{\"ok\":") + (job.ok ? "true" : "false") +
            ",\"unlockedCount\":" + std::to_string(job.unlockedCount) +
            ",\"message\":\"" + JsonEscape(job.message) + "\"}";
        SendHttpResponse(sock, 200, "application/json; charset=utf-8", resp);
    } else if (method == "POST" && fullPath == "/api/player-level") {
        PlayerLevelJob job;
        job.targetLevel = (int32_t)ExtractJsonInt64(body, "level", 1);
        {
            std::unique_lock<std::mutex> lk(g_profileJobMutex);
            g_levelJobQueue.push_back(&job);
            g_profileJobCv.wait_for(lk, std::chrono::milliseconds(3000), [&] { return job.done; });
            if (!job.done) {
                g_levelJobQueue.erase(std::remove(g_levelJobQueue.begin(), g_levelJobQueue.end(), &job), g_levelJobQueue.end());
                job.ok = false;
                job.message = "等待游戏模拟帧超时，请确认已进入游戏世界";
            }
        }
        std::string resp = std::string("{\"ok\":") + (job.ok ? "true" : "false") +
            ",\"message\":\"" + JsonEscape(job.message) +
            "\",\"level\":" + std::to_string(g_livePlayerLevel.load(std::memory_order_acquire)) +
            ",\"levelCap\":" + std::to_string(g_livePlayerLevelCap.load(std::memory_order_acquire)) + "}";
        SendHttpResponse(sock, 200, "application/json; charset=utf-8", resp);
    } else if (method == "POST" && fullPath == "/api/player-currency") {
        PlayerCurrencyJob job;
        std::string m = ExtractJsonString(body, "mode");
        job.isAdd = (m == "add");
        int64_t g = ExtractJsonInt64(body, "gold", 0);
        int64_t s = ExtractJsonInt64(body, "silver", 0);
        int64_t c = ExtractJsonInt64(body, "copper", 0);
        job.copperAmount = g * 10000LL + s * 100LL + c;
        {
            std::unique_lock<std::mutex> lk(g_profileJobMutex);
            g_currencyJobQueue.push_back(&job);
            g_profileJobCv.wait_for(lk, std::chrono::milliseconds(3000), [&] { return job.done; });
            if (!job.done) {
                g_currencyJobQueue.erase(std::remove(g_currencyJobQueue.begin(), g_currencyJobQueue.end(), &job), g_currencyJobQueue.end());
                job.ok = false;
                job.message = "等待游戏模拟帧超时，请确认已进入游戏世界";
            }
        }
        int32_t tot = g_livePlayerCopper.load(std::memory_order_acquire);
        std::string resp = std::string("{\"ok\":") + (job.ok ? "true" : "false") +
            ",\"message\":\"" + JsonEscape(job.message) +
            "\",\"totalCopper\":" + std::to_string(tot) +
            ",\"gold\":" + std::to_string(tot >= 0 ? (tot / 10000) : 0) +
            ",\"silver\":" + std::to_string(tot >= 0 ? ((tot / 100) % 100) : 0) +
            ",\"copper\":" + std::to_string(tot >= 0 ? (tot % 100) : 0) + "}";
        SendHttpResponse(sock, 200, "application/json; charset=utf-8", resp);
    } else if (method == "POST" && fullPath == "/api/overlay-state") {
        bool vis = ExtractJsonBool(body, "visible", false);
        SetOverlayVisibleState(vis);
        SendHttpResponse(sock, 200, "application/json; charset=utf-8", vis ? "{\"ok\":true,\"visible\":true}" : "{\"ok\":true,\"visible\":false}");
    } else if (method == "POST" && fullPath == "/api/launch-updater") {
        char dir[MAX_PATH] = {0};
        GetModuleFileNameA(nullptr, dir, MAX_PATH);
        char* slash = strrchr(dir, '\\');
        if (slash) *(slash + 1) = '\0';
        std::string exePath = std::string(dir) + "WickedUpdater.exe";
        if (GetFileAttributesA(exePath.c_str()) == INVALID_FILE_ATTRIBUTES) {
            SendHttpResponse(sock, 200, "application/json; charset=utf-8", "{\"ok\":false,\"message\":\"未在游戏根目录找到 WickedUpdater.exe\"}");
        } else {
            char cmd[MAX_PATH * 2] = {0};
            snprintf(cmd, sizeof(cmd), "\"%s\" --apply --pid %lu", exePath.c_str(), (unsigned long)GetCurrentProcessId());
            STARTUPINFOA si = {};
            PROCESS_INFORMATION pi = {};
            si.cb = sizeof(si);
            BOOL launched = CreateProcessA(exePath.c_str(), cmd, nullptr, nullptr, FALSE,
                                           DETACHED_PROCESS | CREATE_NEW_PROCESS_GROUP, nullptr, dir, &si, &pi);
            if (launched) {
                CloseHandle(pi.hThread);
                CloseHandle(pi.hProcess);
                SendHttpResponse(sock, 200, "application/json; charset=utf-8", "{\"ok\":true,\"message\":\"已启动独立自动更新程序\"}");
            } else {
                SendHttpResponse(sock, 200, "application/json; charset=utf-8", "{\"ok\":false,\"message\":\"启动 WickedUpdater.exe 失败\"}");
            }
        }
    } else {
        SendHttpResponse(sock, 404, "application/json; charset=utf-8", "{\"error\":\"not_found\"}");
    }
    closesocket(sock);
}

static DWORD WINAPI HttpServerThread(LPVOID) {
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        LogMsg("WSAStartup failed");
        return 0;
    }
    SOCKET srv = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (srv == INVALID_SOCKET) { WSACleanup(); return 0; }

    int opt = 1;
    setsockopt(srv, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt));

    sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = htons(TRAINER_HTTP_PORT);
    if (bind(srv, (sockaddr*)&addr, sizeof(addr)) != 0 || listen(srv, 16) != 0) {
        LogMsg("HTTP server bind/listen failed on 127.0.0.1:%d (err=%d)", TRAINER_HTTP_PORT, WSAGetLastError());
        closesocket(srv);
        WSACleanup();
        return 0;
    }
    g_httpToken = GenerateSessionToken();
    LogMsg("Local Trainer HTTP API listening on http://127.0.0.1:%d (same-origin token guard active)", TRAINER_HTTP_PORT);

    while (!g_shutdown.load()) {
        SOCKET cli = accept(srv, nullptr, nullptr);
        if (cli == INVALID_SOCKET) {
            Sleep(50);
            continue;
        }
        HandleHttpClient(cli);
    }
    closesocket(srv);
    WSACleanup();
    return 0;
}

// ============================================================
// Generic Position-Independent Detour Installer
// ============================================================
static bool InstallDetour(const char* hookName, void* target, void* hook, size_t stealBytes, const uint8_t* expectedPrefix, size_t expectedLen, void** outTrampoline) {
    if (!target || stealBytes < 14 || stealBytes > 32) return false;
    uint8_t* src = (uint8_t*)target;
    if (expectedPrefix && expectedLen > 0 && memcmp(src, expectedPrefix, expectedLen) != 0) {
        std::string expHex, gotHex;
        char b[8];
        for (size_t i = 0; i < expectedLen; ++i) {
            snprintf(b, sizeof(b), "%s%02X", i ? " " : "", expectedPrefix[i]);
            expHex += b;
            snprintf(b, sizeof(b), "%s%02X", i ? " " : "", src[i]);
            gotHex += b;
        }
        LogMsg("ERROR: Prologue mismatch on %s @ %p (expected [%s], got [%s])",
               hookName ? hookName : "unknown", target, expHex.c_str(), gotHex.c_str());
        return false;
    }
    uint8_t* tramp = (uint8_t*)VirtualAlloc(nullptr, 64, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    if (!tramp) return false;

    memcpy(tramp, src, stealBytes);
    tramp[stealBytes] = 0xFF;
    tramp[stealBytes + 1] = 0x25;
    *(uint32_t*)(tramp + stealBytes + 2) = 0;
    *(uint64_t*)(tramp + stealBytes + 6) = (uint64_t)(src + stealBytes);

    DWORD oldProt = 0;
    if (!VirtualProtect(src, stealBytes, PAGE_EXECUTE_READWRITE, &oldProt)) {
        VirtualFree(tramp, 0, MEM_RELEASE);
        return false;
    }
    src[0] = 0xFF;
    src[1] = 0x25;
    *(uint32_t*)(src + 2) = 0;
    *(uint64_t*)(src + 6) = (uint64_t)hook;
    for (size_t i = 14; i < stealBytes; ++i) src[i] = 0x90;
    FlushInstructionCache(GetCurrentProcess(), src, stealBytes);
    VirtualProtect(src, stealBytes, oldProt, &oldProt);

    *outTrampoline = tramp;
    return true;
}

// ============================================================
// Dynamic IL2CPP Method & Enum Resolution
// ============================================================
static const Il2CppClass* FindClass(const char* targetNs, const char* targetClass) {
    auto domain = g_il2cpp.domain_get();
    if (!domain) return nullptr;
    size_t asmCount = 0;
    auto asms = g_il2cpp.domain_get_assemblies(domain, &asmCount);
    for (size_t i = 0; i < asmCount; ++i) {
        auto img = g_il2cpp.assembly_get_image(asms[i]);
        if (!img) continue;
        size_t cc = g_il2cpp.image_get_class_count(img);
        for (size_t c = 0; c < cc; ++c) {
            auto klass = g_il2cpp.image_get_class(img, c);
            if (!klass) continue;
            const char* cn = g_il2cpp.class_get_name(klass);
            const char* ns = g_il2cpp.class_get_namespace(klass);
            if (!cn || strcmp(cn, targetClass) != 0) continue;
            if (targetNs) {
                if (!ns || strcmp(ns, targetNs) != 0) continue;
            }
            return klass;
        }
    }
    return nullptr;
}

static void* FindMethod(const char* targetNs, const char* targetClass, const char* targetMethod, int expectedParams = -1, const char* firstParamSubstr = nullptr, const char* secondParamSubstr = nullptr) {
    const Il2CppClass* klass = FindClass(targetNs, targetClass);
    if (!klass) return nullptr;
    void* iter = nullptr;
    while (auto m = g_il2cpp.class_get_methods(klass, &iter)) {
        const char* mn = g_il2cpp.method_get_name(m);
        if (!mn || strcmp(mn, targetMethod) != 0 || !m->methodPointer) continue;
        if (expectedParams >= 0 && (int)g_il2cpp.method_get_param_count(m) != expectedParams) continue;
        if (firstParamSubstr && g_il2cpp.method_get_param_count(m) >= 1) {
            const Il2CppType* pt = g_il2cpp.method_get_param(m, 0);
            char* tn = pt ? g_il2cpp.type_get_name(pt) : nullptr;
            bool ok = (tn && strstr(tn, firstParamSubstr) != nullptr);
            if (tn) g_il2cpp.il2cpp_free(tn);
            if (!ok) continue;
        }
        if (secondParamSubstr && g_il2cpp.method_get_param_count(m) >= 2) {
            const Il2CppType* pt = g_il2cpp.method_get_param(m, 1);
            char* tn = pt ? g_il2cpp.type_get_name(pt) : nullptr;
            bool ok = (tn && strstr(tn, secondParamSubstr) != nullptr);
            if (tn) g_il2cpp.il2cpp_free(tn);
            if (!ok) continue;
        }
        return m->methodPointer;
    }
    return nullptr;
}

static void* FindNestedMethod(const char* parentNs, const char* parentClass, const char* nestedClass, const char* targetMethod, int expectedParams = -1, const char* firstParamSubstr = nullptr, const char* secondParamSubstr = nullptr) {
    Il2CppDomain* dom = g_il2cpp.domain_get();
    if (!dom || !g_il2cpp.class_get_declaring_type) return nullptr;
    size_t ac = 0;
    const Il2CppAssembly** asms = g_il2cpp.domain_get_assemblies(dom, &ac);
    for (size_t a = 0; a < ac; ++a) {
        const Il2CppImage* img = g_il2cpp.assembly_get_image(asms[a]);
        if (!img) continue;
        size_t cc = g_il2cpp.image_get_class_count(img);
        for (size_t c = 0; c < cc; ++c) {
            const Il2CppClass* k = g_il2cpp.image_get_class(img, c);
            if (!k) continue;
            const char* cn = g_il2cpp.class_get_name(k);
            if (!cn || strcmp(cn, nestedClass) != 0) continue;
            const Il2CppClass* decl = g_il2cpp.class_get_declaring_type(k);
            if (!decl) continue;
            const char* pn = g_il2cpp.class_get_name(decl);
            const char* pns = g_il2cpp.class_get_namespace(decl);
            if (!pn || strcmp(pn, parentClass) != 0) continue;
            if (parentNs && parentNs[0] && (!pns || strcmp(pns, parentNs) != 0)) continue;
            void* iter = nullptr;
            while (const MethodInfo* m = g_il2cpp.class_get_methods(k, &iter)) {
                const char* mn = g_il2cpp.method_get_name(m);
                if (!mn || strcmp(mn, targetMethod) != 0) continue;
                if (expectedParams >= 0 && (int)g_il2cpp.method_get_param_count(m) != expectedParams) continue;
                if (firstParamSubstr && g_il2cpp.method_get_param_count(m) >= 1) {
                    const Il2CppType* pt = g_il2cpp.method_get_param(m, 0);
                    char* tn = pt ? g_il2cpp.type_get_name(pt) : nullptr;
                    bool ok = (tn && strstr(tn, firstParamSubstr) != nullptr);
                    if (tn) g_il2cpp.il2cpp_free(tn);
                    if (!ok) continue;
                }
                if (secondParamSubstr && g_il2cpp.method_get_param_count(m) >= 2) {
                    const Il2CppType* pt = g_il2cpp.method_get_param(m, 1);
                    char* tn = pt ? g_il2cpp.type_get_name(pt) : nullptr;
                    bool ok = (tn && strstr(tn, secondParamSubstr) != nullptr);
                    if (tn) g_il2cpp.il2cpp_free(tn);
                    if (!ok) continue;
                }
                return m->methodPointer;
            }
        }
    }
    return nullptr;
}

static void* FindMethodAnyClass(const char* targetNs, const char* targetMethod, int expectedParams = -1, const char* firstParamSubstr = nullptr) {
    Il2CppDomain* dom = g_il2cpp.domain_get();
    if (!dom) return nullptr;
    size_t ac = 0;
    const Il2CppAssembly** asms = g_il2cpp.domain_get_assemblies(dom, &ac);
    for (size_t a = 0; a < ac; ++a) {
        const Il2CppImage* img = g_il2cpp.assembly_get_image(asms[a]);
        if (!img) continue;
        size_t cc = g_il2cpp.image_get_class_count(img);
        for (size_t c = 0; c < cc; ++c) {
            const Il2CppClass* k = g_il2cpp.image_get_class(img, c);
            if (!k) continue;
            if (targetNs && targetNs[0]) {
                const char* ns = g_il2cpp.class_get_namespace(k);
                if (!ns || strcmp(ns, targetNs) != 0) continue;
            }
            void* iter = nullptr;
            while (const MethodInfo* m = g_il2cpp.class_get_methods(k, &iter)) {
                const char* mn = g_il2cpp.method_get_name(m);
                if (!mn || strcmp(mn, targetMethod) != 0) continue;
                if (expectedParams >= 0 && (int)g_il2cpp.method_get_param_count(m) != expectedParams) continue;
                if (firstParamSubstr && g_il2cpp.method_get_param_count(m) >= 1) {
                    const Il2CppType* pt = g_il2cpp.method_get_param(m, 0);
                    char* tn = pt ? g_il2cpp.type_get_name(pt) : nullptr;
                    bool ok = (tn && strstr(tn, firstParamSubstr) != nullptr);
                    if (tn) g_il2cpp.il2cpp_free(tn);
                    if (!ok) continue;
                }
                if (m->methodPointer) return m->methodPointer;
            }
        }
    }
    return nullptr;
}

static bool GetPeSectionRange(HMODULE mod, const char* secName, uint8_t*& outStart, size_t& outSize) {
    auto* dos = (IMAGE_DOS_HEADER*)mod;
    if (!dos || dos->e_magic != IMAGE_DOS_SIGNATURE) return false;
    auto* nt = (IMAGE_NT_HEADERS*)((uint8_t*)mod + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) return false;
    auto* sec = IMAGE_FIRST_SECTION(nt);
    for (WORD i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
        if (strncmp((const char*)sec[i].Name, secName, 8) == 0) {
            outStart = (uint8_t*)mod + sec[i].VirtualAddress;
            outSize = sec[i].Misc.VirtualSize;
            return true;
        }
    }
    return false;
}

static uint8_t* FindUniquePatternInRange(const uint8_t* start, size_t size, const uint8_t* pat, const char* mask, size_t patLen) {
    if (!start || size < patLen) return nullptr;
    const uint8_t* found = nullptr;
    size_t matches = 0;
    size_t limit = size - patLen;
    uint8_t first = pat[0];
    for (size_t i = 0; i <= limit; ++i) {
        if (start[i] != first) continue;
        bool ok = true;
        for (size_t j = 1; j < patLen; ++j) {
            if (mask[j] == 'x' && start[i + j] != pat[j]) { ok = false; break; }
        }
        if (ok) {
            found = start + i;
            if (++matches > 1) return nullptr;
        }
    }
    return (matches == 1) ? const_cast<uint8_t*>(found) : nullptr;
}

static inline uint8_t* ResolveRel32(const uint8_t* dispAddr) {
    int32_t rel = *(const int32_t*)dispAddr;
    return const_cast<uint8_t*>(dispAddr + 4 + rel);
}

static void LoadItemStatTypeEnum() {
    const Il2CppClass* klass = FindClass("Quantum", "ItemStatType");
    if (!klass) return;
    void* iter = nullptr;
    while (auto f = g_il2cpp.class_get_fields(klass, &iter)) {
        int flags = g_il2cpp.field_get_flags(f);
        if ((flags & 0x40) == 0) continue; // literal enum value
        int32_t val = 0;
        g_il2cpp.field_static_get_value(f, &val);
        const char* fn = g_il2cpp.field_get_name(f);
        if (fn && strcmp(fn, "None") != 0 && strcmp(fn, "Count") != 0) {
            g_itemStatTypes.push_back({val, fn});
        }
    }
    LogMsg("Loaded %zu ItemStatType enum entries", g_itemStatTypes.size());

    const Il2CppClass* stKlass = FindClass("Quantum", "StatType");
    if (stKlass) {
        void* iter2 = nullptr;
        while (auto f = g_il2cpp.class_get_fields(stKlass, &iter2)) {
            int flags = g_il2cpp.field_get_flags(f);
            if ((flags & 0x40) == 0) continue;
            int32_t val = 0;
            g_il2cpp.field_static_get_value(f, &val);
            const char* fn = g_il2cpp.field_get_name(f);
            if (fn) g_statTypeNames[val] = fn;
        }
        LogMsg("Loaded %zu StatType enum entries", g_statTypeNames.size());
    }

    const Il2CppClass* rdKlass = FindClass("Quantum", "RealmDifficulty");
    if (!rdKlass) rdKlass = FindClass("Quantum", "RealmDifficultyLevel");
    if (rdKlass) {
        void* iter3 = nullptr;
        while (auto f = g_il2cpp.class_get_fields(rdKlass, &iter3)) {
            int flags = g_il2cpp.field_get_flags(f);
            if ((flags & 0x40) == 0) continue;
            uint8_t val = 0;
            g_il2cpp.field_static_get_value(f, &val);
            const char* fn = g_il2cpp.field_get_name(f);
            if (fn) g_realmDifficultyLevels.push_back({(int32_t)val, fn});
        }
        std::sort(g_realmDifficultyLevels.begin(), g_realmDifficultyLevels.end(),
                  [](const auto& a, const auto& b) { return a.first < b.first; });
        std::string summary;
        for (const auto& kv : g_realmDifficultyLevels) {
            if (!summary.empty()) summary += ", ";
            summary += std::to_string(kv.first) + "=" + kv.second;
        }
        LogMsg("Loaded %zu RealmDifficulty enum entries: %s", g_realmDifficultyLevels.size(), summary.c_str());
    }

    const Il2CppClass* etKlass = FindClass("Quantum", "EnemyType");
    if (etKlass) {
        uint64_t bossMask = 0;
        std::string etSummary;
        void* iter4 = nullptr;
        while (auto f = g_il2cpp.class_get_fields(etKlass, &iter4)) {
            int flags = g_il2cpp.field_get_flags(f);
            if ((flags & 0x40) == 0) continue;
            int32_t val = 0;
            g_il2cpp.field_static_get_value(f, &val);
            const char* fn = g_il2cpp.field_get_name(f);
            if (fn) {
                g_enemyTypeNames[val] = fn;
                if (!etSummary.empty()) etSummary += ", ";
                etSummary += std::to_string(val) + "=" + fn;
                if (val >= 0 && val < 64 && ContainsCI(fn, "boss")) {
                    bossMask |= (1ULL << val);
                }
            }
        }
        g_bossEnemyTypeMask.store(bossMask, std::memory_order_release);
        LogMsg("Loaded %zu EnemyType enum entries (bossMask=0x%llX): %s",
               g_enemyTypeNames.size(), (unsigned long long)bossMask, etSummary.c_str());
    }

    const Il2CppClass* gfKlass = FindClass("Quantum", "GemFamilyFlags");
    if (gfKlass) {
        void* iter5 = nullptr;
        while (auto f = g_il2cpp.class_get_fields(gfKlass, &iter5)) {
            int flags = g_il2cpp.field_get_flags(f);
            if ((flags & 0x40) == 0) continue;
            uint32_t val = 0;
            g_il2cpp.field_static_get_value(f, &val);
            const char* fn = g_il2cpp.field_get_name(f);
            if (fn && val != 0 && strcmp(fn, "None") != 0 && strcmp(fn, "All") != 0) {
                g_gemFamilyNames[val] = fn;
            }
        }
        LogMsg("Loaded %zu GemFamilyFlags enum entries", g_gemFamilyNames.size());
    }
}

// ============================================================
// Hotkey Thread (F6 = Insight Multiplier, F7 / Home = Trainer UI)
// ============================================================
static DWORD WINAPI HotkeyThread(LPVOID) {
    bool wasToggle = false;
    int wndRetry = 0;
    while (!g_shutdown.load()) {
        // Failsafe sync of overlay visibility & game HWND subclass
        if (!g_gameHwnd && (++wndRetry % 25 == 0)) {
            EnsureGameWndSubclass();
            if (g_gameHwnd) LogMsg("Deferred gameHwnd subclass OK: %p", g_gameHwnd);
        }
        HWND ov = FindWindowW(nullptr, L"WickedTrainerOverlayWindow");
        bool ovVisibleNow = (ov != nullptr && IsWindowVisible(ov) != FALSE);
        if (ovVisibleNow != g_overlayVisible.load(std::memory_order_acquire)) {
            SetOverlayVisibleState(ovVisibleNow);
        }

        auto getKey = g_origGetAsyncKeyState ? g_origGetAsyncKeyState : GetAsyncKeyState;
        bool downToggle = ((getKey(VK_F7) & 0x8000) != 0) || ((getKey(VK_HOME) & 0x8000) != 0);
        if (downToggle && !wasToggle) {
            ToggleOverlayWindow();
        }
        wasToggle = downToggle;

        Sleep(30);
    }
    return 0;
}

// ============================================================
// Main Init Thread
// ============================================================
static DWORD WINAPI InitThread(LPVOID) {
    LogMsg("=== WickedTrainer + InsightMod v3.0 initialized ===");
    LogMsg("GameDir: %s | Initial InsightMultiplier: %.1fx", g_gameDir, g_multiplier);

    CreateThread(nullptr, 0, ToastUiThread, nullptr, 0, nullptr);
    CreateThread(nullptr, 0, HttpServerThread, nullptr, 0, nullptr);

    // SAFE IL2CPP INITIALIZATION WAIT:
    // NEVER call il2cpp_domain_get() before il2cpp_init() finishes! Calling il2cpp_domain_get()
    // prematurely triggers lazy AppDomain creation while il2cpp_defaults.appdomain_class is NULL,
    // crashing at GameAssembly.dll+0xC43D (0xC0000005), especially when other mod loaders (winhttp.dll)
    // delay Unity boot. Instead, passively poll TWO pure read-only exports:
    //   1) mono_thread_get_main() -> returns s_MainThread (pure 2-instruction read, non-NULL ONLY AFTER
    //      Runtime::Init has initialized il2cpp_defaults, Domain::GetCurrent(), and main Thread::Attach);
    //   2) il2cpp_domain_get_assemblies(nullptr, &ac) -> reads s_Assemblies vector (pure read-only)
    // Wait until BOTH are ready and assembly count stays stable for 4 ticks (1.0s) so Runtime::Init
    // has 100% returned before we call il2cpp_domain_get() / il2cpp_thread_attach().
    typedef void* (*fn_mono_thread_get_main)();
    fn_mono_thread_get_main fnGetMainThread = nullptr;
    HMODULE ga = nullptr;
    size_t prevAc = 0;
    int stableTicks = 0;
    bool il2cppReady = false;
    for (int i = 0; i < 480; ++i) { // up to 120s
        if (g_shutdown.load()) return 0;
        if (!ga) {
            ga = GetModuleHandleA("GameAssembly.dll");
            if (ga) {
                g_il2cpp.domain_get = (fn_domain_get)GetProcAddress(ga, "il2cpp_domain_get");
                g_il2cpp.domain_get_assemblies = (fn_domain_get_assemblies)GetProcAddress(ga, "il2cpp_domain_get_assemblies");
                fnGetMainThread = (fn_mono_thread_get_main)GetProcAddress(ga, "mono_thread_get_main");
            }
        }
        if (ga && g_il2cpp.domain_get && g_il2cpp.domain_get_assemblies) {
            void* mainThr = fnGetMainThread ? fnGetMainThread() : nullptr;
            bool mainThreadReady = (!fnGetMainThread) || (mainThr != nullptr);
            size_t ac = 0;
            const Il2CppAssembly** asms = mainThreadReady ? g_il2cpp.domain_get_assemblies(nullptr, &ac) : nullptr;
            if (mainThreadReady && asms && ac >= 30 && ac < 4096) {
                if (ac == prevAc) {
                    stableTicks++;
                } else {
                    prevAc = ac;
                    stableTicks = 0;
                }
                if (stableTicks >= 4) {
                    il2cppReady = true;
                    LogMsg("IL2CPP runtime ready: mainThread=%p, %zu assemblies stable (%d ticks)", mainThr, ac, stableTicks);
                    break;
                }
            } else {
                prevAc = 0;
                stableTicks = 0;
            }
        }
        Sleep(250);
    }
    if (!ga || !il2cppReady || !g_il2cpp.domain_get) {
        LogMsg("ERROR: GameAssembly.dll / IL2CPP did not initialize safely");
        return 0;
    }
    g_gaBase = (uintptr_t)ga;

    g_il2cpp.assembly_get_image = (fn_assembly_get_image)GetProcAddress(ga, "il2cpp_assembly_get_image");
    g_il2cpp.image_get_class_count = (fn_image_get_class_count)GetProcAddress(ga, "il2cpp_image_get_class_count");
    g_il2cpp.image_get_class = (fn_image_get_class)GetProcAddress(ga, "il2cpp_image_get_class");
    g_il2cpp.object_get_class = (fn_object_get_class)GetProcAddress(ga, "il2cpp_object_get_class");
    g_il2cpp.class_get_parent = (fn_class_get_parent)GetProcAddress(ga, "il2cpp_class_get_parent");
    g_il2cpp.class_get_declaring_type = (fn_class_get_declaring_type)GetProcAddress(ga, "il2cpp_class_get_declaring_type");
    g_il2cpp.class_get_name = (fn_class_get_name)GetProcAddress(ga, "il2cpp_class_get_name");
    g_il2cpp.class_get_namespace = (fn_class_get_namespace)GetProcAddress(ga, "il2cpp_class_get_namespace");
    g_il2cpp.class_get_fields = (fn_class_get_fields)GetProcAddress(ga, "il2cpp_class_get_fields");
    g_il2cpp.field_get_name = (fn_field_get_name)GetProcAddress(ga, "il2cpp_field_get_name");
    g_il2cpp.field_get_flags = (fn_field_get_flags)GetProcAddress(ga, "il2cpp_field_get_flags");
    g_il2cpp.field_get_offset = (fn_field_get_offset)GetProcAddress(ga, "il2cpp_field_get_offset");
    g_il2cpp.field_get_type = (fn_field_get_type)GetProcAddress(ga, "il2cpp_field_get_type");
    g_il2cpp.field_static_get_value = (fn_field_static_get_value)GetProcAddress(ga, "il2cpp_field_static_get_value");
    g_il2cpp.class_get_methods = (fn_class_get_methods)GetProcAddress(ga, "il2cpp_class_get_methods");
    g_il2cpp.method_get_name = (fn_method_get_name)GetProcAddress(ga, "il2cpp_method_get_name");
    g_il2cpp.method_get_param_count = (fn_method_get_param_count)GetProcAddress(ga, "il2cpp_method_get_param_count");
    g_il2cpp.method_get_param = (fn_method_get_param)GetProcAddress(ga, "il2cpp_method_get_param");
    g_il2cpp.type_get_name = (fn_type_get_name)GetProcAddress(ga, "il2cpp_type_get_name");
    g_il2cpp.class_from_type = (fn_class_from_type)GetProcAddress(ga, "il2cpp_class_from_type");
    g_il2cpp.class_is_valuetype = (fn_class_is_valuetype)GetProcAddress(ga, "il2cpp_class_is_valuetype");
    g_il2cpp.il2cpp_free = (fn_free)GetProcAddress(ga, "il2cpp_free");
    g_il2cpp.thread_attach = (fn_thread_attach)GetProcAddress(ga, "il2cpp_thread_attach");
    g_il2cpp.thread_detach = (fn_thread_detach)GetProcAddress(ga, "il2cpp_thread_detach");
    g_il2cpp.runtime_invoke = (fn_runtime_invoke)GetProcAddress(ga, "il2cpp_runtime_invoke");
    g_il2cpp.object_unbox = (fn_object_unbox)GetProcAddress(ga, "il2cpp_object_unbox");

    Il2CppDomain* dom = g_il2cpp.domain_get();
    void* attachedThread = (dom && g_il2cpp.thread_attach) ? g_il2cpp.thread_attach(dom) : nullptr;

    LoadItemStatTypeEnum();

    // =========================================================================
    // 100% Dynamic Helper & Generic MethodInfo* Resolution (Hotfix-Proof!)
    // Zero blind RVA jumps: every helper is resolved via IL2CPP reflection or
    // verified unique machine-code patterns / RIP-relative call-target parsing.
    // =========================================================================
    uint8_t* ilStart = nullptr;
    size_t ilSize = 0;
    GetPeSectionRange(ga, "il2cpp", ilStart, ilSize);

    // 1) Pure IL2CPP reflection methods
    g_fnFindWrapperImpl = (fn_FindWrapperImpl)FindMethod("", "RuntimeAssetResolutionContext", "FindWrapperImpl", 1);
    g_fnGetNameLegacy = (fn_GetNameLegacy)FindMethod("", "HeroItemDataAsset", "GetNameLegacy", 0);
    g_fnGetEnchantForItemType = (fn_GetEnchantForItemType)FindMethod("Quantum", "EnchantGemItemData", "GetEnchantForItemType", 1);
    g_fnGetCoreStat = (fn_GetCoreStat)FindMethod("Quantum", "ItemStatsAPI", "GetCoreStat", 7);
    g_fnEvalCurve = (fn_EvalCurve)FindMethod("Quantum", "BalanceCurve", "Evaluate", 1);
    g_fnGetExaltPowerBonus = (fn_GetExaltPowerBonus)FindMethod("Quantum", "ScalingDataUtility", "GetExaltPowerBonus", 2);
    if (const Il2CppClass* dpExtCls = FindClass("Moon.Forsaken", "DescriptionDataProviderExtensions")) {
        void* miter = nullptr;
        while (const MethodInfo* m = g_il2cpp.class_get_methods(dpExtCls, &miter)) {
            const char* mn = g_il2cpp.method_get_name(m);
            if (mn && strcmp(mn, "ResolveDescription") == 0 && g_il2cpp.method_get_param_count(m) == 5) {
                g_miResolveDescription5 = m;
                break;
            }
        }
    }
    if (const Il2CppClass* migCls = FindClass("Moon.Forsaken", "LocalizationSystemMigrationExtensions")) {
        void* miter = nullptr;
        while (const MethodInfo* m = g_il2cpp.class_get_methods(migCls, &miter)) {
            const char* mn = g_il2cpp.method_get_name(m);
            if (mn && strcmp(mn, "ToStringForMigration") == 0 && g_il2cpp.method_get_param_count(m) == 1) {
                g_miLocStrToStringForMigration = m;
                break;
            }
        }
    }
    if (const Il2CppClass* modDataCls = FindClass("Quantum", "ModifierData")) {
        void* miter = nullptr;
        while (const MethodInfo* m = g_il2cpp.class_get_methods(modDataCls, &miter)) {
            const char* mn = g_il2cpp.method_get_name(m);
            if (mn && strcmp(mn, "IsExaltable") == 0 && g_il2cpp.method_get_param_count(m) == 1) {
                g_miModifierDataIsExaltable = m;
                break;
            }
        }
    }
    LogMsg("Description & Scaling APIs: ResolveDescription(5)=%p ToStringForMigration=%p IsExaltable=%p Unbox=%p GetExaltPowerBonus=%p",
           g_miResolveDescription5, g_miLocStrToStringForMigration, g_miModifierDataIsExaltable, g_il2cpp.object_unbox, g_fnGetExaltPowerBonus);

    g_fnFrameGetPlayerHero = (fn_FrameGetPlayerHero)FindMethod("Quantum", "Frame", "GetPlayerHero", 1);
    g_fnInstantiatePickup = (fn_InstantiatePickup)FindMethod("Quantum", "LootSystem", "InstantiatePickup", 3);
    g_fnEnsureEntityHasLootContainer = (fn_EnsureEntityHasLootContainer)FindMethod("Quantum", "LootSystem", "EnsureEntityHasLootContainer", 2);
    g_fnCreateIntoItemData = (fn_CreateIntoItemData)FindMethod("Quantum", "InventoryAPI", "CreateInto", 8);
    g_fnTryGetItemDescriptionWrite = (fn_TryGetItemDescriptionWrite)FindMethod("Quantum", "InventoryAPI", "TryGetItemDescriptionWrite", 2);
    g_fnClearEnchantments = (fn_ClearEnchantments)FindMethod("Quantum", "EnchantmentsAPI", "ClearEnchantments", 2);
    g_fnAddEnchantment = (fn_AddEnchantment)FindMethod("Quantum", "EnchantmentsAPI", "AddEnchantment", 3);
    g_fnReplaceEnchantment = (fn_ReplaceEnchantment)FindMethod("Quantum", "EnchantmentsAPI", "ReplaceEnchantment", 5);
    g_fnEnsureItemHasEnchantmentComponent = (fn_EnsureItemHasEnchantmentComponent)FindMethod("Quantum", "EnchantmentsAPI", "EnsureItemHasEnchantmentComponent", 2);
    g_fnSetGemSlot = (fn_SetGemSlot)FindMethod("Quantum", "EnchantmentsAPI", "SetGemSlot", 4);
    g_fnGetGemSlotCount = (fn_GetGemSlotCount)FindMethod("Quantum", "EnchantmentsAPI", "GetGemSlotCount", 2, "Frame", "ItemRef");
    g_fnClearGemSlots = (fn_ClearGemSlots)FindMethod("Quantum", "EnchantmentsAPI", "ClearGemSlots", 2);
    g_fnItemStatsInitialize = (fn_ItemStatsInitialize)FindMethod("Quantum", "ItemStatsAPI", "Initialize", 2);

    g_fnAddCurrentClassPoints = (fn_AddCurrentClassPoints)FindMethod("Quantum", "ClassAPI", "AddCurrentClassPoints", 3);
    g_fnAddPointsToClass = (fn_AddPointsToClass)FindMethod("Quantum", "ClassAPI", "AddPointsToClass", 6);
    g_fnGetClassData = (fn_GetClassData)FindMethod("Quantum", "ClassComponent", "GetClass", 1);

    g_fnCanChangeRealmDifficulty = (fn_CanChangeRealmDifficulty)FindMethod("Quantum", "RealmDifficultyAPI", "CanChangeRealmDifficulty", 1);
    g_fnIsValidRealmDifficulty = (fn_IsValidRealmDifficulty)FindMethod("Quantum", "RealmDifficultyAPI", "IsValidRealmDifficulty", 1);
    g_fnSetRealmDifficulty = (fn_SetRealmDifficulty)FindMethod("Quantum", "RealmDifficultyAPI", "SetRealmDifficulty", 2);

    g_fnGetSpawnSite = (fn_GetSpawnSite)FindMethod("Quantum", "ViewSidePickupAPI", "GetSpawnSite", 2);
    g_fnFrameSafeDestroy = (fn_FrameSafeDestroy)FindMethod("Quantum", "Frame", "Destroy", 1, "EntityRef");
    g_fnFrameDestroyPending = (fn_FrameDestroyPending)FindMethod("Quantum.Core", "FrameBase", "DestroyPending", 1, "EntityRef");
    g_fnFrameFindAssetName = (fn_FrameFindAssetName)FindMethod("Quantum", "Frame", "FindAssetName", 1);
    if (const Il2CppClass* frmCls = FindClass("Quantum", "Frame")) {
        void* miter = nullptr;
        while (const MethodInfo* m = g_il2cpp.class_get_methods(frmCls, &miter)) {
            const char* mn = g_il2cpp.method_get_name(m);
            if (mn && strcmp(mn, "FindAssetName") == 0 && g_il2cpp.method_get_param_count(m) == 1) {
                g_miFrameFindAssetName = m;
                break;
            }
        }
    }
    g_fnFrameDestroy = (fn_FrameDestroy)FindMethod("Quantum.Core", "FrameBase", "Destroy", 1, "EntityRef");
    LogMsg("Frame destroy/asset APIs: SafeDestroy=%p DestroyPending=%p RawBaseDestroy=%p FindAssetName=%p(mi=%p)",
           g_fnFrameSafeDestroy, g_fnFrameDestroyPending, g_fnFrameDestroy, g_fnFrameFindAssetName, g_miFrameFindAssetName);
    g_fnResolveNpcData = (fn_ResolveNpcData)FindMethod("Quantum", "AssetRefNpcData", "Get", 1);
    g_fnHealthSetMaxAmount = (fn_HealthSetMaxAmount)FindMethod("Quantum", "HealthComponent", "SetMaxHP", 4);
    g_fnGetPlagueSystemState = (fn_GetPlagueSystemState)FindMethod("Quantum", "RunnableAreaAPI", "GetSystemState", 1);
    g_fnRaisePlagueAmplifiersChanged = (fn_RaisePlagueAmplifiersChanged)FindMethod("Quantum", "RunnableAreaEscalationDirector", "RaisePlagueAmplifiersChanged", 1);
    g_fnEventGlobalPlagueTick = (fn_EventGlobalPlagueTick)FindNestedMethod("Quantum", "Frame", "FrameEvents", "GlobalPlagueTick", 1);
    g_fnAreAnyPlagueRunsActive = (fn_AreAnyPlagueRunsActive)FindMethod("Quantum", "RunnableAreaAPI", "AreAnyRunsActive", 1);
    g_fnGetEscalationDirector = (fn_GetEscalationDirector)FindMethod("Quantum", "CommandProcessingSystem", "GetEscalationDirector", 1);
    g_fnIsEscalationActive = (fn_IsEscalationActive)FindMethod("Quantum", "RunnableAreaEscalationDirector", "IsEscalationActive", 1);
    g_fnGetEscalationState = (fn_GetEscalationState)FindMethod("Quantum", "RunnableAreaEscalationDirector", "ResolveState", 1);
    g_fnSetEscalationLevel = (fn_SetEscalationLevel)FindMethod("Quantum", "RunnableAreaEscalationDirector", "StartEscalationLevel", 2);

    g_fnEquipGetItemEntity = (fn_EquipGetItemEntity)FindMethod("Quantum", "EquipmentComponent", "GetItemEntity", 2);
    g_fnEquipItem = (fn_EquipItem)FindMethod("Quantum", "EquipmentComponent", "EquipItem", 4);
    g_fnEquipClearSlot = (fn_EquipClearSlot)FindMethod("Quantum", "EquipmentComponent", "ClearSlot", 3);
    g_fnEquipSetSlotCurrent = (fn_EquipSetSlotCurrent)FindMethod("Quantum", "EquipmentComponent", "SetItemInSlotCurrent", 3);
    g_fnGetInventoryItems = (fn_GetInventoryItems)FindMethod("Quantum", "InventoryAPI", "GetInventoryItems", 4);
    g_fnGetInventoryEnumerator = (fn_GetInventoryEnumerator)FindMethod("Quantum", "InventoryEnumerable", "GetEnumerator", 0);
    g_fnInventoryMoveNext = (fn_InventoryMoveNext)FindMethod("Quantum", "InventoryEnumerator", "MoveNext", 0);
    g_fnTryGetItemDescription = (fn_TryGetItemDescription)FindMethod("Quantum", "InventoryAPI", "TryGetItemDescription", 2);

    // RunesAPI nested classes (Weapon / Utility) & FrameEvents
    g_fnWeaponGetRuneSlots = (fn_WeaponGetRuneSlots)FindNestedMethod("Quantum", "RunesAPI", "Weapon", "GetRuneSlots", 2);
    g_fnWeaponGetRune = (fn_WeaponGetRune)FindNestedMethod("Quantum", "RunesAPI", "Weapon", "GetRune", 3, "Frame", "ItemRef");
    g_fnWeaponUnlockSlotItem = (fn_WeaponUnlockSlotItem)FindNestedMethod("Quantum", "RunesAPI", "Weapon", "UnlockSlot", 3, "Frame", "ItemRef");
    g_fnWeaponClearSlot = (fn_WeaponClearSlot)FindNestedMethod("Quantum", "RunesAPI", "Weapon", "ClearSlot", 3, "Frame", "ItemRef");
    g_fnWeaponUnlockSlotComp = (fn_WeaponUnlockSlotComp)FindNestedMethod("Quantum", "RunesAPI", "Weapon", "UnlockSlot", 3, "Frame", "WeaponComponent");
    g_fnWeaponSetRuneComp = (fn_WeaponSetRuneComp)FindNestedMethod("Quantum", "RunesAPI", "Weapon", "SetRune", 4, "Frame", "WeaponComponent");
    g_fnWeaponGetRunesSlotCount = (fn_WeaponGetRunesSlotCount)FindNestedMethod("Quantum", "RunesAPI", "Weapon", "GetRunesSlotCount", 1);
    g_fnUtilityGetRune = (fn_UtilityGetRune)FindNestedMethod("Quantum", "RunesAPI", "Utility", "GetRune", 3);
    g_fnUtilityUnlockSlot = (fn_UtilityUnlockSlot)FindNestedMethod("Quantum", "RunesAPI", "Utility", "UnlockSlot", 3);
    g_fnUtilitySetRune = (fn_UtilitySetRune)FindNestedMethod("Quantum", "RunesAPI", "Utility", "SetRune", 4);
    g_fnUtilityClearSlot = (fn_UtilityClearSlot)FindNestedMethod("Quantum", "RunesAPI", "Utility", "ClearSlot", 3);
    g_fnEventUtilityRuneMod = (fn_EventUtilityRuneMod)FindNestedMethod("Quantum", "Frame", "FrameEvents", "RuneUtilityModificationEvent", 4);

    g_fnClassApplyTrait = (fn_ClassApplyTrait)FindMethod("Quantum", "ClassAPI", "ApplyClassTrait", 5);
    g_fnClassRemoveTrait = (fn_ClassRemoveTrait)FindMethod("Quantum", "ClassAPI", "RemoveClassTrait", 4);
    g_fnClassEnsureTraitUnlocked = (fn_ClassEnsureTraitUnlocked)FindMethod("Quantum", "ClassAPI", "EnsureTraitUnlockStateForDeserialize", 3);
    g_fnClassTryFindTraitParents = (fn_ClassTryFindTraitParents)FindMethod("Quantum", "ClassAPI", "TryFindTraitParents", 4);

    g_fnCoreGetActiveConfig = (fn_CoreGetActiveConfig)FindMethodAnyClass("Quantum", "GetActiveCoreConfiguration", 2);
    g_fnCoreSelectConfig = (fn_CoreSelectConfig)FindMethodAnyClass("Quantum", "SelectCoreConfiguration", 3);
    g_fnCoreTryGetActiveConfig = (fn_CoreTryGetActiveConfig)FindMethodAnyClass("Quantum", "TryGetActiveCoreConfiguration", 3);
    g_fnCoreSetAtSlot = (fn_CoreSetAtSlot)FindMethodAnyClass("Quantum", "SetCoreAtSlot", 4);
    g_fnCoreSignalChanged = (fn_CoreSignalChanged)FindNestedMethod("Quantum", "Frame", "FrameSignals", "OnCerimCoreChanged", 1);
    g_fnCoreEventChanged = (fn_CoreEventChanged)FindNestedMethod("Quantum", "Frame", "FrameEvents", "CerimCoreChanged", 1);
    LogMsg("CerimCore APIs (Dynamic): GetActive=%p Select=%p TryGetActive=%p SetAtSlot=%p Signal=%p Event=%p",
           g_fnCoreGetActiveConfig, g_fnCoreSelectConfig, g_fnCoreTryGetActiveConfig,
           g_fnCoreSetAtSlot, g_fnCoreSignalChanged, g_fnCoreEventChanged);

    g_fnBossStatsViewSetElementsCount = (fn_BossStatsViewSetElementsCount)FindMethod("Moon.Forsaken", "BossStatsView", "SetElementsCount", 1);
    g_fnBossStatsViewBlend = (fn_BossStatsViewBlend)FindMethod("Moon.Forsaken", "BossStatsView", "BossStatsViewBlend", 2);
    if (!g_fnBossStatsViewBlend) g_fnBossStatsViewBlend = (fn_BossStatsViewBlend)FindMethod("Moon.Forsaken", "BossStatsView", "Blend", 2);
    g_fnBossStatsViewSetTrackedBossEntity = (fn_BossStatsViewSetTrackedBossEntity)FindMethod("Moon.Forsaken", "BossStatsView", "SetTrackedBossEntity", 2);
    g_fnCanvasGroupGetAlpha = (fn_CanvasGroupGetAlpha)FindMethod("UnityEngine", "CanvasGroup", "get_alpha", 0);
    g_fnSliderSetValue = (fn_SliderSetValue)FindMethod("UnityEngine.UI", "Image", "set_fillAmount", 1);
    g_fnGameObjectSetActive = (fn_GameObjectSetActive)FindMethod("UnityEngine", "GameObject", "SetActive", 1);
    LogMsg("BossStatsView APIs: SetCnt=%p Blend=%p Track=%p Alpha=%p Fill=%p Active=%p",
           g_fnBossStatsViewSetElementsCount, g_fnBossStatsViewBlend, g_fnBossStatsViewSetTrackedBossEntity,
           g_fnCanvasGroupGetAlpha, g_fnSliderSetValue, g_fnGameObjectSetActive);

    // 1b) Unlock PTR hardcoded RealmDifficulty override (UseRealmDifficultyOverride = true, override = 1)
    //     Without this, Moon Studios' PTR build forces every realm back to Difficulty 1 on DeserializeRealm
    //     even though SerializeRealm saved the player's chosen difficulty (0/1/2) cleanly to Realm_*.cerimal!
    if (ilStart && ilSize > 0) {
        auto patchBytes = [](uint8_t* dst, const uint8_t* bytes, size_t len) -> bool {
            DWORD oldProt = 0;
            if (!VirtualProtect(dst, len, PAGE_EXECUTE_READWRITE, &oldProt)) return false;
            memcpy(dst, bytes, len);
            FlushInstructionCache(GetCurrentProcess(), dst, len);
            DWORD tmp = 0;
            VirtualProtect(dst, len, oldProt, &tmp);
            return true;
        };
        // Site A: RuntimeConfig builder sets [r14+0x34]=1 & SetFlag(0x8000, true) -> flip r8b to 0 (false)
        static const uint8_t patRdA[] = {
            0x41,0xC6,0x46,0x34,0x01,
            0xE8,0x00,0x00,0x00,0x00,
            0x45,0x33,0xC9,
            0x41,0xB0,0x01,
            0xBA,0x00,0x80,0x00,0x00
        };
        static const char mskRdA[] = "xxxxxx????xxxxxxxxxxx";
        uint8_t* pRdA = FindUniquePatternInRange(ilStart, ilSize, patRdA, mskRdA, sizeof(patRdA));
        bool okA = false;
        if (pRdA) {
            uint8_t zero = 0x00;
            okA = patchBytes(pRdA + 15, &zero, 1);
        }
        // Site B: DeserializeRealm checks `test [rsi+0x30], 0x8000; jbe +0x3a` -> unconditional `jmp +0x3a`
        //         so saved RealmContents.RealmDifficulty ([rdi+0xF0]) is ALWAYS honored on realm load!
        static const uint8_t patRdB[] = {
            0xF7,0x46,0x30,0x00,0x80,0x00,0x00,
            0x76,0x3A,
            0x4C,0x8B,0xB3,0x68,0x03,0x00,0x00
        };
        static const char mskRdB[] = "xxxxxxxxxxxxxxxx";
        uint8_t* pRdB = FindUniquePatternInRange(ilStart, ilSize, patRdB, mskRdB, sizeof(patRdB));
        bool okB = false;
        if (pRdB) {
            uint8_t jmpOp = 0xEB;
            okB = patchBytes(pRdB + 7, &jmpOp, 1);
        }
        LogMsg("PTR RealmDifficulty persist unlock: RuntimeCfgOverride=%s (RVA=0x%llX) DeserializeBranch=%s (RVA=0x%llX)",
               okA ? "OK" : "SKIP", pRdA ? (unsigned long long)((uintptr_t)pRdA - g_gaBase) : 0ULL,
               okB ? "OK" : "SKIP", pRdB ? (unsigned long long)((uintptr_t)pRdB - g_gaBase) : 0ULL);
    }

    // 2) Dynamic RIP-relative extraction from already-resolved IL2CPP methods (100% hotfix-proof!)
    if (ilStart && ilSize > 0) {
        // 2a) MarkStatsDirty + g_miSlotStatsComp + g_fnTryGetStatsComp + g_fnInitRuntimeMetadata
        static const uint8_t patDirty[] = {0xC6,0x80,0x14,0x05,0x00,0x00,0x01, 0x48,0x8B,0x5C,0x24,0x38, 0x48,0x83,0xC4,0x20, 0x5F,0xC3};
        static const char mskDirty[] = "xxxxxxxxxxxxxxxxxx";
        uint8_t* pDirtyTail = FindUniquePatternInRange(ilStart, ilSize, patDirty, mskDirty, sizeof(patDirty));
        if (pDirtyTail && (pDirtyTail - 0x47) >= ilStart) {
            uint8_t* fnDirty = pDirtyTail - 0x47;
            g_fnMarkStatsDirty = (fn_MarkStatsDirty)fnDirty;
            if (fnDirty[0x19] == 0x4C && fnDirty[0x1A] == 0x8B && fnDirty[0x1B] == 0x0D)
                g_miSlotStatsComp = (void**)ResolveRel32(fnDirty + 0x1C);
            if (fnDirty[0x34] == 0xE8)
                g_fnTryGetStatsComp = (fn_TryGetComp)ResolveRel32(fnDirty + 0x35);
            if (fnDirty[0x60] == 0xE8)
                g_fnInitRuntimeMetadata = (fn_InitRuntimeMetadata)ResolveRel32(fnDirty + 0x61);
        }

        // 2b) GetNpcData (self-initializing wrapper: returns NpcData* directly)
        static const uint8_t patNpc[] = {0x48,0x8D,0x48,0x10, 0x45,0x33,0xC0, 0xE8,0,0,0,0, 0x4C,0x8D,0x9C,0x24,0x20,0x01,0x00,0x00};
        static const char mskNpc[] = "xxxxxxxx????xxxxxxxx";
        uint8_t* pNpcMid = FindUniquePatternInRange(ilStart, ilSize, patNpc, mskNpc, sizeof(patNpc));
        if (pNpcMid && (pNpcMid - 0x5B) >= ilStart) {
            g_fnGetNpcData = (fn_GetNpcData)(pNpcMid - 0x5B);
        }

        // 2c) SpawnNpcNearPos (helper2 immediately following unique helper1)
        static const uint8_t patSp1[] = {0x48,0x89,0x5C,0x24,0x08, 0x48,0x89,0x74,0x24,0x10, 0x57, 0x48,0x81,0xEC,0x40,0x01,0x00,0x00, 0x48,0x8B,0xDA, 0x41,0x8B,0xF9};
        static const char mskSp1[] = "xxxxxxxxxxxxxxxxxxxxxxxx";
        uint8_t* pSp1 = FindUniquePatternInRange(ilStart, ilSize, patSp1, mskSp1, sizeof(patSp1));
        if (pSp1) {
            for (size_t k = 0x80; k < 0x140; ++k) {
                if (pSp1[k] == 0xC3 && pSp1[k + 1] == 0xCC) {
                    size_t next = k + 1;
                    while (next < 0x150 && pSp1[next] == 0xCC) ++next;
                    g_fnSpawnNpcNearPos = (fn_SpawnNpcNearPos)(pSp1 + next);
                    break;
                }
            }
        }

        // 2d) SingleBossHealthBarStrategy::Update -> SessMgr, ViewSync, FrameExists, TryGetHealth+mi, TryGetStagger+mi, GetStaggerRatio, TryGetEntityView+mi
        static const uint8_t patSbh[] = {
            0x4C,0x8D,0x45,0xB7, 0x48,0x8B,0xD3, 0x48,0x8B,0xCF, 0xE8,0,0,0,0, 0x84,0xC0, 0x0F,0x84,0,0,0,0,
            0x4C,0x8D,0x45,0xBF, 0x48,0x8B,0xD3, 0x48,0x8B,0xCF, 0xE8
        };
        static const char mskSbh[] = "xxxxxxxxxxx????xxxx????xxxxxxxxxxx";
        uint8_t* pSbh = FindUniquePatternInRange(ilStart, ilSize, patSbh, mskSbh, sizeof(patSbh));
        if (pSbh) {
            if (pSbh[-0x3D] == 0xE8) g_fnGetSessionViewMgr = (fn_GetSessionViewMgr)ResolveRel32(pSbh - 0x3C);
            if (pSbh[-0x28] == 0xE8) g_fnGetViewSync = (fn_GetViewSync)ResolveRel32(pSbh - 0x27);
            if (pSbh[-0x0D] == 0xE8) g_fnFrameExists = (fn_FrameExists)ResolveRel32(pSbh - 0x0C);
            if (pSbh[0x21] == 0xE8) {
                uint8_t* thHealth = ResolveRel32(pSbh + 0x22);
                if (thHealth[0] == 0x4C && thHealth[1] == 0x8B && thHealth[2] == 0x0D && thHealth[7] == 0xE9) {
                    g_miSlotHealthComp = (void**)ResolveRel32(thHealth + 3);
                    g_fnTryGetHealthComp = (fn_TryGetComp)ResolveRel32(thHealth + 8);
                }
            }
            if (pSbh[0x38] == 0xE8) {
                uint8_t* thStagger = ResolveRel32(pSbh + 0x39);
                g_fnTryGetStaggerComp = (fn_TryGetStaggerComp)thStagger;
                if (thStagger[0] == 0x4C && thStagger[1] == 0x8B && thStagger[2] == 0x0D) {
                    g_miSlotStaggerComp = (void**)ResolveRel32(thStagger + 3);
                }
            }
            if (pSbh[0x9C] == 0xE8) g_fnGetStaggerRatio = (fn_GetStaggerRatio)ResolveRel32(pSbh + 0x9D);
            if (pSbh[0xE3] == 0xE8) {
                uint8_t* fnHudHelper = ResolveRel32(pSbh + 0xE4);
                for (size_t i = 0x100; i < 0x260; ++i) {
                    if (fnHudHelper[i] == 0x4C && fnHudHelper[i + 1] == 0x8B && fnHudHelper[i + 2] == 0x0D) {
                        for (size_t k = 7; k < 24; ++k) {
                            if (fnHudHelper[i + k] == 0xE8) {
                                g_miSlotTryGetEntityView = (void**)ResolveRel32(fnHudHelper + i + 3);
                                g_fnTryGetEntityView = (fn_TryGetEntityView)ResolveRel32(fnHudHelper + i + k + 1);
                                break;
                            }
                        }
                        if (g_fnTryGetEntityView) break;
                    }
                }
            }
        }
    }

    // 2e) Extract g_miSlotClassComp/g_fnTryGetClassComp & g_miSlotLevelComp/g_fnTryGetLevelComp from ClassAPI::AddCurrentClassPoints
    if (g_fnAddCurrentClassPoints) {
        const uint8_t* fn = (const uint8_t*)g_fnAddCurrentClassPoints;
        int found = 0;
        for (size_t i = 0x40; i < 0x140 && found < 2; ++i) {
            if (fn[i] == 0x4C && fn[i + 1] == 0x8B && fn[i + 2] == 0x0D && fn[i + 18] == 0xE8) {
                void** miSlot = (void**)ResolveRel32(fn + i + 3);
                uint8_t* target = ResolveRel32(fn + i + 19);
                if (found == 0) {
                    g_miSlotClassComp = miSlot;
                    g_fnTryGetClassComp = (fn_TryGetClassComp)target;
                } else {
                    g_miSlotLevelComp = miSlot;
                    g_fnTryGetLevelComp = (fn_TryGetComp)target;
                }
                ++found;
            }
        }
    }

    // 2f) Extract g_fnItemIsValid from EquipmentComponent::EquipItem
    if (g_fnEquipItem) {
        const uint8_t* fn = (const uint8_t*)g_fnEquipItem;
        for (size_t i = 0x20; i < 0xA0; ++i) {
            if (fn[i] == 0x48 && fn[i+1] == 0x8D && fn[i+2] == 0x4C && fn[i+3] == 0x24 && fn[i+4] == 0x68 && fn[i+5] == 0xE8) {
                g_fnItemIsValid = (fn_ItemIsValid)ResolveRel32(fn + i + 6);
                break;
            }
        }
    }

    // 2h) Player Level & Currency API (v1.2.0: 100% dynamic IL2CPP reflection!)
    g_fnGetPlayerLevelCap = (fn_GetPlayerLevelCap)FindMethod("", "Progression", "GetPlayerLevelCap", 1);
    if (!g_fnGetPlayerLevelCap) g_fnGetPlayerLevelCap = (fn_GetPlayerLevelCap)FindMethodAnyClass("Quantum", "GetPlayerLevelCap", 1);
    g_fnLevelGetLevel = (fn_LevelGetLevel)FindMethod("Quantum", "LevelComponent", "get_Level", 0);
    g_fnInventoryAddGold = (fn_InventoryAddGold)FindMethod("Quantum", "InventoryAPI", "AddGold", 5);
    g_fnInventoryRemoveGold = (fn_InventoryRemoveGold)FindMethod("Quantum", "InventoryAPI", "RemoveGold", 3);

    // Dynamically inspect Quantum.LevelComponent field offsets (subtract 0x10 boxed ValueType header -> raw Quantum ECS offset)
    std::string lvlFieldDump, invFieldDump;
    if (const Il2CppClass* lvlCls = FindClass("Quantum", "LevelComponent")) {
        void* fiter = nullptr;
        while (const FieldInfo* fi = g_il2cpp.class_get_fields(lvlCls, &fiter)) {
            int flags = g_il2cpp.field_get_flags(fi);
            if (flags & 0x10) continue; // skip static
            const char* fnm = g_il2cpp.field_get_name(fi);
            size_t off = g_il2cpp.field_get_offset(fi);
            if (!fnm || off < 0x10) continue;
            size_t rawOff = off - 0x10;
            char fbuf[96];
            snprintf(fbuf, sizeof(fbuf), "%s=0x%zX ", fnm, rawOff);
            lvlFieldDump += fbuf;
            if (strcmp(fnm, "Level") == 0 || strcmp(fnm, "m_level") == 0 || strcmp(fnm, "BaseLevel") == 0) g_offLvlBase = rawOff;
            else if (strcmp(fnm, "m_levelOffset") == 0 || strcmp(fnm, "LevelOffset") == 0) g_offLvlOffset = rawOff;
            else if (strcmp(fnm, "m_experience") == 0 || strcmp(fnm, "Experience") == 0) { g_offLvlExp = rawOff; g_hasLvlExpOff = true; }
        }
    }
    // Dynamically inspect Quantum.HeroInventoryComponent field offsets
    if (const Il2CppClass* invCls = FindClass("Quantum", "HeroInventoryComponent")) {
        void* fiter = nullptr;
        while (const FieldInfo* fi = g_il2cpp.class_get_fields(invCls, &fiter)) {
            int flags = g_il2cpp.field_get_flags(fi);
            if (flags & 0x10) continue;
            const char* fnm = g_il2cpp.field_get_name(fi);
            size_t off = g_il2cpp.field_get_offset(fi);
            if (!fnm || off < 0x10) continue;
            size_t rawOff = off - 0x10;
            if (invFieldDump.size() < 260) {
                char fbuf[96];
                snprintf(fbuf, sizeof(fbuf), "%s=0x%zX ", fnm, rawOff);
                invFieldDump += fbuf;
            }
            if (strcmp(fnm, "Gold") == 0) g_offInvGold = rawOff;
            else if (strcmp(fnm, "CrucibleCurrency") == 0) g_offInvCrucible = rawOff;
        }
    }
    if (!lvlFieldDump.empty()) LogMsg("LevelComponent fields: %s", lvlFieldDump.c_str());
    if (!invFieldDump.empty()) LogMsg("HeroInventoryComponent fields: %s", invFieldDump.c_str());
    // Extract g_miSlotHeroInvComp & g_fnTryGetHeroInvComp from InventoryAPI::RemoveGold (same RIP pattern as 2e)
    if (g_fnInventoryRemoveGold) {
        const uint8_t* fn = (const uint8_t*)g_fnInventoryRemoveGold;
        for (size_t i = 0x10; i < 0x120; ++i) {
            if (fn[i] == 0x4C && fn[i + 1] == 0x8B && fn[i + 2] == 0x0D) {
                for (size_t k = 7; k <= 28 && i + k + 5 < 0x140; ++k) {
                    if (fn[i + k] == 0xE8) {
                        g_miSlotHeroInvComp = (void**)ResolveRel32(fn + i + 3);
                        g_fnTryGetHeroInvComp = (fn_TryGetComp)ResolveRel32(fn + i + k + 1);
                        break;
                    }
                }
                if (g_fnTryGetHeroInvComp) break;
            }
        }
    }
    LogMsg("PlayerProfile API: lvlCap=%p getLvl=%p addGold=%p remGold=%p tryInv=%p (lvlOff=0x%zX/0x%zX/0x%zX invGold=0x%zX)",
           g_fnGetPlayerLevelCap, g_fnLevelGetLevel, g_fnInventoryAddGold, g_fnInventoryRemoveGold, g_fnTryGetHeroInvComp,
           g_offLvlBase, g_offLvlOffset, g_offLvlExp, g_offInvGold);

    // 2i-core) Dynamic reflection of Quantum.AttributesAPI for One-Click Unlock All Cerim Cores
    if (const Il2CppClass* attrApi = FindClass("Quantum", "AttributesAPI")) {
        void* miter = nullptr;
        std::string coreApiDump;
        while (auto m = g_il2cpp.class_get_methods(attrApi, &miter)) {
            const char* mn = g_il2cpp.method_get_name(m);
            if (!mn || !m->methodPointer) continue;
            int pc = (int)g_il2cpp.method_get_param_count(m);
            if (strcmp(mn, "DebugUnlockAllCores") == 0) {
                g_fnDebugUnlockAllCores = m->methodPointer;
                g_debugUnlockAllCoresParams = pc;
            } else if (strcmp(mn, "TryUnlockCoreFromIchor") == 0 && pc == 3) {
                g_fnTryUnlockCoreFromIchor = (fn_TryUnlockCoreFromIchor3)m->methodPointer;
            } else if (strcmp(mn, "TryResearchAllRealmIchorsAtWatcher") == 0 && pc == 2) {
                g_fnTryResearchAllIchors = (fn_TryResearchAllIchors2)m->methodPointer;
            } else if (strcmp(mn, "GrantCerimCoreCurrency") == 0 && pc == 3) {
                g_fnGrantCoreCurrency = (fn_GrantCoreCurrency3)m->methodPointer;
            } else if (strcmp(mn, "TryPurchaseAttributeCore") == 0 && pc == 3) {
                g_fnTryPurchaseCore = (fn_TryPurchaseCore3)m->methodPointer;
            }
            if (strstr(mn, "Unlock") || strstr(mn, "Purchase") || strstr(mn, "Currency") || strstr(mn, "Ichor")) {
                char mb[96];
                snprintf(mb, sizeof(mb), "%s(%d) ", mn, pc);
                if (coreApiDump.size() < 420) coreApiDump += mb;
            }
        }
        LogMsg("AttributesAPI CoreUnlock: debugUnlock=%p(params=%d) unlockFromIchor=%p ichor=%p grantCur=%p buyCore=%p | methods: %s",
               g_fnDebugUnlockAllCores, g_debugUnlockAllCoresParams, g_fnTryUnlockCoreFromIchor, g_fnTryResearchAllIchors, g_fnGrantCoreCurrency, g_fnTryPurchaseCore, coreApiDump.c_str());
    }

    // 2g) Extract g_fnGetEnchantmentsConfig from EnchantmentsAPI::GetGemFusion
    if (void* pGemFus = FindMethod("Quantum", "EnchantmentsAPI", "GetGemFusion", 3)) {
        const uint8_t* fn = (const uint8_t*)pGemFus;
        for (size_t i = 0x20; i < 0x140; ++i) {
            if (fn[i] == 0x33 && fn[i+1] == 0xD2 && fn[i+2] == 0x48 && fn[i+3] == 0x8B && fn[i+4] == 0xCB && fn[i+5] == 0xE8) {
                g_fnGetEnchantmentsConfig = (fn_GetEnchantmentsConfig)ResolveRel32(fn + i + 6);
                break;
            }
        }
    }

    // 2h) Extract g_miSlotWeaponComp & g_fnGetWeaponComp from RunesAPI.Weapon::UnlockSlot(ItemRef)
    if (g_fnWeaponUnlockSlotItem) {
        const uint8_t* fn = (const uint8_t*)g_fnWeaponUnlockSlotItem;
        for (size_t i = 0x20; i < 0xD0; ++i) {
            if (fn[i] == 0x4C && fn[i+1] == 0x8B && fn[i+2] == 0x05 && fn[i+15] == 0xE8) {
                g_miSlotWeaponComp = (void**)ResolveRel32(fn + i + 3);
                g_fnGetWeaponComp = (fn_GetCompOnItemRef)ResolveRel32(fn + i + 16);
                break;
            }
        }
    }

    // 2i) Extract g_miSlotEquipComp & g_fnGetEquipmentComp from BossStatsView::UpdateHudCore
    void* pBossHudMethod = FindMethod("Moon.Forsaken", "BossStatsView", "UpdateHudCore", 3);
    if (pBossHudMethod) {
        const uint8_t* fn = (const uint8_t*)pBossHudMethod;
        for (size_t i = 0x300; i < 0x4A0; ++i) {
            if (fn[i] == 0x4C && fn[i+1] == 0x8B && fn[i+2] == 0x05 && fn[i+7] == 0x49 && fn[i+8] == 0x8B && fn[i+9] == 0xD7 && fn[i+13] == 0xE8) {
                g_miSlotEquipComp = (void**)ResolveRel32(fn + i + 3);
                g_fnGetEquipmentComp = (fn_GetCompOnEntity)ResolveRel32(fn + i + 14);
                break;
            }
        }
    }

    LogMsg("Resolved helpers (Dynamic): EnchCfg=%p EvalCurve=%p GetNpc=%p Dirty=%p SpawnNpc=%p Exists=%p TryHealth=%p TryStats=%p TryClass=%p TryLvl=%p GetEquip=%p GetWep=%p",
           g_fnGetEnchantmentsConfig, g_fnEvalCurve, g_fnGetNpcData, g_fnMarkStatsDirty,
           g_fnSpawnNpcNearPos, g_fnFrameExists, g_fnTryGetHealthComp, g_fnTryGetStatsComp,
           g_fnTryGetClassComp, g_fnTryGetLevelComp, g_fnGetEquipmentComp, g_fnGetWeaponComp);

    // Hook 1: RuntimeAssetResolutionContext::UpdatePendingLoads (17 bytes, Unity Main Thread)
    void* pUpdLoads = FindMethod("", "RuntimeAssetResolutionContext", "UpdatePendingLoads", 0);
    if (pUpdLoads) {
        static const uint8_t exp2[12] = {0x48,0x89,0x5C,0x24,0x10, 0x55, 0x56, 0x57, 0x41,0x56, 0x41,0x57};
        if (InstallDetour("Hook1_UpdatePendingLoads", pUpdLoads, (void*)Hook_UpdatePendingLoads, 17, exp2, 12, (void**)&g_origUpdatePendingLoads)) {
            g_hookOkAssetLoop.store(true);
            LogMsg("Hook 1 OK: UpdatePendingLoads @ %p", pUpdLoads);
        }
    } else {
        LogMsg("WARN: Hook 1 target RuntimeAssetResolutionContext::UpdatePendingLoads not found");
    }

    // Hook 2: Quantum.CommandProcessingSystem::Update (15 bytes, Quantum Sim Main Thread)
    void* pCmdUpd = FindMethod("Quantum", "CommandProcessingSystem", "Update", 1);
    if (pCmdUpd) {
        static const uint8_t exp3[15] = {0x48,0x89,0x5C,0x24,0x08, 0x48,0x89,0x74,0x24,0x10, 0x57, 0x48,0x83,0xEC,0x20};
        if (InstallDetour("Hook2_CommandSysUpdate", pCmdUpd, (void*)Hook_CommandSysUpdate, 15, exp3, 15, (void**)&g_origCommandSysUpdate)) {
            g_hookOkSimLoop.store(true);
            LogMsg("Hook 2 OK: CommandProcessingSystem::Update @ %p", pCmdUpd);
        }
    } else {
        LogMsg("WARN: Hook 2 target CommandProcessingSystem::Update not found");
    }

    // Hook 3: Quantum.StatsComponent::GetStat (16 bytes, Boss/Enemy MaxHealth multiplier)
    {
        void* pGetStat = FindMethod("Quantum", "StatsComponent", "GetStat", 4);
        static const uint8_t exp4[16] = {0x48,0x89,0x5C,0x24,0x08, 0x57, 0x48,0x81,0xEC,0x90,0x00,0x00,0x00, 0x48,0x8B,0xFA};
        if (pGetStat && InstallDetour("Hook3_StatsGetStat", pGetStat, (void*)Hook_GetStatValue, 16, exp4, 16, (void**)&g_origGetStatValue)) {
            g_hookOkStatMult.store(true);
            LogMsg("Hook 3 OK: StatsComponent::GetStatValue @ %p (BossHpMultiplier=%.2fx, EnemyHpMultiplier=%.2fx)",
                   pGetStat, g_bossHpMultiplier.load(std::memory_order_relaxed), g_enemyHpMultiplier.load(std::memory_order_relaxed));
        } else if (!pGetStat) {
            LogMsg("WARN: Hook 3 target StatsComponent::GetStat not found (HP multiplier disabled)");
        }
    }

    // Hook 4: Moon.Forsaken.BossStatsView::UpdateHudCore (17 bytes, native Boss Health Bar for summoned Bosses)
    {
        void* pBossHud = FindMethod("Moon.Forsaken", "BossStatsView", "UpdateHudCore", 3);
        static const uint8_t exp5[17] = {
            0x48,0x89,0x5C,0x24,0x10,
            0x48,0x89,0x74,0x24,0x18,
            0x55, 0x57, 0x41,0x56,
            0x48,0x8B,0xEC
        };
        if (pBossHud && InstallDetour("Hook4_BossStatsViewUpdateHudCore", pBossHud, (void*)Hook_BossStatsViewUpdateHudCore, 17, exp5, 17, (void**)&g_origBossStatsViewUpdateHudCore)) {
            g_hookOkBossHud.store(true);
            LogMsg("Hook 4 OK: BossStatsView::UpdateHudCore @ %p", pBossHud);
        } else if (!pBossHud) {
            LogMsg("WARN: Hook 4 target BossStatsView::UpdateHudCore not found (summoned Boss HUD patch disabled)");
        }
    }

    // Detach InitThread from IL2CPP VM cleanly so GC/exit never hangs!
    if (attachedThread && g_il2cpp.thread_detach) {
        g_il2cpp.thread_detach(attachedThread);
        attachedThread = nullptr;
    }

    InstallInputBlockerHooks();
    CreateThread(nullptr, 0, HotkeyThread, nullptr, 0, nullptr);
    Sleep(1200);
    PrelaunchOverlayHidden();

    ShowToast(L"恶意不息内置修改器已加载", L"F7 / Home 打开全物品图鉴、装备工坊与职业洞察");
    return 0;
}

BOOL WINAPI DllMain(HINSTANCE hInst, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hInst);
        InitializeCriticalSection(&g_logCs);
        InitializeCriticalSection(&g_toastCs);
        GetModuleFileNameA(hInst, g_gameDir, MAX_PATH);
        char* slash = strrchr(g_gameDir, '\\');
        if (slash) *(slash + 1) = '\0';
        snprintf(g_iniPath, MAX_PATH, "%sWickedInsight.ini", g_gameDir);
        snprintf(g_logPath, MAX_PATH, "%sWickedInsight.log", g_gameDir);
        snprintf(g_uiHtmlPath, MAX_PATH, "%sWickedTrainerUI.html", g_gameDir);
        snprintf(g_overlayExePath, MAX_PATH, "%sWickedTrainerOverlay.exe", g_gameDir);
        snprintf(g_buildsPath, MAX_PATH, "%sWickedBuilds.json", g_gameDir);
        LoadConfig();
        LoadBuildsFromDisk();
        CreateThread(nullptr, 0, InitThread, nullptr, 0, nullptr);
    } else if (reason == DLL_PROCESS_DETACH) {
        g_shutdown.store(true);
    }
    return TRUE;
}
