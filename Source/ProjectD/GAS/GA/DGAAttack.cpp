// 근접 공격을 담당하는 게임플레이 어빌리티 클래스
#include "GAS/GA/DGAAttack.h"
#include "DPlayer.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "AbilitySystemComponent.h"
#include "Player/DComboActionData.h"
#include "GAS/GA/DGAAttackHitCheck.h"
#include "DLogger.h"
#include "DTags.h"
#include "Interfaces/DCombatInterface.h"
#include "ProjectDFunctionLibrary.h"
#include "Kismet/KismetMathLibrary.h"

UDGAAttack::UDGAAttack()
{
    // 각 액터마다 인스턴스화
    InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

    // 근접 공격 태그 설정
    FGameplayTagContainer Tags;
    Tags.AddTag(DTAG_ABILITY_ACTION_MELEEATTACK);
    SetAssetTags(Tags);
}

void UDGAAttack::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
    const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{

    if (ADPlayer* Player = Cast<ADPlayer>(ActorInfo->AvatarActor.Get()))
    {
        if (Player->IsUnequipped())
        {
            if (!Player->GetLastEquippedWeaponTypeTag().IsValid() ||
                Player->GetLastEquippedWeaponTypeTag() == DTAG_STATE_UNEQUIPED)
            {
                Player->SetLastEquippedWeaponTypeTag(DTAG_STATE_EQUIP_MELEE);
            }

            if (UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo())
            {
                FGameplayTagContainer EquipTags; 
                EquipTags.AddTag(DTAG_ACTION_EQUIP);
                TArray<FGameplayAbilitySpec*> Specs;
                ASC->GetActivatableGameplayAbilitySpecsByAllMatchingTags(EquipTags, Specs, false);
                if (Specs.Num() > 0 && !Specs[0]->IsActive())
                {
                    ASC->TryActivateAbility(Specs[0]->Handle);
                }
            }

            EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
            return;
        }
    }
    
    Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

    // if (ADPlayer* Player = Cast<ADPlayer>(ActorInfo->AvatarActor.Get()))
    // {
    //     if (AController* Controller = Player->GetController())
    //     {
    //         const FRotator ControllerRotation = Controller->GetControlRotation();
    //         const FRotator YawRotation(0, ControllerRotation.Yaw, 0);
    //         Player->SetActorRotation(YawRotation);
    //     }
    // }
    
    // if (GetAbilitySystemComponentFromActorInfo())
    // {
    //     FGameplayAbilitySpec Spec(UDGAAttackHitCheck::StaticClass(), GetAbilityLevel(), -1, this);
    // }

    ADPlayer* Player = CastChecked<ADPlayer>(ActorInfo->AvatarActor.Get());


    
    CurrentComboData = Player->GetComboActionData();

    // 몽타주 유효성 검사
    UAnimMontage* ComboMontage = Player->GetComboActionMontage();
    if (!ComboMontage)
    {
        DLOG_ERROR(TEXT("Player GetComboActionMontage is nullptr"));
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
    }

    // 콤보 데이터 유효성 검사
    if (!CurrentComboData)
    {
        DLOG_ERROR(TEXT("CurrentComboData is nullptr. Cannot activate attack ability."));
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
    }

    // 콤보 초기화 및 다음 섹션 설정
    CurrentCombo = 0;
    FName NextSection = GetNextSection();
    
    // 재생 속도 설정
    float PlayRate = 1.0f;
    int32 ComboArrayIndex = CurrentCombo - 1;

    if (CurrentComboData->ComboSteps.IsValidIndex(ComboArrayIndex))
    {
        PlayRate = CurrentComboData->ComboSteps[ComboArrayIndex].PlayRate;
    }

    // 마지막 콤보 체크 및 태그 설정
    bIsLastComboAttack = (CurrentCombo == CurrentComboData->GetMaxComboCount());
    if (bIsLastComboAttack && Player->GetAbilitySystemComponent())
    {
        Player->GetAbilitySystemComponent()->AddLooseGameplayTag(DTAG_ACTION_LASTHIT);
    }

    // 몽타주 재생 태스크 설정
    UAbilityTask_PlayMontageAndWait* PlayAttackTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this,
        TEXT("PlayAttack"), ComboMontage, PlayRate, NextSection);
    
    PlayAttackTask->OnCompleted.AddDynamic(this, &UDGAAttack::OnCompleteCallback);
    PlayAttackTask->OnInterrupted.AddDynamic(this, &UDGAAttack::OnInterruptedCallback);
    PlayAttackTask->ReadyForActivation();
    
    StartComboTimer();
}

void UDGAAttack::InputPressed(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
    const FGameplayAbilityActivationInfo ActivationInfo)
{
    // 콤보 입력 처리
    HasNextComboInput = ComboTimerHandle.IsValid();
}

