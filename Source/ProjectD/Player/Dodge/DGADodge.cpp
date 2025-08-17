// Fill out your copyright notice in the Description page of Project Settings.


#include "DGADodge.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "DLogger.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "DPlayer.h"
#include "DPlayerTags.h"
#include "ProjectDFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"

UDGADodge::UDGADodge()
{
	InitTag(DTAG_ACTION_DODGE);
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	CostStamina = -10.f;
	PerfectDodgeDuration = 0.2f;
}

void UDGADodge::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	// CommitAbility를 호출해줘야 코스트,쿨다운 적용됨
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}
	
	ADPlayer* DPlayer = Cast<ADPlayer>(ActorInfo->AvatarActor);

	EInputDirection DodgeDirection = EInputDirection::None;
	// 회피 방향 계산
	if (DPlayer->IsLockOn())
	{
		FVector2D InputDirection = DPlayer->GetCurrentInputDirection();
		DodgeDirection = GetInputDirectionRelative(InputDirection, DPlayer);
	}
	else // if (DPlayer->IsAttacking() || DPlayer->IsBlocking())
	{
		// 플레이어를 입력키 방향으로 강제 회전.
		DPlayer->RotationInputDirection();
	}

	if (DodgeDirection == EInputDirection::None)
	{
		// 기본값 부여
		DodgeDirection = EInputDirection::Forward;
	}
	
	// UAnimMontage* DodgeMontage = DPlayer->IsDowned()?
	// 				GetRollMontageByDirection(DodgeDirection, DPlayer->IsCombat()) :
	// 				GetDodgeMontageByDirection(DodgeDirection, DPlayer->IsCombat());

	UAnimMontage* DodgeMontage = GetRollMontageByDirection(DodgeDirection, DPlayer->IsCombat());
	if (!DodgeMontage)
	{
		DLOGF_ERROR(TEXT("Dodge Montage is not set for direction %d"), static_cast<uint8>(DodgeDirection));
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	ActiveCount++;
	DLOGF(TEXT("UDGADodge ActiveCount: %d"), ActiveCount);
	
	UAbilitySystemComponent* ASC = DPlayer->GetAbilitySystemComponent();
	ASC->AddLooseGameplayTag(DTAG_STATE_INVINCIBLE_PERFECTDODGE);

	// 퍼펙트 닷지로 인한 무적 태그를 지정된 시간  (PerfectDodgeDuration) 동안 유지해줌.
	GetWorld()->GetTimerManager().SetTimer(PerfectDodgeHandle,FTimerDelegate::CreateLambda([&]()
	{
		UAbilitySystemComponent* ASC = ActorInfo ? CurrentActorInfo->AbilitySystemComponent.Get() : nullptr;
		if (ASC)
		{
			ADPlayer* Player = Cast<ADPlayer>(ASC->GetAvatarActor());
			if (Player)
			{
				Player->SetWorldDilation(1.f);
			}
			ASC->RemoveLooseGameplayTag(DTAG_STATE_INVINCIBLE_PERFECTDODGE);
		}
	}), PerfectDodgeDuration, false);
	
	// 몽타주 실행
	UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
		this,
		NAME_None, //TEXT("PlayDodge"),
		DodgeMontage,
		1.2f,
		NAME_None,
		true,
		1.f, 0.f, true
	);

	// MontageTask->OnBlendOut.AddDynamic(this, &UDGADodge::OnMontageBlendOutted);
	MontageTask->OnCompleted.AddDynamic(this, &UDGADodge::OnMontageCompleted);
	MontageTask->OnInterrupted.AddDynamic(this, &UDGADodge::OnMontageInterrupted);
	MontageTask->OnCancelled.AddDynamic(this, &UDGADodge::OnMontageCancelled);

	MontageTask->ReadyForActivation();
	// PlayFOVEffect(DodgeDirection);
}

void UDGADodge::InputPressed(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo)
{
	Super::InputPressed(Handle, ActorInfo, ActivationInfo);

	// 회피키 입력시 InputPressed를 통해서 GA가 활성화 될 예정.
	// DPlayer.cpp에 등록한 코드 있음.
	
}

void UDGADodge::CancelAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateCancelAbility)
{
	Super::CancelAbility(Handle, ActorInfo, ActivationInfo, bReplicateCancelAbility);
	
}

