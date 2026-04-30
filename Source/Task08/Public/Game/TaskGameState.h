// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "Items/TaskItem.h"
#include "TaskGameState.generated.h"

class ATaskItemSpawner;
class ATaskGameMode;

UCLASS()
class TASK08_API ATaskGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;

	// Wave
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wave")
	int32 InitialWave = 1;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Wave")
	int32 CurrentWave = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Wave")
	float WaveTimeLimit = 0.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Wave")
	bool bIsWaveActive = false;

	// Objective
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wave|Objective")
	TSubclassOf<ATaskItem> TargetItemClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wave|Objective")
	int32 TargetItemCount = 5;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Wave|Objective")
	int32 CollectedCount = 0;

	void OnItemCollected(ATaskItem* Item);

	// Spawn
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Spawn")
	TArray<TObjectPtr<ATaskItemSpawner>> Spawners;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawn")
	TArray<TSubclassOf<ATaskItem>> ItemClasses;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Spawn")
	TMap<TSubclassOf<ATaskItem>, int32> SpawnedItemCounts;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawn")
	float SpawnInterval = 3.f;

private:
	TArray<TWeakObjectPtr<ATaskItem>> SpawnedItems;
	FTimerHandle SpawnTimerHandle;
	FTimerHandle NextWaveTimerHandle;

	void SpawnRandomItem();
	void RefreshSpawnCounts();
	void ClearAllItems();
	void ProgressToNextWave();
};
