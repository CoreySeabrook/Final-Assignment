// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Checkpoint.generated.h"


UENUM(BlueprintType)
enum class ECheckpointState : uint8
{
	Unknown		UMETA(DisplayName = "Unknown"),
	Default		UMETA(DisplayName = "Default"),
	Animating	UMETA(DisplayName = "Animating"),
	Mario		UMETA(DisplayName = "Mario")
};

UCLASS()
class PLATFORMER2D_API ACheckpoint : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACheckpoint();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UBoxComponent* BoxComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UPaperFlipbookComponent* FlipbookComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flipbooks")
	class UPaperFlipbook* DefaultFlipbook;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flipbooks")
	class UPaperFlipbook* AnimatingFlipbook;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flipbooks")
	class UPaperFlipbook* MarioFlipbook;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnOverlapBegan(UPrimitiveComponent* OverlapComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnFlipbookFinished();

private:
	void SetState(ECheckpointState state);

	ECheckpointState State;
};
