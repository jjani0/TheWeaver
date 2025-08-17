#pragma once

#include "CoreMinimal.h"
#include "DCharacter.h"
#include "GameplayTagContainer.h"
#include "LockOn/DLockOnTargetInterface.h"
#include "DMonster.generated.h"

class UGameplayEffect;
// --- 전방 선언 ---
class UGameplayAbility;
class ADWeaponActor;
class UAnimMontage;
class UPawnSensingComponent;
class UWidgetComponent;
struct FGameplayEventData;

UCLASS()
class PROJECTD_API ADMonster : public ADCharacter,public IDLockOnTargetInterface
{
	GENERATED_BODY()

public:
	ADMonster();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<ADWeaponActor> CurrentWeaponLeft;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<ADWeaponActor> CurrentWeaponRight;

	UFUNCTION()
	void OnWeaponHit(AActor* HitActor);

	AActor* GetTarget() const { return CurrentTarget; }

	virtual bool CanBeTargeted_Implementation() const override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UWidgetComponent> HealthBarWidgetComponent;
	
	virtual void PossessedBy(AController* NewController) override;
	
	virtual void PostInitializeComponents() override;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GAS")
	TArray<TSubclassOf<UGameplayAbility>> DefaultAbilities;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	TObjectPtr<AActor> CurrentTarget;
	
	virtual void HandleWeaponCollisionEvent(FGameplayTag MatchingTag, const FGameplayEventData* Payload);
	
private:
	FTimerHandle UIUpdateTimerHandle;
	
	void UpdateUIVisibility();
};