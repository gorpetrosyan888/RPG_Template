// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InventoryWidget.generated.h"

class UInventoryComponent;
class UUniformGridPanel;
class UInventorySlotWidget;
UCLASS()
class DINOSURGE_API UInventoryWidget : public UUserWidget
{
	GENERATED_BODY()
public:

	virtual void NativeConstruct() override;

	UPROPERTY()
	TObjectPtr<UInventoryComponent> InventoryComp;

	UFUNCTION()
	void RefreshInventory(int32 slotindex);

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UUniformGridPanel> GridPanel;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UInventorySlotWidget> SlotWidgetClass;

	UPROPERTY()
	TArray<UInventorySlotWidget*> SlotWidgets;
};
