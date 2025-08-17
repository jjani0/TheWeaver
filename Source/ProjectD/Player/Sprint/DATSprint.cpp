// Fill out your copyright notice in the Description page of Project Settings.


#include "DATSprint.h"

#include "DPlayer.h"

void UDATSprint::Activate()
{
	Super::Activate();

	bTickingTask = true;
}

void UDATSprint::TickTask(float DeltaTime)
{
	Super::TickTask(DeltaTime);

	if (CachedPlayer)
	{
		if (CachedPlayer->GetInputDirection() == EInputDirection::None)
		{
			OnNoneDirection.Broadcast();
		}
		else
		{
			OnHasDirection.Broadcast();
		}
	}
}

void UDATSprint::OnDestroy(bool bInOwnerFinished)
{
	Super::OnDestroy(bInOwnerFinished);
}

UDATSprint* UDATSprint::CreateATSprint(UGameplayAbility* OwningAbility, FName TaskInstanceName)
{
	ADPlayer* AvatarPlayer = Cast<ADPlayer>(OwningAbility->GetAvatarActorFromActorInfo());
	if (!AvatarPlayer) return nullptr;

	UDATSprint* Task = NewAbilityTask<UDATSprint>(OwningAbility, TaskInstanceName);
	Task->CachedPlayer = AvatarPlayer;

	return Task;
}
