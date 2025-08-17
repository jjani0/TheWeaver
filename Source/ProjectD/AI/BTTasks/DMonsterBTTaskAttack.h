// DMonsterBTTaskAttack.h

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "GameplayTagContainer.h"
#include "DMonsterBTTaskAttack.generated.h"

UCLASS()
class PROJECTD_API UDMonsterBTTaskAttack : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UDMonsterBTTaskAttack();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	
	virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
	
	virtual EBTNodeResult::Type AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	
	UPROPERTY(EditAnywhere, Category = "GAS")
	FGameplayTag AbilityTagToExecute;
};