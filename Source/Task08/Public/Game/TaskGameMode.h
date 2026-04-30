// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TaskGameMode.generated.h"

UCLASS()
class TASK08_API ATaskGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ATaskGameMode();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Wave")
	TArray<float> WaveTimeLimits;

public:
	void StartWave(int32 WaveIndex);

private:
	void EndWave();

	FTimerHandle WaveTimerHandle;
};
