// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RespawnUI.generated.h"

class UOptionBlock;
/**
 * 
 */
UCLASS()
class PROJECTD_API URespawnUI : public UUserWidget
{
	GENERATED_BODY()

	virtual void NativeConstruct() override;

	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;
	
public:
	UPROPERTY(meta=(BindWidget), BlueprintReadWrite)
	UOptionBlock* RespawnBlock;

	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
	UOptionBlock* MainMenuBlock;

	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
	UOptionBlock* ExitBlock;
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UUserWidget> LoadingScreenClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName LobbyLevel;
	
public:
	UFUNCTION()
	void Respawn();
	
	UFUNCTION()
	void SwitchToLobby();
	
	UFUNCTION()
	void Exit();

	AActor* GetRespawnPoint(UWorld* World);
};
