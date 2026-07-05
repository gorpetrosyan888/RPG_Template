// Fill out your copyright notice in the Description page of Project Settings.


#include "Tests/AttackTest.h"
#include "AttackComponent.h"
#include "Components/SphereComponent.h"

BEGIN_DEFINE_SPEC(
    FAttackCollision,                                    // Имя класса Spec
    "Game.AttackCollision",                                 // Категория в Automation Tests
    EAutomationTestFlags::EditorContext |          // Можно запускать из Editor
    EAutomationTestFlags::EngineFilter             // Показывать в стандартном фильтре
)

UAttackComponent* CompRef;

END_DEFINE_SPEC(FAttackCollision)

void FAttackCollision::Define() 
{
    BeforeEach([this]
        {
            CompRef = NewObject<UAttackComponent>();
        });

    Describe("AttackCollision", [this]
        {
           

            It("Should be component", [this] 
                {
                    TestNotNull("", CompRef);

                });
            It("Should Enable Collision", [this]
                {

                    CompRef->ChangeCollisionState(1, ECollisionEnabled::NoCollision);

                    TestEqual("", CompRef->Attack_Collision->GetCollisionEnabled(), ECollisionEnabled::NoCollision);
                });
        });
}

