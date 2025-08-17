#include "DProjectilePool.h"
#include "DProjectile.h"

ADProjectilePool::ADProjectilePool()
{
    PrimaryActorTick.bCanEverTick = false;
}

void ADProjectilePool::BeginPlay()
{
    Super::BeginPlay();

    for (const FProjectilePoolConfig& Config : PoolConfigs)
    {
        if (Config.ProjectileClass)
        {
            FProjectileArray& PoolWrapper = PooledProjectilesMap.Emplace(Config.ProjectileType);

            for (int32 i = 0; i < Config.PoolSize; ++i)
            {
                ADProjectile* NewProjectile = GetWorld()->SpawnActor<ADProjectile>(Config.ProjectileClass, FVector::ZeroVector, FRotator::ZeroRotator);
                if (NewProjectile)
                {
                    NewProjectile->Deactivate();
                    NewProjectile->SetPool(this);
                    NewProjectile->SetProjectileType(Config.ProjectileType);
                    
                    PoolWrapper.Projectiles.Add(NewProjectile);
                }
            }
        }
    }
}

ADProjectile* ADProjectilePool::SpawnPooledProjectile(DProjectileType ProjectileType)
{
    if (FProjectileArray* PoolWrapper = PooledProjectilesMap.Find(ProjectileType))
    {
        for (ADProjectile* Projectile : PoolWrapper->Projectiles)
        {
            if (Projectile && !Projectile->IsActive())
            {
                return Projectile;
            }
        }
    }

    // 오브젝트가 생성안되면 만드는 부분인데 문제일 수 있어서(일단 보류)
    // for (const FProjectilePoolConfig& Config : PoolConfigs)
    // {
    //     if (Config.ProjectileType == ProjectileType && Config.ProjectileClass)
    //     {
    //         ADProjectile* NewProjectile = GetWorld()->SpawnActor<ADProjectile>(Config.ProjectileClass, FVector::ZeroVector, FRotator::ZeroRotator);
    //         if (NewProjectile)
    //         {
    //             NewProjectile->SetPool(this);
    //             NewProjectile->SetProjectileType(Config.ProjectileType);
    //             
    //             if (FProjectileArray* PoolWrapper = PooledProjectilesMap.Find(ProjectileType))
    //             {
    //                 PoolWrapper->Projectiles.Add(NewProjectile);
    //             }
    //             return NewProjectile;
    //         }
    //     }
    // }
    
    return nullptr;
}

void ADProjectilePool::ReturnProjectileToPool(ADProjectile* ProjectileToReturn)
{
    if (ProjectileToReturn)
    {
        ensureMsgf(!ProjectileToReturn->IsActive(), TEXT("Projectile is still active while being returned to pool!"));
    }
}