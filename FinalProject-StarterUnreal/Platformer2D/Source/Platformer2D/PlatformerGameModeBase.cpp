// Fill out your copyright notice in the Description page of Project Settings.


#include "PlatformerGameModeBase.h"
#include "PlatformerGameStateBase.h"
#include "MarioCamera.h"
#include "GameDataAsset.h"
#include "DeadMario.h"
#include "MarioCharacter.h"
#include "MarioState.h"
#include "MarioTransform.h"
#include "CoinPickup.h"
#include "BreakableBlock.h"
#include "Door.h"
#include "Checkpoint.h"
#include "GameFramework/PlayerStart.h"
#include "PaperFlipbookComponent.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h" 


APlatformerGameModeBase::APlatformerGameModeBase() :
	DataAsset(nullptr),
	DeadMarioTemplate(nullptr),
	MarioTransformTemplate(nullptr),
	CameraTemplate(nullptr),
	Camera(nullptr),
	DeadMario(nullptr),
	MarioTransform(nullptr),
	MarioPlayerStartLocation(),
	CurrentDoor(nullptr),
	CurrentCheckpoint(nullptr),
	FadeInOutTimer(0.0f),
	FadeHoldTimer(0.0f),
	CoinSwitchDuration(0.0f),
	State(EGameState::Unknown)
{
	PrimaryActorTick.bCanEverTick = true;
}

void APlatformerGameModeBase::BeginPlay()
{
	Super::BeginPlay();

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	Camera = GetWorld()->SpawnActor<AMarioCamera>(CameraTemplate, FVector(), FRotator(), SpawnParams);

	// Get the PlayerStart Actor and get it's position
	for (TActorIterator<APlayerStart> ActorItr(GetWorld()); ActorItr; ++ActorItr)
	{
		MarioPlayerStartLocation = (*ActorItr)->GetActorLocation();
		break;
	}

	SetState(EGameState::FadeHold);
}

void APlatformerGameModeBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Ensure the DataAsset isn't null
	if (DataAsset == nullptr)
	{
		return;
	}

	if (State == EGameState::Gameplay)
	{
		if (DeadMario != nullptr)
		{
			if (DeadMario->GetActorLocation().Z < DataAsset->DestroyActorAtZ)
			{
				DeadMario->Destroy();
				DeadMario = nullptr;

				UnpauseActors();
				SetState(EGameState::FadeOut);
			}
		}

		// Handle the game timer's countdown
		APlatformerGameStateBase* gameState = GetGameState<APlatformerGameStateBase>();
		if (gameState != nullptr)
		{
			gameState->TimeRemaining -= DeltaTime;

			if (gameState->TimeRemaining < 0.0f)
			{
				gameState->TimeRemaining = 0.0f;

				AMarioCharacter* mario = GetWorld()->GetFirstPlayerController()->GetPawn<AMarioCharacter>();
				if (mario != nullptr)
				{
					mario->HandleDamage(true);
				}
			}
		}
	}
	else if (State == EGameState::FadeOut)
	{
		FadeInOutTimer -= DeltaTime;

		float elapsed = FMath::Max(0.0f, DataAsset->BlackOverlayFadeInOutDuration - FadeInOutTimer);
		float alpha = elapsed / DataAsset->BlackOverlayFadeInOutDuration;

		APlatformerGameStateBase* gameState = GetGameState<APlatformerGameStateBase>();
		if (gameState != nullptr)
		{
			gameState->BlackOverlayAlpha = alpha;
		}

		if (FadeInOutTimer <= 0.0f)
		{
			FadeInOutTimer = 0.0f;
			SetState(EGameState::FadeHold);
		}
	}
	else if (State == EGameState::FadeHold)
	{
		FadeHoldTimer -= DeltaTime;

		if (FadeHoldTimer <= 0.0f)
		{
			FadeHoldTimer = 0.0f;
			SetState(EGameState::FadeIn);
		}
	}
	else if (State == EGameState::FadeIn)
	{
		FadeInOutTimer -= DeltaTime;

		float elapsed = FMath::Max(0.0f, DataAsset->BlackOverlayFadeInOutDuration - FadeInOutTimer);
		float alpha = 1.0f - (elapsed / DataAsset->BlackOverlayFadeInOutDuration);

		APlatformerGameStateBase* gameState = GetGameState<APlatformerGameStateBase>();
		if (gameState != nullptr)
		{
			gameState->BlackOverlayAlpha = alpha;
		}

		if (FadeInOutTimer <= 0.0f)
		{
			FadeInOutTimer = 0.0f;
			SetState(EGameState::Gameplay);
		}
	}
}

