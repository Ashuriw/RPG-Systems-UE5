#pragma once

#include "CoreMinimal.h"
#include "TargetSelectionTypes.generated.h"

/**
 * 目标选择模式
 */
UENUM(BlueprintType)
enum class ETargetSelectionMode : uint8
{
    Manual         UMETA(DisplayName = "Manual"),
    AutoNearest    UMETA(DisplayName = "Nearest Distance"),
    AutoAngle      UMETA(DisplayName = "Screen Center (Angle)"),
    AutoScored     UMETA(DisplayName = "Weighted Score"),
    AutoThreat     UMETA(DisplayName = "Threat Value"),
};

/**
 * 标签覆盖模式
 */
UENUM(BlueprintType)
enum class ETagOverrideMode : uint8
{
    Merge    UMETA(DisplayName = "Merge with Preset"),
    Replace  UMETA(DisplayName = "Replace Preset"),
};

/**
 * 目标切换方向
 */
UENUM(BlueprintType)
enum class ETargetSwitchDirection : uint8
{
    Left  UMETA(DisplayName = "Left"),
    Right UMETA(DisplayName = "Right"),
};