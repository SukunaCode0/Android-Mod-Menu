// ModMenu.cpp — LGL glue (classic template shape)
// Paste AFTER your template includes. Requires KittyMemory + And64InlineHook.
#include "Patches.h"
#include "And64InlineHook/And64InlineHook.hpp"
#include "KittyMemory/KittyMemory.h"

// ---- hook example: 10x player damage ----
// Check signature in IDA/Ghidra at PlayerDealHit (0xF82854) and fix types.
float damageMult = 10.0f; bool damageMultOn = true;
float (*old_PlayerDealHit)(void*, void*, float) = nullptr;
float new_PlayerDealHit(void* a, void* b, float dmg){ if(damageMultOn) dmg *= damageMult; return old_PlayerDealHit(a,b,dmg); }

// ---- dev-call example: BattleCheats are normal il2cpp methods ----
// Find BattleCheats::SetPlayerHealth (0xF918F4) via dump.cs, hook or call it
// from a Button feature after resolving the instance (see BattleCheats::FindBM).

// LGL feature list (names must match your menu indices)
std::vector<std::string> getFeatureList() {
  return {
    "0_Toggle_God Mode (no enemy damage)",
    "1_Toggle_No DoT damage",
    "2_Toggle_No tension/lust damage",
    "3_Slider_Damage x10 (hook example)",
  };
}

void handleFeature(int index, bool state, int value) {
  // LGL calls this per toggle/slider/button
  int n = 0;
  // God Mode (no enemy damage) (0xF82D00 <- C0 03 5F D6)
  // if(n==INDEX) { state ? God_Mode__no_enemy_damage__patch.Modify() : God_Mode__no_enemy_damage__patch.Restore(); }
  // No DoT damage (0xF83334 <- C0 03 5F D6)
  // if(n==INDEX) { state ? No_DoT_damage_patch.Modify() : No_DoT_damage_patch.Restore(); }
  // No tension/lust damage (0xF7D2E8 <- C0 03 5F D6)
  // if(n==INDEX) { state ? No_tension_lust_damage_patch.Modify() : No_tension_lust_damage_patch.Restore(); }
  // Damage x10 (hook example): hook armed at install; toggle sets damageMultOn
  // if(n==INDEX && "Damage x10 (hook example)") damageMultOn = state;
  (void)n; (void)state; (void)value;
}

// Install hooks once lib is loaded (call from hack thread after libil2cpp.so appears):
void InstallHooks() {
  A64HookFunction((void*)KittyMemory::getAbsoluteAddress("libil2cpp.so", 0xF82854), (void*)new_PlayerDealHit, (void**)&old_PlayerDealHit);
}
