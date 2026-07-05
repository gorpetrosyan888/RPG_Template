// Fill out your copyright notice in the Description page of Project Settings.


#include "AttackComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Components/SphereComponent.h"
#include "DinoSurgeCharacter.h"
// Sets default values for this component's properties
UAttackComponent::UAttackComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	

	Attack_Collision = CreateDefaultSubobject<USphereComponent>("AttackCollision");
	Attack_Collision_Tail = CreateDefaultSubobject<USphereComponent>("AttackCollisionTail");
	ADinoSurgeCharacter* CharRef = Cast<ADinoSurgeCharacter>(GetOwner());
	/*Attack_Collision->SetupAttachment(CharRef->GetMesh(), "AttackSocket");
	Attack_Collision_Tail->SetupAttachment(CharRef->GetMesh(), "AttackTailSocket");*/
}


// Called when the game starts
void UAttackComponent::BeginPlay()
{
	Super::BeginPlay();

	Attack_Collision->OnComponentBeginOverlap.AddDynamic(this, &ThisClass::OverlapAttackCollision);
	Attack_Collision_Tail->OnComponentBeginOverlap.AddDynamic(this, &ThisClass::OverlapAttackCollision);
	
}


// Called every frame
void UAttackComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UAttackComponent::OverlapAttackCollision(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	UGameplayStatics::ApplyDamage(OtherActor, damagePlayer, GetOwner()->GetInstigatorController(), GetOwner(), nullptr);
}

void UAttackComponent::ChangeCollisionState(int32 num, ECollisionEnabled::Type type)
{
	switch (num)
	{
	case 1:
		Attack_Collision->SetCollisionEnabled(type);
		break;
	case 2:
		Attack_Collision_Tail->SetCollisionEnabled(type);
	default:
		break;
	}
}

