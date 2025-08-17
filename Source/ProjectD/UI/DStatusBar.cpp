// Fill out your copyright notice in the Description page of Project Settings.

#include "DStatusBar.h"
#include "DCharacterAttr.h"
#include "DLogger.h"
#include "Components/ProgressBar.h"

void UDStatusBar::OnHealthChanged(const FOnAttributeChangeData& ChangeData)
{
	Health = ChangeData.NewValue;
	UpdateHealthBar();
}

void UDStatusBar::OnMaxHealthChanged(const FOnAttributeChangeData& ChangeData)
{
	MaxHealth = ChangeData.NewValue;
	UpdateHealthBar();
}

void UDStatusBar::OnStaminaChanged(const FOnAttributeChangeData& ChangeData)
{
	Stamina = ChangeData.NewValue;
	UpdateStaminaBar();
}

void UDStatusBar::OnMaxStaminaChanged(const FOnAttributeChangeData& ChangeData)
{
	MaxStamina = ChangeData.NewValue;
	UpdateStaminaBar();
}

void UDStatusBar::UpdateHealthBar()
{
	if (!HealthBar)
	{
		DLOG_ERROR(TEXT("HealthProgressBar is nullptr"));
		return;
	}

	float NewPercent = Health / MaxHealth;
	if (HealthBar->GetPercent() != NewPercent)
	{
		HealthChanged = true;
	}
	
	HealthBar->SetPercent(Health / MaxHealth);
}

void UDStatusBar::UpdateStaminaBar()
{
	if (!StaminaBar)
	{
		DLOG_ERROR(TEXT("StaminaBar is nullptr"));
		return;
	}

	float NewPercent = Stamina / MaxStamina;
	if (StaminaBar->GetPercent() != NewPercent)
	{
		StaminaChanged = true;
	}
}

void UDStatusBar::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	

	if (HealthBar)
	{
		float Current = HealthBar->GetPercent();
		float Target = Health / MaxHealth;
		float Interp = FMath::FInterpTo(Current, Target, InDeltaTime, 5.0f); // 5.0f는 속도 조절값
		HealthBar->SetPercent(Interp);
	}

	if (StaminaBar)
	{
		float Current = StaminaBar->GetPercent();
		float Target = Stamina / MaxStamina;
		float Interp = FMath::FInterpTo(Current, Target, InDeltaTime, 5.0f);
		StaminaBar->SetPercent(Interp);
	}
	
}


void UDStatusBar::SetAbilitySystemComponent(AActor* InOwner)
{
	Super::SetAbilitySystemComponent(InOwner);

	if (ASC)
	{
		ASC->GetGameplayAttributeValueChangeDelegate(UDCharacterAttr::GetHealthAttribute()).AddUObject(this, &UDStatusBar::OnHealthChanged);
		ASC->GetGameplayAttributeValueChangeDelegate(UDCharacterAttr::GetMaxHealthAttribute()).AddUObject(this, &UDStatusBar::OnMaxHealthChanged);
		ASC->GetGameplayAttributeValueChangeDelegate(UDCharacterAttr::GetStaminaAttribute()).AddUObject(this, &UDStatusBar::OnStaminaChanged);
		ASC->GetGameplayAttributeValueChangeDelegate(UDCharacterAttr::GetMaxStaminaAttribute()).AddUObject(this, &UDStatusBar::OnMaxStaminaChanged);
		const UDCharacterAttr* AttributeSet = ASC->GetSet<UDCharacterAttr>();
		if (AttributeSet)
		{
			Health = AttributeSet->GetHealth();
			MaxHealth = AttributeSet->GetMaxHealth();
			Stamina = AttributeSet->GetStamina();
			MaxStamina = AttributeSet->GetMaxStamina();
			
			UpdateHealthBar();
			UpdateStaminaBar();
		}
	}
}
