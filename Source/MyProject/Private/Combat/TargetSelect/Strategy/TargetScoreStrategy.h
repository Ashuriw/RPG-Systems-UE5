#pragma once

#include "CoreMinimal.h"
#include "Combat/TargetSelect/Data/TargetSelectionParams.h"
#include "TargetScoreStrategy.generated.h"

UCLASS(Abstract, Blueprintable, BlueprintType, EditInlineNew, CollapseCategories)
class UTargetScoreStrategy : public UObject
{
    GENERATED_BODY()

public:
    virtual float ScoreTarget(AActor* Candidate, AActor* SelectorOwner,
        const FTargetSelectionParams& Params) const;
};