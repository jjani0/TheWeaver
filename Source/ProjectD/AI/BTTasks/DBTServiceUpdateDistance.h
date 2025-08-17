#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "DBTServiceUpdateDistance.generated.h"

UCLASS()
class PROJECTD_API UDBTServiceUpdateDistance : public UBTService
{
	GENERATED_BODY()

public:
	UDBTServiceUpdateDistance();

protected:
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

public:
	UPROPERTY(EditAnywhere, Category = Blackboard)
	FBlackboardKeySelector TargetPlayerKey;

	UPROPERTY(EditAnywhere, Category = Blackboard)
	FBlackboardKeySelector DistanceKey;
};