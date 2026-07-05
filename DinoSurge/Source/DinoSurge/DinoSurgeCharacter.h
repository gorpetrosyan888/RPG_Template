// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "DinoSurgeCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UWidgetComponent;
class UHealthComponent;
class UAttackComponent;
class UCameraShakeBase;
class USphereComponent;
class UAnimMontage;
class UInventoryComponent;
class UInventoryWidget;
class UInventorySlotWidget;
class UTexture2D;

/**
 *  A controllable top-down perspective character
 */
UCLASS(abstract)
class ADinoSurgeCharacter : public ACharacter
{
	GENERATED_BODY()

private:

	/** Top down camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCameraComponent> TopDownCameraComponent;

	/** Camera boom positioning the camera above the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USpringArmComponent> CameraBoom;

public:

	/** Constructor */
	ADinoSurgeCharacter();

	/** Initialization */
	virtual void BeginPlay() override;

	/** Update */
	virtual void Tick(float DeltaSeconds) override;

	/** Returns the camera component **/
	UCameraComponent* GetTopDownCameraComponent() const { return TopDownCameraComponent.Get(); }

	/** Returns the Camera Boom component **/
	USpringArmComponent* GetCameraBoom() const { return CameraBoom.Get(); }


	UPROPERTY(EditAnywhere)
	TObjectPtr<UWidgetComponent> WidgetBar;

	UFUNCTION()
	void Die();

	UPROPERTY(EditAnywhere)
	TObjectPtr<UHealthComponent> HealthComponent;


	UFUNCTION()
	void HpEffect(float hp);

	UPROPERTY(EditAnywhere)
	TSubclassOf<class UCameraShakeBase> CameraShakeClass;

	UPROPERTY(EditAnywhere)
	float innerRadius = 0;

	UPROPERTY(EditAnywhere)
	float OuterRadius = 50;

	



	UFUNCTION()
	bool CanAttack();

	UPROPERTY(EditAnywhere)
	TArray<UAnimMontage*> MontagesAttack;

	UFUNCTION()
	void AttackPlayer();



	UPROPERTY(EditAnywhere)
	TObjectPtr<UAttackComponent> AttackComponent;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UInventoryComponent> Inventory;

};

