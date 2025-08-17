// DMonsterBTTaskAttack.cpp

#include "DMonsterBTTaskAttack.h"
#include "AIController.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "BehaviorTree/BlackboardComponent.h"

UDMonsterBTTaskAttack::UDMonsterBTTaskAttack()
{
	NodeName = TEXT("Execute Ability By Tag");
	bNotifyTick = true;
}

EBTNodeResult::Type UDMonsterBTTaskAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (AIController == nullptr)
	{
		return EBTNodeResult::Failed;
	}

	APawn* ControlledPawn = AIController->GetPawn();
	if (ControlledPawn == nullptr)
	{
		return EBTNodeResult::Failed;
	}
	
	UAbilitySystemComponent* ASC = ControlledPawn->FindComponentByClass<UAbilitySystemComponent>();
	if (ASC == nullptr)
	{
		IAbilitySystemInterface* ASI = Cast<IAbilitySystemInterface>(ControlledPawn);
		if (ASI)
		{
			ASC = ASI->GetAbilitySystemComponent();
		}
	}

	if (ASC == nullptr)
	{
		return EBTNodeResult::Failed;
	}
	
	if (!AbilityTagToExecute.IsValid())
	{
		return EBTNodeResult::Failed;
	}
	
	FGameplayTagContainer TagContainer;
	TagContainer.AddTag(AbilityTagToExecute);
	
	const bool bSuccess = ASC->TryActivateAbilitiesByTag(TagContainer);

	if (bSuccess)
	{
		return EBTNodeResult::InProgress;
	}
	
	return EBTNodeResult::Failed;
}

void UDMonsterBTTaskAttack::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (AIController == nullptr)
	{
		FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
		return;
	}

	APawn* ControlledPawn = AIController->GetPawn();
	if (ControlledPawn == nullptr)
	{
		FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
		return;
	}

	UAbilitySystemComponent* ASC = ControlledPawn->FindComponentByClass<UAbilitySystemComponent>();
	if (ASC == nullptr)
	{
		IAbilitySystemInterface* ASI = Cast<IAbilitySystemInterface>(ControlledPawn);
		if (ASI) ASC = ASI->GetAbilitySystemComponent();
	}

	if (ASC == nullptr)
	{
		FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
		return;
	}
	
	if (!ASC->HasMatchingGameplayTag(AbilityTagToExecute))
	{
		FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
	}
}

EBTNodeResult::Type UDMonsterBTTaskAttack::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (AIController && AIController->GetPawn())
	{
		UAbilitySystemComponent* ASC = AIController->GetPawn()->FindComponentByClass<UAbilitySystemComponent>();
		if (ASC == nullptr)
		{
			IAbilitySystemInterface* ASI = Cast<IAbilitySystemInterface>(AIController->GetPawn());
			if (ASI) ASC = ASI->GetAbilitySystemComponent();
		}
		
		if (ASC)
		{
			FGameplayTagContainer TagContainer;
			TagContainer.AddTag(AbilityTagToExecute);
			ASC->CancelAbilities(&TagContainer);
		}
	}
	
	return EBTNodeResult::Aborted;
}