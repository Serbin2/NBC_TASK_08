// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FloatingObject.generated.h"

class UStaticMeshComponent;

UCLASS(Blueprintable)
class TASK08_API AFloatingObject : public AActor
{
	GENERATED_BODY()

public:
	AFloatingObject();

public:
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	TObjectPtr<UStaticMeshComponent> MeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Floating")
	float FloatAmplitude = 50.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Floating")
	float FloatSpeed = 2.f;

private:
	float RunningTime = 0.f;
};
