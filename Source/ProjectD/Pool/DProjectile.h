#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GameFramework/Actor.h"
#include "Pool/DProjectilePool.h"
#include "DProjectile.generated.h"

class ADProjectilePool;
class UProjectileMovementComponent;
class UGameplayEffect;
class UStaticMeshComponent;
class USphereComponent;

UCLASS()
class PROJECTD_API ADProjectile : public AActor
{
	GENERATED_BODY()

public:
	ADProjectile();

	void SetAbilityInfo(TSubclassOf<UGameplayEffect> InDamageEffectClass, float InDamage, FGameplayTag InStatusEffectTag, uint8 InStatusEffectLevel);
	void Activate(const FVector& Location, const FRotator& Rotation);
	void Deactivate();
	void SetPool(ADProjectilePool* InPool);
	bool IsActive() const;
	
	void SetProjectileType(DProjectileType InType);
	DProjectileType GetProjectileType() const;
	void SetHomingTarget(AActor* TargetActor);

protected:
	UFUNCTION(BlueprintCallable)
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Effects")
	TObjectPtr<USoundBase> ImpactSound;
	
private:
	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<USphereComponent> CollisionComponent;
    
	UPROPERTY(VisibleAnywhere, Category = "Components")
	UStaticMeshComponent* MeshComponent;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UProjectileMovementComponent* DProjectileMovementComponent;
	
	UPROPERTY(EditAnywhere, Category = "Projectile")
	float LifeSpan = 3.0f;
	
	UPROPERTY()
	TWeakObjectPtr<AActor> HomingTarget;
	
	UPROPERTY()
	TSubclassOf<UGameplayEffect> DamageEffectClass;
	
	UPROPERTY()
	ADProjectilePool* Pool;
	
	FGameplayTag StatusEffectTag;
	uint8 StatusEffectLevel;
	
	FTimerHandle LifeSpanTimer;
	DProjectileType MyProjectileType;
	
	bool bIsActive = false;
	float Damage = 0.0f;
};