// Fill out your copyright notice in the Description page of Project Settings.


#include "DGASUserWidget.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Components/ProgressBar.h"
void UDGASUserWidget::SetAbilitySystemComponent(AActor* InOwner)
{
	if (IsValid(InOwner))
	{
		ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(InOwner);
	}else
	{
		ASC = nullptr;
	}
}

UAbilitySystemComponent* UDGASUserWidget::GetAbilitySystemComponent() const
{
	return ASC;
}
