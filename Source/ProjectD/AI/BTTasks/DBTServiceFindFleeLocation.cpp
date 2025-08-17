// .cpp 파일
#include "DBTServiceFindFleeLocation.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/Pawn.h"
#include "NavigationSystem.h"
#include "Kismet/GameplayStatics.h"

UDBTServiceFindFleeLocation::UDBTServiceFindFleeLocation()
{
    NodeName = "Find Flee Location";
    // 서비스가 얼마나 자주 실행될지 설정 (예: 0.5초마다)
    Interval = 0.5f;
}

void UDBTServiceFindFleeLocation::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
    Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

    AAIController* AIController = OwnerComp.GetAIOwner();
    UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();

    if (!AIController || !BlackboardComp) return;

    APawn* ControllingPawn = AIController->GetPawn();
    if (!ControllingPawn) return;

    // 1. 도망칠 대상의 위치 가져오기 (예: 플레이어)
    UObject* EnemyObject = BlackboardComp->GetValueAsObject(EnemyKey.SelectedKeyName);
    if (!EnemyObject) 
    {
        // 도망칠 대상이 없으면 FleeLocation 키를 비움
        BlackboardComp->ClearValue(FleeLocationKey.SelectedKeyName);
        return;
    }
    AActor* EnemyActor = Cast<AActor>(EnemyObject);
    if (!EnemyActor) return;
    
    const FVector FleeFromLocation = EnemyActor->GetActorLocation();
    const FVector PawnLocation = ControllingPawn->GetActorLocation();

    // 2. 도망 방향 및 위치 계산
    const FVector FleeDirection = (PawnLocation - FleeFromLocation).GetSafeNormal();
    const FVector RawFleeDestination = PawnLocation + FleeDirection * FleeDistance;

    // 3. 내비게이션 메시 위에서 실제 이동 가능한 위치 탐색
    FNavLocation FleeDestination;
    UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(GetWorld());
    if (NavSys && NavSys->GetRandomReachablePointInRadius(RawFleeDestination, 200.0f, FleeDestination))
    {
        // 4. 찾은 위치를 블랙보드에 저장
        BlackboardComp->SetValueAsVector(FleeLocationKey.SelectedKeyName, FleeDestination.Location);
    }
    else
    {
        // 적절한 위치를 못 찾았으면 키를 비움
        BlackboardComp->ClearValue(FleeLocationKey.SelectedKeyName);
    }
}