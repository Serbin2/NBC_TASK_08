// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/TaskItemSpawner.h"

#include "Components/BoxComponent.h"


// Sets default values
ATaskItemSpawner::ATaskItemSpawner()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	SpawnBox = CreateDefaultSubobject<UBoxComponent>("SpawnBox");
	SetRootComponent(SpawnBox);
}

// Called when the game starts or when spawned
void ATaskItemSpawner::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ATaskItemSpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

ATaskItem* ATaskItemSpawner::SpawnItem(TSubclassOf<ATaskItem> ItemClass)
{
	if (!IsValid(ItemClass)) return nullptr;

	const FVector Origin = SpawnBox->GetComponentLocation();
	const FVector Extent = SpawnBox->GetScaledBoxExtent();
	const FVector RandomLocation = FMath::RandPointInBox(FBox(Origin - Extent, Origin + Extent));

	return GetWorld()->SpawnActor<ATaskItem>(ItemClass, RandomLocation, FRotator::ZeroRotator);
}

