#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTDecorator.h"
#include "DBTDecoratorCompareBBKeys.generated.h"

// 비교 방식을 정의하는 열거형
UENUM(BlueprintType)
enum class EKeyCompareOperation : uint8
{
	Equal,
	NotEqual,
	LessThan,
	LessOrEqual,
	GreaterThan,
	GreaterOrEqual
};


UCLASS()
class PROJECTD_API UDBTDecoratorCompareBBKeys : public UBTDecorator
{
	GENERATED_BODY()

public:
	UDBTDecoratorCompareBBKeys();

protected:
	// 조건 검사를 수행하는 핵심 함수
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;

	// 에디터에서 이 노드의 설명을 보여주는 함수
	virtual FString GetStaticDescription() const override;

protected:
	// 비교할 첫 번째 블랙보드 키
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector KeyA;

	// 비교할 두 번째 블랙보드 키
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector KeyB;

	// 비교 연산 방식
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	EKeyCompareOperation Operation;
};