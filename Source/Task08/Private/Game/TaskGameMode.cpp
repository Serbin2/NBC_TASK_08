// Fill out your copyright notice in the Description page of Project Settings.

#include "Game/TaskGameMode.h"
#include "Game/TaskGameState.h"

ATaskGameMode::ATaskGameMode()
{
	WaveTimeLimits = { 60.f, 45.f, 30.f };
	GameStateClass = ATaskGameState::StaticClass();
}

void ATaskGameMode::BeginPlay()
{
	Super::BeginPlay();

	ATaskGameState* GS = GetGameState<ATaskGameState>();
	if (!IsValid(GS))	return;
	StartWave(1);
}

void ATaskGameMode::StartWave(int32 WaveIndex)
{
	ATaskGameState* GS = GetGameState<ATaskGameState>();
	if (!IsValid(GS)) return;

	int32 WaveArrayIndex = WaveIndex - 1;
	if (!WaveTimeLimits.IsValidIndex(WaveArrayIndex)) return;

	GS->CurrentWave = WaveIndex;
	GS->WaveTimeLimit = WaveTimeLimits[WaveArrayIndex];
	GS->bIsWaveActive = true;

	UE_LOG(LogTemp, Log, TEXT("[Wave] Wave %d Started | Time Limit: %.0f seconds"), WaveIndex, GS->WaveTimeLimit);

	GetWorldTimerManager().SetTimer(WaveTimerHandle, this, &ATaskGameMode::EndWave, GS->WaveTimeLimit, false);
}

void ATaskGameMode::EndWave()
{
	ATaskGameState* GS = GetGameState<ATaskGameState>();
	if (!IsValid(GS)) return;

	int32 FinishedWave = GS->CurrentWave;
	GS->bIsWaveActive = false;

	UE_LOG(LogTemp, Log, TEXT("[Wave] Wave %d Ended"), FinishedWave);
}
