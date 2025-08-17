// Fill out your copyright notice in the Description page of Project Settings.

#include "GAS/GA/DGAEquipUnequipWeapon.h"
#include "Player/DPlayer.h"
#include "Player/DPlayerWeaponActor.h"
#include "Components/SkeletalMeshComponent.h"
#include "DTags.h"
#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"

UDGAEquipUnequipWeapon::UDGAEquipUnequipWeapon()
{
    InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
    NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;

    // 어빌리티에 태그를 추가하여 해당 어빌리티를 찾을 수 있도록 합니다.
	FGameplayTagContainer InAbilityTags;
    InAbilityTags.AddTag(DTAG_ACTION_EQUIP);
    InAbilityTags.AddTag(DTAG_ACTION_UNEQUIP);
	SetAssetTags(InAbilityTags);
}

// 어빌리티 활성화 가능 여부를 확인합니다.
bool UDGAEquipUnequipWeapon::CanActivateAbility(const FGameplayAbilitySpecHandle Handle,
    const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags,
    const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const
{
    if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags))
    {
       return false;
    }
    
    ADPlayer* Player = Cast<ADPlayer>(ActorInfo->AvatarActor.Get());
    if (!Player)
    {
       return false;
    }

    return true;
}

// 어빌리티 활성화 시 호출됩니다.
void UDGAEquipUnequipWeapon::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
    const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
    const FGameplayEventData* TriggerEventData)
{
    Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

    ADPlayer* Player = Cast<ADPlayer>(ActorInfo->AvatarActor.Get());
    if (!Player || !EquipMontage)
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
    }

    FName MontageSectionName = NAME_None;

    if (Player->IsUnequipped())
    {
        // 장착할 무기 타입을 결정 (상태 변경은 하지 않음)
        FGameplayTag WeaponToEquipTag = Player->GetLastEquippedWeaponTypeTag();
        if (!WeaponToEquipTag.IsValid() || WeaponToEquipTag == DTAG_STATE_UNEQUIPED)
        {
            WeaponToEquipTag = DTAG_STATE_EQUIP_MELEE;
        }
        // 이 시점에 어떤 무기를 장착할지 미리 알려줘야 합니다.
        Player->SetLastEquippedWeaponTypeTag(WeaponToEquipTag);
        MontageSectionName = (WeaponToEquipTag == DTAG_STATE_EQUIP_MELEE) ? FName("Equip_Melee") : FName("Equip_Ranged");
    }
    else
    {
        // 현재 장착된 무기 태그를 가져와서 해제 애니메이션 결정
        FGameplayTag CurrentWeaponTag = Player->GetCurrentEquippedWeaponType();
        MontageSectionName = (CurrentWeaponTag == DTAG_STATE_EQUIP_MELEE) ? FName("Unequip_Melee") : FName("Unequip_Ranged");
    }

    // 몽타주 재생 태스크 실행 (기존과 동일)
    UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, TEXT("EquipUnequipMontage"), EquipMontage, 1.0f, MontageSectionName);
    if (MontageTask)
    {
        MontageTask->OnCompleted.AddDynamic(this, &UDGAEquipUnequipWeapon::OnMontageCompleted);
        MontageTask->OnInterrupted.AddDynamic(this, &UDGAEquipUnequipWeapon::OnMontageInterrupted);
        MontageTask->ReadyForActivation();
    }
    else
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
    }
}

void UDGAEquipUnequipWeapon::CancelAbility(const FGameplayAbilitySpecHandle Handle,
    const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
    bool bReplicateCancelAbility)
{
    Super::CancelAbility(Handle, ActorInfo, ActivationInfo, bReplicateCancelAbility);
}


// 어빌리티가 종료될 때 호출됩니다.
void UDGAEquipUnequipWeapon::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
    Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UDGAEquipUnequipWeapon::InputPressed(const FGameplayAbilitySpecHandle Handle,
    const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo)
{
    Super::InputPressed(Handle, ActorInfo, ActivationInfo);

    CancelAbility(Handle, ActorInfo, ActivationInfo, true);
}

// 몽타주 재생이 성공적으로 완료되었을 때 호출됩니다.
void UDGAEquipUnequipWeapon::OnMontageCompleted()
{
    // 어빌리티가 활성 상태일 때만 종료 시도
    if (IsActive())
    {
        EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
    }
}

// 몽타주 재생이 외부 요인으로 중단되었을 때 호출됩니다.
void UDGAEquipUnequipWeapon::OnMontageInterrupted()
{
    // 어빌리티가 활성 상태일 때만 취소된 상태로 종료
    if (IsActive())
    {
        EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
    }
}

// 몽타주 재생이 명시적으로 취소되었을 때 호출됩니다.
void UDGAEquipUnequipWeapon::OnMontageCancelled()
{
    // 어빌리티가 활성 상태일 때만 취소된 상태로 종료
    if (IsActive())
    {
        EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
    }
}

// 몽타주가 다른 애니메이션으로 블렌드 아웃될 때 호출됩니다.
void UDGAEquipUnequipWeapon::OnMontageBlendedOut()
{
    // 어빌리티가 활성 상태일 때만 취소된 상태로 종료
    if (IsActive())
    {
        EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
    }
}