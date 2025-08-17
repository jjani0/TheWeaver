// 파일 경로: ProjectD/AI/BTTasks/DBTTask_MoveTo.h

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_MoveTo.h"
#include "GameplayTagContainer.h" // FGameplayTag를 사용하기 위해 필요
#include "DBTTask_MoveTo.generated.h"

// 전방 선언
class UAbilitySystemComponent;
class UBehaviorTreeComponent;

UCLASS()
class PROJECTD_API UDBTTask_MoveTo : public UBTTask_MoveTo
{
	GENERATED_BODY()

public:
	UDBTTask_MoveTo();

	// 감시할 게임플레이 태그입니다. 에디터의 Details 패널에서 설정할 수 있습니다.
	UPROPERTY(EditAnywhere, Category = "Gameplay Tag")
	FGameplayTag StopMovementTag;

protected:
	// 태스크 시작 시 호출
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	// 태스크가 외부 요인에 의해 중단될 때 호출
	virtual EBTNodeResult::Type AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	// 태스크가 성공 또는 실패로 끝났을 때 호출
	virtual void OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult) override;

	// 태그 변경 시 호출될 콜백 함수
	void OnGameplayTagChanged(const FGameplayTag Tag, int32 NewCount);

	// 이벤트 등록을 해제하기 위한 핸들
	FDelegateHandle TagEventHandle;

	// 콜백 함수에서 컴포넌트들을 안전하게 사용하기 위한 TWeakObjectPtr
	TWeakObjectPtr<UAbilitySystemComponent> ASCPtr;
	TWeakObjectPtr<UBehaviorTreeComponent> OwnerCompPtr;
};