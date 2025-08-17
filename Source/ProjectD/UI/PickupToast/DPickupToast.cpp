// Fill out your copyright notice in the Description page of Project Settings.


#include "DPickupToast.h"
#include "UObject/WeakObjectPtrTemplates.h"
#include "CoreMinimal.h"
#include "Blueprint/WidgetBlueprintLibrary.h"

void UDPickupToast::OnFadeOutFinished()
{
	RemoveFromParent();
}

void UDPickupToast::FadeOutAndRemove()
{
	if (FadeOutAnim)
	{
		FadeOutFinished.Clear();
		FadeOutFinished.BindDynamic(this, &UDPickupToast::OnFadeOutFinished);
	    BindToAnimationFinished(FadeOutAnim, FadeOutFinished);

		PlayAnimation(FadeOutAnim);
	}
}