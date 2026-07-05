// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MainUI.generated.h"

class UProgressBar;
class UHealthComponent;


UCLASS()
class DINOSURGE_API UMainUI : public UUserWidget
{
	GENERATED_BODY()
public:

	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> HpBar;

	UFUNCTION()
	void ShowHp(float value);

	UPROPERTY()
	TObjectPtr<UHealthComponent> CompRef;

	

};
