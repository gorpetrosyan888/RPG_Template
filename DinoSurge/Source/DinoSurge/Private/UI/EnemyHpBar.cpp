// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/EnemyHpBar.h"
#include "Components/ProgressBar.h"

void UEnemyHpBar::NativeConstruct()
{
	Super::NativeConstruct();

	
}

void UEnemyHpBar::ShowHpEnemy(float value)
{
	HpBar->SetPercent(value / 100);
	//UE_LOG(LogTemp, Warning, TEXT("ShowHpEnemy %f"), value);

}
