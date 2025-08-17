#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayEffect.h"
#include "NiagaraComponent.h"
#include "DPlayerWeaponActor.generated.h"

DECLARE_DELEGATE_OneParam(FOnTargetInteractedDelegate, AActor*);

class UStaticMeshComponent;

/**
 * 플레이어 전용 근접 무기 액터
 */
UCLASS()
class PROJECTD_API ADPlayerWeaponActor : public AActor
{
	GENERATED_BODY()

public:
	ADPlayerWeaponActor();

	UPROPERTY()
	TSet<AActor*> HitActors;

	// 부착용 무기 메시
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	TObjectPtr<UStaticMeshComponent> WeaponMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Effects")
	TObjectPtr<UNiagaraComponent> DistortionTrailComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Effects")
	TObjectPtr<UNiagaraComponent> SwingTrailComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Effects")
	TObjectPtr<UNiagaraComponent> FinalAttackTrailComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	TSubclassOf<UGameplayEffect> DamageEffect;


	// UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Damage")
	// float WeaponDamage = 30.0f; 

	FOnTargetInteractedDelegate OnWeaponHitTarget;
	FOnTargetInteractedDelegate OnWeaponPulledFromTarget;

protected:
	virtual void BeginPlay() override;
};
