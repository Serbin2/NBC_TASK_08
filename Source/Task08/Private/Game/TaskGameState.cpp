// Fill out your copyright notice in the Description page of Project Settings.

#include "Game/TaskGameState.h"
#include "Game/TaskGameMode.h"
#include "Items/TaskItemSpawner.h"
#include "EngineUtils.h"

void ATaskGameState::BeginPlay()
{
	Super::BeginPlay();

	for (ATaskItemSpawner* Spawner : TActorRange<ATaskItemSpawner>(GetWorld()))
	{
		if (IsValid(Spawner))
		{
			Spawners.Add(Spawner);
		}
	}

	GetWorldTimerManager().SetTimer(SpawnTimerHandle, this, &ATaskGameState::SpawnRandomItem, SpawnInterval, true);
}

void ATaskGameState::SpawnRandomItem()
{
	RefreshSpawnCounts();

	if (Spawners.IsEmpty() || ItemClasses.IsEmpty()) return;

	TSubclassOf<ATaskItem> ChosenClass = ItemClasses[FMath::RandHelper(ItemClasses.Num())];
	if (!IsValid(ChosenClass)) return;

	ATaskItemSpawner* ChosenSpawner = Spawners[FMath::RandHelper(Spawners.Num())];
	if (!IsValid(ChosenSpawner)) return;

	ATaskItem* SpawnedItem = ChosenSpawner->SpawnItem(ChosenClass);
	if (!IsValid(SpawnedItem)) return;

	SpawnedItems.Add(SpawnedItem);
	SpawnedItemCounts.FindOrAdd(ChosenClass)++;
}

void ATaskGameState::OnItemCollected(ATaskItem* Item)
{
	if (!IsValid(TargetItemClass) || !Item->IsA(TargetItemClass)) return;

	CollectedCount++;

	if (CollectedCount < TargetItemCount) return;

	ClearAllItems();
	GetWorldTimerManager().ClearTimer(SpawnTimerHandle);

	GetWorldTimerManager().SetTimer(NextWaveTimerHandle, this, &ATaskGameState::ProgressToNextWave, 3.f, false);
}

void ATaskGameState::ClearAllItems()
{
	for (TWeakObjectPtr<ATaskItem>& Item : SpawnedItems)
	{
		if (Item.IsValid())
		{
			Item->Destroy();
		}
	}
	SpawnedItems.Empty();
	SpawnedItemCounts.Reset();
	CollectedCount = 0;
}

void ATaskGameState::ProgressToNextWave()
{
	ATaskGameMode* GM = GetWorld()->GetAuthGameMode<ATaskGameMode>();
	if (IsValid(GM))
	{
		GM->StartWave(CurrentWave + 1);
	}

	//	아이템 스폰 타이머 재설정
	GetWorldTimerManager().SetTimer(SpawnTimerHandle, this, &ATaskGameState::SpawnRandomItem, SpawnInterval, true);
}

void ATaskGameState::RefreshSpawnCounts()
{
	//	삭제된 아이템들 정리
	SpawnedItems.RemoveAll([](const TWeakObjectPtr<ATaskItem>& Item)
	{
		return !Item.IsValid();
	});

	SpawnedItemCounts.Reset();
	for (const TWeakObjectPtr<ATaskItem>& Item : SpawnedItems)
	{
		SpawnedItemCounts.FindOrAdd(Item->GetClass())++;
	}
}
