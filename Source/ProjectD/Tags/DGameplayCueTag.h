#pragma once
#include "GameplayTagContainer.h"
 
// 플레이어 액션
#define DTAG_GC_PERFECTDODGE FGameplayTag::RequestGameplayTag(FName("GameplayCue.PerfectDodge"), false)
#define DTAG_GC_PARRY FGameplayTag::RequestGameplayTag(FName("GameplayCue.Parry"), false)
#define DTAG_GC_ATTACK_HIT_NORMAL FGameplayTag::RequestGameplayTag(FName("GameplayCue.Attack.Hit.Normal"), false)
#define DTAG_GC_HIT_IMPACT FGameplayTag::RequestGameplayTag(FName("GameplayCue.HitImpact"), false)
#define DTAG_GC_BLOCKING FGameplayTag::RequestGameplayTag(FName("GameplayCue.Blocking"), false)

// 상태효과
#define DTAG_GC_GRAVITYBOOSTING FGameplayTag::RequestGameplayTag(FName("GameplayCue.GravityBoosting"), false)
#define DTAG_GC_BURNING FGameplayTag::RequestGameplayTag(FName("GameplayCue.Burning"), false)
#define DTAG_GC_STURNING FGameplayTag::RequestGameplayTag(FName("GameplayCue.Sturning"), false)
#define DTAG_GC_BINDINGWOOD FGameplayTag::RequestGameplayTag(FName("GameplayCue.BindingWood"), false)
#define DTAG_GC_BINDINGMETAL FGameplayTag::RequestGameplayTag(FName("GameplayCue.BindingMetal"), false)
#define DTAG_GC_BINDINGEARTH FGameplayTag::RequestGameplayTag(FName("GameplayCue.BindingEarth"), false)
#define DTAG_GC_POISONING FGameplayTag::RequestGameplayTag(FName("GameplayCue.Poisoning"), false)
#define DTAG_GC_POISONINGHEALBAN FGameplayTag::RequestGameplayTag(FName("GameplayCue.PoisoningHealban"), false)
#define DTAG_GC_GRAVITYBOOSTING FGameplayTag::RequestGameplayTag(FName("GameplayCue.GravityBoosting"), false)

// 스킬
#define DTAG_GC_SKILL_FLAMEDASH FGameplayTag::RequestGameplayTag(FName("GameplayCue.FlameDash"), false)
#define DTAG_GC_SKILL_FLAMEDASH_HIT FGameplayTag::RequestGameplayTag(FName("GameplayCue.FlameDash.Hit"), false)

#define DTAG_GC_SKILL_VINEBIND FGameplayTag::RequestGameplayTag(FName("GameplayCue.VineBind"), false)
