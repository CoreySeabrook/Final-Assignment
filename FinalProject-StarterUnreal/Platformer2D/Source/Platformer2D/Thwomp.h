// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemy.h"
#include "Thwomp.generated.h"

UENUM(BlueprintType)
enum class EThwompState : uint8
{
	Unknown			UMETA(DisplayName = "Unknown"),
	Hiding			UMETA(DisplayName = "Hiding"),
	Shaking			UMETA(DisplayName = "Shaking"),
	Sitting			UMETA(DisplayName = "Sitting"),
	AnimatingUp		UMETA(DisplayName = "AnimUp"),
	AnimatingDown	UMETA(DisplayName = "AnimDown")
};


/**
 * 
 */
UCLASS()
class PLATFORMER2D_API AThwomp : public AEnemy
{
	GENERATED_BODY()
	

public:
	AThwomp();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UBoxComponent* FrontOverlap;

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	UFUNCTION()
	void OnForwardOverlap(UPrimitiveComponent* OverlapComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);


public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	EThwompState GetState();
	//ETwompState SetState();
private:
	void SetState(EThwompState state);

	FVector Velocity;
	EThwompState State;
	
	FVector HidingLocation;
	FVector CrushedLocation;
	FVector ActivateCrushLocations[2];
	float HoldTimer;
	float AnimationTimer;
};

