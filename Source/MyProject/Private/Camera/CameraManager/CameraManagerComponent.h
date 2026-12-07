// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Camera/CameraManager/Interface/CameraControlRequest.h"
#include "UObject/WeakInterfacePtr.h"
#include "CameraManagerComponent.generated.h"

class USpringArmComponent;

USTRUCT(BlueprintType)
struct FCameraRequestEntry
{
	GENERATED_BODY()

public:
	TWeakInterfacePtr<ICameraControlRequest> Request;  // 实现 ICameraControlRequest 的对象
	FName Flag;                       // 请求标识

	ICameraControlRequest* Get() const{ return Request.Get();}
};

UCLASS( ClassGroup="Camera|CameraManager", meta = (BlueprintSpawnableComponent) )
class UCameraManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UCameraManagerComponent();

	// 栈空时的默认行为开关
	UPROPERTY(EditAnywhere, Category = "Camera|Default")
	bool bEnableDefaultFallback = true;

	// 默认回归的目标旋转（相对旋转）
	UPROPERTY(EditAnywhere, Category = "Camera|Default")
	FRotator DefaultRelativeRotation = FRotator(-30.f, 0.f, 0.f);

	// 默认回归的插值速度
	UPROPERTY(EditAnywhere, Category = "Camera|Default")
	float DefaultFallbackInterpSpeed = 5.f;

	// 初始化：必须在 BeginPlay 时调用，传入 SpringArm
	void Initialize(USpringArmComponent* InSpringArm);

	// 压栈：请求控制摄像机
	void PushRequest(ICameraControlRequest* Request, FName Flag);

	// 出栈：通过 Flag 移除指定请求
	void PopRequest(FName Flag);

	bool HasAnyRequest() const { return RequestStack.Num() > 0; }
	FName GetTopFlag() const;
	int32 GetTopPriority() const;

	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	UPROPERTY()
	TArray<FCameraRequestEntry> RequestStack;

	UPROPERTY()
	TWeakObjectPtr<USpringArmComponent> SpringArm = nullptr;

	void SortStack();            // 按优先级升序，同优先级后入优先
	void ApplyTopRequest(float DeltaTime);
	void ApplyDefaultFallback(float DeltaTime);
		
};
