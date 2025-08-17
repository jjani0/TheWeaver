// Fill out your copyright notice in the Description page of Project Settings.


#include "CutScene/DCutsceneHUDWidget.h"
#include "Delegates/Delegate.h"

void UDCutsceneHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (Anim_FadeOut)
	{
		FWidgetAnimationDynamicEvent EndEvt;
		// 엔진 버전에 따라 콜백 시그니처 선택
		EndEvt.BindDynamic(this, &UDCutsceneHUDWidget::HandleFadeOutAnimFinished);                // ①
		// EndEvt.BindDynamic(this, &UCutsceneHUDWidget::HandleFadeOutAnimFinished_Anim);       // ②

		BindToAnimationFinished(Anim_FadeOut, EndEvt);
	}

	if (Anim_FadeIn)
	{
		FWidgetAnimationDynamicEvent EndEvt;
		EndEvt.BindDynamic(this, &UDCutsceneHUDWidget::HandleFadeInAnimFinished);                // ①
		// EndEvt.BindDynamic(this, &UCutsceneHUDWidget::HandleFadeInAnimFinished_Anim);        // ②

		BindToAnimationFinished(Anim_FadeIn, EndEvt);
	}

	if (Anim_LetterboxOut)
	{
		FWidgetAnimationDynamicEvent EndEvt;
		EndEvt.BindDynamic(this, &UDCutsceneHUDWidget::HandleLetterboxOutAnimFinished);                // ①
		// EndEvt.BindDynamic(this, &UCutsceneHUDWidget::HandleFadeInAnimFinished_Anim);        // ②

		BindToAnimationFinished(Anim_LetterboxOut, EndEvt);
	}
}

void UDCutsceneHUDWidget::HandleFadeOutAnimFinished()
{
	OnFadeOutFinished.Broadcast();
}

void UDCutsceneHUDWidget::HandleFadeInAnimFinished()
{
	OnFadeInFinished.Broadcast();
}

void UDCutsceneHUDWidget::HandleLetterboxOutAnimFinished()
{
	OnLetterboxOut.Broadcast();
}
