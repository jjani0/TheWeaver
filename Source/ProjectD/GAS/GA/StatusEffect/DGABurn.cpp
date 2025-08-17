#include "DGABurn.h"
#include "DTags.h"
#include "DLogger.h"

UDGABurn::UDGABurn()
{
	InitTag(DTAG_DEBUFF_BURN);
}

void UDGABurn::PostActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::PostActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	FGameplayEffectSpecHandle SpecHandle = MakeOutgoingGameplayEffectSpec(Effect, EffectLevel);
	// 데이터 추가.
	SpecHandle.Data->SetSetByCallerMagnitude(DTAG_DATA_PERCENT, BurnPercent);
	ActiveEffectDurationUpdate(Effect, SpecHandle);

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}
