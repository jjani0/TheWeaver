#include "DMonsterBTTaskRandomAttack.h"
#include "AIController.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/KismetMathLibrary.h"       // 랜덤 선택을 위해 FMath::RandRange 사용

UDMonsterBTTaskRandomAttack::UDMonsterBTTaskRandomAttack()
{
    NodeName = TEXT("Execute Random Ability By Tag");
    bNotifyTick = true; 
}

EBTNodeResult::Type UDMonsterBTTaskRandomAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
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
   
    if (PossibleAbilitiesToExecute.IsEmpty())
    {
       return EBTNodeResult::Failed;
    }

    // --- 랜덤 어빌리티 선택 로직 ---
    TArray<FGameplayTag> LocalAbilityTags;
    PossibleAbilitiesToExecute.GetGameplayTagArray(LocalAbilityTags); // 컨테이너의 태그들을 배열로 가져옵니다.

    if (LocalAbilityTags.Num() == 0)
    {
        // GetGameplayTagArray() 호출 후에도 배열이 비어 있다면 실패
        return EBTNodeResult::Failed;
    }

    // 배열에서 랜덤으로 하나의 태그를 선택합니다.
    CurrentExecutingAbilityTag = LocalAbilityTags[FMath::RandRange(0, LocalAbilityTags.Num() - 1)];
    // --- 랜덤 어빌리티 선택 로직 끝 ---
    
    if (!CurrentExecutingAbilityTag.IsValid())
    {
       // 선택된 태그가 유효하지 않으면 실패 (사실상 위에 걸릴 확률이 높음)
       UE_LOG(LogTemp, Warning, TEXT("UDMonsterBTTaskRandomAttack: Randomly selected an invalid tag for %s"), *ControlledPawn->GetName());
       return EBTNodeResult::Failed;
    }
    
    FGameplayTagContainer TagContainerToActivate;
    TagContainerToActivate.AddTag(CurrentExecutingAbilityTag);
    
    // 선택된 어빌리티를 활성화 시도합니다.
    const bool bSuccess = ASC->TryActivateAbilitiesByTag(TagContainerToActivate);

    if (bSuccess)
    {
       // 어빌리티 활성화 성공 시, 태스크를 InProgress 상태로 유지하여 완료를 기다립니다.
       UE_LOG(LogTemp, Log, TEXT("UDMonsterBTTaskRandomAttack: Successfully tried to activate ability %s on %s"), *CurrentExecutingAbilityTag.ToString(), *ControlledPawn->GetName());
       return EBTNodeResult::InProgress;
    }
    else
    {
       // 어빌리티 활성화 실패 (예: 쿨타임, 조건 불충족 등) 시, 태스크는 즉시 실패로 종료됩니다.
       UE_LOG(LogTemp, Warning, TEXT("UDMonsterBTTaskRandomAttack: Failed to activate ability %s on %s. (Possibly on cooldown or conditions not met)"), *CurrentExecutingAbilityTag.ToString(), *ControlledPawn->GetName());
       return EBTNodeResult::Failed;
    }
}

void UDMonsterBTTaskRandomAttack::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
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
       FinishLatentTask(OwnerComp, EBTNodeResult::Failed); // ASC가 없어지면 실패
       return;
    }
    
    // 현재 실행 중인 어빌리티 태그가 유효하고, 해당 태그를 더 이상 가지고 있지 않다면 어빌리티가 종료된 것으로 간주합니다.
    // 이는 어빌리티가 자신의 실행 기간 동안 특정 태그를 부여하고, 종료 시 제거한다는 가정하에 동작합니다.
    // 더 정교한 방법은 어빌리티 시스템의 델리게이트나 상태 변경을 직접 추적하는 것입니다.
    if (CurrentExecutingAbilityTag.IsValid() && !ASC->HasMatchingGameplayTag(CurrentExecutingAbilityTag))
    {
       UE_LOG(LogTemp, Log, TEXT("UDMonsterBTTaskRandomAttack: Ability %s finished on %s."), *CurrentExecutingAbilityTag.ToString(), *ControlledPawn->GetName());
       FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
    }
    // TODO: 만약 어빌리티가 영구적으로 태그를 가지는 경우, 다른 종료 조건을 구현해야 합니다.
    // 예를 들어, 어빌리티가 블랙보드 키를 업데이트하여 완료를 알리거나, 특정 애니메이션 노티파이를 사용하는 등.
}

EBTNodeResult::Type UDMonsterBTTaskRandomAttack::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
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
       
       if (ASC && CurrentExecutingAbilityTag.IsValid())
       {
          // 현재 실행 중이던 어빌리티를 취소합니다.
          FGameplayTagContainer TagContainerToCancel;
          TagContainerToCancel.AddTag(CurrentExecutingAbilityTag);
          ASC->CancelAbilities(&TagContainerToCancel);
          UE_LOG(LogTemp, Log, TEXT("UDMonsterBTTaskRandomAttack: Aborted and cancelled ability %s on %s."), *CurrentExecutingAbilityTag.ToString(), *AIController->GetPawn()->GetName());
       }
    }
    
    return EBTNodeResult::Aborted;
}