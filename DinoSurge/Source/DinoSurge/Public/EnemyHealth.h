// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EnemyHealth.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHpUpdatedEnemy, float, UpdatedHp);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DINOSURGE_API UEnemyHealth : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UEnemyHealth();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(EditAnywhere)
	float hp = 100;


	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	FOnHpUpdatedEnemy OnHpUpdatedEnemy;

	UFUNCTION()
	void DecreaseHpEnemy(float value);
};
