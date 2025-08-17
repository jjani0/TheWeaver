#pragma once

#include "GameplayTagContainer.h"

#define DTAG_COOLDOWN FGameplayTag::RequestGameplayTag(FName("Cooldown"))

// 설치형 스킬 태그 정의
#define DTAG_STATE_ISCASTING FGameplayTag::RequestGameplayTag(FName("Character.State.IsCasting"))

#define DTAG_SKILL_FLAMEDASH FGameplayTag::RequestGameplayTag(FName("Character.Skill.Active.FlameDash"))
#define DTAG_SKILL_VINEBIND FGameplayTag::RequestGameplayTag(FName("Character.Skill.Active.VineBind"))

// 플레이어 액션
#define DTAG_ACTION_DODGE FGameplayTag::RequestGameplayTag(FName("Character.Action.Dodge"))
#define DTAG_ACTION_BLOCK FGameplayTag::RequestGameplayTag(FName("Character.Action.Block"))
#define DTAG_ACTION_PARRY FGameplayTag::RequestGameplayTag(FName("Character.Action.Parry"))
#define DTAG_ACTION_LASTHIT FGameplayTag::RequestGameplayTag(FName("Attack.Combo.LastHit"))
#define DTAG_ACTION_ATTACKHITCHECK_BODY FGameplayTag::RequestGameplayTag(FName("Character.Action.AttackHitCheck.Body"))
#define DTAG_ACTION_GETUPINPUT FGameplayTag::RequestGameplayTag(FName("Character.Action.GetUpInput"))

//상태 (State)
#define DTAG_STATE_ISATTACKING		FGameplayTag::RequestGameplayTag(FName("Character.State.IsAttacking"))
#define DTAG_STATE_ISIDLE			FGameplayTag::RequestGameplayTag(FName("Character.State.IsIdle"))
#define DTAG_STATE_ISJUMPING		FGameplayTag::RequestGameplayTag(FName("Character.State.IsJumping"))
#define DTAG_STATE_ISSPRINTING		FGameplayTag::RequestGameplayTag(FName("Character.State.IsSprinting"))
#define DTAG_STATE_ISCROUCHING		FGameplayTag::RequestGameplayTag(FName("Character.State.IsCrouching"))
#define DTAG_STATE_STAMINAEXHAUSTED	FGameplayTag::RequestGameplayTag(FName("Character.State.StaminaExhausted"))
#define DTAG_STATE_PERFECTDODGED FGameplayTag::RequestGameplayTag(FName("Character.State.PerfectDodged"))
#define DTAG_STATE_ISBLOCKING		FGameplayTag::RequestGameplayTag(FName("Character.State.IsBlocking"))
#define DTAG_STATE_PARRYED FGameplayTag::RequestGameplayTag(FName("Character.State.Parryed"))
#define DTAG_STATE_HITREACTION FGameplayTag::RequestGameplayTag(FName("Character.State.HitReaction"))
#define DTAG_STATE_KNOCKDOWN FGameplayTag::RequestGameplayTag(FName("Character.State.Knockdown"))
#define DTAG_STATE_KNOCKINGDOWN FGameplayTag::RequestGameplayTag(FName("Character.State.KnockingDown")) // 넘어지는 중
#define DTAG_STATE_BUSY FGameplayTag::RequestGameplayTag(FName("Character.State.Busy"))
#define DTAG_STATE_ISDOWNED FGameplayTag::RequestGameplayTag(FName("Character.State.IsDowned")) // 넘어진 상태

// 무적 상태
#define DTAG_STATE_INVINCIBLE FGameplayTag::RequestGameplayTag(FName("Character.State.Invincible"))
#define DTAG_STATE_INVINCIBLE_PERFECTDODGE FGameplayTag::RequestGameplayTag(FName("Character.State.Invincible.PerfectDodge"))
#define DTAG_STATE_INVINCIBLE_PARRYABLE FGameplayTag::RequestGameplayTag(FName("Character.State.Invincible.Parryable"))


// 어빌리티 
#define DTAG_ABILITY_SPRINT			FGameplayTag::RequestGameplayTag(FName("Ability.Sprint"))

//액션 
#define DTAG_ACTION_ATTACKHITCHECK	FGameplayTag::RequestGameplayTag(FName("Character.Action.AttackHitCheck")) // 트레이스 기반
#define DTAG_ACTION_ATTACKHIT	FGameplayTag::RequestGameplayTag(FName("Character.Action.AttackHit")) // Weapon 기반

// 플레이어 상태
// 무기 상태
#define DTAG_STATE_MELEE_EQUIPPED	FGameplayTag::RequestGameplayTag(FName("State.Weapon.MeleeEquipped"))	// 근거리 무기 상태
#define DTAG_STATE_RANGED_EQUIPPED	FGameplayTag::RequestGameplayTag(FName("State.Weapon.RangedEquipped"))	// 원거리 무기 상태
// 무기 장착 상태
#define DTAG_STATE_EQUIP_MELEE FGameplayTag::RequestGameplayTag(FName("Character.State.Equip.Melee"))
#define DTAG_STATE_EQUIP_RANGED FGameplayTag::RequestGameplayTag(FName("Character.State.Equip.Ranged"))
#define DTAG_STATE_EQUIP FGameplayTag::RequestGameplayTag(FName("Character.State.Equip"))
#define DTAG_STATE_UNEQUIPED FGameplayTag::RequestGameplayTag(FName("Character.State.Unequiped"))

// 플레이어 상태
// 무기 액션 어빌리티 에셋 태그
#define DTAG_ACTION_EQUIP FGameplayTag::RequestGameplayTag(FName("Character.Action.Equip"))
#define DTAG_ACTION_UNEQUIP FGameplayTag::RequestGameplayTag(FName("Character.Action.Unequip"))

#define DTAG_EVENT_HIT_PLAYER FGameplayTag::RequestGameplayTag(FName("Event.Hit.Player"))
#define DTAG_EVENT_HIT_KNOCKBACK FGameplayTag::RequestGameplayTag(FName("Event.Hit.KnockBack"))
