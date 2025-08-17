#pragma once

#include "CoreMinimal.h"
#include "DGameplayAbility.h"
#include "DGAEquipWeaponAbility.generated.h"

class ADWeaponActor;

UCLASS()
class PROJECTD_API UDGAEquipWeaponAbility : public UDGameplayAbility
{
	GENERATED_BODY()

public:
	UDGAEquipWeaponAbility();
	
	virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags = nullptr, const FGameplayTagContainer* TargetTags = nullptr, OUT FGameplayTagContainer* OptionalRelevantTags = nullptr) const override;
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

protected:
	
	UPROPERTY(EditDefaultsOnly, Category = "Weapon|Right Hand")
	TSubclassOf<ADWeaponActor> RightHandWeaponClass;
	
	UPROPERTY(EditDefaultsOnly, Category = "Weapon|Right Hand")
	FName RightHandSocketName;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon|Left Hand")
	TSubclassOf<ADWeaponActor> LeftHandWeaponClass;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon|Left Hand")
	FName LeftHandSocketName;
};