// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/AT/DATAbilityTaskTick.h"

UDATAbilityTaskTick* UDATAbilityTaskTick::CreateTask(UGameplayAbility* OwningAbility, FName TaskInstanceName)
{
	UDATAbilityTaskTick* MyTask = NewAbilityTask<UDATAbilityTaskTick>(OwningAbility, TaskInstanceName);
	return MyTask;
}

/**
 * 태스크가 ReadyForActivation() 호출 후 실제로 시작될 때 실행됩니다.
 */
void UDATAbilityTaskTick::Activate()
{
	Super::Activate();
	
	// UAbilityTask의 bTickingTask 변수를 true로 설정하여,
	// 이 태스크의 TickTask 함수가 매 프레임 호출되도록 합니다.
	bTickingTask = true; 
}

// bTickingTask가 true일 경우, 어빌리티 시스템에 의해 매 프레임 호출됩니다.
void UDATAbilityTaskTick::TickTask(float DeltaTime)
{
	Super::TickTask(DeltaTime);
	// OnTick 델리게이트를 방송(Broadcast)하여,
	// 이 델리게이트에 바인딩된 모든 함수를 실행시킵니다.
	OnTick.Broadcast(DeltaTime);
}