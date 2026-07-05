// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "OOP/OverlapBase.h"
#include "InventoryTypes.h"
#include "ItemBase.generated.h"

/**
 * 
 */
UCLASS()
class DINOSURGE_API AItemBase : public AOverlapBase
{
	GENERATED_BODY()
public:

	AItemBase();

	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere)
	FInventoryItem ItemInfo;

	

	UFUNCTION()
	void OnClickItemBase(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed);

	UPROPERTY()
	bool bCanTake = false;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> Mesh;

};
