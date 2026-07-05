// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InventoryTypes.generated.h"

USTRUCT()
struct FInventoryItem
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	int32 count = 0;

	UPROPERTY(EditAnywhere)
	FName ItemID;

	UPROPERTY(EditAnywhere)
	UTexture2D* Icon = nullptr;
};

USTRUCT()
struct FInventorySlot
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere)
	bool bIsOccupied = false;

	UPROPERTY(EditAnywhere)
	FInventoryItem Item;

};

class DINOSURGE_API InventoryTypes
{

};
