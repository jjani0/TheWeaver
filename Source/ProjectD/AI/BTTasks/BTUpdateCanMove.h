// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTDecorator.h"
#include "BTUpdateCanMove.generated.h"


class ADCharacter;
class AIController;

/**
 * */
UCLASS()
class PROJECTD_API UBTUpdateCanMove : public UBTDecorator
{
	GENERATED_BODY()

public:
	UBTUpdateCanMove();

protected:
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
};