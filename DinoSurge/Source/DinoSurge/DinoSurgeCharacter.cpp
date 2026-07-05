// Copyright Epic Games, Inc. All Rights Reserved.

#include "DinoSurgeCharacter.h"
#include "UObject/ConstructorHelpers.h"
#include "Camera/CameraComponent.h"
#include "Components/DecalComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Materials/Material.h"
#include "Engine/World.h"



#include "Components/WidgetComponent.h"
#include "Components/SphereComponent.h"
#include "HealthComponent.h"
#include "Camera/CameraShakeBase.h"
#include "Kismet/GameplayStatics.h"
#include "AttackComponent.h"
#include "InventoryComponent.h"
#include "Blueprint/UserWidget.h"
#include "UI/InventoryWidget.h"
#include "UI/InventorySlotWidget.h"

ADinoSurgeCharacter::ADinoSurgeCharacter()
{
	// Set size for player capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	// Don't rotate character to camera direction
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 640.f, 0.f);
	GetCharacterMovement()->bConstrainToPlane = true;
	GetCharacterMovement()->bSnapToPlaneAtStart = true;

	// Create the camera boom component
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));

	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->SetUsingAbsoluteRotation(true);
	CameraBoom->TargetArmLength = 800.f;
	CameraBoom->SetRelativeRotation(FRotator(-60.f, 0.f, 0.f));
	CameraBoom->bDoCollisionTest = false;

	// Create the camera component
	TopDownCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("TopDownCamera"));

	TopDownCameraComponent->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	TopDownCameraComponent->bUsePawnControlRotation = false;

	// Activate ticking in order to update the cursor every frame.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;


	WidgetBar = CreateDefaultSubobject<UWidgetComponent>("Widget");
	WidgetBar->SetupAttachment(GetMesh());

	HealthComponent = CreateDefaultSubobject<UHealthComponent>("HealthComponent");

	AttackComponent = CreateDefaultSubobject<UAttackComponent>("Attack Component");
	AttackComponent->Attack_Collision->SetupAttachment(GetMesh(), "AttackSocket");
	AttackComponent->Attack_Collision_Tail->SetupAttachment(GetMesh(), "AttackTailSocket");

	Inventory = CreateDefaultSubobject<UInventoryComponent>("Inventory");

	Tags.Add("Player");
}

void ADinoSurgeCharacter::BeginPlay()
{
	Super::BeginPlay();

	
	

	HealthComponent->OnDeath.AddDynamic(this, &ThisClass::Die);
	HealthComponent->OnHpUpdated.AddDynamic(this, &ThisClass::HpEffect);
	
	
	
	
	
}

void ADinoSurgeCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

	// stub
}

void ADinoSurgeCharacter::Die()
{
	GetMesh()->SetSimulatePhysics(true);
}

void ADinoSurgeCharacter::HpEffect(float hp)
{
	switch (HealthComponent->HpState)
	{
	case E_HpState::Increase:
		break;
	case E_HpState::Decrease:
		UGameplayStatics::PlayWorldCameraShake(GetWorld(), CameraShakeClass,
			GetTopDownCameraComponent()->GetComponentLocation(), innerRadius, OuterRadius);
		break;
	default:
		break;
	}
	
}



bool ADinoSurgeCharacter::CanAttack()
{
	return !GetMesh()->GetAnimInstance()->IsAnyMontagePlaying();
}

void ADinoSurgeCharacter::AttackPlayer()
{
	if (CanAttack())
	{
		int32 randomIndex = rand() % MontagesAttack.Num();
		GetMesh()->GetAnimInstance()->Montage_Play(MontagesAttack[randomIndex]);
	}
}







