// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/SkillQuickSlot.h"

#include "DAbilitySystemComponent.h"
#include "DPlayer.h"
#include "Components/ProgressBar.h"
#include "Elements/Columns/TypedElementAlertColumns.h"
#include "Kismet/GameplayStatics.h"


FReply USkillQuickSlot::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	return FReply::Handled();
}

void USkillQuickSlot::NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent,
	UDragDropOperation*& OutOperation)
{
}

bool USkillQuickSlot::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
	UDragDropOperation* InOperation)
{
	return false;
}

void USkillQuickSlot::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
}

void USkillQuickSlot::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
}

void USkillQuickSlot::StartCoolTime()
{
	
	//AccumulateTime = 0.0f;
	//CoolTime = SkillData.Cooldown;
	
	// update cool time using timer
	// bloop = true until the timer exists, by rate = .1f
	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle, this, &USkillQuickSlot::UpdateCoolTime, 0.1f, true);


	// log
	if (SkillData.SkillID)
	{
		UE_LOG(LogTemp, Warning, TEXT("Skill ID: %d,  CoolTime: %f"),
		   SkillData.SkillID, SkillData.Cooldown);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("No Skill Data"));
	}
}

void USkillQuickSlot::UpdateCoolTime()
{
	// reset the timer and make the skill available for use
	UDAbilitySystemComponent* DASC = Cast<UDAbilitySystemComponent>(GetAbilitySystemComponent());
	DASC->GetCooldownTimeByTag(SkillData.CooldownTag, RemainingTime, CoolTime);
	
	if (RemainingTime <= 0)
	{
		RemainingTime = 0.0f;
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle);
		return;
	}
	
	// update percentage of the cooldown progress bar
	float Percent = FMath::Clamp(RemainingTime / CoolTime, 0.0f, 1.0f);
	CooldownBar->SetPercent(Percent);
}

void USkillQuickSlot::UseSkill()
{
	ADPlayer* Player = Cast<ADPlayer>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	if (Player)
	{
		
		Player->TryActiveSkillByID(SkillData.SkillID);
	}
}

void USkillQuickSlot::OnCooldownStart(FGameplayTag CooldownTag)
{
	// 델리게이트 등록해둔 함수,
	// 현재 퀵슬롯에 등록된 스킬의 쿨다운 태그가. ASC에 추가 되었을때 호출됨. 
	if (CooldownTag == SkillData.CooldownTag)
	{
		StartCoolTime();
	}
}

void USkillQuickSlot::SetAbilitySystemComponent(AActor* InOwner)
{
	Super::SetAbilitySystemComponent(InOwner);

	UDAbilitySystemComponent* DASC = Cast<UDAbilitySystemComponent>(GetAbilitySystemComponent());
	if (DASC && !DASC->CooldownDelegates.IsAlreadyBound(this, &USkillQuickSlot::OnCooldownStart))
	{
		DASC->CooldownDelegates.AddDynamic(this, &USkillQuickSlot::OnCooldownStart);
	}
}
