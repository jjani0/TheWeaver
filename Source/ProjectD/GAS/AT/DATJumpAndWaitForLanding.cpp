// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/AT/DATJumpAndWaitForLanding.h"
#include "GameFramework/Character.h"


UDATJumpAndWaitForLanding::UDATJumpAndWaitForLanding()
{
}

UDATJumpAndWaitForLanding* UDATJumpAndWaitForLanding::CreateTask(UGameplayAbility* OwningAbility)
{
	UDATJumpAndWaitForLanding* NewTask = NewAbilityTask<UDATJumpAndWaitForLanding>(OwningAbility);
	return NewTask;
}

void UDATJumpAndWaitForLanding::Activate()
{
	Super::Activate();

	ACharacter* Character = CastChecked<ACharacter>(GetAvatarActor());
	Character->LandedDelegate.AddDynamic(this, &UDATJumpAndWaitForLanding::OnLandedCallback);
	Character->Jump();

	SetWaitingOnAvatar();
}

void UDATJumpAndWaitForLanding::OnDestroy(bool AbilityEnded)
{
	ACharacter* Character = CastChecked<ACharacter>(GetAvatarActor());
	Character->LandedDelegate.RemoveDynamic(this, &UDATJumpAndWaitForLanding::OnLandedCallback);

	Super::OnDestroy(AbilityEnded);
}

void UDATJumpAndWaitForLanding::OnLandedCallback(const FHitResult& Hit)
{
	if (ShouldBroadcastAbilityTaskDelegates())
	{
		OnComplete.Broadcast();
	}
}
