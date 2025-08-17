// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/InventoryStatusBar.h"

#include "AbilitySystemComponent.h"
#include "DCharacter.h"
#include "DCharacterAttr.h"
#include "DPlayerController.h"
#include "Components/ProgressBar.h"
#include "Kismet/GameplayStatics.h"

void UInventoryStatusBar::NativeConstruct()
{
	Super::NativeConstruct();

	ADCharacter* Character = Cast<ADCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(),0));
	SetAbilitySystemComponent(Character);
	
	if (ASC)
	{
		const UDCharacterAttr* AttributeSet = ASC->GetSet<UDCharacterAttr>();
		if (AttributeSet)
		{
			UE_LOG(LogTemp, Warning, TEXT("UInventoryStatusBar::NativeConstruct"));
			
			Health = AttributeSet->GetHealth();
			Attack = AttributeSet->GetAttack();
			Defence = AttributeSet->GetDefence();
			MaxHealth = AttributeSet->GetMaxHealth();
			MaxAttack = 100.0f;
			MaxDefence = 100.0f;

			HealthBar->SetPercent(Health/MaxHealth);
			AttackBar->SetPercent(Attack/MaxAttack);
			DefenceBar->SetPercent(Defence/MaxDefence);
			UpgradeHealthBar->SetPercent(0.0f);
			UpgradeAttackBar->SetPercent(0.0f);
			UpgradeDefenceBar->SetPercent(0.0f);
		}
	} 
}

void UInventoryStatusBar::SetAbilitySystemComponent(AActor* InOwner)
{
	Super::SetAbilitySystemComponent(InOwner);

	if (ASC)
	{
		ASC->GetGameplayAttributeValueChangeDelegate(UDCharacterAttr::GetHealAttribute()).AddUObject(this, &UInventoryStatusBar::OnHealthChanged);
		ASC->GetGameplayAttributeValueChangeDelegate(UDCharacterAttr::GetHealAttribute()).AddUObject(this, &UInventoryStatusBar::OnMaxHealthChanged);
	}
}

void UInventoryStatusBar::OnHealthChanged(const FOnAttributeChangeData& ChangeData)
{
	Health += ChangeData.NewValue;
	UpdateHealthBar();
}

void UInventoryStatusBar::OnMaxHealthChanged(const FOnAttributeChangeData& ChangeData)
{
	//MaxHealth = ChangeData.NewValue;
	UpdateHealthBar();
}

void UInventoryStatusBar::UpdateHealthBar()
{
	if (HealthBar)
	{
		float NewPercent = Health/MaxHealth;
		HealthBar->SetPercent(NewPercent);
	}
}

void UInventoryStatusBar::InitStatusBar()
{
	if (ASC)
	{
		const UDCharacterAttr* AttributeSet = ASC->GetSet<UDCharacterAttr>();
		if (AttributeSet)
		{
			UE_LOG(LogTemp, Warning, TEXT("UInventoryStatusBar::InitStatusBar"));
			
			Health = AttributeSet->GetHealth();
			Attack = AttributeSet->GetAttack();
			Defence = AttributeSet->GetDefence();
			MaxHealth = AttributeSet->GetMaxHealth();
			MaxAttack = 100.0f;
			MaxDefence = 100.0f;

			HealthBar->SetPercent(Health/MaxHealth);
			AttackBar->SetPercent(Attack/MaxAttack);
			DefenceBar->SetPercent(Defence/MaxDefence);
			UpgradeHealthBar->SetPercent(0.0f);
			UpgradeAttackBar->SetPercent(0.0f);
			UpgradeDefenceBar->SetPercent(0.0f);
		}
	} 
}

void UInventoryStatusBar::SetCurrentStatusBar()
{
	
}
