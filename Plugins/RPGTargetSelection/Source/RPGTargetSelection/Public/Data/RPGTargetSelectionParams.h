#pragma once

#include "CoreMinimal.h"
#include "Engine/EngineTypes.h"
#include "GameplayTagContainer.h"
#include "RPGTargetSelectionDefaults.h"
#include "RPGTargetSelectionTypes.h"
#include "RPGTargetSelectionParams.generated.h"

class URPGTargetScoreStrategy;

/**
 * Fully-resolved set of parameters the selector actually runs on.
 * Produced by URPGTargetSelectionDataAsset::ApplyToParams + overrides,
 * then consumed read-only by URPGTargetSelectorComponent at runtime.
 */
USTRUCT(BlueprintType)
struct RPGTARGETSELECTION_API FRPGTargetSelectionParams
{
	GENERATED_BODY()

	// === Search ===
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Params")
	ERPGTargetSelectionMode SelectionMode = ERPGTargetSelectionMode::AutoScored;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Params")
	float SearchRadius = 1500.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Params")
	float MaxDistance = 1500.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Params")
	bool bRequireFOV = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Params")
	float FOVDegrees = 160.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Params")
	bool bRequireLOS = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Params")
	float LOSGraceTime = 0.4f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Params")
	TEnumAsByte<ECollisionChannel> TraceChannel = ECC_Visibility;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Params")
	TEnumAsByte<ECollisionChannel> DetectorChannel = ECC_WorldDynamic;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Params")
	TArray<TSubclassOf<AActor>> TargetActorClasses;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Params")
	bool bIgnoreDead = true;

	// === Scoring ===
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category = "Params")
	TObjectPtr<URPGTargetScoreStrategy> ScoreStrategy = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Params")
	float DistanceWeight = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Params")
	float AngleWeight = 10.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Params")
	float ThreatWeight = 1.f;

	// === Switching ===
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Params")
	float SwitchAngleThreshold = 30.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Params")
	bool bSwitchRespectFOV = true;

	// === Filter ===
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Params")
	FGameplayTagContainer RequiredTargetTags;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Params")
	FGameplayTagContainer BlockedTargetTags;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Params")
	bool bRequireAllTags = false;

	// === History ===
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Params")
	int32 MaxHistorySize = 5;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Params")
	float HistoryBonus = 50.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Params")
	float HistoryDecayPerSecond = 5.f;
};
