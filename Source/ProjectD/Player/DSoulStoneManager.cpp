// Fill out your copyright notice in the Description page of Project Settings.


#include "DSoulStoneManager.h"
#include "GameplayTagContainer.h"
#include "DCharacterTags.h"
#include "DLogger.h"
#include "GameFramework/PlayerState.h"

bool UDSoulStoneManager::IsValidElementType(FGameplayTag ElementType) const
{
	if (false == ElementType.MatchesTag(DTAG_FIVEELEMENT_CATEGORY))
	{
		DLOG_ERROR("USoulStoneManager::InValidElementType");
		return false;
	}
	return true;
}

APawn* UDSoulStoneManager::GetOuterAvater()
{
	APlayerState* PlayerState = GetTypedOuter<APlayerState>();
	if (!PlayerState) return nullptr;

	AController* Controller = PlayerState->GetOwner<AController>();
	if (!Controller) return nullptr;

	APawn* Pawn = Controller->GetPawn();
	if (!Pawn) return nullptr;

	return Pawn;
}

UDSoulStoneManager::UDSoulStoneManager()
{
	
}

void UDSoulStoneManager::AddSoulStone(FGameplayTag ElementType, int32 Amount)
{
	if (false == IsValidElementType(ElementType)) return;
	
	SoulStoneMap.FindOrAdd(ElementType) += Amount;

}

int32 UDSoulStoneManager::GetSoulStoneCount(FGameplayTag ElementType) const
{
	if (false == IsValidElementType(ElementType)) return -1;

	return SoulStoneMap.FindRef(ElementType);
}

bool UDSoulStoneManager::IsHaveSoulStone(FGameplayTag ElementType, int Amount) const
{
	if (GetSoulStoneCount(ElementType) >= (Amount)) return true;

	return false;
}

bool UDSoulStoneManager::UseSoulStone(FGameplayTag ElementType, int Amount)
{
	if (IsHaveSoulStone(ElementType, Amount))
	{
		SoulStoneMap.FindOrAdd(ElementType) -= Amount;
		return true;
	}
	return false;
}
