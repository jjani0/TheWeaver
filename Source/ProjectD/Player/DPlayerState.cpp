// Fill out your copyright notice in the Description page of Project Settings.


#include "DPlayerState.h"

// Fill out your copyright notice in the Description page of Project Settings.

#include "DCharacterAttr.h"
#include "DMoneyManager.h"


ADPlayerState::ADPlayerState()
{
	//ASC->SetIsReplicated(true);
	ASC = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("ASC"));
	// AttributeSet = CreateDefaultSubobject<UDCharacterAttr>(TEXT("AttributeSet"));
	
	SoulStoneManager = nullptr;
}

void ADPlayerState::BeginPlay()
{
	Super::BeginPlay();

	if (!MoneyManager)
	{
		MoneyManager = NewObject<UDMoneyManager>(this);
	}
	
	if (!SoulStoneManager)
	{
		SoulStoneManager = NewObject<UDSoulStoneManager>(this);
	}
}

UAbilitySystemComponent* ADPlayerState::GetAbilitySystemComponent() const
{
	return ASC;
}

void ADPlayerState::AddSoulStone(FGameplayTag ElementType, int32 Amount)
{
	SoulStoneManager->AddSoulStone(ElementType, Amount);
}

int32 ADPlayerState::GetSoulStoneCount(FGameplayTag ElementType) const
{
	return SoulStoneManager->GetSoulStoneCount(ElementType);
}

bool ADPlayerState::IsHaveSoulStone(FGameplayTag ElementType, int Amount) const
{
	return SoulStoneManager->IsHaveSoulStone(ElementType, Amount);
}

bool ADPlayerState::UseSoulStone(FGameplayTag ElementType, int Amount)
{
	return SoulStoneManager->UseSoulStone(ElementType, Amount);
}

int32 ADPlayerState::GetMoney() const
{
	if (!MoneyManager)
	{
		return 0;
	}
	return MoneyManager->GetMoney();
}

void ADPlayerState::AddMoney(int32 Gain)
{
	MoneyManager->AddMoney(Gain);
}

bool ADPlayerState::UseMoney(int32 Price)
{
	return MoneyManager->UseMoney(Price);
}

FOnMoneyChanged& ADPlayerState::GetOnMoneyChangedDelegate()
{
	return MoneyManager->OnMoneyChanged;
	//return MoneyManager->OnMoneyChanged;	// returning a copy
}
