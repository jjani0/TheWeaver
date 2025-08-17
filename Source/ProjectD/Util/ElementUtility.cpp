#include "ElementUtility.h"

#include "DCharacterTags.h"
#include "DStatusEffectTags.h"

FGameplayTag FElementUtility::GetFirstTagInCategory(const FGameplayTagContainer* Container, const FGameplayTag& CategoryTag)
{
	const TArray<FGameplayTag>& TagArray = Container->GetGameplayTagArray();
	for (const FGameplayTag& Tag : TagArray)
	{
		if (Tag.MatchesTag(CategoryTag))  // "Element.Fire" matches "Element"
		{
			return Tag;
		}
	}

	return FGameplayTag(); // InvalidTag
}

const TMap<TPair<FGameplayTag, FGameplayTag>, float>& FElementUtility::GetDamageMultipliers()
{
	static TMap<TPair<FGameplayTag, FGameplayTag>, float> DamageMultipliers;

	static bool bInitialized = false;
	if (!bInitialized)
	{
		const FGameplayTag Fire = DTAG_FIVEELEMENT_FIRE;
		const FGameplayTag Water = DTAG_FIVEELEMENT_WATER;
		const FGameplayTag Wood = DTAG_FIVEELEMENT_WOOD;
		const FGameplayTag Metal =DTAG_FIVEELEMENT_METAL;
		const FGameplayTag Earth = DTAG_FIVEELEMENT_EARTH;

		if (Fire.IsValid() && Water.IsValid() && Wood.IsValid() && Metal.IsValid() && Earth.IsValid())
		{
			float EffectiveDamage = 1.5f;
			float ResistedDamage = 0.5f;
			
			DamageMultipliers.Add(TPair<FGameplayTag, FGameplayTag>(Fire, Metal), EffectiveDamage);
			DamageMultipliers.Add(TPair<FGameplayTag, FGameplayTag>(Fire, Water), ResistedDamage);
			DamageMultipliers.Add(TPair<FGameplayTag, FGameplayTag>(Water, Fire), EffectiveDamage);
			DamageMultipliers.Add(TPair<FGameplayTag, FGameplayTag>(Water, Earth), ResistedDamage);
			DamageMultipliers.Add(TPair<FGameplayTag, FGameplayTag>(Wood, Earth), EffectiveDamage);
			DamageMultipliers.Add(TPair<FGameplayTag, FGameplayTag>(Wood, Metal), ResistedDamage);
			DamageMultipliers.Add(TPair<FGameplayTag, FGameplayTag>(Metal, Wood), EffectiveDamage);
			DamageMultipliers.Add(TPair<FGameplayTag, FGameplayTag>(Metal, Fire), ResistedDamage);
			DamageMultipliers.Add(TPair<FGameplayTag, FGameplayTag>(Earth, Wood), EffectiveDamage);
			DamageMultipliers.Add(TPair<FGameplayTag, FGameplayTag>(Metal, Wood), ResistedDamage);
			DamageMultipliers.Add(TPair<FGameplayTag, FGameplayTag>(Metal, Fire), ResistedDamage);

			bInitialized = true;
		}
		
	}

	return DamageMultipliers;
}

float FElementUtility::GetElementalDamageMultiplier(const FGameplayTag& AttackElementTag, const FGameplayTag& TargetElementTag)
{
	const TMap<TPair<FGameplayTag,FGameplayTag>, float> DamageMultipliers = GetDamageMultipliers();
	float DamageMultiplier = 1.0f;	// 기본배율
	
	if (AttackElementTag.IsValid() && TargetElementTag.IsValid())
	{
		const TPair<FGameplayTag, FGameplayTag> Key(AttackElementTag, TargetElementTag);

		const float* ValuePtr = DamageMultipliers.Find(Key);
		if (ValuePtr)
		{
			DamageMultiplier = *ValuePtr;
		}
	}
	
	return DamageMultiplier;
}

float FElementUtility::GetElementalDamageMultiplier(const FGameplayTag& AttackElementTag, const FGameplayTagContainer* TargetTags)
{
	float DamageMultiplier = 1.0f;
	
	FGameplayTag Category = DTAG_FIVEELEMENT_CATEGORY;
	if (Category.IsValid())
	{
		FGameplayTag TargetElementTag = GetFirstTagInCategory(TargetTags, Category);
		DamageMultiplier = GetElementalDamageMultiplier(AttackElementTag, TargetElementTag);
	}
	return DamageMultiplier;
}


float FElementUtility::GetAdditionalEDM(const FGameplayTag& AttackElementTag, const FGameplayTagContainer* TargetTags)
{
	float DamageMultiplier = 1.0f;

	static TMap<TPair<FGameplayTag, FGameplayTag>, float> DamageMultipliers;
	static bool bInitialized = false;
	if (!bInitialized)
	{
		// ex: 타겟이 바인딩우드인 상태인데, 불속성 공격을 받은 경우. (2배)
		DamageMultipliers.Add(TPair<FGameplayTag, FGameplayTag>(DTAG_FIVEELEMENT_FIRE, DTAG_DEBUFF_BINDINGWOOD), 2.f);
		DamageMultipliers.Add(TPair<FGameplayTag, FGameplayTag>(DTAG_FIVEELEMENT_METAL, DTAG_DEBUFF_BINDINGEARTH), 2.f);
		DamageMultipliers.Add(TPair<FGameplayTag, FGameplayTag>(DTAG_FIVEELEMENT_WATER, DTAG_DEBUFF_BINDINGMETAL), 2.f);
		bInitialized = true;
	}

	// 반복하면서 곱해주기.
	if (TargetTags)
	{
		for (const FGameplayTag& TargetTag : *TargetTags)
		{
			TPair<FGameplayTag, FGameplayTag> Key(AttackElementTag, TargetTag);

			if (const float* FoundMultiplier = DamageMultipliers.Find(Key))
			{
				DamageMultiplier *= *FoundMultiplier;
			}
		}
	}
	
	return DamageMultiplier;
}
