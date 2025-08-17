// DGACrackSkill.cpp

#include "DGACrackSkill.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "DMonster.h"
#include "DWeaponActor.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "NiagaraFunctionLibrary.h"
#include "GameplayTagContainer.h"
#include "Abilities/GameplayAbilityTypes.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "GameplayEffectTypes.h"
#include "Engine/OverlapResult.h"
#include "ProjectDFunctionLibrary.h"
#include "DTags.h"


UDGACrackSkill::UDGACrackSkill()
{
    InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

    FGameplayTagContainer InAbilityTags;
    InAbilityTags.AddTag(DTAG_ABILITY_ACTION_CRACKSKILL);
    SetAssetTags(InAbilityTags);

    SkillSocketName = TEXT("SkillSocket");

    DamageRadius = 200.f;
    Damage.SetValue(10.f);
    ParticleScale = FVector(1.0f, 1.0f, 1.0f);
    CameraShakePower = 10.0f;
    MinDuration = 1.0f;

   HitEventTag =  DTAG_EVENT_HIT_KNOCKBACK;
}

void UDGACrackSkill::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                     const FGameplayAbilityActorInfo* ActorInfo,
                                     const FGameplayAbilityActivationInfo ActivationInfo,
                                     const FGameplayEventData* TriggerEventData)
{
    Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

    ADMonster* OwningMonster = Cast<ADMonster>(ActorInfo->AvatarActor.Get());
    if (!OwningMonster)
    {
       EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
       return;
    }
    
    // --- 이펙트 및 사운드 재생 ---
    UStaticMeshComponent* WeaponMeshComponent = nullptr;
    if (ADWeaponActor* TargetWeapon = OwningMonster->CurrentWeaponRight)
    {
       WeaponMeshComponent = TargetWeapon->GetWeaponMesh();
    }
    if (!WeaponMeshComponent)
    {
       EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
       return;
    }

    const FTransform SocketTransform = WeaponMeshComponent->GetSocketTransform(SkillSocketName);
    const FVector SkillLocation = SocketTransform.GetLocation();

    if (CrackParticleEffect)
    {
       UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), CrackParticleEffect, SkillLocation, SocketTransform.GetRotation().Rotator(), ParticleScale);
    }
    if (CrackSoundEffect)
    {
       UGameplayStatics::PlaySoundAtLocation(GetWorld(), CrackSoundEffect, SkillLocation);
    }
    if (ACharacter* PlayerCharacter = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0))
    {
       UProjectDFunctionLibrary::PlayHitCameraShake(PlayerCharacter, CameraShakePower, MinDuration);
    }
    
    // --- 데미지 및 이벤트 처리 ---
    if (!DamageEffect)
    {
       EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
       return;
    }

    UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo();
    if (!SourceASC)
    {
       EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
       return;
    }
    
    // 1. (변경) 기본 Context와 함께 데미지 Spec을 만듭니다.
    FGameplayEffectSpecHandle SpecHandle = MakeOutgoingGameplayEffectSpec(DamageEffect, GetAbilityLevel());
    if (!SpecHandle.IsValid())
    {
       EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
       return;
    }
    
    const float CalculatedDamage = Damage.GetValueAtLevel(GetAbilityLevel());
    SpecHandle.Data->SetSetByCallerMagnitude(DTAG_DATA_DAMAGE, CalculatedDamage);

    // 2. (변경) Overlap된 모든 타겟에게 데미지 적용과 함께 '넘어짐' 이벤트를 보냅니다.
    const FVector TraceOrigin = SkillLocation;
    FCollisionShape CollisionShape = FCollisionShape::MakeSphere(DamageRadius);
    TArray<FOverlapResult> OverlapResults;
    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(OwningMonster);
    
    const bool bHasOverlap = GetWorld()->OverlapMultiByChannel(OverlapResults, TraceOrigin, FQuat::Identity, ECC_Pawn, CollisionShape, QueryParams);
       
    if (bHasOverlap)
    {
       for (const FOverlapResult& Overlap : OverlapResults)
       {
          AActor* HitActor = Overlap.GetActor();
          if (HitActor && HitActor != OwningMonster)
          {
             if (UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(HitActor))
             {
                // 데미지 GameplayEffect 적용
                TargetASC->ApplyGameplayEffectSpecToSelf(*(SpecHandle.Data.Get()));

                // '넘어짐' 반응을 위한 GameplayEvent 전송
                if (HitEventTag.IsValid())
                {
                    FGameplayEventData Payload;
                    Payload.EventTag = HitEventTag;
                    Payload.Instigator = OwningMonster;
                    Payload.Target = HitActor;
                    Payload.EventMagnitude = CalculatedDamage;

                    UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(HitActor, HitEventTag, Payload);
                }
             }
          }
       }
    }

    EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
}

void UDGACrackSkill::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
                                const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility,
                                bool bWasCancelled)
{
    Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}