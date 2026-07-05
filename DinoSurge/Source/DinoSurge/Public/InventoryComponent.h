// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventoryTypes.h"
#include "InventoryComponent.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInventoryUpdated,
	int32, SlotIndex);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DINOSURGE_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UInventoryComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(EditAnywhere)
	int32 MaxSlots = 40;

	UPROPERTY()
	TArray<FInventorySlot> Slots;

	UFUNCTION()
	bool AddItem(FInventoryItem& Item);

	UFUNCTION()
	bool RemoveItem(FInventoryItem& Item);

	UPROPERTY(BlueprintAssignable)
	FOnInventoryUpdated OnInventoryUpdated;


	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;


	UFUNCTION()
	int32 GetEmptyInventory();
};