void UDGADodge::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
                           const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{

	if (GetWorld()->GetTimerManager().IsTimerActive(PerfectDodgeHandle))
	{
		GetWorld()->GetTimerManager().ClearTimer(PerfectDodgeHandle);
	}
	
	ADPlayer* DPlayer = Cast<ADPlayer>(ActorInfo->AvatarActor);
	if (DPlayer)
	{
		UAbilitySystemComponent* ASC = DPlayer->GetAbilitySystemComponent();
		if (ASC)
		{
			// 완벽한 회피가 성공했고, 회피중일때 공격해야만 회피성공 공격이 나가야하니, 완벽화회피 후 공격 가능한 태그 제거
			DPlayer->SetWorldDilation(1.f);
			ASC->RemoveLooseGameplayTag(DTAG_STATE_PERFECTDODGED);
			ASC->RemoveLooseGameplayTag(DTAG_STATE_INVINCIBLE_PERFECTDODGE);
		}
	}
	
	EndCount++;
	DLOGF(TEXT("UDGADodge EndCount: %d"), EndCount);

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

}
void UDGADodge::OnMontageCompleted()
{
	DLOG(TEXT("UDGADodge::OnMontageCompleted"));
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UDGADodge::OnMontageCancelled()
{
	DLOG(TEXT("UDGADodge::OnMontageCancelled"));
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UDGADodge::OnMontageBlendOutted()
{
	DLOG(TEXT("UDGADodge::OnMontageBlendOutted"));
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UDGADodge::OnMontageInterrupted()
{
	DLOG(TEXT("UDGADodge::OnMontageInterrupted"));
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

UAnimMontage* UDGADodge::GetDodgeMontageByDirection(EInputDirection Direction, bool IsCombat) const
{
	const UEnum* EnumPtr = StaticEnum<EInputDirection>();
	FString enumStr = EnumPtr->GetNameStringByValue(static_cast<int64>(Direction));

	UAnimMontage* Montage = ForwardMontage;
	switch (Direction)
	{
	case EInputDirection::Forward:
		Montage = IsCombat? CombatForwardMontage : ForwardMontage;
		break;
	case EInputDirection::ForwardRight:
		Montage = IsCombat? CombatForwardRightMontage : ForwardRightMontage;
		break;
	case EInputDirection::ForwardLeft:
		Montage =  IsCombat? CombatForwardLeftMontage : ForwardLeftMontage;
		break;
	case EInputDirection::Backward:
		Montage = IsCombat? CombatBackwardMontage : BackwardMontage;
		break;
	case EInputDirection::BackwardLeft:
		Montage = IsCombat? CombatBackwardLeftMontage : BackwardLeftMontage;
		break;
	case EInputDirection::BackwardRight:
		Montage = IsCombat? CombatBackwardRightMontage : BackwardRightMontage;
		break;
	case EInputDirection::Left:
		Montage = IsCombat? CombatLeftMontage : LeftMontage;
		break;
	case EInputDirection::Right:
		Montage = IsCombat? CombatRightMontage : RightMontage;
		break;
	}
	return Montage;
}

UAnimMontage* UDGADodge::GetRollMontageByDirection(EInputDirection Direction, bool IsCombat) const
{
	return IsCombat? CombatRollMontageMap[Direction] : RollMontageMap[Direction];
}

void UDGADodge::PlayFOVEffect(EInputDirection InputDirection)
{
	ADPlayer* Player = Cast<ADPlayer>(CurrentActorInfo->AvatarActor);
	
	if (InputDirection == EInputDirection::Forward ||
		InputDirection == EInputDirection::ForwardLeft ||
		InputDirection == EInputDirection::ForwardRight)
	{
		UProjectDFunctionLibrary::FOVChangedEffect(Player, -20.f, 5.f, 10.f);
	}else if (InputDirection == EInputDirection::Backward ||
		InputDirection == EInputDirection::BackwardLeft ||
		InputDirection == EInputDirection::BackwardRight)
	{
		UProjectDFunctionLibrary::FOVChangedEffect(Player, 20.f, 5.f, 10.f);
	}else
	{	// 왼쪽이나 오른쪽이네.
		UProjectDFunctionLibrary::FOVChangedEffect(Player, 20.f, 5.f, 10.f);
	}
	
}
