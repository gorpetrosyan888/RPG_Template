// Fill out your copyright notice in the Description page of Project Settings.


#include "InventoryComponent.h"
#include "StructuralAssets/InventorySave.h"
#include "Kismet/GameplayStatics.h"

// Sets default values for this component's properties
UInventoryComponent::UInventoryComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...

	
}


// Called when the game starts
void UInventoryComponent::BeginPlay()
{
	Super::BeginPlay();

	
	
	UInventorySave* SaveRef = Cast<UInventorySave>
		(UGameplayStatics::CreateSaveGameObject(UInventorySave::StaticClass()));

	Slots = SaveRef->LoadInventory();

	Slots.SetNum(MaxSlots);

	for (size_t i = 0; i < Slots.Num(); i++)
	{
		OnInventoryUpdated.Broadcast(i);
	}

}


// Called every frame
void UInventoryComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

bool UInventoryComponent::AddItem(FInventoryItem& Item)
{

	for (size_t i = 0; i < Slots.Num(); i++)
	{
		
		if (Slots[i].bIsOccupied && Slots[i].Item.ItemID == Item.ItemID)
		{
			Slots[i].Item.count += Item.count;

			OnInventoryUpdated.Broadcast(i);


			return true;
		}
	}
	for (size_t i = 0; i < Slots.Num(); i++)
	{
		if (!Slots[i].bIsOccupied)
		{
			Slots[i].bIsOccupied = true;
			Slots[i].Item = Item;

			OnInventoryUpdated.Broadcast(i);

			

			return true;
		}
	}
	return false;
}

bool UInventoryComponent::RemoveItem(FInventoryItem& Item)
{

	
	
	return false;
}

void UInventoryComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UInventorySave* SaveRef = Cast<UInventorySave>
		(UGameplayStatics::CreateSaveGameObject(UInventorySave::StaticClass()));
	SaveRef->SaveInventory(Slots);
}

int32 UInventoryComponent::GetEmptyInventory()
{
	int32 inventoryCount = 0;
	for(FInventorySlot Slot : Slots)
	{
		if (Slot.bIsOccupied)
		{
			
			inventoryCount++;

			
		}
	}
	return inventoryCount;
	
}


