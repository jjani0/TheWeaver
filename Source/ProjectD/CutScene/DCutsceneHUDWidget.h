// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DCutsceneHUDWidget.generated.h"

/**
 * 
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCutsceneSimple);

UCLASS()
class PROJECTD_API UDCutsceneHUDWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintAssignable, Category="Cutscene|Events")
	FOnCutsceneSimple OnFadeOutFinished;

	UPROPERTY(BlueprintAssignable, Category="Cutscene|Events")
	FOnCutsceneSimple OnFadeInFinished;

	UPROPERTY(BlueprintAssignable, Category="Cutscene|Events")
	FOnCutsceneSimple OnLetterboxOut;

	UFUNCTION(BlueprintCallable,BlueprintImplementableEvent, Category="Cutscene|Skip")
	void ShowSkipInfo();

	UFUNCTION(BlueprintCallable,BlueprintImplementableEvent, Category="Cutscene|Skip")
	void HideSkipInfo();
	
	UFUNCTION(BlueprintImplementableEvent, Category="Cutscene|Skip")
	void ShowSkipRing();

	UFUNCTION(BlueprintImplementableEvent, Category="Cutscene|Skip")
	void SetSkipProgress(float Percent);

	UFUNCTION(BlueprintImplementableEvent, Category="Cutscene|Fade")
	void PlayFadeOut();

	UFUNCTION(BlueprintImplementableEvent, Category="Cutscene|Fade")
	void PlayFadeIn();

	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent, Category="Cutscene|LetterBox")
	void LetterboxIn();

	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent, Category="Cutscene|LetterBox")
	void LetterboxOut();
protected:
	virtual void NativeConstruct() override;

	// UMG 애니메이션 바인딩 (WBP에서 이름을 이 변수명과 동일하게)
	UPROPERTY(meta=(BindWidgetAnim), BlueprintReadWrite,Transient)
	UWidgetAnimation* Anim_FadeOut = nullptr;

	UPROPERTY(meta=(BindWidgetAnim),BlueprintReadWrite, Transient)
	UWidgetAnimation* Anim_FadeIn  = nullptr;

	UPROPERTY(meta=(BindWidgetAnim),BlueprintReadWrite, Transient)
	UWidgetAnimation* Anim_LetterboxOut  = nullptr;

	// 콜백은 UFUNCTION이어야 BindDynamic 가능
	UFUNCTION() void HandleFadeOutAnimFinished();                // (시그니처 ①)
	// 또는 버전에 따라 ↓ 시그니처가 필요할 수 있음
	//UFUNCTION() void HandleFadeOutAnimFinished_Anim(UWidgetAnimation* Animation); // (시그니처 ②)

	UFUNCTION() void HandleFadeInAnimFinished();
	//UFUNCTION() void HandleFadeInAnimFinished_Anim(UWidgetAnimation* Animation);

	UFUNCTION() void HandleLetterboxOutAnimFinished();
	
};
