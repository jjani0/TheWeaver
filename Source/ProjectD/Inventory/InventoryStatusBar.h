// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI/DGASUserWidget.h"
#include "InventoryStatusBar.generated.h"

struct FOnAttributeChangeData;
class UProgressBar;
/**
 * 
 */
UCLASS()
class PROJECTD_API UInventoryStatusBar : public UDGASUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

	virtual void SetAbilitySystemComponent(AActor* InOwner) override;

	virtual void OnHealthChanged(const FOnAttributeChangeData& ChangeData);
	virtual void OnMaxHealthChanged(const FOnAttributeChangeData& ChangeData);
	
	void UpdateHealthBar();
	
	
	UPROPERTY(meta = (BindWidget))
	UProgressBar* HealthBar;

	UPROPERTY(meta = (BindWidget))
	UProgressBar* UpgradeHealthBar;
	
	UPROPERTY(meta = (BindWidget))
	UProgressBar* AttackBar;

	UPROPERTY(meta = (BindWidget))
	UProgressBar* UpgradeAttackBar;

	UPROPERTY(meta = (BindWidget))
	UProgressBar* DefenceBar;

	UPROPERTY(meta = (BindWidget))
	UProgressBar* UpgradeDefenceBar;

public:
	float Health;
	float Attack;
	float Defence;
	float MaxHealth;
	float MaxAttack;
	float MaxDefence;

	void InitStatusBar();
public:
	void SetCurrentStatusBar();
};
