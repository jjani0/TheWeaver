// // Fill out your copyright notice in the Description page of Project Settings.
//
//
// #include "GAS/GA/DGASwapWeapon.h"
// #include "Player/DPlayer.h"
// #include "Player/DPlayerWeaponActor.h"
// #include "DTags.h"
// #include "AbilitySystemComponent.h"
// #include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
//
// // 생성자: 어빌리티의 인스턴싱 정책, 네트워크 실행 정책 및 태그를 설정합니다.
// UDGASwapWeapon::UDGASwapWeapon()
// {
//     InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
//     NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
//
// 	FGameplayTagContainer InAbilityTags;
//     InAbilityTags.AddTag(DTAG_ACTION_SWAP);
// 	SetAssetTags(InAbilityTags);
// }
//
// // 어빌리티 활성화 가능 여부를 확인합니다.
// bool UDGASwapWeapon::CanActivateAbility(const FGameplayAbilitySpecHandle Handle,
//     const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags,
//     const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const
// {
//     if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags))
//     {
//        return false;
//     }
//
//     ADPlayer* Player = Cast<ADPlayer>(ActorInfo->AvatarActor.Get());
//     if (!Player)
//     {
//        return false;
//     }
//
//     // 플레이어가 스왑할 수 있는 무기를 가지고 있는지 확인 (클래스 또는 인스턴스)
//     if (!Player->GetMeleeWeaponClass() && !Player->GetRangedWeaponClass() && 
//         !IsValid(Player->MeleeWeaponInstance) && !IsValid(Player->RangedWeaponInstance))
//     {
//        return false;
//     }
//
//     return true;
// }
//
// // 어빌리티 활성화 시 호출됩니다.
// void UDGASwapWeapon::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
//     const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
//     const FGameplayEventData* TriggerEventData)
// {
//     Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
//
//     ADPlayer* Player = Cast<ADPlayer>(ActorInfo->AvatarActor.Get());
//     if (!Player || !Player->GetMesh() || !Player->GetAbilitySystemComponent())
//     {
//        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
//        return;
//     }
//
//     // 핵심 로직: 몽타주 재생 여부와 관계없이 스왑 로직을 즉시 실행합니다.
//     PerformSwapLogic(); 
//
//     UAnimMontage* TargetMontage = SwapMontage; // 스왑 애니메이션 몽타주
//     if (!TargetMontage)
//     {
//        // 몽타주가 없더라도 PerformSwapLogic은 이미 호출되었으므로 바로 종료
//        EndAbility(Handle, ActorInfo, ActivationInfo, true, false); 
//        return;
//     }
//
//     FName MontageSectionToPlay = NAME_None;
//     FGameplayTag CurrentEquippedType = Player->GetCurrentEquippedWeaponType();
//
//     if (CurrentEquippedType == DTAG_STATE_EQUIP_RANGED)
//     {
//        MontageSectionToPlay = FName("Swap_MeleeToRanged"); 
//     }
//     else if (CurrentEquippedType == DTAG_STATE_EQUIP_MELEE)
//     {
//        MontageSectionToPlay = FName("Swap_RangedToMelee"); 
//     }
//     else // 미장착 상태 (PerformSwapLogic에서 이미 태그만 변경)
//     {
//        // 이 경우 몽타주를 재생하지 않고 어빌리티를 종료합니다.
//        EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
//        return;
//     }
//
//     // 몽타주 재생 태스크를 생성하고 콜백을 바인딩합니다.
//     UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
//        this,
//        TEXT("SwapWeaponMontage"),
//        TargetMontage,
//        1.0f, // 재생 속도
//        MontageSectionToPlay // <--- **여기를 수정해야 합니다!**
//     );
//
//     if (MontageTask)
//     {
//        // 몽타주 완료, 중단, 취소, 블렌드 아웃 시 어빌리티 종료
//        MontageTask->OnCompleted.AddDynamic(this, &UDGASwapWeapon::OnMontageCompleted);
//        MontageTask->OnInterrupted.AddDynamic(this, &UDGASwapWeapon::OnMontageInterrupted);
//        MontageTask->OnCancelled.AddDynamic(this, &UDGASwapWeapon::OnMontageCancelled);
//        MontageTask->OnBlendOut.AddDynamic(this, &UDGASwapWeapon::OnMontageBlendedOut);
//        MontageTask->ReadyForActivation();
//     }
//     else
//     {
//        // 몽타주 태스크 생성 실패 시 어빌리티 종료
//        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
//     }
// }
//
// // 어빌리티가 종료될 때 호출됩니다.
// void UDGASwapWeapon::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
//     const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
// {
//     Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
// }
//
// // 몽타주 재생이 성공적으로 완료되었을 때 호출됩니다.
// void UDGASwapWeapon::OnMontageCompleted()
// {
//     // 어빌리티가 활성 상태일 때만 종료 시도
//     if (IsActive()) 
//     {
//        EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
//     }
// }
//
// // 몽타주 재생이 외부 요인으로 중단되었을 때 호출됩니다.
// void UDGASwapWeapon::OnMontageInterrupted()
// {
//     // 어빌리티가 활성 상태일 때만 취소된 상태로 종료
//     if (IsActive())
//     {
//        EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
//     }
// }
//
// // 몽타주 재생이 명시적으로 취소되었을 때 호출됩니다.
// void UDGASwapWeapon::OnMontageCancelled()
// {
//     // 어빌리티가 활성 상태일 때만 취소된 상태로 종료
//     if (IsActive())
//     {
//        EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
//     }
// }
//
// // 몽타주가 다른 애니메이션으로 블렌드 아웃될 때 호출됩니다.
// void UDGASwapWeapon::OnMontageBlendedOut()
// {
//     // 어빌리티가 활성 상태일 때만 취소된 상태로 종료
//     if (IsActive()) 
//     {
//        EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
//     }
// }
//
// // 실제 무기 스왑 로직을 처리합니다.
// void UDGASwapWeapon::PerformSwapLogic()
// {
//     ADPlayer* Player = Cast<ADPlayer>(GetAvatarActorFromActorInfo());
//     if (!Player || !Player->GetAbilitySystemComponent())
//     {
//        return;
//     }
//
//     FGameplayTag CurrentEquippedType = Player->GetCurrentEquippedWeaponType(); // 현재 장착된 무기 타입
//     FGameplayTag TargetWeaponTypeToEquip; // 다음에 장착할 무기 타입
//
//     // 현재 장착 상태에 따라 다음 장착할 무기 타입을 결정합니다.
//     if (CurrentEquippedType == DTAG_STATE_EQUIP_MELEE) 
//     {
//        TargetWeaponTypeToEquip = DTAG_STATE_EQUIP_RANGED;
//     }
//     else if (CurrentEquippedType == DTAG_STATE_EQUIP_RANGED) 
//     {
//        TargetWeaponTypeToEquip = DTAG_STATE_EQUIP_MELEE;
//     }
//     else if (CurrentEquippedType == DTAG_STATE_UNEQUIPED) 
//     {
//         // 미장착 상태일 때 Q를 누르면, 마지막으로 장착했던 무기 타입의 반대 무기를 즉시 장착합니다.
//        if (Player->GetLastEquippedWeaponTypeTag() == DTAG_STATE_EQUIP_MELEE)
//        {
//           TargetWeaponTypeToEquip = DTAG_STATE_EQUIP_RANGED;
//        }
//        else // 마지막에 장착했던 것이 원거리였거나, 아무것도 없었다면 근접으로 설정
//        {
//           TargetWeaponTypeToEquip = DTAG_STATE_EQUIP_MELEE;
//        }
//     }
//     else // 알 수 없는 상태일 경우, 기본적으로 근접 무기를 장착하도록 폴백
//     {
//         TargetWeaponTypeToEquip = DTAG_STATE_EQUIP_MELEE;
//     }
//
//     // 최종적으로 결정된 무기 타입으로 무기를 장착합니다.
//     if (TargetWeaponTypeToEquip.IsValid())
//     {
//         Player->Internal_EquipWeaponType(TargetWeaponTypeToEquip);
//     }
// }