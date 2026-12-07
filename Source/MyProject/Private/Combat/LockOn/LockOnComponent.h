// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Combat/TargetSelect/Data/TargetSelectionTypes.h"
#include "LockOnComponent.generated.h"

class UTargetSelectorComponent;

UCLASS( ClassGroup="Combat|LockOn", meta = (BlueprintSpawnableComponent))
class ULockOnComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	ULockOnComponent();

    // ===== 依赖 =====
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dependencies")
    TObjectPtr<UTargetSelectorComponent> TargetSelector;

	//=====接口=====
    UFUNCTION(BlueprintCallable, Category = "Dependencies")
	void SetTargetSelector(UTargetSelectorComponent* Selector);

	UFUNCTION(BlueprintCallable, Category = "LockOn")
	void EnableLockOn(bool bEnable);

    UFUNCTION(BlueprintCallable, Category = "LockOn")
    bool IsLockOnEnabled() const;

    UFUNCTION(BlueprintCallable, Category = "LockOn|Switch")
    bool SwitchTarget(ETargetSwitchDirection Direction, float StickMagnitude);

    // ===== 相机 =====
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
    float CameraInterpSpeed = 8.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
    float TargetPointZOffset = 30.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
    float PitchClampMin = -45.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
    float PitchClampMax = 45.f;

    // ===== 角色朝向 =====
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rotation")
    bool bLockActorRotation = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rotation")
    float ActorYawInterpSpeed = 12.f;

    // ===== 预测瞄准 =====
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Prediction")
    bool bEnableLeadPrediction = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Prediction",
        meta = (EditCondition = "bEnableLeadPrediction"))
    float ProjectileSpeed = 3000.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Prediction",
        meta = (EditCondition = "bEnableLeadPrediction"))
    float MaxPredictionTime = 2.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Prediction",
        meta = (EditCondition = "bEnableLeadPrediction"))
    float PredictionInterpSpeed = 5.f;

    UPROPERTY(EditAnywhere, Category = "LockOn|Switch")
    float SwitchCooldown = 0.18f;      // 两次切换最小间隔

    UPROPERTY(EditAnywhere, Category = "LockOn|Switch")
    float StickTriggerThreshold = 0.5f; // 摇杆越过这个值才切

    // ===== 移动重映射 =====
    UFUNCTION(BlueprintCallable, Category = "Movement")
    FVector GetLockOnMoveDirection(const FVector2D& Input) const;

protected:
	virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* ThisTickFunction) override;

private:
    void UpdateCamera(float DeltaTime);
    void UpdateActorRotation(float DeltaTime);
    FVector CalculateLeadPrediction(AActor* Target);

    FVector SmoothedPredictionOffset = FVector::ZeroVector;

    float LastSwitchTime = -10.f;
    bool bStickReleased = true;
};
