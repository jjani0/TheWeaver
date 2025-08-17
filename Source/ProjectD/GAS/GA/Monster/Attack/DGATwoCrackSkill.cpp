// Fill out your copyright notice in the Description page of Project Settings.
#include "DGATwoCrackSkill.h"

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
#include "ProjectDFunctionLibrary.h" // 사용자 정의 함수 라이브러리


UDGATwoCrackSkill::UDGATwoCrackSkill()
{
    InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
    
    FGameplayTagContainer InAbilityTags;
    InAbilityTags.AddTag(DTAG_ABILITY_ACTION_TWOCRACKSKILL);
    SetAssetTags(InAbilityTags);
    
    SkillSocketName = TEXT("SkillSocket");
    DamageRadius = 200.f;
    CapsuleHalfHeight = 150.f;
    Damage.SetValue(10.f);
    ParticleScale = FVector(1.0f, 1.0f, 1.0f);
    CameraShakePower = 1.0f;
    MinDuration = 1.0f;
    HitEventTag = DTAG_EVENT_HIT_KNOCKBACK;
}
void UDGATwoCrackSkill::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
    Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

    ADMonster* OwningMonster = Cast<ADMonster>(ActorInfo->AvatarActor.Get());
    if (!OwningMonster)
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
    }
    
    // 몬스터의 오른손 무기를 가져옵니다.
    ADWeaponActor* TargetWeapon = OwningMonster->CurrentWeaponRight;
    UStaticMeshComponent* WeaponMeshComponent = TargetWeapon ? TargetWeapon->GetWeaponMesh() : nullptr;

    if (!WeaponMeshComponent)
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
    }
    
    // 스킬 이펙트 재생
    FTransform SocketTransform = WeaponMeshComponent->GetSocketTransform(SkillSocketName);
    FVector SkillLocation = SocketTransform.GetLocation();

    if (CrackParticleEffect)
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), CrackParticleEffect, SkillLocation, SocketTransform.GetRotation().Rotator(), ParticleScale);
    }
    if (CrackSoundEffect)
    {
        UGameplayStatics::PlaySoundAtLocation(GetWorld(), CrackSoundEffect, SkillLocation);
    }
    
    // 카메라 쉐이크
    ACharacter* PlayerCharacter = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
    UProjectDFunctionLibrary::PlayHitCameraShake(PlayerCharacter, CameraShakePower, MinDuration);
    
    // 충돌 감지
    FVector TraceOrigin = SkillLocation;
    TArray<FOverlapResult> OverlapResults;
    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(OwningMonster);

    FCollisionShape CollisionShape = FCollisionShape::MakeCapsule(DamageRadius, CapsuleHalfHeight);

    bool bHasOverlap = GetWorld()->OverlapMultiByChannel(
        OverlapResults,
        TraceOrigin,
        FQuat::Identity,
        ECC_Pawn,        
        CollisionShape,
        QueryParams
    );

    if (!DamageEffect)
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, false); 
        return;
    }

    // 데미지 GameplayEffect Spec 생성
    FGameplayEffectSpecHandle SpecHandle = MakeOutgoingGameplayEffectSpec(DamageEffect, GetAbilityLevel());
    if (!SpecHandle.IsValid())
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
        return;
    }
    
    float CalculatedDamage = Damage.GetValueAtLevel(GetAbilityLevel());
    SpecHandle.Data->SetSetByCallerMagnitude(DTAG_DATA_DAMAGE, CalculatedDamage);

    if (bHasOverlap)
    {
        for (const FOverlapResult& Overlap : OverlapResults)
        {
            AActor* HitActor = Overlap.GetActor();
            if (HitActor && HitActor != OwningMonster)
            {
                UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(HitActor);
                if (TargetASC)
                {
                    // 1. 데미지 GameplayEffect 적용
                    TargetASC->ApplyGameplayEffectSpecToSelf(*(SpecHandle.Data.Get()));

                    // 2. 피격 반응을 위한 GameplayEvent 전송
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

    // 어빌리티 즉시 종료
    EndAbility(Handle, ActorInfo, ActivationInfo, true, false); 
}

void UDGATwoCrackSkill::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
    Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}