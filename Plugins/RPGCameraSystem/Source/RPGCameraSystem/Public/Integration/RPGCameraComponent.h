// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Core/RPGCameraTypes.h"
#include "Camera/CameraComponent.h"
#include "Mode/RPGCameraMode.h"
#include "Mode/RPGCameraModeStack.h"
#include "PreventPenetration/RPGCameraPenetrationPreventer.h"
#include "Mode/FreeLook/RPGCameraModeConfig_FreeLook.h"
#include "RPGCameraComponent.generated.h"


/**
 * RPGCameraComponent - 项目中的一个相机位（相机管线的最上层，即L1，由独占栈顶的镜头来决定产出的POV）
 * 语义上是决定相机最终位姿的一个候选者，同时拥有FreeLook作为角色的固有属性，并向外提供接口
 * 继承UCameraComponent的参数
 * 拥有镜头栈，理念是：外面想要用相机的只管Push镜头，冲突由镜头参数在栈内部自行解决
 * 栈默认淡入淡出
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class RPGCAMERASYSTEM_API URPGCameraComponent : public UCameraComponent
{
    GENERATED_BODY()

public:
    URPGCameraComponent();

    // ---- 配置 ----
    /** 优先级树的配置*/
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RPGCamera|Config")
    TObjectPtr<URPGCameraTagPriorityAsset> PriorityAsset;

    /** 避障器 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "RPGCamera|Config")
	TObjectPtr<URPGCameraPenetrationPreventer> PenetrationPreventer;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RPGCamera|Config")
    TObjectPtr<URPGCameraModeConfig_FreeLook> FreeLookModeConfig;

    // ---- 生命周期 ----
protected:
	virtual void OnRegister() override;

public:
    // ========================================
    // 引擎接口
    // ========================================
    virtual void GetCameraView(float DeltaTime, FMinimalViewInfo& DesiredView) override;

    // ========================================
    // 镜头栈
    // ========================================
    /** 只允许Push类，而不允许Push实例，语义上Mode是栈的内部状态，外部无权访问，想要持续控制需要Mode自己去读公共属性*/
    UFUNCTION(BlueprintCallable, Category = "RPGCamera|Mode")
    FRPGCameraModeHandle PushMode(TSubclassOf<URPGCameraMode> ModeClass, URPGCameraModeConfig* Config);

    UFUNCTION(BlueprintCallable, Category = "RPGCamera|Mode")
    void PopMode(FRPGCameraModeHandle Handle);

    UFUNCTION(BlueprintPure, Category = "RPGCamera|Mode")
    FGameplayTag GetActiveTag() const;

    UFUNCTION(BlueprintPure, Category = "RPGCamera|Mode")
    bool IsModeActive(FGameplayTag Tag) const;

    // ========================================
    // 避障器
    // ========================================
	void ActivatePenetrationPreventer(bool bActivate) { PenetrationPreventer->bPreventPenetration = bActivate; }

    // ========================================
    // 查询接口
    // ========================================
    UFUNCTION(BlueprintCallable, Category = "RPGCamera|Query")
    FRPGCameraPose GetCameraPose() const { return CachedPose; }

	UFUNCTION(Blueprintable, Category = "RPGCamera|Query")
    AActor* GetTargetActor() const { return GetOwner(); }

private:
    //镜头栈
    UPROPERTY(Transient)
	TObjectPtr<URPGCameraModeStack> ModeStack;
    UPROPERTY(Transient)
    TArray<TObjectPtr<URPGCameraMode>> ModeInstances;
    FRPGCameraPose CachedPose;

	URPGCameraMode* GetCameraModeInstance(TSubclassOf<URPGCameraMode> ModeClass, URPGCameraModeConfig* Config);
};

