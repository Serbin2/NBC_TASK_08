// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "../BlockingObject.h"
#include "MovingObstacle.generated.h"

UCLASS(Blueprintable)
class TASK08_API AMovingObstacle : public ABlockingObject
{
	GENERATED_BODY()

public:
	AMovingObstacle();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	/** 이동 방향 (로컬 기준, 정규화 자동 처리) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obstacle|Movement")
	FVector MoveDirection = FVector(1.f, 0.f, 0.f);

	/** 왕복 이동 거리 (단방향 최대 거리, cm) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obstacle|Movement")
	float MoveDistance = 300.f;

	/** 이동 속도 배율 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obstacle|Movement")
	float MoveSpeed = 1.f;

	/** false이면 이동 일시정지 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obstacle|Movement")
	bool bIsActive = true;

	/** 게임모드에서 활성화/비활성화 제어용 */
	UFUNCTION(BlueprintCallable, Category = "Obstacle")
	virtual void SetActive(bool bActive) override;

	/** 원점 위치로 복귀하고 경과 시간 초기화 */
	UFUNCTION(BlueprintCallable, Category = "Obstacle")
	virtual void Reset() override;

private:
	FVector StartLocation;
	float ElapsedTime = 0.f;
};
