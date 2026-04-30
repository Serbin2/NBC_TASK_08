// Fill out your copyright notice in the Description page of Project Settings.

#include "Items/BombItem.h"
#include "PlayerCharacter.h"

void ABombItem::OnPickedUpByPlayer(APlayerCharacter* Player)
{
	Player->ReceiveDamage();
}
