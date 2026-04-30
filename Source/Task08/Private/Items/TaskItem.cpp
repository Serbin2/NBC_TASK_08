// Fill out your copyright notice in the Description page of Project Settings.

#include "Items/TaskItem.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "PlayerCharacter.h"
#include "Game/TaskGameState.h"

ATaskItem::ATaskItem()
{
	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	SphereCollision = CreateDefaultSubobject<USphereComponent>(TEXT("SphereCollision"));
	SphereCollision->SetupAttachment(SceneRoot);

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetupAttachment(SphereCollision);

	SphereCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	SphereCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	SphereCollision->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	SphereCollision->OnComponentBeginOverlap.AddDynamic(this, &ATaskItem::OnSphereOverlap);
}

void ATaskItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!IsOnGround())
	{
		UpdateMovement(DeltaTime);
	}
}

bool ATaskItem::IsOnGround() const
{
	const FVector Center = SphereCollision->GetComponentLocation();
	const float Radius = SphereCollision->GetScaledSphereRadius();

	FHitResult HitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	return GetWorld()->SweepSingleByChannel(
		HitResult,
		Center,
		Center + FVector(0.f, 0.f, -GroundCheckDistance),
		FQuat::Identity,
		ECC_WorldStatic,
		FCollisionShape::MakeSphere(Radius),
		QueryParams
	);
}

void ATaskItem::OnSphereOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	APlayerCharacter* Player = Cast<APlayerCharacter>(OtherActor);
	if (!IsValid(Player)) return;

	OnPickedUpByPlayer(Player);

	if (ATaskGameState* GS = GetWorld()->GetGameState<ATaskGameState>())
	{
		GS->OnItemCollected(this);
	}

	Destroy();
}

void ATaskItem::UpdateMovement(float DeltaTime)
{
	AddActorWorldOffset(FVector(0.f, 0.f, -FallSpeed * DeltaTime));
}
