// Fill out your copyright notice in the Description page of Project Settings.

#include "MarioCamera.h"
#include "MarioCharacter.h"
#include "MarioState.h"
#include "CameraDataAsset.h"
#include "Camera/CameraComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/PlayerController.h"
#include "EngineUtils.h"
#include "PaperTileMapActor.h" 
#include "PaperTileMapComponent.h"
#include "PaperTileMap.h"


// Sets default values
AMarioCamera::AMarioCamera() :
	Settings(nullptr),
	SphereComponent(nullptr),
	Camera(nullptr),
	MarioCharacter(nullptr),
	TileMapComponent(nullptr),
	TileMapSize(),
	ShakeOffset(),
	ShakeTimer(0.0f),
	ShakeCount(0),
	IsShaking(false),
	ShakeSize(ECameraShakeSize::Unknown),
	ShakeDirectionX(ECameraShakeDirection::Unknown),
	ShakeDirectionY(ECameraShakeDirection::Unknown)
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SphereComponent = CreateDefaultSubobject<USphereComponent>("CameraSphereComponent");
	RootComponent = SphereComponent;

	Camera = CreateDefaultSubobject<UCameraComponent>("Camera Component");
	Camera->SetProjectionMode(ECameraProjectionMode::Orthographic);
	Camera->SetupAttachment(RootComponent);

	Tags.Add("MarioCamera");
}

// Called when the game starts or when spawned
void AMarioCamera::BeginPlay()
{
	Super::BeginPlay();
	
	// Capture the initial location
	InitialLocation = GetActorLocation();

	// Set the Camera's initial settings
	if (Camera != nullptr && Settings != nullptr)
	{
		float aspectRatio = Settings->ResolutionWidth / Settings->ResolutionHeight;
		Camera->SetAspectRatio(aspectRatio);
		Camera->SetConstraintAspectRatio(true);
		Camera->SetOrthoWidth(Settings->ResolutionWidth);
		Camera->SetRelativeLocation(FVector(0.0f, Settings->CameraDepthY, 0.0f));
		Camera->SetRelativeRotation(FQuat(FRotator(0.0f, Settings->CameraRotationYaw, 0.0f)));
	}

	// Get the APaperTileMapActor from the World
	UPaperTileMapComponent* tileMapComponent = nullptr;
	for (TActorIterator<APaperTileMapActor> ActorItr(GetWorld()); ActorItr; ++ActorItr)
	{
		APaperTileMapActor* tileMapActor = Cast<APaperTileMapActor>(*ActorItr);
		if (tileMapActor != nullptr)
		{
			// Get the TileMapComponent from the TileMapActor
			tileMapComponent = tileMapActor->GetRenderComponent();
			break;
		}
	}

	// Safety check the tileMapComponent
	if (tileMapComponent != nullptr)
	{
		SetTileMapComponent(tileMapComponent);
	}

	// Get the MarioCharacter Pawn
	APlayerController* playerController = GetWorld()->GetFirstPlayerController();
	MarioCharacter = playerController->GetPawn<AMarioCharacter>();

	// Set the first player controller's view target (this)
	GetWorld()->GetFirstPlayerController()->SetViewTargetWithBlend(this);
}

// Called every frame
void AMarioCamera::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (MarioCharacter != nullptr && Settings != nullptr)
	{
		// Is the Camera shaking?
		if (IsShaking)
		{
			ShakeTimer -= DeltaTime;
			if (ShakeTimer <= 0.0f)
			{
				ShakeTimer = 0.0f;
				OnShake();
			}
		}

		// Get mario and the camera locations'
		if (MarioCharacter->GetPlayerState<AMarioState>()->State != EMarioState::Dead)
		{
			// Get mario and the camera locations
			FVector marioLocation = MarioCharacter->GetActorLocation();
			FVector cameraLocation = Camera->GetComponentLocation();

			// Set the X value
			cameraLocation.X = FMath::FInterpTo(cameraLocation.X, marioLocation.X, DeltaTime, Settings->MovementSpeed) + ShakeOffset.X;
			cameraLocation.Z = InitialLocation.Z + ShakeOffset.Y;

			// Set the camera location
			SetCameraLocation(FVector2D(cameraLocation.X, cameraLocation.Z));
		}
	}
}

void AMarioCamera::SetCameraLocation(FVector2D location)
{
	if (Settings != nullptr)
	{
		float halfWidth = Settings->ResolutionWidth * 0.5f;
		float halfHeight = Settings->ResolutionHeight * 0.5f;

		float maxCameraX = TileMapSize.X - halfWidth;
		float minCameraX = halfWidth;
		float maxCameraZ = TileMapSize.Z - halfHeight;
		float minCameraZ = halfHeight;

		float shakeZ = ShakeOffset.Y < 0.0f ? ShakeOffset.Y : 0.0f;
		if (minCameraZ < Settings->CameraMinZ + shakeZ)
		{
			minCameraZ = Settings->CameraMinZ + shakeZ;
		}

		FVector cameraLocation = GetActorLocation();
		cameraLocation.X = FMath::Clamp(location.X, minCameraX, maxCameraX);
		cameraLocation.Z = FMath::Clamp(location.Y, minCameraZ, maxCameraZ);
		SetActorLocation(cameraLocation);
	}
}

