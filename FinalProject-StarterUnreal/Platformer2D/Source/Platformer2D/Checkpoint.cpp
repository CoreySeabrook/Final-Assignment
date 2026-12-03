// Fill out your copyright notice in the Description page of Project Settings.


#include "Checkpoint.h"
#include "PlatformerGameModeBase.h"
#include "Components/BoxComponent.h"
#include "PaperFlipbookComponent.h"


// Sets default values
ACheckpoint::ACheckpoint() :
	BoxComponent(nullptr),
	FlipbookComponent(nullptr),
	DefaultFlipbook(nullptr),
	AnimatingFlipbook(nullptr),
	MarioFlipbook(nullptr),
	State(ECheckpointState::Unknown)
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create the Box component and set it as the root component
	BoxComponent = CreateDefaultSubobject<UBoxComponent>("BoxComponent");
	BoxComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	BoxComponent->SetCollisionProfileName("OverlapOnlyPawn");
	BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &ACheckpoint::OnOverlapBegan);
	BoxComponent->SetGenerateOverlapEvents(true);
	RootComponent = BoxComponent;

	// Create the Flipbook component and attach it to the root component
	FlipbookComponent = CreateDefaultSubobject<UPaperFlipbookComponent>("FlipbookComponent");
	FlipbookComponent->SetLooping(false);
	FlipbookComponent->OnFinishedPlaying.AddDynamic(this, &ACheckpoint::OnFlipbookFinished);
	FlipbookComponent->SetCollisionProfileName("NoCollision");
	FlipbookComponent->SetupAttachment(RootComponent);

	// Add "Checkpoint" to the Actor tags
	Tags.Add("Checkpoint");
}

// Called when the game starts or when spawned
void ACheckpoint::BeginPlay()
{
	Super::BeginPlay();
	
	SetState(ECheckpointState::Default);
}

void ACheckpoint::OnOverlapBegan(UPrimitiveComponent* OverlapComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor->ActorHasTag("MarioCharacter"))
	{
		if (State == ECheckpointState::Default)
		{
			SetState(ECheckpointState::Animating);

			APlatformerGameModeBase* gameMode = GetWorld()->GetAuthGameMode<APlatformerGameModeBase>();
			if (gameMode != nullptr)
			{
				gameMode->HandleCheckpoint(this);
			}
		}
	}
}

void ACheckpoint::OnFlipbookFinished()
{
	if (State == ECheckpointState::Animating)
	{
		SetState(ECheckpointState::Mario);
	}
}

void ACheckpoint::SetState(ECheckpointState state)
{
	if (State != state)
	{
		State = state;

		if (State == ECheckpointState::Default)
		{
			FlipbookComponent->SetFlipbook(DefaultFlipbook);
			FlipbookComponent->PlayFromStart();
		}
		else if (State == ECheckpointState::Animating)
		{
			FlipbookComponent->SetFlipbook(AnimatingFlipbook);
			FlipbookComponent->PlayFromStart();
		}
		else if (State == ECheckpointState::Mario)
		{
			FlipbookComponent->SetFlipbook(MarioFlipbook);
			FlipbookComponent->PlayFromStart();
		}
	}
}

