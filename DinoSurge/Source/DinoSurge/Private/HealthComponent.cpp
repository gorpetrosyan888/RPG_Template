// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthComponent.h"
#include "Kismet/GameplayStatics.h"
#include "StructuralAssets/PlayerStats.h"

// Sets default values for this component's properties
UHealthComponent::UHealthComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	UPlayerStats* SaveRef = Cast<UPlayerStats>
		(UGameplayStatics::CreateSaveGameObject(UPlayerStats::StaticClass()));
	//hp = SaveRef->LoadHp(SlotName);
	
	
}


// Called every frame
void UHealthComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

float UHealthComponent::GetHp() const
{
	return hp;
}

void UHealthComponent::IncreaseHp(float value)
{
	HpState = E_HpState::Increase;
	hp += value;
	hp = FMath::Clamp(hp, 0, 100);

	OnHpUpdated.Broadcast(hp);

	
}

void UHealthComponent::DecreaseHp(float value)
{
	HpState = E_HpState::Decrease;
	hp -= value;
	hp = FMath::Clamp(hp, 0, 100);
	OnHpUpdated.Broadcast(hp);

	if (hp <= 0)
	{
		OnDeath.Broadcast();
	}
	


}

void UHealthComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UPlayerStats* SaveRef = Cast<UPlayerStats>
		(UGameplayStatics::CreateSaveGameObject(UPlayerStats::StaticClass()));
	SaveRef->SaveHp(hp, SlotName);
}









