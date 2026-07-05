// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "EnemyHpBar.generated.h"

class UProgressBar;
class UHealthComponent;
class AEnemy;
UCLASS()
class DINOSURGE_API UEnemyHpBar : public UUserWidget
{
	GENERATED_BODY()
public:

	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> HpBar;

	

	UFUNCTION()
	void ShowHpEnemy(float value);
};
