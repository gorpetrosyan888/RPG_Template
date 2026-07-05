// Fill out your copyright notice in the Description page of Project Settings.


#include "OOP/ItemBase.h"
#include "DinoSurgePlayerController.h"
#include "InventoryComponent.h"
#include "DinoSurgeCharacter.h"
#include "StructuralAssets/UnneededActors.h"
#include "Kismet/GameplayStatics.h"

AItemBase::AItemBase()
{
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	Mesh->SetupAttachment(GetRootComponent());

	Tags.Add("Item");
}

void AItemBase::BeginPlay()
{
	Super::BeginPlay();

	Mesh->OnClicked.AddDynamic(this, &ThisClass::OnClickItemBase);

	
}


void AItemBase::OnClickItemBase(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed)
{
	FHitResult HitResult;

	bool bHitSuccessful = false;

	GetWorld()->GetFirstPlayerController()->
		GetHitResultUnderCursorByChannel(UEngineTypes::ConvertToTraceType(ECC_Visibility), 
			true, HitResult);

	if (HitResult.GetActor()->ActorHasTag("Item"))
	{
		int32 Distance = FVector::Dist(GetWorld()->GetFirstPlayerController()->
			GetPawn()->GetActorLocation(), GetActorLocation());
		if (Distance >= 200)
		{
			ADinoSurgePlayerController* ControllerRef = Cast<ADinoSurgePlayerController>
				(GetWorld()->GetFirstPlayerController());
			ControllerRef->MoveToDirection(GetActorLocation());
			GEngine->AddOnScreenDebugMessage(-1, 2, FColor::Cyan, FString::FromInt(Distance));
		}

		else
		{
			ADinoSurgeCharacter* CharRef = Cast<ADinoSurgeCharacter>(GetWorld()->
				GetFirstPlayerController()->GetPawn());
			if (CharRef)
			{
				CharRef->Inventory->AddItem(ItemInfo);

				UUnneededActors* SaveRef = Cast<UUnneededActors>
					(UGameplayStatics::LoadGameFromSlot("UnneededSlot", 0));
				if (!SaveRef)
				{
					SaveRef = Cast<UUnneededActors>(UGameplayStatics::
						CreateSaveGameObject(UUnneededActors::StaticClass()));
				}
				SaveRef->GuidArrays.Add(GetActorGuid());
				UGameplayStatics::SaveGameToSlot(SaveRef, "UnneededSlot", 0);
				Destroy();
			}
		}
		
		
		
	}
}
