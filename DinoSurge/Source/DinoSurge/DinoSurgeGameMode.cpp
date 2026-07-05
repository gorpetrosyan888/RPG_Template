// Copyright Epic Games, Inc. All Rights Reserved.

#include "DinoSurgeGameMode.h"
#include "StructuralAssets/UnneededActors.h"
#include "StructuralAssets/PlayerStats.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "EnemyHealthComponent.h"
#include "Enemy.h"

ADinoSurgeGameMode::ADinoSurgeGameMode()
{
	// stub
}

void ADinoSurgeGameMode::BeginPlay()
{
	Super::BeginPlay();

	UUnneededActors* SaveRef = Cast<UUnneededActors>
		(UGameplayStatics::LoadGameFromSlot("UnneededSlot", 0));
	
	


	if (SaveRef)
	{
		for (AActor* Actor : TActorRange<AActor>(GetWorld()))
		{
			if (SaveRef->GuidArrays.Contains(Actor->GetActorGuid()))
			{
				Actor->Destroy();
			}
		}
	}


	

}





