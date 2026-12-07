#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "RPGTargetSelectionDefaults.h"
#include "RPGTargetSelectionTypes.h"
#include "RPGTargetSelectionOverrides.generated.h"

/**
 * 用于特殊单位覆盖配置
 */
USTRUCT(BlueprintType)
struct RPGTARGETSELECTION_API FRPGTargetSelectionOverrides
{
	GENERATED_BODY()

	// ===== 探查相关 =====
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search", meta = (InlineEditConditionToggle))
	bool bOverride_SearchRadius = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search", meta = (EditCondition = "bOverride_SearchRadius"))
	float SearchRadius = 1500.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search", meta = (InlineEditConditionToggle))
	bool bOverride_MaxDistance = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search", meta = (EditCondition = "bOverride_MaxDistance"))
	float MaxDistance = 1500.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search", meta = (InlineEditConditionToggle))
	bool bOverride_bRequireFOV = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search", meta = (EditCondition = "bOverride_bRequireFOV"))
	bool bRequireFOV = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search", meta = (InlineEditConditionToggle))
	bool bOverride_FOVDegrees = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search", meta = (EditCondition = "bOverride_FOVDegrees"))
	float FOVDegrees = 160.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search", meta = (InlineEditConditionToggle))
	bool bOverride_bRequireLOS = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search", meta = (EditCondition = "bOverride_bRequireLOS"))
	bool bRequireLOS = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search", meta = (InlineEditConditionToggle))
	bool bOverride_LOSGraceTime = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search", meta = (EditCondition = "bOverride_LOSGraceTime"))
	float LOSGraceTime = 0.4f;

	// ===== 评分 =====
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scoring", meta = (InlineEditConditionToggle))
	bool bOverride_DistanceWeight = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scoring", meta = (EditCondition = "bOverride_DistanceWeight"))
	float DistanceWeight = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scoring", meta = (InlineEditConditionToggle))
	bool bOverride_AngleWeight = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scoring", meta = (EditCondition = "bOverride_AngleWeight"))
	float AngleWeight = 10.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scoring", meta = (InlineEditConditionToggle))
	bool bOverride_ThreatWeight = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scoring", meta = (EditCondition = "bOverride_ThreatWeight"))
	float ThreatWeight = 1.f;

	// ===== 历史 =====
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "History", meta = (InlineEditConditionToggle))
	bool bOverride_HistoryBonus = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "History", meta = (EditCondition = "bOverride_HistoryBonus"))
	float HistoryBonus = 50.f;

	// ===== Filter =====
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Filter")
	ERPGTagOverrideMode TagOverrideMode = ERPGTagOverrideMode::Merge;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Filter")
	FGameplayTagContainer AdditionalRequiredTags;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Filter")
	FGameplayTagContainer AdditionalBlockedTags;
};
