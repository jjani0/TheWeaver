// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DGASUserWidget.h"
#include "GameplayEffectTypes.h"
#include "Components/ProgressBar.h"
#include "DStatusBar.generated.h"

UCLASS()
class PROJECTD_API UDStatusBar : public UDGASUserWidget
{
    GENERATED_BODY()

public:
    UPROPERTY()
    bool HealthChanged = false;

    UPROPERTY()
    bool StaminaChanged = false;

    // 현재 체력/스태미나 값
    UPROPERTY()
    float Health = 0.0f;

    UPROPERTY()
    float MaxHealth = 0.1f;

    UPROPERTY()
    float Stamina = 0.0f;

    UPROPERTY()
    float MaxStamina = 0.1f;

    UPROPERTY()
    TObjectPtr<AActor> OwningActor;
    
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UProgressBar> HealthBar;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FLinearColor HealthColor = FLinearColor::Red;
    
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UProgressBar> StaminaBar;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FLinearColor StaminaColor = FLinearColor::Blue;

protected:
    virtual void OnHealthChanged(const FOnAttributeChangeData& ChangeData);
    virtual void OnMaxHealthChanged(const FOnAttributeChangeData& ChangeData);
    virtual void OnStaminaChanged(const FOnAttributeChangeData& ChangeData);
    virtual void OnMaxStaminaChanged(const FOnAttributeChangeData& ChangeData);
    void UpdateHealthBar();
    void UpdateStaminaBar();
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

public:
    virtual void SetAbilitySystemComponent(AActor* InOwner) override;

};