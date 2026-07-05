// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/InventorySlotWidget.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

void UInventorySlotWidget::NativeConstruct()
{

	Super::NativeConstruct();

}

void UInventorySlotWidget::SetSlotWidget(FInventorySlot& Slott)
{
	
	if (Slott.bIsOccupied)
	{
		Icon->SetBrushFromTexture(Slott.Item.Icon);
		TextCount->SetText(FText::AsNumber(Slott.Item.count));
	}
	else
	{
		Icon->SetBrushFromTexture(nullptr);
		TextCount->SetText(FText::GetEmpty());
	}
	
	
}
