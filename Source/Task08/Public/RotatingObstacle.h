// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "../BlockingObject.h"
#include "RotatingObstacle.generated.h"

UCLASS(Blueprintable)
class TASK08_API ARotatingObstacle : public ABlockingObject
{
	GENERATED_BODY()

public:
	ARotatingObstacle();

	virtual void Tick(float DeltaTime) override;

	/** 초당 회전 속도 (도/초) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obstacle|Rotation")
	float RotationSpeed = 90.f;

	/** 회전 축 벡터 (정규화 권장: X=Roll, Y=Pitch, Z=Yaw) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obstacle|Rotation")
	FRotator RotationRate = FRotator(0.f, 1.f, 0.f);

	/** false이면 회전 일시정지 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obstacle|Rotation")
	bool bIsActive = true;

	/** 게임모드에서 활성화/비활성화 제어용 */
	UFUNCTION(BlueprintCallable, Category = "Obstacle")
	virtual void SetActive(bool bActive) override;

	UFUNCTION(BlueprintCallable, Category = "Obstacle")
	virtual void Reset() override;
};
