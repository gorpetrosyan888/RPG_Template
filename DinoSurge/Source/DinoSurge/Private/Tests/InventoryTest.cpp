// Fill out your copyright notice in the Description page of Project Settings.


#include "Tests/InventoryTest.h"
#include "InventoryComponent.h"
#include "InventoryTypes.h"
#include "Tests/AutomationEditorCommon.h"
#include "DinoSurgeCharacter.h"
#include "Engine/World.h"

BEGIN_DEFINE_SPEC(
	FInventoryTest,
	"Game.Inventory",
	EAutomationTestFlags::EditorContext |          // Можно запускать из Editor
	EAutomationTestFlags::EngineFilter

)

UInventoryComponent* CompRef;

END_DEFINE_SPEC(FInventoryTest)

void FInventoryTest::Define()
{
	BeforeEach([this] 
		{

			CompRef = NewObject<UInventoryComponent>();
			CompRef->Slots.SetNum(40);
			
		});

	Describe("InventoryTest", [this] 
		{
			It("ShouldComponentExist", [this] 
				{
					TestNotNull("", CompRef);
				});

			It("ShouldInventoryEmpty", [this] 
				{
					const int32 Count = CompRef->GetEmptyInventory();

					TestEqual<int32>(
						TEXT("Count"),
						Count,
						int32(0));
				});

			It("Should add item to empty inventory", [this] 
				{
					FInventoryItem Item;
					Item.count = int32(1);
					Item.Icon = nullptr;
					Item.ItemID = "Test";

					bool bIsAdded = CompRef->AddItem(Item);

					//UE_LOG(LogTemp, Display, TEXT("Added = %s"), bIsAdded ? TEXT("true") : TEXT("false"));
					
					const int32 count = CompRef->GetEmptyInventory();
					//UE_LOG(LogTemp, Display, TEXT("Count = %i"), count);
					
					TestTrue("", count > 0);
				});

			It("Should add in current stack", [this] 
				{
					FInventoryItem Item;
					Item.count = int32(1);
					Item.Icon = nullptr;
					Item.ItemID = "Test";

					CompRef->AddItem(Item);
					CompRef->AddItem(Item);

					UE_LOG(LogTemp, Display, TEXT("Item count %i"), CompRef->Slots[0].Item.count);

					TestEqual("", CompRef->Slots[0].Item.count, 2);


				});

			It("Should different items be in different slots", [this]
				{
					FInventoryItem Item;
					Item.count = int32(1);
					Item.Icon = nullptr;
					Item.ItemID = "Sword";

					FInventoryItem Item2;
					Item2.count = int32(1);
					Item2.Icon = nullptr;
					Item2.ItemID = "Potion";


					CompRef->AddItem(Item);
					CompRef->AddItem(Item2);

					TestEqual("", CompRef->GetEmptyInventory(), 2);
					UE_LOG(LogTemp, Display, TEXT("Occupied slots %i"), CompRef->GetEmptyInventory());

					TestEqual("", CompRef->Slots[0].Item.ItemID, FName("Sword"));
					TestEqual("", CompRef->Slots[1].Item.ItemID, FName("Potion"));
					UE_LOG(LogTemp, Display, TEXT("Slot 1 Item ID %s"), *CompRef->Slots[0].Item.ItemID.ToString());
					UE_LOG(LogTemp, Display, TEXT("Slot 2 Item ID %s"), *CompRef->Slots[1].Item.ItemID.ToString());

				});

			It("Should not add to full inventory", [this]
				{
					for (size_t i = 0; i < 40; i++)
					{
						FInventoryItem Item;
						Item.count = int32(1);
						Item.Icon = nullptr;
						Item.ItemID = *FString::Printf(TEXT("Sword%d"), i);

						CompRef->AddItem(Item);
					}

					UE_LOG(LogTemp, Display, TEXT("%i"), CompRef->GetEmptyInventory());

					FInventoryItem Last;
					Last.count = int32(1);
					Last.Icon = nullptr;

					CompRef->AddItem(Last);

					TestFalse(TEXT("Inventory Full"), CompRef->AddItem(Last));

				});
		});
}