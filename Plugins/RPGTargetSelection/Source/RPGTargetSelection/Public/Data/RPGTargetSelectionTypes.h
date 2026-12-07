#pragma once

#include "CoreMinimal.h"
#include "RPGTargetSelectionTypes.generated.h"

/**
 * How the selector picks a target among valid candidates.
 */
UENUM(BlueprintType)
enum class ERPGTargetSelectionMode : uint8
{
	Manual        UMETA(DisplayName = "Manual"),
	AutoNearest   UMETA(DisplayName = "Nearest Distance"),
	AutoAngle     UMETA(DisplayName = "Screen Center (Angle)"),
	AutoScored    UMETA(DisplayName = "Weighted Score"),
	AutoThreat    UMETA(DisplayName = "Threat Value"),
};

/**
 * How runtime/inline tag overrides combine with the preset's tag containers.
 */
UENUM(BlueprintType)
enum class ERPGTagOverrideMode : uint8
{
	Merge   UMETA(DisplayName = "Merge with Preset"),
	Replace UMETA(DisplayName = "Replace Preset"),
};

/**
 * Direction used when cycling between locked targets.
 */
UENUM(BlueprintType)
enum class ERPGTargetSwitchDirection : uint8
{
	Left  UMETA(DisplayName = "Left"),
	Right UMETA(DisplayName = "Right"),
};
