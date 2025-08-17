// Fill out your copyright notice in the Description page of Project Settings.


#include "DECSimpleDamage.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "DCharacterAttr.h"
#include "AbilitySystemComponent.h"
#include "DCharacter.h"
#include "GameplayEffectTypes.h"
#include "DLogger.h"
#include "DPlayer.h"
#include "DTags.h"
#include "ElementUtility.h"

bool UDECSimpleDamage::InvincibleCheck(UAbilitySystemComponent* TargetASC) const
{
	// 너 무적이니?
	if (TargetASC->HasMatchingGameplayTag(DTAG_STATE_INVINCIBLE))
	{
		// 너 완벽환 회피중이라 무적이니?
		if (TargetASC->HasMatchingGameplayTag(DTAG_STATE_INVINCIBLE_PERFECTDODGE))
		{
			// [개선사항]
			// 여기도 아래있는 패리처럼, 퍼펙트 닷지 어빌리티를 활성화하면,
			// 그 퍼펙트 닷지 어빌리티가 스스로 게임플레이큐 활성화 하게 하는 구조가 더 좋아보임.
			// FGameplayTagContainer ParryTags;
			// ParryTags.AddTag(DTAG_ACTION_PARRY);
			// TargetASC->TryActivateAbilitiesByTag(ParryTags);
			//
			// 완벽한 회피에 성공했다는 태그 남김. (회피중 적 타격 완벽히회피 -> 부가효과를 위한 상태남김)
			if (TargetASC->HasMatchingGameplayTag(DTAG_STATE_PERFECTDODGED) == false)
			{
				// 여러개 중첩되지 않도록.
				ADPlayer* Player = Cast<ADPlayer>(TargetASC->GetAvatarActor());
				if (Player)
				{
					Player->SetWorldDilation(0.5f);
				}
				TargetASC->AddLooseGameplayTag(DTAG_STATE_PERFECTDODGED);
			}
			
			// GC 파티클 + 소리
			TargetASC->ExecuteGameplayCue(DTAG_GC_PERFECTDODGE);
			
		}
		else if (TargetASC->HasMatchingGameplayTag(DTAG_STATE_INVINCIBLE_PARRYABLE))
		{
			// 패리가능한 상태인가? (방어하고 0.n초 이내일때만 유지되는 태그)
			FGameplayTagContainer ParryTags;
			ParryTags.AddTag(DTAG_ACTION_PARRY);
			TargetASC->TryActivateAbilitiesByTag(ParryTags);
		}
		return true;
	}

	return false;
}
// 속성 데미지 계산이랑, 막기데미지 계산 분리해주면 더 좋을듯?
float UDECSimpleDamage::ApplyDamage(const FGameplayEffectCustomExecutionParameters& ExecutionParams,
	FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();
	UAbilitySystemComponent* SourceASC = ExecutionParams.GetSourceAbilitySystemComponent();
	UAbilitySystemComponent* TargetASC = ExecutionParams.GetTargetAbilitySystemComponent();
	AActor* SourceActor = SourceASC->GetAvatarActor();
	AActor* TargetActor = TargetASC->GetAvatarActor();
	
	float Damage = Spec.GetSetByCallerMagnitude(DTAG_DATA_DAMAGE, true, 0);
	float FinalDamage = 0.f;

	if (Damage != 0)
	{
		float Multiplier = 1.f;

		// 상성에 따른 데미지 계수 구하기.
		FGameplayTagContainer AssetTags;
		Spec.GetAllAssetTags(AssetTags);

		// 태그 캡처
		const FGameplayTagContainer* SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
		const FGameplayTagContainer* TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();

		// 공격속성을 GE의 AssetTags에서 구하는 이유? : 플레이어가 다른 속성의 공격 스킬을 사용 할 수 있기 때문에.
		// 플레이어의 오행타입이 아닌, 플레이어가 한 공격 효과인 GE의 오행타입을 구해야 한다.
		FGameplayTag AttackElementTag = FElementUtility::GetFirstTagInCategory(&AssetTags, DTAG_FIVEELEMENT_CATEGORY);
		FGameplayTag TargetElementTag = FElementUtility::GetFirstTagInCategory(TargetTags, DTAG_FIVEELEMENT_CATEGORY);
		if (AttackElementTag.IsValid() && TargetElementTag.IsValid())
		{
			Multiplier *= FElementUtility::GetElementalDamageMultiplier(AttackElementTag, TargetElementTag);
		}

		Multiplier *= FElementUtility::GetAdditionalEDM(AttackElementTag, TargetTags);

		if (IsBlocking(TargetASC))
		{
			// 이 막았을때 데미지 감소 비율도 다른데서 가져오는 구조가 좋을 것 같다.
			// 캐릭터 어트리뷰트에 있으면 좋지 않았을까?
			// 막기 데미지 감소율같은? 그러면 나중에 장비나, 패시브 스킬로 강화도 간편하지.
			Multiplier *= 0.5;
		}
		
		// 최종 데미지 계산
		FinalDamage = Damage * Multiplier;
		// 데미지 로그.
		DLogger::DLogDamage(SourceActor, AttackElementTag,TargetActor, TargetElementTag, FinalDamage);
			
		OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(
			UDCharacterAttr::GetDamageAttribute(), EGameplayModOp::Additive, FinalDamage));
	}

	return FinalDamage;
}

