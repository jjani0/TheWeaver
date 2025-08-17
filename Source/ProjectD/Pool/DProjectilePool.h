#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DProjectileType.h"
#include "DProjectilePool.generated.h"

class ADProjectile;

USTRUCT(BlueprintType)
struct FProjectilePoolConfig
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Object Pool")
	DProjectileType ProjectileType = DProjectileType::Bullet;

	UPROPERTY(EditAnywhere, Category = "Object Pool")
	TSubclassOf<ADProjectile> ProjectileClass;

	UPROPERTY(EditAnywhere, Category = "Object Pool", meta = (ClampMin = "1"))
	int32 PoolSize = 20;
};

USTRUCT()
struct FProjectileArray
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<ADProjectile*> Projectiles;
};

UCLASS()
class PROJECTD_API ADProjectilePool : public AActor
{
	GENERATED_BODY()

public:
	ADProjectilePool();
	
	ADProjectile* SpawnPooledProjectile(DProjectileType ProjectileType);
	void ReturnProjectileToPool(ADProjectile* ProjectileToReturn);

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(EditAnywhere, Category = "Object Pool", meta = (TitleProperty = "ProjectileType"))
	TArray<FProjectilePoolConfig> PoolConfigs;
	
	UPROPERTY()
	TMap<DProjectileType, FProjectileArray> PooledProjectilesMap;
};