#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "TargetSelectionDefaults.h"
#include "TargetSelectionTypes.h"
#include "TargetSelectionOverrides.generated.h"

USTRUCT(BlueprintType)
struct FTargetSelectionOverrides
{
    GENERATED_BODY()

    // ===== 搜索 =====
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search",
        meta = (InlineEditConditionToggle))
    bool bOverride_SearchRadius = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search",
        meta = (EditCondition = "bOverride_SearchRadius"))
    float SearchRadius = FTargetSelectionDefaults::SearchRadius;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search",
        meta = (InlineEditConditionToggle))
    bool bOverride_MaxDistance = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search",
        meta = (EditCondition = "bOverride_MaxDistance"))
    float MaxDistance = FTargetSelectionDefaults::MaxDistance;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search",
        meta = (InlineEditConditionToggle))
    bool bOverride_bRequireFOV = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search",
        meta = (EditCondition = "bOverride_bRequireFOV"))
    bool bRequireFOV = FTargetSelectionDefaults::bRequireFOV;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search",
        meta = (InlineEditConditionToggle))
    bool bOverride_FOVDegrees = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search",
        meta = (EditCondition = "bOverride_FOVDegrees"))
    float FOVDegrees = FTargetSelectionDefaults::FOVDegrees;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search",
        meta = (InlineEditConditionToggle))
    bool bOverride_bRequireLOS = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search",
        meta = (EditCondition = "bOverride_bRequireLOS"))
    bool bRequireLOS = FTargetSelectionDefaults::bRequireLOS;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search",
        meta = (InlineEditConditionToggle))
    bool bOverride_LOSGraceTime = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search",
        meta = (EditCondition = "bOverride_LOSGraceTime"))
    float LOSGraceTime = FTargetSelectionDefaults::LOSGraceTime;

    // ===== 评分 =====
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scoring",
        meta = (InlineEditConditionToggle))
    bool bOverride_DistanceWeight = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scoring",
        meta = (EditCondition = "bOverride_DistanceWeight"))
    float DistanceWeight = FTargetSelectionDefaults::DistanceWeight;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scoring",
        meta = (InlineEditConditionToggle))
    bool bOverride_AngleWeight = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scoring",
        meta = (EditCondition = "bOverride_AngleWeight"))
    float AngleWeight = FTargetSelectionDefaults::AngleWeight;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scoring",
        meta = (InlineEditConditionToggle))
    bool bOverride_ThreatWeight = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scoring",
        meta = (EditCondition = "bOverride_ThreatWeight"))
    float ThreatWeight = FTargetSelectionDefaults::ThreatWeight;

    // ===== 历史 =====
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "History",
        meta = (InlineEditConditionToggle))
    bool bOverride_HistoryBonus = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "History",
        meta = (EditCondition = "bOverride_HistoryBonus"))
    float HistoryBonus = FTargetSelectionDefaults::HistoryBonus;

    // ===== 标签 =====
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Filter")
    ETagOverrideMode TagOverrideMode = ETagOverrideMode::Merge;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Filter")
    FGameplayTagContainer AdditionalRequiredTags;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Filter")
    FGameplayTagContainer AdditionalBlockedTags;
};