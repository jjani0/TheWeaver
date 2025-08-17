#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "DBTServiceFindFleeLocation.generated.h"

UCLASS()
class PROJECTD_API UDBTServiceFindFleeLocation : public UBTService
{
	GENERATED_BODY()

public:
	UDBTServiceFindFleeLocation();

protected:
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

public:
	// 도망칠 대상(예: 플레이어)의 위치를 가져올 블랙보드 키
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector EnemyKey;

	// 계산된 도망칠 위치를 저장할 블랙보드 키
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector FleeLocationKey;

	UPROPERTY(EditAnywhere, Category = "AI")
	float FleeDistance = 500.0f;
};