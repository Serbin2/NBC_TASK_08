// Fill out your copyright notice in the Description page of Project Settings.


#include "Controller/TaskPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/Character.h"
#include "PlayerCharacter.h"

void ATaskPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputLocalPlayerSubsystem* InputSubsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());

	if (!IsValid(InputSubsystem))	return;

	for (UInputMappingContext* Context : InputMappingContexts)
	{
		InputSubsystem->AddMappingContext(Context, 0);
	}

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);
	if (!IsValid(EnhancedInputComponent))	return;

	EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ThisClass::Jump);
	EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ThisClass::StopJumping);
	EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ThisClass::Move);
	EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ThisClass::Look);
	EnhancedInputComponent->BindAction(ZoomAction, ETriggerEvent::Triggered, this, &ThisClass::Zoom);
}

void ATaskPlayerController::Jump()
{
	if (!IsValid(GetCharacter()))	return;

	GetCharacter()->Jump();
}

void ATaskPlayerController::StopJumping()
{
	if (!IsValid(GetCharacter()))	return;

	GetCharacter()->StopJumping();
}

void ATaskPlayerController::Move(const FInputActionValue& value)
{
	if (!IsValid(GetPawn()))	return;

	const FVector2D MovementVector = value.Get<FVector2D>();
	const FRotator YawRot(0.f, GetControlRotation().Yaw, 0.f);
	const FVector ForwardDir = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
	const FVector RightDir = FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y);

	GetPawn()->AddMovementInput(ForwardDir, MovementVector.X);
	GetPawn()->AddMovementInput(RightDir, MovementVector.Y);
}

void ATaskPlayerController::Look(const FInputActionValue& value)
{
	const FVector2D LookAxisVector = value.Get<FVector2D>();

	AddYawInput(LookAxisVector.X);
	AddPitchInput(LookAxisVector.Y);
}

void ATaskPlayerController::Zoom(const FInputActionValue& value)
{
	APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(GetCharacter());
	if (!IsValid(PlayerCharacter)) return;

	PlayerCharacter->ZoomCamera(value.Get<float>());
}