void APlatformerGameModeBase::SetState(EGameState state)
{
	// Ensure the DataAsset isn't null
	if (DataAsset == nullptr)
	{
		return;
	}

	if (State != state)
	{
		State = state;

		if (State == EGameState::Gameplay)
		{
			APlatformerGameStateBase* gameState = GetGameState<APlatformerGameStateBase>();
			if (gameState != nullptr)
			{
				gameState->BlackOverlayAlpha = 0.0f;
			}

			OnGameplay();
		}
		else if (State == EGameState::FadeOut)
		{
			APlatformerGameStateBase* gameState = GetGameState<APlatformerGameStateBase>();
			if (gameState != nullptr)
			{
				gameState->BlackOverlayAlpha = 0.0f;
			}

			FadeInOutTimer = DataAsset->BlackOverlayFadeInOutDuration;
		}
		else if (State == EGameState::FadeHold)
		{
			APlatformerGameStateBase* gameState = GetGameState<APlatformerGameStateBase>();
			if (gameState != nullptr)
			{
				gameState->BlackOverlayAlpha = 1.0f;
			}

			FadeHoldTimer = DataAsset->BlackOverlayFadeHoldDuration;
		}
		else if (State == EGameState::FadeIn)
		{
			APlatformerGameStateBase* gameState = GetGameState<APlatformerGameStateBase>();
			if (gameState != nullptr)
			{
				gameState->BlackOverlayAlpha = 1.0f;
			}

			AMarioCharacter* mario = GetWorld()->GetFirstPlayerController()->GetPawn<AMarioCharacter>();
			if (mario != nullptr)
			{
				// If Mario died (and not just switching rooms), reset the Time Remaining back
				AMarioState* playerState = mario->GetPlayerState<AMarioState>();
				if (playerState != nullptr)
				{
					if (playerState->State == EMarioState::Dead)
					{
						if (gameState != nullptr)
						{
							gameState->TimeRemaining = DataAsset->DefaultGameDuration;
						}
					}
				}

				// Respawn Mario
				FVector spawnLocation = GetSpawnLocation();
				mario->Respawn(spawnLocation);

				// Set the Camera to mario's location
				Camera->SetCameraLocation(FVector2D(spawnLocation.X, spawnLocation.Z));

				// We are done transiting rooms, set the CurrentDoor pointer to null
				CurrentDoor = nullptr;
			}

			FadeInOutTimer = DataAsset->BlackOverlayFadeInOutDuration;
		}
	}
}

void APlatformerGameModeBase::MarioHasDied(bool spawnDeadMario)
{
	// Get Mario's player state and decrease the Lives value by one
	AMarioCharacter* mario = GetWorld()->GetFirstPlayerController()->GetPawn<AMarioCharacter>();
	if (mario != nullptr)
	{
		AMarioState* marioState = mario->GetPlayerState<AMarioState>();
		if (marioState != nullptr)
		{
			if (marioState->Lives > 0)
			{
				marioState->Lives--;

				// Do we spawn dead mario or not?
				if (spawnDeadMario)
				{
					SpawnDeadMario(mario->GetActorLocation());
				}
				else
				{
					// If not fade out immediately
					SetState(EGameState::FadeOut);
				}

				OnMarioDied();
			}
			else
			{
				APlatformerGameStateBase* gameState = GetGameState<APlatformerGameStateBase>();
				if (gameState != nullptr)
				{
					gameState->IsGameOver = true;
				}

				OnGameOver();
			}
		}
	}
}

void APlatformerGameModeBase::HandleDoor(ADoor* door)
{
	CurrentDoor = door;
	SetState(EGameState::FadeOut);
}

void APlatformerGameModeBase::HandleCheckpoint(ACheckpoint* checkpoint)
{
	CurrentCheckpoint = checkpoint;
}

void APlatformerGameModeBase::ApplyCameraShake(ECameraShakeSize size)
{
	if (Camera != nullptr)
	{
		Camera->ApplyCameraShake(size);
	}
}

void APlatformerGameModeBase::SpawnMarioTransform(FVector location, EMarioForm oldForm, EMarioForm newForm, EMarioDirection direction)
{
	if (MarioTransform == nullptr)
	{
		PauseActors();

		if (MarioTransformTemplate != nullptr)
		{
			FActorSpawnParameters SpawnParams;
			SpawnParams.Owner = this;
			SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

			MarioTransform = GetWorld()->SpawnActor<AMarioTransform>(MarioTransformTemplate, location, FRotator(), SpawnParams);
			MarioTransform->SetFlipbook(oldForm, newForm, direction);
		}
	}
}

void APlatformerGameModeBase::OnMarioTransformEnded()
{
	UnpauseActors();

	if (MarioTransform != nullptr)
	{
		MarioTransform->Destroy();
		MarioTransform = nullptr;
	}
}

void APlatformerGameModeBase::OnMarioDied()
{
}

void APlatformerGameModeBase::OnGameOver()
{
}

void APlatformerGameModeBase::OnGameplay()
{
}

FVector APlatformerGameModeBase::GetSpawnLocation()
{
	if (CurrentDoor != nullptr)
	{
		return CurrentDoor->GetActorLocation();
	}

	if (CurrentCheckpoint != nullptr)
	{
		FVector location = CurrentCheckpoint->GetActorLocation();
		location.Y = 0.0f;
		return location;
	}

	return MarioPlayerStartLocation;
}

void APlatformerGameModeBase::PauseActors()
{
	for (TActorIterator<AActor> ActorItr(GetWorld()); ActorItr; ++ActorItr)
	{
		AActor* actor = *ActorItr;
		actor->CustomTimeDilation = 0.0f;

		if (actor->ActorHasTag("MarioCharacter"))
		{
			AMarioCharacter* mario = Cast<AMarioCharacter>(actor);
			mario->GetSprite()->SetVisibility(false);
		}
	}
}

void APlatformerGameModeBase::UnpauseActors()
{
	for (TActorIterator<AActor> ActorItr(GetWorld()); ActorItr; ++ActorItr)
	{
		AActor* actor = *ActorItr;
		actor->CustomTimeDilation = 1.0f;

		if (actor->ActorHasTag("MarioCharacter"))
		{
			AMarioCharacter* mario = Cast<AMarioCharacter>(actor);
			mario->GetSprite()->SetVisibility(true);
		}
	}
}

void APlatformerGameModeBase::SpawnDeadMario(FVector location)
{
	if (DeadMario == nullptr)
	{
		if (DeadMarioTemplate != nullptr)
		{
			PauseActors();

			FActorSpawnParameters SpawnParams;
			SpawnParams.Owner = this;
			SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

			DeadMario = GetWorld()->SpawnActor<ADeadMario>(DeadMarioTemplate, location, FRotator(), SpawnParams);
		}
	}
}
