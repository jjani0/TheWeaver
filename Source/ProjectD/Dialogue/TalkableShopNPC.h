// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Dialogue/TalkableNPC.h"
#include "TalkableShopNPC.generated.h"

class UShop;
/**
 * 
 */
UCLASS()
class PROJECTD_API ATalkableShopNPC : public ATalkableNPC
{
	GENERATED_BODY()

public:
	ATalkableShopNPC();

	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDataTable* ItemDataTable;
	
	void InitShopItemCountMap();
	
public:
	virtual void MultipleChoiceDialogue(int32 ID) override;

	virtual void SetDialogue(int32 ID) override;
	
	virtual void SetNextDialogue(int32 ID) override;
	
public:
	UPROPERTY()
	UShop* Shop;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UShop> ShopClass;

	TMap<FName, int32> ShopItemCountMap;
	
	void SetShopWidgetInVisible(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex);

	void AddShopToViewport();
	
public:
	int32 NodeIDShop = 999;		// NodeID for shop
	
	bool bHasOfferedGoods;
	bool bHasExplainedFateCouncil;
	bool bHasItemsForSale;

	int32 NodeIDMeetPlayer = 119;
	
	int32 NodeIDOfferGoods = 110;
	int32 NodeIDFirstOffer = 112;
	int32 NodeIDAlreadyOffered = 117;

	// fate council variables
	int32 NodeIDExplainFateCouncil = 193;
	int32 NodeIDFirstExplain = 113;
	int32 NodeIDAlreadyExplained = 113;
	// multiple choice인지, true false 관련인지가 data table에 있으면 더 좋을거같다
	// 그리고 true false인 경우 NextNode ID array에서의 index로 구분하면 더 좋을거같다
	// true이면 무조건 0, false면 1로
	
	int32 NodeIDAskShop = 195;
	int32 NodeIDNoItemLeft = 118;
	
	virtual void CheckPoints(int32 ID) override;
};
