// Copyright Epic Games, Inc. All Rights Reserved.

#include "DinoSurgePlayerController.h"
#include "GameFramework/Pawn.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"
#include "NiagaraSystem.h"
#include "NiagaraFunctionLibrary.h"
#include "DinoSurgeCharacter.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "Navigation/PathFollowingComponent.h"
#include "InputActionValue.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "DinoSurge.h"
#include "Kismet/KismetMathLibrary.h"
#include "DinoSurgeCharacter.h"
#include "UI/InventoryWidget.h"

ADinoSurgePlayerController::ADinoSurgePlayerController()
{
	bIsTouch = false;
	bMoveToMouseCursor = false;

	// create the path following comp
	PathFollowingComponent = CreateDefaultSubobject<UPathFollowingComponent>(TEXT("Path Following Component"));

	// configure the controller
	bShowMouseCursor = true;
	DefaultMouseCursor = EMouseCursor::Default;
	CachedDestination = FVector::ZeroVector;
	FollowTime = 0.f;
}

void ADinoSurgePlayerController::SetupInputComponent()
{
	// set up gameplay key bindings
	Super::SetupInputComponent();

	// Only set up input on local player controllers
	if (IsLocalPlayerController())
	{
		// Add Input Mapping Context
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}

		// Set up action bindings
		if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
		{
			// Setup mouse input events
			EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Started, this, &ADinoSurgePlayerController::OnInputStarted);
			EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Triggered, this, &ADinoSurgePlayerController::OnSetDestinationTriggered);
			EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Completed, this, &ADinoSurgePlayerController::OnSetDestinationReleased);
			EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Canceled, this, &ADinoSurgePlayerController::OnSetDestinationReleased);
			EnhancedInputComponent->BindAction(InventoryAction, ETriggerEvent::Started, this, &ADinoSurgePlayerController::InventoryLook);
			EnhancedInputComponent->BindAction(InventoryAction, ETriggerEvent::Completed, this, &ADinoSurgePlayerController::InventoryDisable);
			
		}
		else
		{
			UE_LOG(LogDinoSurge, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
		}
	}
}

void ADinoSurgePlayerController::OnInputStarted()
{
	StopMovement();

	// Update the move destination to wherever the cursor is pointing at
	UpdateCachedDestination();
}

void ADinoSurgePlayerController::OnSetDestinationTriggered()
{
	FHitResult HitResult;
	GetHitResultUnderCursorByChannel(UEngineTypes::ConvertToTraceType(ECollisionChannel::ECC_Visibility), true, HitResult);

	if (HitResult.GetActor()->ActorHasTag("Enemy"))
	{
		
		int32 Distance = FVector::Dist(GetPawn()->GetActorLocation(), HitResult.GetActor()->GetActorLocation());
		
		if (Distance >= DistanceForEnemy)
		{
			// We flag that the input is being pressed
			FollowTime += GetWorld()->GetDeltaSeconds();

			// Update the move destination to wherever the enemy is pointing at
			UpdateCachedDestination();

			// Move towards enemy
			APawn* ControlledPawn = GetPawn();
			if (ControlledPawn != nullptr)
			{
				
				FVector EnemyDirection = HitResult.GetActor()->GetActorLocation();
				ControlledPawn->AddMovementInput(EnemyDirection, 1.0, false);
			}
		}
		else
		{
			//Attack
			ADinoSurgeCharacter* CharRef =
				Cast<ADinoSurgeCharacter>(GetPawn());
			CharRef->AttackPlayer();
		}
	}
	else
	{
		// We flag that the input is being pressed
		FollowTime += GetWorld()->GetDeltaSeconds();
	
		// Update the move destination to wherever the cursor is pointing at
		UpdateCachedDestination();
	
		// Move towards mouse pointer or touch
		APawn* ControlledPawn = GetPawn();
		if (ControlledPawn != nullptr)
		{
			FVector WorldDirection = (CachedDestination - ControlledPawn->GetActorLocation()).GetSafeNormal();
			ControlledPawn->AddMovementInput(WorldDirection, 1.0, false);
		}
	}
}

void ADinoSurgePlayerController::OnSetDestinationReleased()
{
	// If it was a short press
	if (FollowTime <= ShortPressThreshold)
	{
		// We move there and spawn some particles
		UAIBlueprintHelperLibrary::SimpleMoveToLocation(this, CachedDestination);
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, FXCursor, CachedDestination, FRotator::ZeroRotator, FVector(1.f, 1.f, 1.f), true, true, ENCPoolMethod::None, true);
	}

	FollowTime = 0.f;
}

// Triggered every frame when the input is held down
void ADinoSurgePlayerController::OnTouchTriggered()
{
	bIsTouch = true;
	OnSetDestinationTriggered();
}

void ADinoSurgePlayerController::OnTouchReleased()
{
	bIsTouch = false;
	OnSetDestinationReleased();
}

void ADinoSurgePlayerController::UpdateCachedDestination()
{
	// We look for the location in the world where the player has pressed the input
	FHitResult Hit;
	bool bHitSuccessful = false;
	if (bIsTouch)
	{
		bHitSuccessful = GetHitResultUnderFinger(ETouchIndex::Touch1, ECollisionChannel::ECC_Visibility, true, Hit);
	}
	else
	{
		bHitSuccessful = GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, true, Hit);
	}

	// If we hit a surface, cache the location
	if (bHitSuccessful)
	{
		CachedDestination = Hit.Location;
	}
}

void ADinoSurgePlayerController::MoveToDirection(FVector direction)
{
	// We flag that the input is being pressed
	FollowTime += GetWorld()->GetDeltaSeconds();

	// Update the move destination to wherever the enemy is pointing at
	UpdateCachedDestination();

	// Move towards enemy
	APawn* ControlledPawn = GetPawn();
	if (ControlledPawn != nullptr)
	{
		ControlledPawn->AddMovementInput(direction, 1.0, false);
	}
}

void ADinoSurgePlayerController::InventoryLook()
{

	if (InventoryWidget)
	{
		InventoryWidgetInstance = CreateWidget<UInventoryWidget>(GetWorld(), InventoryWidget);
		InventoryWidgetInstance->AddToViewport();
	}
}

void ADinoSurgePlayerController::InventoryDisable()
{
	if (InventoryWidget && InventoryWidgetInstance)
	{
		InventoryWidgetInstance->RemoveFromParent();
	}
}
