// Fill out your copyright notice in the Description page of Project Settings.


#include "Door.h"
#include "PlatformerGameModeBase.h"
#include "Components/BoxComponent.h"


// Sets default values
ADoor::ADoor()
{
    // Create the BoxComponent and set it as the Root component
    BoxComponent = CreateDefaultSubobject<UBoxComponent>("BoxComponent");
    BoxComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    BoxComponent->SetCollisionProfileName("OverlapAll");
    BoxComponent->SetBoxExtent(FVector(16.0f, 16.0f, 32.0f));
    BoxComponent->SetGenerateOverlapEvents(true);
    RootComponent = BoxComponent;

    Tags.Add("Door");
}

void ADoor::DoorAction()
{
    if (Type == EDoorType::Exit)
    {
        APlatformerGameModeBase* gameMode = GetWorld()->GetAuthGameMode<APlatformerGameModeBase>();
        if (gameMode != nullptr)
        {
            gameMode->HandleDoor(Counterpart);
        }
    }
}
