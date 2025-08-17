// Fill out your copyright notice in the Description page of Project Settings.


#include "ProjectD/AI/BTTasks/BTUpdateCanMove.h"
#include "ProjectD/DCharacter.h"
#include "ProjectD/AI/DMonsterAIController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"

UBTUpdateCanMove::UBTUpdateCanMove()
{
	NodeName = TEXT("CanMove"); // 비헤이비어 트리 에디터에 표시될 이름입니다.
}

bool UBTUpdateCanMove::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	// 부모 함수의 기능을 먼저 호출합니다.
	Super::CalculateRawConditionValue(OwnerComp, NodeMemory);
	
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (AIController == nullptr)
	{
		return false;
	}
	
	ADCharacter* Character = Cast<ADCharacter>(AIController->GetPawn());
	if (Character == nullptr)
	{
		return false;
	}
	return Character->CanMove();
}
