#include "DGAPoison.h"
#include "DTags.h"
#include "DLogger.h"

UDGAPoison::UDGAPoison()
{
	InitTag(DTAG_DEBUFF_POISON);
}

void UDGAPoison::PostActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::PostActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	FGameplayEffectSpecHandle PoisonSpecHandle = MakeOutgoingGameplayEffectSpec(PoisonEffect, EffectLevel);
	PoisonSpecHandle.Data->SetSetByCallerMagnitude(DTAG_DATA_PERCENT, PoisonPercent);
	ActiveEffectDurationUpdate(PoisonEffect, PoisonSpecHandle);

	FGameplayEffectSpecHandle HealBanSpecHandle = MakeOutgoingGameplayEffectSpec(HealBanEffect, EffectLevel);
	ActiveEffectDurationUpdate(HealBanEffect, HealBanSpecHandle);
	
	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}
