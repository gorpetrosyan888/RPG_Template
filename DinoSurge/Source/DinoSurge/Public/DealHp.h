// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "OOP/OverlapBase.h"
#include "DealHp.generated.h"

UENUM()
enum class E_DealHp
{
	Increase,
	Decrease
};
UCLASS()
class DINOSURGE_API ADealHp : public AOverlapBase
{
	GENERATED_BODY()
public:


	virtual void OnEnter(AActor* OtherActor) override;


	UPROPERTY(EditAnywhere)
	float value = 0;

	UPROPERTY(EditAnywhere)
	E_DealHp EnumDeal = E_DealHp::Increase;


	
};
