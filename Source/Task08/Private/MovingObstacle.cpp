// Fill out your copyright notice in the Description page of Project Settings.

#include "MovingObstacle.h"

AMovingObstacle::AMovingObstacle()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AMovingObstacle::BeginPlay()
{
	Super::BeginPlay();
	StartLocation = GetActorLocation();
}

void AMovingObstacle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bIsActive) return;

	ElapsedTime += DeltaTime;

	// 0~1 사이로 부드럽게 왕복 (sin 기반)
	float Alpha = (FMath::Sin(ElapsedTime * MoveSpeed * PI) + 1.f) * 0.5f;
	FVector Offset = MoveDirection.GetSafeNormal() * MoveDistance * Alpha;
	SetActorLocation(StartLocation + Offset);
}

void AMovingObstacle::SetActive(bool bActive)
{
	bIsActive = bActive;
}

void AMovingObstacle::Reset()
{
	ElapsedTime = 0.f;
	SetActorLocation(StartLocation);
}
