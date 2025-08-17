// Fill out your copyright notice in the Description page of Project Settings.


#include "DPickupToastViewer.h"
#include "DPickupToast.h"
#include "Components/Image.h"
#include "Components/RichTextBlock.h"
#include "Components/VerticalBox.h"
#include "DGameInstance.h"
#include "DLogger.h"
#include "Kismet/GameplayStatics.h"

void UDPickupToastViewer::NativeConstruct()
{
	Super::NativeConstruct();
}

void UDPickupToastViewer::AddItemToast(FName ItemID, int Count)
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	UDPickupToast* ToastWidget = CreateWidget<UDPickupToast>(PC, Toast);
	if (!ToastWidget) return;

	FItemData ItemData;
	UDGameInstance* GameInstance = GetGameInstance<UDGameInstance>();
	if (GameInstance && GameInstance->GetItemData(ItemID, ItemData))
	{
		ToastWidget->ItemImage->SetBrushFromTexture(ItemData.ItemThumbNail);
		ToastWidget->ItemName->SetText(FText::FromName(ItemData.ItemName));
		ToastWidget->ItemCount->SetText(FText::FromString(FString::Printf(TEXT(" X %d"), Count)));
		
		// 혹시 모를 부모 제거
		ToastWidget->RemoveFromParent();

		// Viewer->AddChild(ToastWidget);
		Viewer->InsertChildAt(Viewer->GetChildrenCount(), ToastWidget);
		
		// 레이아웃 강제 갱신 (혹시 몰라 추가)
		Viewer->InvalidateLayoutAndVolatility();
		
		// 2초 뒤 자동 제거
		FTimerHandle TimerHandle;
		GetWorld()->GetTimerManager().SetTimer(
			TimerHandle,
			FTimerDelegate::CreateLambda([ToastWidget]()
			{
				if (ToastWidget && ToastWidget->IsValidLowLevel())
				{
					ToastWidget->FadeOutAndRemove();
				}
			}),
			2.0f, false
		);
	}
}
