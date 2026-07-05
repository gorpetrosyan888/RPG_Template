// Fill out your copyright notice in the Description page of Project Settings.


#include "StructuralAssets/PlayerStats.h"
#include "Kismet/GameplayStatics.h"


float UPlayerStats::SaveHp(float value, FString SlotName)
{
	newHp = value;
	
	UGameplayStatics::SaveGameToSlot(this, SlotName, 0);

	
	return newHp;
}

float UPlayerStats::LoadHp(FString SlotName)
{
	if (UGameplayStatics::DoesSaveGameExist(SlotName, 0))
	{
		UPlayerStats* SaveRef = Cast<UPlayerStats>
			(UGameplayStatics::LoadGameFromSlot(SlotName, 0));
		newHp = SaveRef->newHp;
	}
	return newHp;
}

float UPlayerStats::SaveHpEnemy(float value)
{

	EnemyHp = value;

	UGameplayStatics::SaveGameToSlot(this, "EnemyHpSlot", 0);

	return EnemyHp;
}

float UPlayerStats::LoadHpEnemy()
{
	if (UGameplayStatics::DoesSaveGameExist("EnemyHpSlot", 0))
	{
		UPlayerStats* SaveRef = Cast<UPlayerStats>
			(UGameplayStatics::LoadGameFromSlot("EnemyHpSlot", 0));
		EnemyHp = SaveRef->EnemyHp;
	}
	return EnemyHp;
}
