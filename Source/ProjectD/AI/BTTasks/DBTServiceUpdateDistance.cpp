#include "DBTServiceUpdateDistance.h"
#include "AI/DMonsterAIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Pawn.h"

UDBTServiceUpdateDistance::UDBTServiceUpdateDistance()
{
	NodeName = "Update Distance To Player";
	Interval = 0.5f;
	RandomDeviation = 0.1f;
}

void UDBTServiceUpdateDistance::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
	
	ADMonsterAIController* AIController = Cast<ADMonsterAIController>(OwnerComp.GetAIOwner());
	UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
	
	if (AIController && BlackboardComp)
	{
		AActor* TargetPlayer = Cast<AActor>(BlackboardComp->GetValueAsObject(TargetPlayerKey.SelectedKeyName));
		APawn* ControlledPawn = AIController->GetPawn();

		if (TargetPlayer && ControlledPawn)
		{
			float Distance = FVector::Distance(TargetPlayer->GetActorLocation(), ControlledPawn->GetActorLocation());
			BlackboardComp->SetValueAsFloat(DistanceKey.SelectedKeyName, Distance);
		}
	}
}