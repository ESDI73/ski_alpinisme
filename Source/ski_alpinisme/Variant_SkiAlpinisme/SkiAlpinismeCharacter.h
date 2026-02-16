// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SkiAlpinismeTerrainTypes.h"
#include "SkiAlpinismeCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputAction;
class USkiAlpinismeTerrainQuery;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogSkiAlpinismeCharacter, Log, All);

/**
 *  Third Person Character with terrain awareness for ski alpinisme.
 *  Queries the terrain subsystem every frame and exposes the current
 *  terrain state to Blueprint for gameplay logic and visual feedback.
 *  Abstract: designers should create a Blueprint subclass.
 */
UCLASS(abstract)
class ASkiAlpinismeCharacter : public ACharacter
{
	GENERATED_BODY()

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta=(AllowPrivateAccess="true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta=(AllowPrivateAccess="true"))
	UCameraComponent* FollowCamera;

protected:

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* LookAction;

	/** Mouse Look Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* MouseLookAction;

	/** Current terrain state, updated each frame */
	UPROPERTY(BlueprintReadOnly, Category="Terrain")
	FTerrainQueryResult CurrentTerrainState;

	/** Previous mountain zone, used to detect zone changes */
	EMountainZone PreviousMountainZone = EMountainZone::Valley;

public:

	/** Constructor */
	ASkiAlpinismeCharacter();

protected:

	/** Initialization */
	virtual void BeginPlay() override;

	/** Per-frame update */
	virtual void Tick(float DeltaTime) override;

	/** Initialize input action bindings */
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);

public:

	/** Handles move inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);

	/** Handles look inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoLook(float Yaw, float Pitch);

	/** Handles jump pressed inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpStart();

	/** Handles jump released inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpEnd();

protected:

	/** Updates the cached terrain state by querying the terrain subsystem */
	void UpdateTerrainState();

	/** Blueprint event fired when the terrain state changes significantly */
	UFUNCTION(BlueprintImplementableEvent, Category="Terrain")
	void BP_OnTerrainStateChanged(const FTerrainQueryResult& NewState);

	/** Blueprint event fired when the character enters a new mountain zone */
	UFUNCTION(BlueprintImplementableEvent, Category="Terrain")
	void BP_OnZoneChanged(EMountainZone NewZone, EMountainZone PreviousZone);

	/** Cached terrain query subsystem */
	UPROPERTY()
	TObjectPtr<USkiAlpinismeTerrainQuery> TerrainQuery;

public:

	/** Returns CameraBoom subobject */
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }

	/** Returns FollowCamera subobject */
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }

	/** Returns the current terrain state */
	UFUNCTION(BlueprintPure, Category="Terrain")
	const FTerrainQueryResult& GetCurrentTerrainState() const { return CurrentTerrainState; }
};
