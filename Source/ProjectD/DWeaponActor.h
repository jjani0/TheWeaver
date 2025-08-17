#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DWeaponActor.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class UNiagaraSystem;

DECLARE_DELEGATE_OneParam(FOnTargetInteractedDelegate, AActor*);

UCLASS()
class PROJECTD_API ADWeaponActor : public AActor
{
	GENERATED_BODY()

public:	
	ADWeaponActor();

	FOnTargetInteractedDelegate OnWeaponHitTarget;
	FOnTargetInteractedDelegate OnWeaponPulledFromTarget;
	
	void DWeaponEnableCollisionBox();
	void DWeaponDisableCollisionBox() const;

	FORCEINLINE UBoxComponent* GetDWeaponCollisionBox() const { return DWeaponCollisionBox; }

	UStaticMeshComponent* GetWeaponMesh() const { return DWeaponMesh; }
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapons")
	TObjectPtr<UStaticMeshComponent> DWeaponMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapons")
	TObjectPtr<UBoxComponent> DWeaponCollisionBox;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "D|Effects")
	TObjectPtr<UNiagaraSystem> HitVFX;
	
	UFUNCTION()
	virtual void OnCollisionBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	virtual void OnCollisionBoxEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

private:
	void ClearHitActors();
	
	UPROPERTY()
	TArray<TObjectPtr<AActor>> HitActors;
};