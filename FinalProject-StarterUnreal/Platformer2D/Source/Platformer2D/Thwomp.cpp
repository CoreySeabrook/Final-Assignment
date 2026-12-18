// Fill out your copyright notice in the Description page of Project Settings.


#include "Thwomp.h"
#include "EnemyDataAsset.h"
#include "MarioCharacter.h"
#include "MarioController.h"
#include "Components/BoxComponent.h"
#include "Math/UnrealMathUtility.h"

AThwomp::AThwomp() :
	State(EThwompState::Unknown),
	HidingLocation(),
	HoldTimer(0.0f),
	AnimationTimer(0.0f)
{
	BoxComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	BoxComponent->SetCollisionProfileName("BlockAllDynamic");
	BoxComponent->SetEnableGravity(false);
	BoxComponent->SetSimulatePhysics(false);
	BoxComponent->OnComponentHit.AddDynamic(this, &AThwomp::OnHit);

	Type = EEnemyType::Thwomp;
	Tags.Add("Thwomp");
}

void AThwomp::BeginPlay()
{
	Super::BeginPlay();

	if (DataAsset != nullptr)
	{
		HidingLocation = GetActorLocation();
		ActivateCrushLocations[0] = HidingLocation + FVector(-96.0f, -0.0f, 0.0f);
		ActivateCrushLocations[1] = HidingLocation + FVector(96.0f, -0.0f, 0.0f);
	}

	SetState(EThwompState::Hiding);
}




void AThwomp::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (DataAsset != nullptr)
	{

		if (State == EThwompState::Hiding)
		{
			//mario is under? start to shake
			AMarioCharacter* mario = GetWorld()->GetFirstPlayerController()->GetPawn<AMarioCharacter>();
			FVector marioLocation = mario->GetActorLocation();

			if (marioLocation.X > ActivateCrushLocations[0].X && marioLocation.X < ActivateCrushLocations[1].X)
			{
				SetState(EThwompState::Shaking);
				return;
			}

		}
		else if (State == EThwompState::Shaking)
		{
			//shake then go donw
			HoldTimer -= DeltaTime;

			if (HoldTimer <= 0.0f)
			{
				HoldTimer = 0.0f;
				//HoldTimer = 0.10f;
				Velocity.Z = -DataAsset->ThwompCrushSpeed;
				SetState(EThwompState::AnimatingDown);
			}
		}
		else if (State == EThwompState::AnimatingDown)
		{
			// while animating down check if hitting world
			AnimationTimer += DeltaTime;
		}
		else if (State == EThwompState::Sitting)
		{
			//sit before going up
			HoldTimer -= DeltaTime;

			if (HoldTimer <= 0.0f)
			{
				CrushedLocation = GetActorLocation();
				//Set ActorLocation;
				HoldTimer = 0.0f;
				SetState(EThwompState::AnimatingUp);
			}
		}
		else if (State == EThwompState::AnimatingUp)
		{
			AnimationTimer -= DeltaTime;

			float pct = 1.0f - (AnimationTimer / DataAsset->ThwompAnimationDuration);
			FVector location = FMath::Lerp(CrushedLocation, HidingLocation, pct);
			SetActorLocation(location);

			if (AnimationTimer <= 0.0f)
			{
				AnimationTimer = 0.0f;
				SetState(EThwompState::Hiding);
			}
		}
	}
}

EThwompState AThwomp::GetState()
{
	return State;
}

void AThwomp::SetState(EThwompState state)
{
	if (DataAsset == nullptr)
	{
		return;
	}


	if (State != state)
	{
		State = state;

		if (State == EThwompState::Hiding)
		{
			BoxComponent->SetSimulatePhysics(false);
			SetActorLocation(HidingLocation);
		}
		else if (State == EThwompState::AnimatingUp)
		{
			AnimationTimer = DataAsset->ThwompAnimationDuration;
		}
		else if (State == EThwompState::Shaking)
		{
			HoldTimer = DataAsset->ThwompShakingDuration;
		}
		else if (State == EThwompState::Sitting)
		{


			BoxComponent->SetSimulatePhysics(false);
			HoldTimer = DataAsset->ThwompSittingDuration;
		}
		else if (State == EThwompState::AnimatingDown)
		{
			BoxComponent->SetSimulatePhysics(true);
			BoxComponent->AddImpulse(FVector(0.0f, 0.0f, -15000.0f));
		}
	}
}

void AThwomp::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (OtherActor->ActorHasTag("World"))
	{
		if (Hit.Normal.Z >= 0.7f)
		{

			SetState(EThwompState::Sitting);
		}
	}

	if (OtherActor->ActorHasTag("MarioCharacter"))
	{
		if (Hit.Normal.X <= -0.8f || Hit.Normal.X >= 0.8f)
		{
			Cast<AMarioCharacter>(OtherActor)->HandleDamage();

		}
		else if (Hit.Normal.Z >= 0.7f)
		{
			Cast<AMarioCharacter>(OtherActor)->HandleDamage();
			SetState(EThwompState::Sitting);
		}
		else if (Hit.Normal.Z <= -0.7f)
		{

		}
	}
}

//TODO
void AThwomp::OnForwardOverlap(UPrimitiveComponent* OverlapComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor->ActorHasTag("World"))
	{
		if (DataAsset != nullptr)
		{
			Velocity.Z = +DataAsset->ThwompCrushSpeed;
			SetState(EThwompState::Sitting);
		}
	}


}
