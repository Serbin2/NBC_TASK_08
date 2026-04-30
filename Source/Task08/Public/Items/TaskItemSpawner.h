// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Items/TaskItem.h"
#include "TaskItemSpawner.generated.h"

UCLASS()
class TASK08_API ATaskItemSpawner : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ATaskItemSpawner();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item")
	TObjectPtr<class UBoxComponent> SpawnBox;
	
	ATaskItem* SpawnItem(TSubclassOf<ATaskItem> ItemClass);
};
