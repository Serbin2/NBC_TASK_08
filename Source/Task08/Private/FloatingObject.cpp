// Fill out your copyright notice in the Description page of Project Settings.


#include "Task08/Public/FloatingObject.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
AFloatingObject::AFloatingObject()
{
	PrimaryActorTick.bCanEverTick = true;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	RootComponent = MeshComponent;
}

// Called every frame
void AFloatingObject::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	RunningTime += DeltaTime;
	float DeltaZ = FMath::Cos(RunningTime * FloatSpeed) * FloatAmplitude * DeltaTime;
	AddActorWorldOffset(FVector(0.f, 0.f, DeltaZ));
}

