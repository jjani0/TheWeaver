// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystem/DSoulStoneSpawnSystem.h"
#include "UI/DUIManager.h"
#include "Engine/GameInstance.h"
#include "SkillTree/SkillData.h"
#include "Inventory/ItemData.h"
#include "DGameInstance.generated.h"


class USkillDataSubsystem;
class UDSoulStoneSpawnSystem;
class UDUIManager;
/**
 * AI가 잘 말아주는 클래스 설명
 * UDGameInstance 클래스는 프로젝트 전역에서 참조할 수 있는 커스텀 게임 인스턴스 클래스입니다.
 * 특정 서브시스템이나 매니저 객체의 전역 접근을 지원하기 위한 함수들을 포함합니다.
 */
UCLASS()
class PROJECTD_API UDGameInstance : public UGameInstance
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditdefaultsOnly, Category = "DataTables")
	TObjectPtr<UDataTable> SkillTable;

	UPROPERTY(EditdefaultsOnly, Category = "DataTables")
	TObjectPtr<UDataTable> ItemTable;

	UPROPERTY(EditAnywhere, BlueprintReadOnly) 
	TSubclassOf<UDSoulStoneSpawnSystem> SoulStoneSpawnSystemClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly) 
	TSubclassOf<UDUIManager> UIManagerClass;
	
public:
	virtual void Init() override;

	UFUNCTION(BlueprintCallable)
	bool GetSkillData(int SkillID, FSkillData& OutSkillData);

	UFUNCTION(BlueprintCallable)
	bool GetItemData(FName ItemID, FItemData& OutItemData);
	
	/** 전역 서브시스템 접근자 (편의 함수) */
	//UFUNCTION()
	//FORCEINLINE UDFloatingTextManager* GetFloatTextManager() const { return GetSubsystem<UDFloatingTextManager>(); }
	
	UFUNCTION()
	FORCEINLINE UDSoulStoneSpawnSystem* GetSoulStoneManager() const { return GetSubsystem<UDSoulStoneSpawnSystem>(); }
	
	UFUNCTION()
	FORCEINLINE UDUIManager* GetUIManager() const {return GetSubsystem<UDUIManager>(); }
	
	UPROPERTY(EditDefaultsOnly, Category = "Debug")
	bool bDebugDrawCollision = false;
	UPROPERTY(EditDefaultsOnly, Category = "Debug")
	bool bDebugGAS = false;
	UPROPERTY(EditDefaultsOnly, Category = "Debug")
	bool bHideUI = false;
	UPROPERTY(EditDefaultsOnly, Category = "Debug")
	bool bCinematic = false;

	void SetLoadingScreen(UUserWidget* NewWidget);
	void RemoveLoadingScreen(UUserWidget* NewWidget);

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FName MainMenuLevel;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FName MainGameLevel;
	
	UPROPERTY()
	UUserWidget* LoadingScreen;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UUserWidget> LoadingScreenClass;
	
	void SwitchToMainMenu();

	void SwitchToMainGame();
};
