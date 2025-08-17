// DBTService_UpdateCanMove.h
#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "DBTServiceUpdateCanMove.generated.h"

UCLASS()
class PROJECTD_API UDBTServiceUpdateCanMove : public UBTService
{
	GENERATED_BODY()

public:
	UDBTServiceUpdateCanMove();

protected:
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector CanMoveKey;
};
