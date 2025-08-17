// Fill out your copyright notice in the Description page of Project Settings.

#include "DMonsterStatusBar.h"
#include "DCharacterAttr.h"
#include "Components/ProgressBar.h"
#include "GameFramework/PlayerController.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"

void UDMonsterStatusBar::SetAbilitySystemComponent(AActor* InOwner)
{
    OwningActor = InOwner; 
    
    if (!InOwner) 
    {
        if (ASC)
        {
            ASC->GetGameplayAttributeValueChangeDelegate(UDCharacterAttr::GetHealthAttribute()).RemoveAll(this);
            ASC->GetGameplayAttributeValueChangeDelegate(UDCharacterAttr::GetMaxHealthAttribute()).RemoveAll(this);
        }
        ASC = nullptr;
        return;
    }
    
    UAbilitySystemComponent* OwnerASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(InOwner);
    if (OwnerASC)
    {
        ASC = OwnerASC;
        
        ASC->GetGameplayAttributeValueChangeDelegate(UDCharacterAttr::GetHealthAttribute()).AddUObject(this, &UDMonsterStatusBar::OnHealthChanged);
        ASC->GetGameplayAttributeValueChangeDelegate(UDCharacterAttr::GetMaxHealthAttribute()).AddUObject(this, &UDMonsterStatusBar::OnMaxHealthChanged);
        
        const UDCharacterAttr* AttributeSet = ASC->GetSet<UDCharacterAttr>();
        if (AttributeSet)
        {
           Health = AttributeSet->GetHealth();
           MaxHealth = AttributeSet->GetMaxHealth();
           UpdateHealthBar();
        }
    }
}

void UDMonsterStatusBar::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
}

void UDMonsterStatusBar::OnHealthChanged(const FOnAttributeChangeData& ChangeData)
{
    Health = ChangeData.NewValue;
    UpdateHealthBar();
}

void UDMonsterStatusBar::OnMaxHealthChanged(const FOnAttributeChangeData& ChangeData)
{
    MaxHealth = ChangeData.NewValue;
    UpdateHealthBar(); 
}

void UDMonsterStatusBar::UpdateHealthBar()
{
    if (HealthBar == nullptr) return;
    
    if (MaxHealth > 0.f)
    {
        HealthBar->SetPercent(Health / MaxHealth);
    }
    else
    {
        HealthBar->SetPercent(0.f);
    }
}