#include "DStatusEffectComponent.h"
#include "AbilitySystemComponent.h"
#include "GameplayTagContainer.h"
#include "DLogger.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "StatusEffectGASet.h"

void UDStatusEffectComponent::RegisterAllStatusEffects()
{
    // GameInstance에서 읽어와서 동적 등록 해준다면?
    if (!ASC || !StatusEffects)
    {
        DLOG(TEXT("ASC || StatusEffectGASet is null"));
        return;
    }
    
    for (auto& AbilityClass : StatusEffects->Abilities)
    {
        if (AbilityClass)
        {
            FGameplayAbilitySpec Spec(AbilityClass, 1, INDEX_NONE);
            ASC->GiveAbility(Spec);
        }
    }
}

UDStatusEffectComponent::UDStatusEffectComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UDStatusEffectComponent::Initialize(UAbilitySystemComponent* InASC)
{
    ASC = InASC;
    RegisterAllStatusEffects();
}

void UDStatusEffectComponent::ApplyStatusEffectByTag(const FGameplayTag& EffectTag, AActor* SourceActor, float Duration)
{
    if (!ASC) return;

    // FGameplayTagContainer TagContainer;
    // TagContainer.AddTag(EffectTag);
    if (false == ASC->HasMatchingGameplayTag(EffectTag))
    {
        // ASC->TryActivateAbilitiesByTag(TagContainer);
        FGameplayEventData EventData;
        EventData.EventTag = EffectTag;
        EventData.Instigator = SourceActor;      
        EventData.Target = GetOwner();          // 대상이 나임.
        EventData.OptionalObject = nullptr;

        // 여기에 Duration을 임시로 담기 (예: Magnitude로 사용)
        EventData.EventMagnitude = Duration;  // Duration 5초
        
        // 나의 ASC 어빌리티 발동
        ASC->HandleGameplayEvent(EventData.EventTag, &EventData);

        // 이벤트로 처리 하는 방법. 외부에서 이벤트 발생.
        // UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(GetOwner(), EventData.EventTag, EventData);
    }
    else
    {
        DLOG(TEXT("HasMatchingGameplayTag_EffectTag"));
    }
    
}
