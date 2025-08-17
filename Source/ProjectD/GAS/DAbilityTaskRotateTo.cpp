// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/DAbilityTaskRotateTo.h"
#include "GameFramework/Controller.h"
#include "AbilitySystemComponent.h"

void UDAbilityTaskRotateTo::TickTask(float DeltaTime)
{
	Super::TickTask(DeltaTime);

	AController* Controller = Ability->GetCurrentActorInfo()->PlayerController.Get();
	if (!Controller)
	{
		EndTask();
		return;
	}

	TimeElapsed += DeltaTime;

	// 목표 회전 값에 도달했거나 최대 지속 시간이 지나면 태스크를 종료
	if (TimeElapsed >= Duration || Controller->GetControlRotation().Equals(TargetRotation, 1.0f))
	{
		Controller->SetControlRotation(TargetRotation);
		OnRotateTo.Broadcast();
		EndTask();
		return;
	}

	// 매 프레임 목표 지점을 향해 회전
	const FRotator NewRotation = FMath::RInterpTo(Controller->GetControlRotation(), TargetRotation, DeltaTime, InterpSpeed);
	Controller->SetControlRotation(NewRotation);
}

UDAbilityTaskRotateTo* UDAbilityTaskRotateTo::RotateTo(UGameplayAbility* OwningAbility, FRotator TargetRotation,
	float InterpSpeed, float Duration)
{
	UDAbilityTaskRotateTo* MyTask = NewAbilityTask<UDAbilityTaskRotateTo>(OwningAbility);
	if (MyTask)
	{
		MyTask->TargetRotation = TargetRotation;
		MyTask->InterpSpeed = InterpSpeed;      
		MyTask->Duration = Duration;
	}
	return MyTask;
}

void UDAbilityTaskRotateTo::Activate()
{
	Super::Activate();
	AController* Controller = Ability->GetCurrentActorInfo()->PlayerController.Get();
	if (!Controller)
	{
		EndTask();
		return;
	}

	StartRotation = Controller->GetControlRotation();
	TimeElapsed = 0.0f;
	bTickingTask = true;
}
