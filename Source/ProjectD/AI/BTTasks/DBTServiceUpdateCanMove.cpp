// DBTService_UpdateCanMove.cpp
#include "DBTServiceUpdateCanMove.h"
#include "AIController.h"
#include "DCharacter.h"
#include "BehaviorTree/BlackboardComponent.h"

UDBTServiceUpdateCanMove::UDBTServiceUpdateCanMove()
{
	NodeName = "Update CanMove State";
	Interval = 0.2f; 
	RandomDeviation = 0.05f; 
}

void UDBTServiceUpdateCanMove::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	AAIController* AIController = OwnerComp.GetAIOwner();
	UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
	
	if (AIController && BlackboardComp)
	{
		ADCharacter* Character = Cast<ADCharacter>(AIController->GetPawn());
		if (Character)
		{
			bool bResult = Character->CanMove();
			
			BlackboardComp->SetValueAsBool(CanMoveKey.SelectedKeyName, bResult);
		}
	}
}