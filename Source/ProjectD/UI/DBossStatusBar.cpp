// Fill out your copyright notice in the Description page of Project Settings.


#include "DBossStatusBar.h"
#include "DLogger.h"
#include "DCharacterAttr.h"
#include "Components/ProgressBar.h"

void UDBossStatusBar::OnHealthChanged(const FOnAttributeChangeData& ChangeData)
{
	Health = ChangeData.NewValue;
	UpdateHealthBar();
}

void UDBossStatusBar::OnMaxHealthChanged(const FOnAttributeChangeData& ChangeData)
{
	MaxHealth = ChangeData.NewValue;
	UpdateHealthBar();
}

void UDBossStatusBar::UpdateHealthBar()
{
	if (!HealthBar)
	{
		DLOG_ERROR(TEXT("HealthProgressBar is nullptr"));
		return;
	}

	if (0 < MaxHealth)
	{
		float NewPercent = Health / MaxHealth;
		HealthBar->SetPercent(NewPercent);
	}
	
}

void UDBossStatusBar::SetAbilitySystemComponent(AActor* InOwner)
{
	Super::SetAbilitySystemComponent(InOwner);
	
	if (ASC)
	{
		ASC->GetGameplayAttributeValueChangeDelegate(UDCharacterAttr::GetHealthAttribute()).AddUObject(this, &UDBossStatusBar::OnHealthChanged);
		ASC->GetGameplayAttributeValueChangeDelegate(UDCharacterAttr::GetMaxHealthAttribute()).AddUObject(this, &UDBossStatusBar::OnMaxHealthChanged);
		
		const UDCharacterAttr* AttributeSet = ASC->GetSet<UDCharacterAttr>();
		if (AttributeSet)
		{
			Health = AttributeSet->GetHealth();
			MaxHealth = AttributeSet->GetMaxHealth();
		
			UpdateHealthBar();
			SetVisibility(ESlateVisibility::Visible);

		}
	}
	else
	{
		SetVisibility(ESlateVisibility::Hidden);
	}
	
}
