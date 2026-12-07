#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "RPGTargetableInterface.generated.h"

UINTERFACE(MinimalAPI, Blueprintable, meta = (DisplayName = "RPG Targetable"))
class URPGTargetableInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 可被选择目标的接口
 */
class RPGTARGETSELECTION_API IRPGTargetableInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "RPGTarget")
	FVector GetTargetPoint() const;

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "RPGTarget")
	bool IsTargetable() const;

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "RPGTarget")
	void OnSelected(APawn* Selector);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "RPGTarget")
	void OnDeselected(APawn* Selector);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "RPGTarget")
	float GetThreatValue() const;
};
