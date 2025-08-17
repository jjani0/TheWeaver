// Fill out your copyright notice in the Description page of Project Settings.


#include "DMonsterBTTaskSetBlackBoard.h"
#include "BehaviorTree/BlackboardComponent.h"

UDMonsterBTTaskSetBlackBoard::UDMonsterBTTaskSetBlackBoard()
{
	NodeName = TEXT("DMonsterBTTaskSetBlackBoard");
	BooleanKey.AddBoolFilter(this, GET_MEMBER_NAME_CHECKED(UDMonsterBTTaskSetBlackBoard, BooleanKey));
}

EBTNodeResult::Type UDMonsterBTTaskSetBlackBoard::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
	if (!BlackboardComp)
	{
		UE_LOG(LogTemp, Error, TEXT("BTTask_SetBlackboardBool: Blackboard Component is null!"));
		return EBTNodeResult::Failed;
	}
	
	if (BooleanKey.SelectedKeyName == NAME_None)
	{
		UE_LOG(LogTemp, Error, TEXT("BTTask_SetBlackboardBool: BooleanKey is not set in editor!"));
		return EBTNodeResult::Failed;
	}
	
	BlackboardComp->SetValueAsBool(BooleanKey.SelectedKeyName, bSetValue);

	return EBTNodeResult::Succeeded;
}
