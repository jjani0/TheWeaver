// ElementUtility.h
#pragma once

#include "GameplayTagContainer.h"

class FElementUtility
{
public:
    static FGameplayTag GetFirstTagInCategory(const FGameplayTagContainer* Container, const FGameplayTag& CategoryTag);
    static const TMap<TPair<FGameplayTag, FGameplayTag>, float>& GetDamageMultipliers();

    static float GetElementalDamageMultiplier(const FGameplayTag& AttackElementTag,const FGameplayTag& TargetElementTag);
    static float GetElementalDamageMultiplier(const FGameplayTag& AttackElementTag,const FGameplayTagContainer* TargetTags);

    static float GetAdditionalEDM(const FGameplayTag& AttackElementTag, const FGameplayTagContainer* TargetTags);
};
