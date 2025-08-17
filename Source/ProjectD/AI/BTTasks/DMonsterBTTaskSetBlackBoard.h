// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "DMonsterBTTaskSetBlackBoard.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTD_API UDMonsterBTTaskSetBlackBoard : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UDMonsterBTTaskSetBlackBoard();

private:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	
	UPROPERTY(EditAnywhere, Category = Blackboard)
	FBlackboardKeySelector BooleanKey; 

	UPROPERTY(EditAnywhere, Category = Blackboard)
	bool bSetValue; 
};
