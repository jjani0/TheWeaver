// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GameplayEffectTypes.h"
#include "DGATwoCrackSkill.generated.h"

class UNiagaraSystem;
class USoundBase;

UCLASS()
class PROJECTD_API UDGATwoCrackSkill : public UGameplayAbility
{
    GENERATED_BODY()

public:
    UDGATwoCrackSkill();

protected:
    /** 스킬이 활성화될 때 실행되는 메인 로직입니다. */
    virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

    /** 어빌리티 종료 로직입니다. */
    virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
    
    /** 스킬 이펙트가 생성될 무기의 소켓 이름입니다. */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
    FName SkillSocketName;

    /** 데미지를 적용할 범위 (캡슐의 반지름) */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
    float DamageRadius;

    /** 데미지 판정 캡슐의 절반 높이 */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
    float CapsuleHalfHeight;

    /** 대상에게 적용할 데미지 GameplayEffect입니다. */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
    TSubclassOf<class UGameplayEffect> DamageEffect;

    /** 기본 데미지 값입니다. SetByCaller로 전달됩니다. */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill", Meta = (ShowOnlyInnerProperties))
    FScalableFloat Damage;

    /** 이 스킬에 맞은 대상에게 보낼 이벤트 태그입니다. */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
    FGameplayTag HitEventTag;

    /** 스킬 시전 시 나타날 나이아가라 파티클입니다. */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill|Effects")
    UNiagaraSystem* CrackParticleEffect;

    /** 파티클의 크기입니다. */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill|Effects")
    FVector ParticleScale;
    
    /** 스킬 시전 시 재생할 사운드입니다. */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill|Effects")
    USoundBase* CrackSoundEffect;

    /** 카메라 쉐이크 강도입니다. */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill|Effects")
    float CameraShakePower;

    /** 카메라 쉐이크 최소 지속시간입니다. */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill|Effects")
    float MinDuration;
};