#pragma once

#include "CoreMinimal.h"
#include "DGameplayAbility.h"
#include "pool/DProjectileType.h"
#include "DGARangedAttack.generated.h"

class ADProjectilePool;
class UAnimMontage;
class UGameplayEffect;

/**
 * 몬스터의 호밍 원거리 공격을 처리하는 게임플레이 어빌리티입니다.
 * 오브젝트 풀에서 투사체를 가져와, 몽타주에 맞춰 발사하며 데미지와 상태이상을 적용합니다.
 */
UCLASS()
class PROJECTD_API UDGARangedAttack : public UDGameplayAbility
{
    GENERATED_BODY()

public:
    UDGARangedAttack();
    
    virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

protected:
    
    UPROPERTY(EditDefaultsOnly, Category = "Projectile")
    DProjectileType ProjectileType;
    
    UPROPERTY(EditDefaultsOnly, Category = "Montage")
    TObjectPtr<UAnimMontage> AttackMontage;
    
    UPROPERTY(EditDefaultsOnly, Category = "Montage", meta = (AllowPrivateAccess = true))
    FGameplayTag MuzzleFlashEventTag;
    
    UPROPERTY(EditDefaultsOnly, Category = "Damage", meta = (AllowPrivateAccess = true))
    TSubclassOf<UGameplayEffect> DamageEffect;
    
    UPROPERTY(EditDefaultsOnly, Category = "Damage", meta = (AllowPrivateAccess = true))
    float Damage = 20.0f;
    
    UPROPERTY(EditDefaultsOnly, Category = "StatusEffect", meta = (AllowPrivateAccess = true))
    FGameplayTag StatusEffectTag;
    
    UPROPERTY(EditDefaultsOnly, Category = "StatusEffect", meta = (AllowPrivateAccess = true))
    uint8 StatusEffectLevel = 1;
    
    UPROPERTY(EditDefaultsOnly, Category = "Effects", meta = (AllowPrivateAccess = true))
    FGameplayTag FireCueTag;

    // --- 내부 기능 및 델리게이트 핸들러 ---
    UFUNCTION()
    void OnMuzzleFlashEvent(FGameplayEventData Payload);
    
    UFUNCTION()
    void OnMontageCompleted();

    UFUNCTION()
    void OnMontageInterrupted();
    
private:
    UPROPERTY()
    TObjectPtr<ADProjectilePool> DProjectilePool;
};