#pragma once

// 캐릭터 행동
#define DTAG_ABILITY_ACTION_EQUIP FGameplayTag::RequestGameplayTag(FName("Ability.Action.Equip"))
#define DTAG_ABILITY_ACTION_MELEEATTACK FGameplayTag::RequestGameplayTag(FName("Ability.Action.MeleeAttack"))
#define DTAG_ABILITY_ACTION_HEAVYATTACK FGameplayTag::RequestGameplayTag(FName("Ability.Action.HeavyAttack"))
#define DTAG_ABILITY_ACTION_COMBOATTACK FGameplayTag::RequestGameplayTag(FName("Ability.Action.ComboAttack"))
#define DTAG_ABILITY_ACTION_RANGEDATTACK FGameplayTag::RequestGameplayTag(FName("Ability.Action.RangedAttack"))
#define DTAG_ABILITY_ACTION_DODGEATTACK FGameplayTag::RequestGameplayTag(FName("Ability.Action.DodgeAttack"))
#define DTAG_ABILITY_ACTION_TRIPLECOMBOATTACK FGameplayTag::RequestGameplayTag(FName("Ability.Action.TripleComboAttack"))
#define DTAG_EVENT_COLLISION FGameplayTag::RequestGameplayTag(FName("Event.Collision"))
#define DTAG_EVENT_COLLISION_ENABLE FGameplayTag::RequestGameplayTag(FName("Event.Collision.Enable"))
#define DTAG_EVENT_COLLISION_ENABLE_LEFT FGameplayTag::RequestGameplayTag(FName("Event.Collision.Enable.Left"))
#define DTAG_EVENT_COLLISION_ENABLE_RIGHT FGameplayTag::RequestGameplayTag(FName("Event.Collision.Enable.Right"))

#define DTAG_EVENT_COLLISION_DISABLE FGameplayTag::RequestGameplayTag(FName("Event.Collision.Disable"))
#define DTAG_EVENT_COLLISION_DISABLE_LEFT FGameplayTag::RequestGameplayTag(FName("Event.Collision.Disable.Left"))
#define DTAG_EVENT_COLLISION_DISABLE_RIGHT FGameplayTag::RequestGameplayTag(FName("Event.Collision.Disable.Right"))

#define DTAG_EVENT_POOL_MUZZLEFLASH FGameplayTag::RequestGameplayTag(FName("Event.Pool.MuzzleFlash"))

#define DTAG_EVENT_HIT_TARGET FGameplayTag::RequestGameplayTag(FName("Event.Hit.Target"))
#define DTAG_EVENT_HIT_REACT FGameplayTag::RequestGameplayTag(FName("Event.Hit.React"))

// 패링
#define DTAG_ACTION_MONSTER_PARRINGSTUN FGameplayTag::RequestGameplayTag(FName("Action.Monster.ParringStun"))
#define DTAG_STATE_PARRINGSTUNNED FGameplayTag::RequestGameplayTag(FName("State.ParringStunned"))
#define DTAG_EVENT_ATTACK_PARRIED FGameplayTag::RequestGameplayTag(FName("Event.Attack.Parried"))

#define DTAG_ABILITY_ACTION_CRACKSKILL FGameplayTag::RequestGameplayTag(FName("Ability.Skill.CrackSkill"))
#define DTAG_ABILITY_ACTION_CRACKSKILLRIGHT FGameplayTag::RequestGameplayTag(FName("Ability.Skill.CrackSkill.Right"))
#define DTAG_ABILITY_ACTION_CRACKSKILLLEFT FGameplayTag::RequestGameplayTag(FName("Ability.Skill.CrackSkill.Left"))

#define DTAG_ABILITY_ACTION_TWOCRACKSKILL FGameplayTag::RequestGameplayTag(FName("Ability.Skill.TwoCrackSkill"))