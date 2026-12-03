// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MarioCamera.generated.h"

UENUM(BlueprintType)
enum class ECameraShakeSize : uint8
{
	Unknown			UMETA(DisplayName = "Unknown"),
	Small			UMETA(DisplayName = "Small"),
	Medium			UMETA(DisplayName = "Medium"),
	Large			UMETA(DisplayName = "Large")
};

UENUM(BlueprintType)
enum class ECameraShakeDirection : uint8
{
	Unknown			UMETA(DisplayName = "Unknown"),
	Negative		UMETA(DisplayName = "Negative"),
	Positive		UMETA(DisplayName = "Positive")
};


UCLASS()
class PLATFORMER2D_API AMarioCamera : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMarioCamera();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	class UCameraDataAsset* Settings;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class USphereComponent* SphereComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Camera")
	class UCameraComponent* Camera;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void SetCameraLocation(FVector2D location);

	void ApplyCameraShake(ECameraShakeSize size = ECameraShakeSize::Medium);

private:
	void SetTileMapComponent(class UPaperTileMapComponent* tileMapComponent);

	void OnShake();
	ECameraShakeDirection GetShakeDirection(ECameraShakeDirection direction);
	float GetShakeDirectionFloat(ECameraShakeDirection direction);

	class AMarioCharacter* MarioCharacter;
	class UPaperTileMapComponent* TileMapComponent;
	FVector TileMapSize;

	FVector InitialLocation;
	FVector2D ShakeOffset;
	float ShakeTimer;
	int32 ShakeCount;
	bool IsShaking;
	ECameraShakeSize ShakeSize;
	ECameraShakeDirection ShakeDirectionX;
	ECameraShakeDirection ShakeDirectionY;
};
