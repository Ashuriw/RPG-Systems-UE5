#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "RPGCameraModeConfig.generated.h"


/**
 * 镜头模式配置基类（纯数据）
 * 派生具体配置类按模式类型扩展参数。
 * 配置可被多个模式实例复用；逻辑与参数解耦。
 */
UCLASS(BlueprintType)
class RPGCAMERASYSTEM_API URPGCameraModeConfig : public UDataAsset
{
	GENERATED_BODY()

public:
	/** 身份，必须在优先级树中注册 */
	UPROPERTY(EditAnywhere, Category = "Identity", meta = (Categories = "Camera"))
	FGameplayTag PrimaryTag;

	/** 越权：本模式优先级低于栈顶时，若含栈顶 Tag 则强行抢过 */
	UPROPERTY(EditAnywhere, Category = "Arbitration", meta = (Categories = "Camera"))
	FGameplayTagContainer CanBlockTags;

	UPROPERTY(EditAnywhere, Category = "Transition")
	float BlendInTime = 0.3f;

	UPROPERTY(EditAnywhere, Category = "Transition")
	float BlendOutTime = 0.3f;

	/** 播完自动 Pop（一次性演出） */
	UPROPERTY(EditAnywhere, Category = "Transition")
	bool bFinishAndPop = false;

#if WITH_EDITORONLY_DATA
	UPROPERTY(EditAnywhere, Category = "Debug")
	FString DesignerNote;
#endif
};

