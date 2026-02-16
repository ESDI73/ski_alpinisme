// Copyright Epic Games, Inc. All Rights Reserved.


#include "SkiAlpinismeCharacter.h"
#include "SkiAlpinismeTerrainQuery.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"

DEFINE_LOG_CATEGORY(LogSkiAlpinismeCharacter);

ASkiAlpinismeCharacter::ASkiAlpinismeCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(35.0f, 90.0f);

	// configure character movement
	GetCharacterMovement()->MaxWalkSpeed = 600.0f;

	// create the camera boom
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 300.0f;
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->bEnableCameraLag = true;
	CameraBoom->bEnableCameraRotationLag = true;

	// create the follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
}

void ASkiAlpinismeCharacter::BeginPlay()
{
	Super::BeginPlay();

	// cache the terrain query subsystem
	TerrainQuery = GetWorld()->GetSubsystem<USkiAlpinismeTerrainQuery>();

	if (!TerrainQuery)
	{
		UE_LOG(LogSkiAlpinismeCharacter, Warning, TEXT("TerrainQuery subsystem not available."));
	}
}

void ASkiAlpinismeCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	UpdateTerrainState();
}

void ASkiAlpinismeCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (MoveAction)
		{
			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ASkiAlpinismeCharacter::Move);
		}

		if (LookAction)
		{
			EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ASkiAlpinismeCharacter::Look);
		}

		if (MouseLookAction)
		{
			EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &ASkiAlpinismeCharacter::Look);
		}

		if (JumpAction)
		{
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ASkiAlpinismeCharacter::DoJumpStart);
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ASkiAlpinismeCharacter::DoJumpEnd);
		}
	}
}

void ASkiAlpinismeCharacter::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();
	DoMove(MovementVector.X, MovementVector.Y);
}

void ASkiAlpinismeCharacter::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void ASkiAlpinismeCharacter::DoMove(float Right, float Forward)
{
	if (GetController() == nullptr)
	{
		return;
	}

	// find out which way is forward
	const FRotator Rotation = GetController()->GetControlRotation();
	const FRotator YawRotation(0, Rotation.Yaw, 0);

	// get forward and right direction vectors
	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	// add movement input
	AddMovementInput(ForwardDirection, Forward);
	AddMovementInput(RightDirection, Right);
}

void ASkiAlpinismeCharacter::DoLook(float Yaw, float Pitch)
{
	AddControllerYawInput(Yaw);
	AddControllerPitchInput(Pitch);
}

void ASkiAlpinismeCharacter::DoJumpStart()
{
	Jump();
}

void ASkiAlpinismeCharacter::DoJumpEnd()
{
	StopJumping();
}

void ASkiAlpinismeCharacter::UpdateTerrainState()
{
	if (!TerrainQuery)
	{
		return;
	}

	const FTerrainQueryResult NewState = TerrainQuery->QueryTerrain(GetActorLocation());

	if (NewState.bIsValid)
	{
		CurrentTerrainState = NewState;
		BP_OnTerrainStateChanged(CurrentTerrainState);

		// check for zone change
		if (CurrentTerrainState.MountainZone != PreviousMountainZone)
		{
			UE_LOG(LogSkiAlpinismeCharacter, Log, TEXT("Zone changed: %s -> %s"),
				*UEnum::GetValueAsString(PreviousMountainZone),
				*UEnum::GetValueAsString(CurrentTerrainState.MountainZone));

			BP_OnZoneChanged(CurrentTerrainState.MountainZone, PreviousMountainZone);
			PreviousMountainZone = CurrentTerrainState.MountainZone;
		}
	}
}
