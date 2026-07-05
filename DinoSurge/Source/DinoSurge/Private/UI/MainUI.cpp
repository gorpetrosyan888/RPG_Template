// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/MainUI.h"
#include "DinoSurgeCharacter.h"
#include "Components/ProgressBar.h"
#include "HealthComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Components/WidgetComponent.h"

void UMainUI::NativeConstruct()
{
	Super::NativeConstruct();
	
	ADinoSurgeCharacter* CharRef = Cast<ADinoSurgeCharacter>
		(GetWorld()->GetFirstPlayerController()->GetPawn());

	CharRef->HealthComponent->OnHpUpdated.AddDynamic(this, &ThisClass::ShowHp);
	CharRef->HealthComponent->OnHpUpdated.Broadcast(CharRef->HealthComponent->hp);
}

void UMainUI::ShowHp(float value)
{
	HpBar->SetPercent(value / 100);
}
