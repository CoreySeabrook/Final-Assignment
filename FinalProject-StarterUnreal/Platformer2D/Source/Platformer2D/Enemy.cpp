// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy.h"
#include "PlatformerGameModeBase.h"
#include "GameDataAsset.h"
#include "PaperFlipbook.h"
#include "PaperFlipbookComponent.h"
#include "Components/BoxComponent.h"


// Sets default values
AEnemy::AEnemy() :
	BoxComponent(nullptr),
	FlipbookComponent(nullptr),
	DataAsset(nullptr),
	Type(EEnemyType::Unknown)
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create the Box component and set it as the root component
	BoxComponent = CreateDefaultSubobject<UBoxComponent>("EnemyBoxComponent");
	BoxComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	BoxComponent->SetCollisionProfileName("OverlapAll");
	BoxComponent->SetGenerateOverlapEvents(true);
	BoxComponent->BodyInstance.bLockXRotation = true;
	BoxComponent->BodyInstance.bLockYRotation = true;
	BoxComponent->BodyInstance.bLockZRotation = true;
	BoxComponent->BodyInstance.bLockYTranslation = true;
	RootComponent = BoxComponent;

	// Create the Flipbook component and attach it to the root component
	FlipbookComponent = CreateDefaultSubobject<UPaperFlipbookComponent>("EnemyFlipbook");
	FlipbookComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	FlipbookComponent->SetCollisionProfileName("NoCollision");
	FlipbookComponent->SetupAttachment(RootComponent);

	// Add "Enemy" to the Actor tags
	Tags.Add("Enemy");
}

// Called when the game starts or when spawned
void AEnemy::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	APlatformerGameModeBase* gameMode = GetWorld()->GetAuthGameMode<APlatformerGameModeBase>();
	if (gameMode != nullptr && gameMode->DataAsset != nullptr)
	{
		if (GetActorLocation().Z < gameMode->DataAsset->DestroyActorAtZ)
		{
			Destroy();
		}
	}
}

EEnemyType AEnemy::GetEnemyType()
{
	return Type;
}

