// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DialogueData.generated.h"

USTRUCT(BlueprintType)
struct FDialogueData: public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 NodeID;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 NPC_ID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText NPC_EngName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText NPC_KorName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText EngText;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText KorText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<int32> NextNodeID;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<int32> PrevNodeID;
	
	FDialogueData()
	:
	NodeID(-1),
	NPC_ID(-1),
	NPC_EngName(FText::GetEmpty()),
	NPC_KorName(FText::GetEmpty()),
	EngText(FText::GetEmpty()),
	KorText(FText::GetEmpty()),
	NextNodeID(TArray<int32>()),
	PrevNodeID(TArray<int32>())
	{}
};