void AMarioCamera::ApplyCameraShake(ECameraShakeSize size)
{
	// Ensure that the size parameter isn't unknown
	if (size == ECameraShakeSize::Unknown)
	{
		return;
	}

	// Ensure that the camera isn't already shaking
	if (IsShaking == false)
	{
		IsShaking = true;
		ShakeSize = size;
		ShakeTimer = Settings->ShakeDurations[(uint8)ShakeSize - 1];
		ShakeCount = 0;
		ShakeOffset = FVector2D();
		ShakeDirectionX = ECameraShakeDirection::Unknown;
		ShakeDirectionY = ECameraShakeDirection::Unknown;
	}
}

void AMarioCamera::SetTileMapComponent(UPaperTileMapComponent* tileMapComponent)
{
	// Safety check the TileMapComponent parameter
	if (tileMapComponent != nullptr)
	{
		// Set the TileMapComponent member
		TileMapComponent = tileMapComponent;

		// Local variables
		float separationPerLayer = 0.0f;
		float tileWidth = 0.0f;
		float tileHeight = 0.0f;
		int32 columns = 0;
		int32 rows = 0;
		int32 numLayers = 0;

		// Get the SeparationPerLayer value from the TileMap
		if (tileMapComponent->TileMap != nullptr)
		{
			separationPerLayer = tileMapComponent->TileMap->SeparationPerLayer;
			tileWidth = tileMapComponent->TileMap->TileWidth;
			tileHeight = tileMapComponent->TileMap->TileHeight;
		}

		// Get the number of rows and columns in the tileMap
		TileMapComponent->GetMapSize(columns, rows, numLayers);

		// Convert the rows and columns to pixels and set the Camera's TileMapSize
		float width = (float)columns * tileWidth;
		float height = (float)rows * tileHeight;
		float depth = (float)numLayers * separationPerLayer;
		TileMapSize = FVector(width, depth, height);
	}
}

void AMarioCamera::OnShake()
{
	// Increase the shake count
	ShakeCount++;

	// Set the shake time
	ShakeTimer = Settings->ShakeDurations[(uint8)ShakeSize - 1];

	// Randomize the horizontal shake amount and the direction (left or right) of the shake
	ShakeDirectionX = GetShakeDirection(ShakeDirectionX);
	float horizontalShakeMinExtent = Settings->HorizontalShakeMinExtents[(uint8)ShakeSize - 1];
	float horizontalShakeMaxExtent = Settings->HorizontalShakeMaxExtents[(uint8)ShakeSize - 1];
	float shakeX = FMath::RandRange(horizontalShakeMinExtent, horizontalShakeMaxExtent);
	float signX = GetShakeDirectionFloat(ShakeDirectionX);
	ShakeOffset.X = signX * shakeX;

	// Randomize the vertical shake amount and the direction (up or down) of the shake
	ShakeDirectionY = GetShakeDirection(ShakeDirectionY);
	float verticalShakeMinExtent = Settings->VerticalShakeMinExtents[(uint8)ShakeSize - 1];
	float verticalShakeMaxExtent = Settings->VerticalShakeMaxExtents[(uint8)ShakeSize - 1];
	float shakeY = FMath::RandRange(verticalShakeMinExtent, verticalShakeMaxExtent);
	float signY = GetShakeDirectionFloat(ShakeDirectionY);
	ShakeOffset.Y = signY * shakeY;

	// If the shake count exceeds the max shakes for this shake size, stop shaking
	int maxShakes = Settings->NumShakes[(uint8)ShakeSize - 1];
	if (ShakeCount >= maxShakes)
	{
		IsShaking = false;
		ShakeTimer = 0.0f;
		ShakeCount = 0;
		ShakeOffset = FVector2D();
		ShakeDirectionX = ECameraShakeDirection::Unknown;
		ShakeDirectionY = ECameraShakeDirection::Unknown;
	}
}

ECameraShakeDirection AMarioCamera::GetShakeDirection(ECameraShakeDirection direction)
{
	ECameraShakeDirection returnDirection = ECameraShakeDirection::Unknown;

	if (direction == ECameraShakeDirection::Unknown)
	{
		returnDirection = FMath::RandRange(0, 9) % 2 == 0 ? ECameraShakeDirection::Positive : ECameraShakeDirection::Negative;
	}
	else if (direction == ECameraShakeDirection::Positive)
	{
		returnDirection = ECameraShakeDirection::Negative;
	}
	else if (direction == ECameraShakeDirection::Negative)
	{
		returnDirection = ECameraShakeDirection::Positive;
	}

	return returnDirection;
}

float AMarioCamera::GetShakeDirectionFloat(ECameraShakeDirection direction)
{
	float returnDirection = 0.0f;

	if (direction == ECameraShakeDirection::Positive)
	{
		returnDirection = 1.0f;
	}
	else if (direction == ECameraShakeDirection::Negative)
	{
		returnDirection = -1.0f;
	}

	return returnDirection;
}