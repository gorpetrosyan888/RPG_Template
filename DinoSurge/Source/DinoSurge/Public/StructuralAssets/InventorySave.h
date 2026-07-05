// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "InventoryTypes.h"
#include "InventorySave.generated.h"

/**
 * 
 */
UCLASS()
class DINOSURGE_API UInventorySave : public USaveGame
{
	GENERATED_BODY()
public:

	UFUNCTION()
	TArray<FInventorySlot> SaveInventory(TArray<FInventorySlot> Slots);

	UFUNCTION()
	TArray<FInventorySlot> LoadInventory();

	UPROPERTY()
	TArray<FInventorySlot> NewSlots;


};
