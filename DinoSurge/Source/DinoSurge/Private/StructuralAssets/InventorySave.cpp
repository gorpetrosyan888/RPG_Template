// Fill out your copyright notice in the Description page of Project Settings.


#include "StructuralAssets/InventorySave.h"
#include "Kismet/GameplayStatics.h"

TArray<FInventorySlot> UInventorySave::SaveInventory(TArray<FInventorySlot> Slots)
{
	NewSlots = Slots;

	UGameplayStatics::SaveGameToSlot(this, "InventorySlot", 0);

	return NewSlots;
}

TArray<FInventorySlot> UInventorySave::LoadInventory()
{
	NewSlots.SetNum(40);

	if (UGameplayStatics::DoesSaveGameExist("InventorySlot", 0))
	{
		UInventorySave* SaveRef = Cast<UInventorySave>
			(UGameplayStatics::LoadGameFromSlot("InventorySlot", 0));
		NewSlots = SaveRef->NewSlots;
	}
	

	return NewSlots;
}
