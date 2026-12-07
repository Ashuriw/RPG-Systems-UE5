#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "RPGTargetSelectionDefaults.h"
#include "RPGTargetSelectionTypes.h"
#include "GameplayTagContainer.h"
#include "RPGTargetSelectionDataAsset.generated.h"

class URPGTargetScoreStrategy;
struct FRPGTargetSelectionParams;

/**
 * 目标选择的参数配置
 */
UCLASS(BlueprintType, meta = (DisplayName = "RPG Target Selection Preset"))
class RPGTARGETSELECTION_API URPGTargetSelectionDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	// === 配置 ===
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Selection")
    ERPGTargetSelectionMode SelectionMode = FRPGTargetSelectionDefaults::DefaultMode;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Selection")
    float SearchRadius = FRPGTargetSelectionDefaults::SearchRadius;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Selection")
    float MaxDistance = FRPGTargetSelectionDefaults::MaxDistance;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Selection")
    float FOVDegrees = FRPGTargetSelectionDefaults::FOVDegrees;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Selection")
    bool bRequireLOS = FRPGTargetSelectionDefaults::bRequireLOS;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Selection")
    float LOSGraceTime = FRPGTargetSelectionDefaults::LOSGraceTime;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Selection")
    TEnumAsByte<ECollisionChannel> TraceChannel = FRPGTargetSelectionDefaults::TraceChannel;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Selection")
    TEnumAsByte<ECollisionChannel> DetectorChannel = FRPGTargetSelectionDefaults::DetectorChannel;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Selection")
    TArray<TSubclassOf<AActor>> TargetActorClasses;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Selection")
    bool bIgnoreDead = true;

    // === 评分 ===
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category = "Scoring")
    TObjectPtr<URPGTargetScoreStrategy> ScoreStrategy;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scoring")
    float DistanceWeight = FRPGTargetSelectionDefaults::DistanceWeight;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scoring")
    float AngleWeight = FRPGTargetSelectionDefaults::AngleWeight;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scoring")
    float ThreatWeight = FRPGTargetSelectionDefaults::ThreatWeight;

    // === 切换 ===
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Switching")
    float SwitchAngleThreshold = FRPGTargetSelectionDefaults::SwitchAngleThreshold;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Switching")
    bool bSwitchRespectFOV = FRPGTargetSelectionDefaults::bSwitchRespectFOV;

    // === 标签过滤 ===
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Filter")
    FGameplayTagContainer RequiredTargetTags;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Filter")
    FGameplayTagContainer BlockedTargetTags;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Filter")
    bool bRequireAllTags = false;

    // === 历史 ===
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "History")
    int32 MaxHistorySize = FRPGTargetSelectionDefaults::MaxHistorySize;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "History")
    float HistoryBonus = FRPGTargetSelectionDefaults::HistoryBonus;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "History")
    float HistoryDecayPerSecond = FRPGTargetSelectionDefaults::HistoryDecayPerSecond;

    void ApplyToParams(struct FRPGTargetSelectionParams& OutParams) const;
};
