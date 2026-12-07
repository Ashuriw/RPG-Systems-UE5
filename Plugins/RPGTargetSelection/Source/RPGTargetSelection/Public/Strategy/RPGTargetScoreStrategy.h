#pragma once

#include "CoreMinimal.h"
#include "Data/RPGTargetSelectionParams.h"
#include "RPGTargetScoreStrategy.generated.h"

/**
 * 目标选择的策略模式基类
 */
UCLASS(Abstract, Blueprintable, BlueprintType, EditInlineNew, CollapseCategories,
	meta = (DisplayName = "RPG Target Score Strategy"))
class RPGTARGETSELECTION_API URPGTargetScoreStrategy : public UObject
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "RPGTarget")
	float ScoreTarget(AActor* Candidate, AActor* SelectorOwner,
		const FRPGTargetSelectionParams& Params) const;
};
