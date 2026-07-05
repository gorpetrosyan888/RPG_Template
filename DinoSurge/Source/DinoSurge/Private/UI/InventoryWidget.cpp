// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/InventoryWidget.h"

#include "InventoryComponent.h"
#include "Components/UniformGridPanel.h"
#include "UI/InventorySlotWidget.h"
#include "DinoSurgeCharacter.h"

void UInventoryWidget::NativeConstruct()
{
	Super::NativeConstruct();

	//ACharacter* CharRef = GetOwningPlayerPawn<ACharacter>();

	ADinoSurgeCharacter* CharRef = Cast<ADinoSurgeCharacter>
		(GetWorld()->GetFirstPlayerController()->GetPawn());


	

	if (CharRef)
	{
		InventoryComp = CharRef->Inventory;

		if (InventoryComp)
		{
			InventoryComp->OnInventoryUpdated.AddDynamic(this, &ThisClass::RefreshInventory);
			
		}
	}

	for (size_t i = 0; i < 40; i++)
	{
		auto Slott = CreateWidget<UInventorySlotWidget>(GetWorld(), SlotWidgetClass);

		SlotWidgets.Add(Slott);

		GridPanel->AddChildToUniformGrid(Slott, i / 10, i % 10);

		
	}
	for (int32 i = 0; i < InventoryComp->Slots.Num(); i++)
	{
		SlotWidgets[i]->SetSlotWidget(InventoryComp->Slots[i]);
	}
}

void UInventoryWidget::RefreshInventory(int32 slotindex)
{
	SlotWidgets[slotindex]->SetSlotWidget(InventoryComp->Slots[slotindex]);
}
