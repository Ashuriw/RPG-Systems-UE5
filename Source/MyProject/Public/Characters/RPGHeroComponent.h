// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Mode/FreeLook/RPGCameraMode_FreeLook.h"
#include "RPGHeroComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class MYPROJECT_API URPGHeroComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	URPGHeroComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RPGCamera|Config")
	TObjectPtr<URPGCameraModeConfig_FreeLook> FreeLookModeConfig;

protected:
	// Called when the game starts
	virtual void OnRegister() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
