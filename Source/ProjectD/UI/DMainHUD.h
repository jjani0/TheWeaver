// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DGASUserWidget.h"
#include "RespawnUI.h"
#include "DMainHUD.generated.h"
class UDSkillQuickSlotHUD;
class UOptionUI;
class UDBossStatusBar;
class UDPickupToastViewer;
class UDStatusBar;

/**
 * 
 */
UCLASS()
class PROJECTD_API UDMainHUD : public UDGASUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

public:
	virtual void SetAbilitySystemComponent(AActor* InOwner) override;
		
	void BindRespawnUIDelegate();

	void InitHUD();

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDPickupToastViewer> ToastViewer;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDStatusBar> PlayerStatusBar;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDBossStatusBar> BossStatusBar;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDSkillQuickSlotHUD> SkillQuickSlotHUD;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UOptionUI> OptionUI;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<URespawnUI> RespawnUI;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UUserWidget> CommandList;
	
public:
	UFUNCTION(BlueprintCallable, Category = "UI")
	void ShowToast(FName ItemID, int ItemCount);

	UFUNCTION(BlueprintCallable, Category = "UI")
	void SetBoss(AActor* InActor);

	UFUNCTION(BlueprintCallable, Category = "UI")
	void ToggleOnOptionUI();

	UFUNCTION(BlueprintCallable, Category = "UI")
	void BindToggleOnRespawnUI();
	
	UFUNCTION(BlueprintCallable, Category = "UI")
	void ToggleOnRespawnUI();

	UFUNCTION(BlueprintCallable, Category = "UI")
	void ToggleCommandList();
	
	UDSkillQuickSlotHUD* GetSkillHUD();
};
