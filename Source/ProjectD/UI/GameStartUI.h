// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameStartUI.generated.h"

class UOptionBlock;
class UButton;
/**
 * 
 */
UCLASS()
class PROJECTD_API UGameStartUI : public UUserWidget
{
	GENERATED_BODY()

	virtual void NativeConstruct() override;

public:
	UPROPERTY(meta=(BindWidget), BlueprintReadWrite)
	UOptionBlock* StartBlock;

	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
	UOptionBlock* OptionBlock;

	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
	UOptionBlock* ExitBlock;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UUserWidget> LoadingScreenClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName NewLevel;
	
public:
	UFUNCTION()
	void SwitchLevel();

	UFUNCTION()
	void Exit();
	
};
