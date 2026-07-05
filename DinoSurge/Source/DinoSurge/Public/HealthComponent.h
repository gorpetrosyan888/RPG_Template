// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHpUpdated, float, UpdatedHp);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeath);


UENUM()
enum class E_HpState
{
	Increase,
	Decrease
};
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DINOSURGE_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UHealthComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;


	UPROPERTY(EditAnywhere)
	float hp = 100;

	FOnHpUpdated OnHpUpdated;

	FOnDeath OnDeath;

	UFUNCTION()
	float GetHp() const;

	UFUNCTION()
	void IncreaseHp(float value);

	UFUNCTION()
	void DecreaseHp(float value);

	E_HpState HpState;

	UPROPERTY(EditAnywhere)
	FString SlotName;

	
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;


	
		
};
