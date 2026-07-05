// Fill out your copyright notice in the Description page of Project Settings.

#include "Public/Tests/AutomationSpec.h"
#include "Misc/AutomationTest.h"
#include "HealthComponent.h"

BEGIN_DEFINE_SPEC(
    FHealthSpec,                                    // Имя класса Spec
    "Game.Health",                                 // Категория в Automation Tests
    EAutomationTestFlags::EditorContext |          // Можно запускать из Editor
    EAutomationTestFlags::EngineFilter             // Показывать в стандартном фильтре
)

UHealthComponent* HealthRef;

END_DEFINE_SPEC(FHealthSpec)

void FHealthSpec::Define()
{
    BeforeEach([this]()
    {
       
        HealthRef = NewObject<UHealthComponent>();

    });

    Describe("Health Component", [this]()
        {
            It("Should be created", [this]()
                {
                    TestNotNull(TEXT("Health Component null"), HealthRef);
                });
            It("Should get health", [this]()
                {
                    TestEqual(TEXT("Hp is 100"), HealthRef->GetHp(), 100.f);
                });
            It("Should Decrease Hp", [this]() {
                

                HealthRef->DecreaseHp(20);

                TestEqual("Hp is 80", HealthRef->GetHp(), 80.f);
            });

            It("Should not decrease to 0", [this] 
                {

                    HealthRef->DecreaseHp(200);

                    UE_LOG(LogTemp, Error, TEXT("Hp is %f"), HealthRef->GetHp());

                    TestEqual(TEXT("Hp is 0"), HealthRef->GetHp(), 0.f);
                    
                    
                });

            It("Should not increased above 100", [this]
                {

                    HealthRef->IncreaseHp(1000);
                    UE_LOG(LogTemp, Error, TEXT("Hp is %f"), HealthRef->GetHp());

                    TestEqual(TEXT("Hp is 100"), HealthRef->GetHp(), 100.f);
                   
                });
        });
}