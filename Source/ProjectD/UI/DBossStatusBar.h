// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DCharacterAttr.h"
#include "DGASUserWidget.h"
#include "DBossStatusBar.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTD_API UDBossStatusBar : public UDGASUserWidget
{
	GENERATED_BODY()

protected:
	void UpdateHealthBar();
	void OnHealthChanged(const FOnAttributeChangeData& ChangeData);
	void OnMaxHealthChanged(const FOnAttributeChangeData& ChangeData);
	
public:
	
	virtual void SetAbilitySystemComponent(AActor* InOwner) override;
	
	float Health;
	float MaxHealth;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UProgressBar> HealthBar;
};
