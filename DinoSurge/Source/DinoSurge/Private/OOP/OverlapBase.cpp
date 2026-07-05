// Fill out your copyright notice in the Description page of Project Settings.


#include "OOP/OverlapBase.h"
#include "Components/SphereComponent.h"
// Sets default values
AOverlapBase::AOverlapBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	Sphere = CreateDefaultSubobject<USphereComponent>("Sphere");
	RootComponent = Sphere;
}

// Called when the game starts or when spawned
void AOverlapBase::BeginPlay()
{
	Super::BeginPlay();
	Sphere->OnComponentBeginOverlap.AddDynamic(this, &ThisClass::Overlap);
}

// Called every frame
void AOverlapBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AOverlapBase::Overlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor->ActorHasTag("Player"))
	{
		OnEnter(OtherActor);

	}
}

void AOverlapBase::EndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor->ActorHasTag("Player"))
	{
		OnOut(OtherActor);

	}
}

void AOverlapBase::OnEnter(AActor* OtherActor)
{

}

void AOverlapBase::OnOut(AActor* OtherActor)
{

}

