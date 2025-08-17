// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/DragWidget.h"
#include "Components/Image.h"

void UDragWidget::SetImage(UTexture2D* Image)
{
	DragImage->SetBrushFromTexture(Image, true);
}
