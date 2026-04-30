// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TaskItem.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class APlayerCharacter;

UCLASS(Blueprintable)
class TASK08_API ATaskItem : public AActor
{
	GENERATED_BODY()

public:
	ATaskItem();

protected:
	virtual void Tick(float DeltaTime) override;

	virtual void UpdateMovement(float DeltaTime);
	//	아이템별 기능 여기에 재정의
	virtual void OnPickedUpByPlayer(APlayerCharacter* Player) {}

private:
	UFUNCTION()
	void OnSphereOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	bool IsOnGround() const;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float GroundCheckDistance = 5.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USphereComponent> SphereCollision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> MeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float FallSpeed = 200.f;
};
