// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyHealth.h"
#include "Kismet/GameplayStatics.h"
#include "StructuralAssets/PlayerStats.h"

// Sets default values for this component's properties
UEnemyHealth::UEnemyHealth()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UEnemyHealth::BeginPlay()
{
	Super::BeginPlay();

	// ...
	UPlayerStats* SaveRef = Cast<UPlayerStats>
		(UGameplayStatics::CreateSaveGameObject(UPlayerStats::StaticClass()));

	hp = SaveRef->LoadHpEnemy();
}


// Called every frame
void UEnemyHealth::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UEnemyHealth::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UPlayerStats* SaveRef = Cast<UPlayerStats>
		(UGameplayStatics::CreateSaveGameObject(UPlayerStats::StaticClass()));
	SaveRef->SaveHpEnemy(hp);
}

void UEnemyHealth::DecreaseHpEnemy(float value)
{
	hp -= value;
	OnHpUpdatedEnemy.Broadcast(hp);
}



