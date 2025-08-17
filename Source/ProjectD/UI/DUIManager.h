// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "DMainHUD.h"
#include "DUIManager.generated.h"

/**
 * 
 */
UCLASS(Blueprintable)
class PROJECTD_API UDUIManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()

protected:
	//UPROPERTY(EditDefaultsOnly, Category = "UI")
	//TSubclassOf<UDMainHUD> MainHUDClass;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TObjectPtr<UDMainHUD> MainHUD;
	
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
	
public:
	void Initialize(UWorld* World);
	
	UFUNCTION(BlueprintCallable, Category = "UI")
	void ShowToast(FName ItemID, int ItemCount);

	UFUNCTION(BlueprintCallable)
	void SetVisibleMainHUD(bool Visible);

	UFUNCTION(BlueprintCallable)
	void SetBoss(AActor* Boss);
	
	void SetAbilitySystemComponent(AActor* InOwner);

	UFUNCTION(BlueprintCallable, Category = "UI")
	UDMainHUD* GetMainHUD() { return MainHUD; }

	void BindRespawnUIDelegate();
};
