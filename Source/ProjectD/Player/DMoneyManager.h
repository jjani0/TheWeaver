// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "DMoneyManager.generated.h"


DECLARE_MULTICAST_DELEGATE_OneParam(FOnMoneyChanged, int32)

/**
 * 
 */
UCLASS()
class PROJECTD_API UDMoneyManager : public UObject
{
	GENERATED_BODY()

	UDMoneyManager();

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Money;

	// delegate for broadcasting if the money is changed
	FOnMoneyChanged OnMoneyChanged;
	
	int32 GetMoney();
	void AddMoney(int32 Gain);
	bool UseMoney(int32 Price);
};
