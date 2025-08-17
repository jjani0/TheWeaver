#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "GameplayTagContainer.h"
#include "DMonsterBTTaskRandomAttack.generated.h"

UCLASS()
class PROJECTD_API UDMonsterBTTaskRandomAttack : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UDMonsterBTTaskRandomAttack();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
	virtual EBTNodeResult::Type AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

public:
	UPROPERTY(EditAnywhere, Category = "Ability", meta = (Categories = "Ability"))
	FGameplayTagContainer PossibleAbilitiesToExecute;

private:
	FGameplayTag CurrentExecutingAbilityTag;
};