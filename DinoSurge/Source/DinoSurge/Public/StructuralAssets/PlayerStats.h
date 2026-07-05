// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "PlayerStats.generated.h"

/**
 * 
 */
UCLASS()
class DINOSURGE_API UPlayerStats : public USaveGame
{
	GENERATED_BODY()
public:

	UFUNCTION()
	float SaveHp(float value, FString SlotName);

	

	UFUNCTION()
	float LoadHp(FString SlotName);

	UPROPERTY()
	float newHp = 100;


	UPROPERTY()
	float EnemyHp = 100;

	UFUNCTION()
	float SaveHpEnemy(float value);

	UFUNCTION()
	float LoadHpEnemy();

	

	
};
