// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"


// Sets default values
APlayerCharacter::APlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	
	//	Components/CapsuleComponent.h
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	bUseControllerRotationYaw = true;

	//	GameFramework/CharacterMovementComponent.h
	GetCharacterMovement()->bOrientRotationToMovement = false;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
	JumpMaxCount = 2;
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.f;

	//	GameFramework/SpringArmComponent.h
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>("CameraBoom");
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 600.f;
	CameraBoom->bUsePawnControlRotation = true;

	//	Camera/CameraComponent.h
	FollowCamera = CreateDefaultSubobject<UCameraComponent>("FollowCamera");
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
}

void APlayerCharacter::Jump()
{
	if (!GetCharacterMovement()->IsMovingOnGround())
	{
		bCanDoubleJump = false;
	}
	Super::Jump();
}

void APlayerCharacter::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);
	bCanDoubleJump = true;
}

void APlayerCharacter::AddCoin()
{
	CoinScore++;
}

void APlayerCharacter::ReceiveDamage()
{
	HP--;
}

void APlayerCharacter::ZoomCamera(float ZoomDelta)
{
	if (!IsValid(CameraBoom)) return;

	float NewLength = FMath::Clamp(CameraBoom->TargetArmLength - ZoomDelta * ZoomStep, ZoomMin, ZoomMax);
	CameraBoom->TargetArmLength = NewLength;
}