void UDECSimpleDamage::ApplyStatusEffect(const FGameplayEffectCustomExecutionParameters& ExecutionParams) const
{
	const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();
	UAbilitySystemComponent* SourceASC = ExecutionParams.GetSourceAbilitySystemComponent();
	UAbilitySystemComponent* TargetASC = ExecutionParams.GetTargetAbilitySystemComponent();
	AActor* SourceActor = SourceASC->GetAvatarActor();
	AActor* TargetActor = TargetASC->GetAvatarActor();
	
	FGameplayTagContainer AssetTags;
	Spec.GetAllAssetTags(AssetTags);

	FGameplayTag DebuffTag = FGameplayTag::EmptyTag;
	for (const FGameplayTag& Tag : AssetTags)
	{
		if (Tag.MatchesTag(DTAG_DEBUFF))
		{
			DebuffTag = Tag;
		}
	}

	if (DebuffTag.IsValid())
	{
		float FloatValue = Spec.GetSetByCallerMagnitude(DTAG_DATA_LEVEL, false, 1);
		uint8 EffectLevel = FMath::Clamp(FMath::RoundToInt(FloatValue), 0, 255);
		
		ADCharacter* Character = Cast<ADCharacter>(SourceActor);
		Character->GiveStatusEffect(TargetActor, DebuffTag, EffectLevel);
	}
	
}

bool UDECSimpleDamage::IsBlocking(UAbilitySystemComponent* TargetASC) const
{
	// 너 막는중이니?
	if (TargetASC->HasMatchingGameplayTag(DTAG_STATE_ISBLOCKING))
	{
		return true;
	}
	return false;
}

void UDECSimpleDamage::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams,
                                              FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	Super::Execute_Implementation(ExecutionParams, OutExecutionOutput);

	// Source의 공격 속성이랑 데미지를 구해서 Target의 메타 어트리뷰트(데미지)를 변경한다.

	// ASC, Actor들은 코드 참고용으로 남겨둡니다.
	UAbilitySystemComponent* SourceASC = ExecutionParams.GetSourceAbilitySystemComponent();
	UAbilitySystemComponent* TargetASC = ExecutionParams.GetTargetAbilitySystemComponent();
	
	// 누워있으면 데미지 무시
	if (TargetASC && TargetASC->HasMatchingGameplayTag(DTAG_STATE_ISDOWNED))
	{
		return;
	}
	
	if (SourceASC && TargetASC)
	{
		ADCharacter* SourceCharacter = Cast<ADCharacter>(SourceASC->GetAvatarActor());
		ADCharacter* TargetCharacter =  Cast<ADCharacter>(TargetASC->GetAvatarActor());

		if (SourceCharacter && TargetCharacter)
		{
			if (InvincibleCheck(TargetASC))
			{
				// 무적이니까 그만 진행.
				if (TargetASC->HasMatchingGameplayTag(DTAG_STATE_INVINCIBLE_PARRYABLE))
				{
					FGameplayEventData Payload;
					Payload.EventTag = DTAG_EVENT_ATTACK_PARRIED; 
					UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(SourceCharacter, DTAG_EVENT_ATTACK_PARRIED, Payload);
				}
				return;
			}

			ApplyStatusEffect(ExecutionParams);
			
			float FinalDamage = ApplyDamage(ExecutionParams, OutExecutionOutput);
			if (FinalDamage > 0.f && TargetCharacter)
			{
				// 플레이어쪽에서 공격시 스스로 느려지게 하는게 더 좋은 구조
				// 플레이어만 공격자 공격 애니메이션 속도 조절.
				if (SourceCharacter->IsA(ADPlayer::StaticClass()))
				{
					SourceCharacter->ApplyHitStop(0.05, 0.1);
				}
				
				if (IsBlocking(TargetASC))
				{
					// 스태미너 감소.
					OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(UDCharacterAttr::GetStaminaAttribute(), EGameplayModOp::Additive, -10));
				}
				
				const FGameplayTag HitReactTag = DTAG_EVENT_HIT_TARGET;
				
				FGameplayEventData Payload;
				Payload.EventTag = HitReactTag;
				Payload.Instigator = SourceCharacter;
				Payload.Target = TargetCharacter;
				
				UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(TargetCharacter, HitReactTag, Payload);
				
			}
		}
	}
}
