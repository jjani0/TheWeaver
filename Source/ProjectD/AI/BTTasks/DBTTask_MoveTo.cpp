// 파일 경로: ProjectD/AI/BTTasks/DBTTask_MoveTo.cpp

#include "ProjectD/AI/BTTasks/DBTTask_MoveTo.h"
#include "ProjectD/DCharacter.h" // 실제 캐릭터 클래스 헤더로 변경
#include "AIController.h"
#include "AbilitySystemComponent.h"
#include "BehaviorTree/BehaviorTreeComponent.h"

UDBTTask_MoveTo::UDBTTask_MoveTo()
{
	NodeName = TEXT("D Move To (Event-Driven)");
	// 태스크가 시작될 때 ExecuteTask가 호출되고,
	// 태스크가 실행 중일 때 TickTask가 아닌 우리가 등록한 이벤트가 상태를 감시합니다.
	// 따라서 이 태스크는 Tick을 호출할 필요가 없습니다.
	bNotifyTick = false; 
}

EBTNodeResult::Type UDBTTask_MoveTo::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	// 감시할 태그가 유효하지 않으면 즉시 실패 처리
	if (!StopMovementTag.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("DMoveTo: 감시할 StopMovementTag가 지정되지 않았습니다!"));
		return EBTNodeResult::Failed;
	}

	ADCharacter* Character = Cast<ADCharacter>(OwnerComp.GetAIOwner()->GetPawn());
	if (!Character)
	{
		return EBTNodeResult::Failed;
	}

	UAbilitySystemComponent* ASC = Character->GetAbilitySystemComponent();
	if (ASC)
	{
		// 나중에 사용하기 위해 컴포넌트들을 약한 포인터로 저장
		ASCPtr = ASC;
		OwnerCompPtr = &OwnerComp;
		
		// 태그가 추가되거나 제거될 때 OnGameplayTagChanged 함수를 호출하도록 '이벤트 구독'
		TagEventHandle = ASC->RegisterGameplayTagEvent(StopMovementTag, EGameplayTagEventType::NewOrRemoved)
			.AddUObject(this, &UDBTTask_MoveTo::OnGameplayTagChanged);
	}
	
	// 모든 설정이 끝나면, 부모 클래스의 ExecuteTask를 호출하여 실제 이동을 시작
	return Super::ExecuteTask(OwnerComp, NodeMemory);
}

// 태그가 추가(NewCount > 0)되거나 제거(NewCount == 0)될 때 호출되는 함수
void UDBTTask_MoveTo::OnGameplayTagChanged(const FGameplayTag Tag, int32 NewCount)
{
	// 태그가 1개 이상이 되면 (즉, 새로 추가되면)
	if (NewCount > 0)
	{
		// 유효한 컴포넌트 포인터가 있는지 확인 (안전장치)
		if (OwnerCompPtr.IsValid() && ASCPtr.IsValid())
		{
			UE_LOG(LogTemp, Warning, TEXT("DMoveTo: '%s' 태그 감지! 이동을 중단합니다."), *Tag.ToString());

			// 태스크를 실패 처리하고 이동을 멈춤
			OwnerCompPtr->GetAIOwner()->StopMovement();
			FinishLatentTask(*OwnerCompPtr, EBTNodeResult::Failed);
		}
	}
}

// 태스크가 외부 요인(상위 노드 등)에 의해 강제 중단될 때
EBTNodeResult::Type UDBTTask_MoveTo::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	// 등록했던 이벤트를 반드시 해제! (메모리 누수 방지)
	if (ASCPtr.IsValid())
	{
		ASCPtr->UnregisterGameplayTagEvent(TagEventHandle, StopMovementTag, EGameplayTagEventType::NewOrRemoved);
	}

	// 부모의 AbortTask를 호출하여 마무리
	return Super::AbortTask(OwnerComp, NodeMemory);
}


// 태스크가 스스로의 판단(성공 또는 실패)으로 끝났을 때
void UDBTTask_MoveTo::OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult)
{
	// 등록했던 이벤트를 반드시 해제! (메모리 누수 방지)
	if (ASCPtr.IsValid())
	{
		ASCPtr->UnregisterGameplayTagEvent(TagEventHandle, StopMovementTag, EGameplayTagEventType::NewOrRemoved);
	}
	
	// 부모의 OnTaskFinished를 호출하여 마무리
	Super::OnTaskFinished(OwnerComp, NodeMemory, TaskResult);
}