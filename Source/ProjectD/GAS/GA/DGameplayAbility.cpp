// Fill out your copyright notice in the Description page of Project Settings.


#include "DGameplayAbility.h"
#include "DDataTags.h"
#include "AbilitySystemComponent.h"
#include "DCharacterAttr.h"

void UDGameplayAbility::InitTag(const FGameplayTag& InTag)
{
	if (InTag.IsValid())
	{
		// 요놈 어빌리티를 활성화 시키기 위한 태그.
		FGameplayTagContainer tags;
		tags.AddTag(InTag);
		SetAssetTags(tags);

		// 어빌리티 활성화중일 때, 담겨질 태그. 
		ActivationOwnedTags.AddTag(InTag);
		
		// 태그를 이벤트로 트리커하기 위해 추가.
		FAbilityTriggerData TriggerData;	//EGameplayAbilityTriggerSource::GameplayEvent 디폴트임.
		TriggerData.TriggerTag = InTag;
		AbilityTriggers.Add(TriggerData);
	}
}

bool UDGameplayAbility::CheckCost(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	FGameplayTagContainer* OptionalRelevantTags) const
{
	// if (!Super::CheckCost(Handle, ActorInfo, OptionalRelevantTags)) return false;

	float CostFloat = CostStamina.GetValueAtLevel(GetAbilityLevel());
	if (0 <= CostFloat) return true;
	
	UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get();
	if (ASC)
	{
		const UDCharacterAttr* AttrSet = ASC->GetSet<UDCharacterAttr>();
		if (AttrSet)
		{
			float CurrentStamina = AttrSet->GetStamina();
			return CurrentStamina >= -CostFloat;
		}
	}

	return false;
}

void UDGameplayAbility::ApplyCost(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo) const
{
	//Super::ApplyCost(Handle, ActorInfo, ActivationInfo);
	
	UGameplayEffect* CostEfect = GetCostGameplayEffect();
	float CostFloat = CostStamina.GetValueAtLevel(GetAbilityLevel());
	
	if (CostEfect && CostFloat < 0)
	{
		FGameplayEffectSpecHandle SpecHandle =
			MakeOutgoingGameplayEffectSpec(CostEfect->GetClass(), GetAbilityLevel());
		
		SpecHandle.Data->SetSetByCallerMagnitude(DTAG_DATA_COST, CostFloat);
		ApplyGameplayEffectSpecToOwner(Handle, ActorInfo, ActivationInfo, SpecHandle);
	}
	
}

UGameplayEffect* UDGameplayAbility::GetCooldownGameplayEffect() const
{
	return Super::GetCooldownGameplayEffect();
}

const FGameplayTagContainer* UDGameplayAbility::GetCooldownTags() const
{
	return &CooldownTags;
}

void UDGameplayAbility::ApplyCooldown(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) const
{
	// Super::ApplyCooldown(Handle, ActorInfo, ActivationInfo);

	UGameplayEffect* CooldownEffect = GetCooldownGameplayEffect();

	if (CooldownEffect)
	{
		FGameplayEffectSpecHandle SpecHandle =
			MakeOutgoingGameplayEffectSpec(CooldownEffect->GetClass(), GetAbilityLevel());
		// 어빌리티마다 다른 쿨다운 적용을 위해
		
		float CooldownFloat = Cooldown.GetValueAtLevel(GetAbilityLevel());
		SpecHandle.Data->SetSetByCallerMagnitude(DTAG_DATA_COOLDOWN, CooldownFloat);
		// 태그등록해줘
		SpecHandle.Data.Get()->DynamicGrantedTags.AppendTags(CooldownTags);
		
		ApplyGameplayEffectSpecToOwner(Handle, ActorInfo, ActivationInfo, SpecHandle);
	}

}

void UDGameplayAbility::OnAvatarSet(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnAvatarSet(ActorInfo, Spec);

	// 블루프린트에서 설정한 CooldownTag를 CooldownTags에 등록
	if (CooldownTag.IsValid())
	{
		CooldownTags.AddTag(CooldownTag);
		ActivationBlockedTags.AddTag(CooldownTag);
	}
	
}

UDGameplayAbility::UDGameplayAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	Cooldown = 0.f;
}

void UDGameplayAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

}
