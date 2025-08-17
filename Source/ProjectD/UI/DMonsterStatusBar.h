// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DGASUserWidget.h"
#include "DMonsterStatusBar.generated.h"

struct FOnAttributeChangeData;

/**
 * 몬스터의 HP 상태를 표시하는 전용 위젯
 */
UCLASS()
class PROJECTD_API UDMonsterStatusBar : public UDGASUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	float MaxDrawDistance = 1500.0f;

	//~ Begin UDGASUserWidget Interface
	UFUNCTION(BlueprintCallable, Category = "GAS UI")
	virtual void SetAbilitySystemComponent(AActor* InOwner) override;
	//~ End UDGASUserWidget Interface
	
protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UProgressBar> HealthBar;
	
	UPROPERTY()
	TObjectPtr<AActor> OwningActor;

	//~ Begin UUserWidget Interface
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	//~ End UUserWidget Interface
	
	void OnHealthChanged(const FOnAttributeChangeData& ChangeData);
	void OnMaxHealthChanged(const FOnAttributeChangeData& ChangeData);
	void UpdateHealthBar();

private:
	UPROPERTY()
	float Health = 0.f;

	UPROPERTY()
	float MaxHealth = 0.f;
};

