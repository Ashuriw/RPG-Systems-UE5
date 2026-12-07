#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "CameraControlRequest.generated.h"

class USpringArmComponent;

// 摄像机控制请求接口
UINTERFACE(MinimalAPI, Blueprintable)
class UCameraControlRequest : public UInterface
{
    GENERATED_BODY()
};

class ICameraControlRequest : public IInterface
{
    GENERATED_BODY()

public:
    // 获取优先级（越高越优先）
    UFUNCTION(BlueprintNativeEvent, Category = "Camera")
    int32 GetPriority() const;
    virtual int32 GetPriority_Implementation() const { return 0; }

    // 获取UObject指针（用于弱引用管理）
    // 蓝图实现时：直接返回 "Self" 节点即可
    UFUNCTION(BlueprintNativeEvent, Category = "Camera")
    UObject* GetRequestObject() const;
    virtual UObject* GetRequestObject_Implementation() const { return nullptr; }

    // 每帧更新：请求者在此实现具体的摄像机控制逻辑
    UFUNCTION(BlueprintNativeEvent, Category = "Camera")
    void UpdateCamera(float DeltaTime, USpringArmComponent* SpringArm);
    virtual void UpdateCamera_Implementation(float DeltaTime, USpringArmComponent* SpringArm) {}

    // 获得控制权时调用
    UFUNCTION(BlueprintNativeEvent, Category = "Camera")
    void OnAcquired(USpringArmComponent* SpringArm);
    virtual void OnAcquired_Implementation(USpringArmComponent* SpringArm) {}

    // 失去控制权时调用
    UFUNCTION(BlueprintNativeEvent, Category = "Camera")
    void OnReleased(USpringArmComponent* SpringArm);
    virtual void OnReleased_Implementation(USpringArmComponent* SpringArm) {}
};