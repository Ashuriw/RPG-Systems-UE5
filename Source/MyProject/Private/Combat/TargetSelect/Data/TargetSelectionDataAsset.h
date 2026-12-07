// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "TargetSelectionDefaults.h"
#include "Combat/TargetSelect/Strategy/TargetScoreStrategy.h"
#include "GameplayTagContainer.h"
#include "TargetSelectionDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class UTargetSelectionDataAsset : public UDataAsset
{
	GENERATED_BODY()
	
public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Selection")
    ETargetSelectionMode SelectionMode = FTargetSelectionDefaults::DefaultMode;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Selection")
    float SearchRadius = FTargetSelectionDefaults::SearchRadius;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Selection")
    float MaxDistance = FTargetSelectionDefaults::MaxDistance;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Selection")
    float FOVDegrees = FTargetSelectionDefaults::FOVDegrees;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Selection")
    bool bRequireLOS = FTargetSelectionDefaults::bRequireLOS;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Selection")
    float LOSGraceTime = FTargetSelectionDefaults::LOSGraceTime;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Selection")
    TEnumAsByte<ECollisionChannel> TraceChannel = FTargetSelectionDefaults::TraceChannel;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Selection")
    TArray<TSubclassOf<AActor>> TargetActorClasses;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Selection")
    bool bIgnoreDead = true;

    // === 评分 ===
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category = "Scoring")
    TObjectPtr<UTargetScoreStrategy> ScoreStrategy;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scoring")
    float DistanceWeight = FTargetSelectionDefaults::DistanceWeight;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scoring")
    float AngleWeight = FTargetSelectionDefaults::AngleWeight;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scoring")
    float ThreatWeight = FTargetSelectionDefaults::ThreatWeight;

    // === 切换 ===
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Switching")
    float SwitchAngleThreshold = FTargetSelectionDefaults::SwitchAngleThreshold;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Switching")
    bool bSwitchRespectFOV = FTargetSelectionDefaults::bSwitchRespectFOV;

    // === 标签过滤 ===
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Filter")
    FGameplayTagContainer RequiredTargetTags;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Filter")
    FGameplayTagContainer BlockedTargetTags;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Filter")
    bool bRequireAllTags = false;

    // === 历史 ===
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "History")
    int32 MaxHistorySize = FTargetSelectionDefaults::MaxHistorySize;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "History")
    float HistoryBonus = FTargetSelectionDefaults::HistoryBonus;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "History")
    float HistoryDecayPerSecond = FTargetSelectionDefaults::HistoryDecayPerSecond;

    void ApplyToParams(struct FTargetSelectionParams& OutParams) const;
};