void UDGAAttack::CancelAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
    const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateCancelAbility)
{
    Super::CancelAbility(Handle, ActorInfo, ActivationInfo, bReplicateCancelAbility);
}

void UDGAAttack::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
    const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
    if (ADPlayer* Player = Cast<ADPlayer>(GetAvatarActorFromActorInfo()))
    {
        Player->SetIsComboAttacking(false);
    }
    
    if (ActorInfo)
    {
        if (UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get())
        {
            FGameplayTagContainer TagsToCancel;
            TagsToCancel.AddTag(DTAG_ACTION_ATTACKHITCHECK);
            ASC->CancelAbilities(&TagsToCancel);
        }
    }
    
    Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

    // 무기 콜리전 비활성화
    ADPlayer* Player = Cast<ADPlayer>(ActorInfo->AvatarActor.Get());
    if (Player)
    {
        IDCombatInterface::Execute_DisableWeaponCollision(Player, Player->GetRightHandWeaponSocketName());
        IDCombatInterface::Execute_DisableWeaponCollision(Player, Player->GetRangedWeaponSocketName());
    }

    // 캐릭터 상태 초기화
    ADCharacter* DCharacter = CastChecked<ADCharacter>(ActorInfo->AvatarActor.Get());
    ADPlayer* PlayerCast = Cast<ADPlayer>(DCharacter);
    if (PlayerCast)
    {
        PlayerCast->CurrentComboIndex = 0;
        if (PlayerCast->GetAbilitySystemComponent())
        {
            PlayerCast->GetAbilitySystemComponent()->RemoveLooseGameplayTag(DTAG_ACTION_LASTHIT);
        }
    }

    // 어빌리티 상태 초기화
    CurrentComboData = nullptr;
    CurrentCombo = 0;
    HasNextComboInput = false;
    bIsLastComboAttack = false;
}

void UDGAAttack::OnCompleteCallback()
{
    CheckComboInput();
    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UDGAAttack::OnInterruptedCallback()
{
    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}

FName UDGAAttack::GetNextSection()
{
    if (!CurrentComboData)
    {
        return FName();
    }

    ADPlayer* Player = Cast<ADPlayer>(GetAvatarActorFromActorInfo());
    if (!Player || !Player->GetAbilitySystemComponent())
    {
        return FName();
    }

    // 이전 태그 제거
    Player->GetAbilitySystemComponent()->RemoveLooseGameplayTag(DTAG_ACTION_LASTHIT);

    // 다음 콤보 섹션 계산
    CurrentCombo = FMath::Clamp(CurrentCombo + 1, 1, CurrentComboData->GetMaxComboCount());
    FName NextSection = *FString::Printf(TEXT("%s%d"), *CurrentComboData->MontageSectionNamePrefix, CurrentCombo);

    if (Player)
    {
        Player->CurrentComboIndex = CurrentCombo;
    }

    // 마지막 콤보 체크
    bIsLastComboAttack = (CurrentCombo == CurrentComboData->GetMaxComboCount());
    if (bIsLastComboAttack)
    {
        Player->GetAbilitySystemComponent()->AddLooseGameplayTag(DTAG_ACTION_LASTHIT);
    }

    return NextSection;
}

void UDGAAttack::StartComboTimer()
{
    int32 ComboIndex = CurrentCombo - 1;
    
    if (!CurrentComboData || !CurrentComboData->ComboSteps.IsValidIndex(ComboIndex))
    {
        return;
    }

    if (ADPlayer* Player = Cast<ADPlayer>(GetAvatarActorFromActorInfo()))
    {
        Player->SetIsComboAttacking(true);
    }

    // 콤보 타이머 설정
    const float ComboEffectiveTime = CurrentComboData->ComboSteps[ComboIndex].EffectiveTime;
    if (ComboEffectiveTime > 0.0f)
    {
        GetWorld()->GetTimerManager().SetTimer(ComboTimerHandle, this, &UDGAAttack::CheckComboInput, 
            ComboEffectiveTime, false);
    }
    else
    {
        CheckComboInput();
    }
}

void UDGAAttack::CheckComboInput()
{
    ADPlayer* Player = Cast<ADPlayer>(GetAvatarActorFromActorInfo());
    if (Player)
    {
        Player->SetIsComboAttacking(false);

        ComboTimerHandle.Invalidate();
        if (HasNextComboInput)
        {
            // 다음 콤보가 유효한지 확인
            if (CurrentCombo + 1 > CurrentComboData->GetMaxComboCount())
            {
                HasNextComboInput = false;
                return;
            }

            if (!Player->IsLockOn())
            {   
                Player->RotationInputDirection();
            }
            
            MontageJumpToSection(GetNextSection());
            StartComboTimer();
            HasNextComboInput = false;
        }
    }
}
