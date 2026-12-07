#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "TargetableInterface.generated.h"

UINTERFACE(MinimalAPI, Blueprintable)
class UTargetableInterface : public UInterface
{
    GENERATED_BODY()
};

class ITargetableInterface
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Target")
    FVector GetTargetPoint() const;

    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Target")
    bool IsTargetable() const;

    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Target")
    void OnSelected(APawn* Selector);

    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Target")
    void OnDeselected(APawn* Selector);

    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Target")
    float GetThreatValue() const;
};