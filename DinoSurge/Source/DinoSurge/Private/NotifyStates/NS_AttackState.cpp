// Fill out your copyright notice in the Description page of Project Settings.


#include "NotifyStates/NS_AttackState.h"
#include "DinoSurgeCharacter.h"
#include "Components/SphereComponent.h"
#include "AttackComponent.h"

void UNS_AttackState::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	
	ADinoSurgeCharacter* CharRef = Cast<ADinoSurgeCharacter>(MeshComp->GetOwner());
	
	if (MeshComp && MeshComp->GetOwner() && CharRef)
	{	
		
		CharRef->AttackComponent->ChangeCollisionState(num, ECollisionEnabled::QueryAndPhysics);

	}
	else
	{
		return;
	}
}

void UNS_AttackState::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{

	ADinoSurgeCharacter* CharRef = Cast<ADinoSurgeCharacter>(MeshComp->GetOwner());

	if (MeshComp && MeshComp->GetOwner() && CharRef)
	{
		CharRef->AttackComponent->ChangeCollisionState(num, ECollisionEnabled::NoCollision);

		
	}
	else
	{
		return;
	}
}
