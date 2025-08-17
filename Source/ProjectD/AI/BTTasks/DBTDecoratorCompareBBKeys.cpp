#include "DBTDecoratorCompareBBKeys.h"
#include "BehaviorTree/BlackboardComponent.h"

UDBTDecoratorCompareBBKeys::UDBTDecoratorCompareBBKeys()
{
	NodeName = "Compare BB Keys";
}

bool UDBTDecoratorCompareBBKeys::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	// 부모 클래스의 함수를 먼저 호출해주는 것이 안전합니다.
	Super::CalculateRawConditionValue(OwnerComp, NodeMemory);
	
	const UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
	if (BlackboardComp == nullptr)
	{
		return false;
	}

	// 두 키의 값을 Float으로 가져옵니다.
	const float ValueA = BlackboardComp->GetValueAsFloat(KeyA.SelectedKeyName);
	const float ValueB = BlackboardComp->GetValueAsFloat(KeyB.SelectedKeyName);

	// 설정된 연산 방식에 따라 값을 비교하고 결과를 반환합니다.
	switch (Operation)
	{
	case EKeyCompareOperation::Equal:			return ValueA == ValueB;
	case EKeyCompareOperation::NotEqual:		return ValueA != ValueB;
	case EKeyCompareOperation::LessThan:		return ValueA < ValueB;
	case EKeyCompareOperation::LessOrEqual:		return ValueA <= ValueB;
	case EKeyCompareOperation::GreaterThan:		return ValueA > ValueB;
	case EKeyCompareOperation::GreaterOrEqual:	return ValueA >= ValueB;
	default:									return false;
	}
}

// 비헤이비어 트리 에디터에 표시될 노드의 설명을 만들어주는 함수
FString UDBTDecoratorCompareBBKeys::GetStaticDescription() const
{
	return FString::Printf(TEXT("%s: Compare %s and %s"), *Super::GetStaticDescription(), *KeyA.SelectedKeyName.ToString(), *KeyB.SelectedKeyName.ToString());
}