#pragma once

#include "CoreMinimal.h"
#include "Engine/EngineTypes.h"
#include "GameplayTagContainer.h"
#include "TargetSelectionDefaults.h"
#include "TargetSelectionTypes.h"
#include "TargetSelectionParams.generated.h"

class UTargetScoreStrategy;

USTRUCT(BlueprintType)
struct FTargetSelectionParams
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Params")
    ETargetSelectionMode SelectionMode = FTargetSelectionDefaults::DefaultMode;

    UPROPERTY(BlueprintReadOnly, Category = "Params")
    float SearchRadius = FTargetSelectionDefaults::SearchRadius;

    UPROPERTY(BlueprintReadOnly, Category = "Params")
    float MaxDistance = FTargetSelectionDefaults::MaxDistance;

    UPROPERTY(BlueprintReadOnly, Category = "Params")
    bool bRequireFOV = FTargetSelectionDefaults::bRequireFOV;

    UPROPERTY(BlueprintReadOnly, Category = "Params")
    float FOVDegrees = FTargetSelectionDefaults::FOVDegrees;

    UPROPERTY(BlueprintReadOnly, Category = "Params")
    bool bRequireLOS = FTargetSelectionDefaults::bRequireLOS;

    UPROPERTY(BlueprintReadOnly, Category = "Params")
    float LOSGraceTime = FTargetSelectionDefaults::LOSGraceTime;

    UPROPERTY(BlueprintReadOnly, Category = "Params")
    TEnumAsByte<ECollisionChannel> TraceChannel = FTargetSelectionDefaults::TraceChannel;

    UPROPERTY(BlueprintReadOnly, Category = "Params")
    TEnumAsByte<ECollisionChannel> DetectorChannel = FTargetSelectionDefaults::DetectorChannel;

    UPROPERTY(BlueprintReadOnly, Category = "Params")
    TArray<TSubclassOf<AActor>> TargetActorClasses;

    UPROPERTY(BlueprintReadOnly, Category = "Params")
    bool bIgnoreDead = true;

    UPROPERTY(BlueprintReadOnly, Category = "Params")
    TObjectPtr<UTargetScoreStrategy> ScoreStrategy = nullptr;

    UPROPERTY(BlueprintReadOnly, Category = "Params")
    float DistanceWeight = FTargetSelectionDefaults::DistanceWeight;

    UPROPERTY(BlueprintReadOnly, Category = "Params")
    float AngleWeight = FTargetSelectionDefaults::AngleWeight;

    UPROPERTY(BlueprintReadOnly, Category = "Params")
    float ThreatWeight = FTargetSelectionDefaults::ThreatWeight;

    UPROPERTY(BlueprintReadOnly, Category = "Params")
    float SwitchAngleThreshold = FTargetSelectionDefaults::SwitchAngleThreshold;

    UPROPERTY(BlueprintReadOnly, Category = "Params")
    bool bSwitchRespectFOV = FTargetSelectionDefaults::bSwitchRespectFOV;

    UPROPERTY(BlueprintReadOnly, Category = "Params")
    FGameplayTagContainer RequiredTargetTags;

    UPROPERTY(BlueprintReadOnly, Category = "Params")
    FGameplayTagContainer BlockedTargetTags;

    UPROPERTY(BlueprintReadOnly, Category = "Params")
    bool bRequireAllTags = false;

    UPROPERTY(BlueprintReadOnly, Category = "Params")
    int32 MaxHistorySize = FTargetSelectionDefaults::MaxHistorySize;

    UPROPERTY(BlueprintReadOnly, Category = "Params")
    float HistoryBonus = FTargetSelectionDefaults::HistoryBonus;

    UPROPERTY(BlueprintReadOnly, Category = "Params")
    float HistoryDecayPerSecond = FTargetSelectionDefaults::HistoryDecayPerSecond;
};