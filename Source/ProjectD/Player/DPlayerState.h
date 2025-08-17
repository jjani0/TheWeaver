// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "AbilitySystemInterface.h"
#include "DMoneyManager.h"
#include "GameplayTagContainer.h"
#include "DSoulStoneManager.h"
#include "DPlayerState.generated.h"

class UDMoneyManager;
/**
 * 
 */
UCLASS()
class PROJECTD_API ADPlayerState : public APlayerState,public IAbilitySystemInterface
{
	GENERATED_BODY()

	UPROPERTY()
	TObjectPtr<UDSoulStoneManager> SoulStoneManager;

	UPROPERTY()
	TObjectPtr<UDMoneyManager> MoneyManager;

protected:
	UPROPERTY(EditAnywhere, Category = GAS)
	TObjectPtr<UAbilitySystemComponent> ASC;
	
	virtual void BeginPlay() override;

public:
	ADPlayerState();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	
	void AddSoulStone(FGameplayTag ElementType, int32 Amount);
	int32 GetSoulStoneCount(FGameplayTag ElementType) const;

	bool IsHaveSoulStone(FGameplayTag ElementType, int Amount) const;
	bool UseSoulStone(FGameplayTag ElementType, int Amount);

	// money related functions
	int32 GetMoney() const;
	void AddMoney(int32 Gain);
	bool UseMoney(int32 Price);

	FOnMoneyChanged& GetOnMoneyChangedDelegate();
};
