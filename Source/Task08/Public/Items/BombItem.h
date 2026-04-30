// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Items/TaskItem.h"
#include "BombItem.generated.h"

UCLASS(Blueprintable)
class TASK08_API ABombItem : public ATaskItem
{
	GENERATED_BODY()

protected:
	virtual void OnPickedUpByPlayer(APlayerCharacter* Player) override;
};
