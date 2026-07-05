// Fill out your copyright notice in the Description page of Project Settings.


#include "DealHp.h"
#include "DinoSurgeCharacter.h"
#include "HealthComponent.h"


void ADealHp::OnEnter(AActor* OtherActor)
{

	

	switch (EnumDeal)
	{
	case E_DealHp::Increase:
		Cast<ADinoSurgeCharacter>(GetWorld()->GetFirstPlayerController()->GetPawn())->HealthComponent->IncreaseHp(value);
		break;
	case E_DealHp::Decrease:
		
		Cast<ADinoSurgeCharacter>(GetWorld()->GetFirstPlayerController()->GetPawn())->HealthComponent->DecreaseHp(value);
		break;
	default:
		break;
	}
}
