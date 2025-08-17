// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/DMoneyManager.h"


UDMoneyManager::UDMoneyManager()
{
	Money = 1000;
}

int32 UDMoneyManager::GetMoney()
{
	return Money;
}

void UDMoneyManager::AddMoney(int32 Gain)
{
	Money += Gain;
	OnMoneyChanged.Broadcast(Money);
}

bool UDMoneyManager::UseMoney(int32 Price)
{
	if (Money >= Price)
	{
		Money -= Price;
		OnMoneyChanged.Broadcast(Money);
		return true;
	}
	
	return false;
}
