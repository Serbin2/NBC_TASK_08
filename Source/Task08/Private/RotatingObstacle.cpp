// Fill out your copyright notice in the Description page of Project Settings.

#include "RotatingObstacle.h"

ARotatingObstacle::ARotatingObstacle()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ARotatingObstacle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bIsActive) return;

	FRotator Delta = RotationRate * RotationSpeed * DeltaTime;
	AddActorLocalRotation(Delta);
}

void ARotatingObstacle::SetActive(bool bActive)
{
	bIsActive = bActive;
}

void ARotatingObstacle::Reset()
{
	SetActorRotation(FRotator::ZeroRotator);
}
