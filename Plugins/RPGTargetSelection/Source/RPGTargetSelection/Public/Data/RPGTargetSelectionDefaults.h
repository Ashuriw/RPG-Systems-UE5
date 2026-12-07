#pragma once

#include "CoreMinimal.h"
#include "Engine/EngineTypes.h"
#include "RPGTargetSelectionTypes.h"

/**
 *目标选择参数的默认值
 */
struct RPGTARGETSELECTION_API FRPGTargetSelectionDefaults
{
	// === Search ===
	static constexpr float SearchRadius = 1500.f;
	static constexpr float MaxDistance = 1500.f;
	static constexpr bool  bRequireFOV = true;
	static constexpr float FOVDegrees = 160.f;
	static constexpr bool  bRequireLOS = true;
	static constexpr float LOSGraceTime = 0.4f;
	static constexpr ECollisionChannel TraceChannel = ECC_Visibility;
	static const ECollisionChannel DetectorChannel = ECC_GameTraceChannel1;//需要自己配

	// === Scoring ===
	static constexpr float DistanceWeight = 0.5f;
	static constexpr float AngleWeight = 10.f;
	static constexpr float ThreatWeight = 1.f;
	static constexpr float HealthWeight = 0.f;

	// === Switching ===
	static constexpr float SwitchAngleThreshold = 30.f;
	static constexpr bool  bSwitchRespectFOV = true;

	// === History ===
	static constexpr int32 MaxHistorySize = 5;
	static constexpr float HistoryBonus = 50.f;
	static constexpr float HistoryDecayPerSecond = 5.f;

	// === Mode ===
	static constexpr ERPGTargetSelectionMode DefaultMode = ERPGTargetSelectionMode::AutoScored;
};
