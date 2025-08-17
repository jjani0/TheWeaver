#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "DStatusEffectComponent.generated.h"

class UGameplayAbility;
class UAbilitySystemComponent;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UDStatusEffectComponent : public UActorComponent
{
    GENERATED_BODY()
    
protected:
    UPROPERTY()
    UAbilitySystemComponent* ASC;

    // 상태이상 어빌리티 
    UPROPERTY(EditDefaultsOnly, Category = "GAS")
    class UStatusEffectGASet* StatusEffects;
    
    // ASC에 상태이상 어빌리티 등록
    void RegisterAllStatusEffects();
    
public:
    UDStatusEffectComponent();

    // ASC 연결
    void Initialize(UAbilitySystemComponent* InASC);

    // 상태이상 발동 (태그로 활성화)
    void ApplyStatusEffectByTag(const FGameplayTag& EffectTag, AActor* SourceActor, float Duration = 5.f);


};
