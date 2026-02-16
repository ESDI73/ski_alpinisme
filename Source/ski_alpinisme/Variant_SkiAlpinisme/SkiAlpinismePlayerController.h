// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "SkiAlpinismePlayerController.generated.h"

class UInputMappingContext;
class UUserWidget;

/**
 *  Player Controller for the ski alpinisme variant.
 *  Manages input mapping contexts with optional mobile touch controls.
 *  Abstract: designers should create a Blueprint subclass.
 */
UCLASS(abstract, Config="Game")
class ASkiAlpinismePlayerController : public APlayerController
{
	GENERATED_BODY()

protected:

	/** Input Mapping Contexts applied for all platforms */
	UPROPERTY(EditAnywhere, Category="Input|Input Mappings")
	TArray<UInputMappingContext*> DefaultMappingContexts;

	/** Input Mapping Contexts excluded on mobile platforms */
	UPROPERTY(EditAnywhere, Category="Input|Input Mappings")
	TArray<UInputMappingContext*> MobileExcludedMappingContexts;

	/** Mobile controls widget class to spawn */
	UPROPERTY(EditAnywhere, Category="Input|Touch Controls")
	TSubclassOf<UUserWidget> MobileControlsWidgetClass;

	/** Pointer to the spawned mobile controls widget */
	UPROPERTY()
	TObjectPtr<UUserWidget> MobileControlsWidget;

	/** If true, forces UMG touch controls even on non-mobile platforms */
	UPROPERTY(EditAnywhere, Config, Category="Input|Touch Controls")
	bool bForceTouchControls = false;

protected:

	/** Gameplay initialization */
	virtual void BeginPlay() override;

	/** Input mapping context setup */
	virtual void SetupInputComponent() override;

	/** Returns true if the player should use UMG touch controls */
	bool ShouldUseTouchControls() const;
};
