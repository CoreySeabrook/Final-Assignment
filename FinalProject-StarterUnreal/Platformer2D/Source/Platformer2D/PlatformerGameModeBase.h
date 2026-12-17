// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MarioCamera.h"
#include "GameFramework/GameModeBase.h"
#include "PlatformerGameModeBase.generated.h"

enum class EMarioForm : uint8;
enum class EMarioDirection : uint8;

UENUM(BlueprintType)
enum class EGameState : uint8
{
	Unknown 	UMETA(DisplayName = "Unknown"),
	Gameplay 	UMETA(DisplayName = "Gameplay"),
	FadeOut 	UMETA(DisplayName = "FadeOut"),
	FadeHold 	UMETA(DisplayName = "FadeHold"),
	FadeIn 		UMETA(DisplayName = "FadeIn")
};

/**
 * 
 */
UCLASS()
class PLATFORMER2D_API APlatformerGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	APlatformerGameModeBase();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Data Asset")
	class UGameDataAsset* DataAsset;

	UPROPERTY(EditAnywhere, Category = "Templates")
	TSubclassOf<class ADeadMario> DeadMarioTemplate;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Templates")
	TSubclassOf<class AMarioTransform> MarioTransformTemplate;

	UPROPERTY(EditAnywhere, Category = "Templates")
	TSubclassOf<class AMarioCamera> CameraTemplate;
	
protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable)
	void SetState(EGameState state);

	void MarioHasDied(bool spawnDeadMario);

	void HandleDoor(class ADoor* door);
	void HandleCheckpoint(class ACheckpoint* checkpoint);

	void ApplyCameraShake(ECameraShakeSize size = ECameraShakeSize::Medium);

	void SpawnMarioTransform(FVector location, EMarioForm oldForm, EMarioForm newForm, EMarioDirection direction);
	void OnMarioTransformEnded();

protected:
	void OnMarioDied();
	void OnGameOver();
	void OnGameplay();

private:
	FVector GetSpawnLocation();

	UFUNCTION(BlueprintCallable)
	void PauseActors();
	void UnpauseActors();

	void SpawnDeadMario(FVector location);

	UPROPERTY() class AMarioCamera* Camera;
	UPROPERTY() class ADeadMario* DeadMario;
	UPROPERTY() class AMarioTransform* MarioTransform;
	FVector MarioPlayerStartLocation;
	class ADoor* CurrentDoor;
	class ACheckpoint* CurrentCheckpoint;
	float FadeInOutTimer;
	float FadeHoldTimer;
	float CoinSwitchDuration;
	EGameState State;
};
