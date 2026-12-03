// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CameraDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class PLATFORMER2D_API UCameraDataAsset : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, Category = "Resolution")
	float ResolutionWidth = 640.0f;

	UPROPERTY(EditAnywhere, Category = "Resolution")
	float ResolutionHeight = 480.0f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float MovementSpeed = 8.0f;

	UPROPERTY(EditAnywhere, Category = "Position")
	float CameraMinZ = 240.0f;

	UPROPERTY(EditAnywhere, Category = "Position")
	float CameraDepthY = 200.0f;

	UPROPERTY(EditAnywhere, Category = "Rotation")
	float CameraRotationYaw = 270.0f;

	const static int32 kShakeCount = 3;

	UPROPERTY(EditAnywhere, Category = "Shake")
	int32 NumShakes[kShakeCount] = { 8, 10, 12 };

	UPROPERTY(EditAnywhere, Category = "Shake")
	float ShakeDurations[kShakeCount] = { 0.04f, 0.05f, 0.06f };

	UPROPERTY(EditAnywhere, Category = "Shake")
	float HorizontalShakeMinExtents[kShakeCount] = { 0.32f, 0.64f, 0.96f };

	UPROPERTY(EditAnywhere, Category = "Shake")
	float HorizontalShakeMaxExtents[kShakeCount] = { 1.28f, 1.6f, 1.92f };

	UPROPERTY(EditAnywhere, Category = "Shake")
	float VerticalShakeMinExtents[kShakeCount] = { 0.8f, 1.28f, 1.92f };

	UPROPERTY(EditAnywhere, Category = "Shake")
	float VerticalShakeMaxExtents[kShakeCount] = { 2.4f, 3.04f, 3.68f };
};
