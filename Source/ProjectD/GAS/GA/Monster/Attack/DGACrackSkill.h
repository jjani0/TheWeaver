#pragma once

#include "CoreMinimal.h"
#include "DGameplayAbility.h" 
#include "Abilities/GameplayAbility.h" 
#include "NiagaraSystem.h" 
#include "DGACrackSkill.generated.h"

class USoundBase;      
class UDamageType; 
struct FScalableFloat; 

UCLASS()
class PROJECTD_API UDGACrackSkill : public UDGameplayAbility
{
    GENERATED_BODY()

public:
    UDGACrackSkill();
    
    //로직 변수
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill|Crack")
    FName SkillSocketName; 
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill|Crack|Damage")
    float DamageRadius; 
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill|Crack|Damage")
    FScalableFloat Damage;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill|Crack|Damage")
    TSubclassOf<UGameplayEffect> DamageEffect; 
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill|Crack|Damage")
    TSubclassOf<UDamageType> DamageTypeClass;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
    FGameplayTag HitEventTag;

    //VFX
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill|Crack")
    class UNiagaraSystem* CrackParticleEffect;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill|Crack|VFX")
    FVector ParticleScale;
    //Sound
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill|Crack")
    USoundBase* CrackSoundEffect;
    
    //카메라
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill|Crack|CameraShake")
    float CameraShakePower;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill|Crack|CameraShake")
    float  MinDuration;

protected:
    //로직
    virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
    virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
};