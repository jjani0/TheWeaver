// Fill out your copyright notice in the Description page of Project Settings.

#include "DGAInstallSkillBase.h"
#include "DATInstallMagicCircle.h"
#include "DLogger.h"

UDGAInstallSkillBase::UDGAInstallSkillBase()
	:Radius(100), MaxDistance(5000)
{
	
}

void UDGAInstallSkillBase::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
								   const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	AT = UDATInstallMagicCircle::CreateATInstallMagicCircle(this,TEXT("MagicCircle"),
														DecalMagicCircle, Radius, MaxDistance);
	AT->ReadyForActivation();
	
}

void UDGAInstallSkillBase::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

	// DecalMagicCircle = nullptr;//?????????????????????????????
}

void UDGAInstallSkillBase::ConfirmMagicCircle()
{
	if (AT)
	{
		FVector CircleClocation = AT->ConfirmMaginCircle();
		AT = nullptr;

		OnConfirmedMagicCircle(CircleClocation);
	}
}

void UDGAInstallSkillBase::OnConfirmedMagicCircle( const FVector& Location)
{
	// 타겟 액터 생성하여. Location과 Radius를 이용해 해당 범위에 있는 액터들을 모두 구한다.
	DLOG(TEXT("OnConfirmedMagicCircle"));
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, false, false);
}
