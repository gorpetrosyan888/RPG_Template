// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy.h"
#include "EnemyHealth.h"
#include "Components/WidgetComponent.h"
#include "UI/EnemyHpBar.h"


// Sets default values
AEnemy::AEnemy()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	HealthComponent = CreateDefaultSubobject<UEnemyHealth>("HealthComponent");
	WidgetBar = CreateDefaultSubobject<UWidgetComponent>("Widget");
	WidgetBar->SetupAttachment(GetMesh());

	Tags.Add("Enemy");


	
}

// Called when the game starts or when spawned
void AEnemy::BeginPlay()
{
	Super::BeginPlay();
	

	


	UUserWidget* WidgetRef = WidgetBar->GetUserWidgetObject();

	UEnemyHpBar* MyWidget = Cast<UEnemyHpBar>(WidgetRef);

	if (MyWidget)
	{
		HealthComponent->OnHpUpdatedEnemy.AddDynamic(MyWidget, &UEnemyHpBar::ShowHpEnemy);
		
		HealthComponent->OnHpUpdatedEnemy.Broadcast(HealthComponent->hp);
		
	}

	//HealthComponent->OnDeath.AddDynamic(this, &ThisClass::DieEnemy);
	
	
}

// Called every frame
void AEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AEnemy::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

float AEnemy::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{

	HealthComponent->DecreaseHpEnemy(DamageAmount);

	return 0.0f;
}

void AEnemy::DieEnemy()
{
	GetMesh()->SetSimulatePhysics(true);


}






