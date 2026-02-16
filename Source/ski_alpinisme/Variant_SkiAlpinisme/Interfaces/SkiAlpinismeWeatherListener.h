// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "SkiAlpinismeWeatherTypes.h"
#include "SkiAlpinismeWeatherListener.generated.h"

/**
 *  Interface for actors that want to be notified of weather changes.
 */
UINTERFACE(MinimalAPI, BlueprintType)
class USkiAlpinismeWeatherListener : public UInterface
{
	GENERATED_BODY()
};

class ISkiAlpinismeWeatherListener
{
	GENERATED_BODY()

public:

	/** Called when the weather state changes */
	UFUNCTION(BlueprintNativeEvent, Category="Ski Alpinisme|Weather")
	void OnWeatherChanged(const FSkiWeatherState& NewWeatherState);
};
