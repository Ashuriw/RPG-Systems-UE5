// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Integration/RPGCameraComponent.h"
#include "RPGCharacter.generated.h"

struct FInputActionValue;
class UTargetSelectorComponent;
class ULockOnComponent;

UCLASS()
class MYPROJECT_API ARPGCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ARPGCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void Move(const FInputActionValue& Value);
	virtual void Jump(const FInputActionValue& Value);
	virtual void Look(const FInputActionValue& Value);
	virtual void LockOn(const FInputActionValue& Value);
	virtual void SwitchTarget(const FInputActionValue& Value);
	virtual void MouseSwitchTargetLeft(const FInputActionValue& Value);
	virtual void MouseSwitchTargetRight(const FInputActionValue& Value);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category = "Combat|TargetSelector")
	TObjectPtr<UTargetSelectorComponent> TargetSelectorComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat|LockOn")
	TObjectPtr<ULockOnComponent> LockOnComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<URPGCameraComponent> CameraComponent;

private:
	bool IsLockedOn()const;
};
