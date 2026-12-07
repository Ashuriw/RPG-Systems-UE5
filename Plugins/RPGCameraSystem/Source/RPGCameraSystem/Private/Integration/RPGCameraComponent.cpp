// Fill out your copyright notice in the Description page of Project Settings.


#include "Integration/RPGCameraComponent.h"
#include "Mode/RPGCameraMode.h"
#include "Mode/FreeLook/RPGCameraMode_FreeLook.h"

URPGCameraComponent::URPGCameraComponent()
{
    PrimaryComponentTick.bCanEverTick = false;

    PenetrationPreventer = CreateDefaultSubobject<URPGCameraPenetrationPreventer>(TEXT("PenetrationPreventer"));
    check(PenetrationPreventer);
    FreeLookModeConfig = CreateDefaultSubobject<URPGCameraModeConfig_FreeLook>(TEXT("FreeLookModeConfig"));
    check(FreeLookModeConfig);
}


// ========================================
// 初始化 
// ========================================
void URPGCameraComponent::OnRegister()
{
	Super::OnRegister();

    if (!ModeStack)
    {
        ModeStack = NewObject<URPGCameraModeStack>(this);
        check(ModeStack);
    }
    if (PriorityAsset)
    {
		ModeStack->SetPriorityAsset(PriorityAsset);
    }
    PushMode(URPGCameraMode_FreeLook::StaticClass(), FreeLookModeConfig);
}
// ========================================
// 引擎接口
// ========================================
void URPGCameraComponent::GetCameraView(float DeltaTime, FMinimalViewInfo& DesiredView)
{
    Super::GetCameraView(DeltaTime, DesiredView);

	//镜头栈更新
    UWorld* World = GetWorld();
    ModeStack->Update(DeltaTime, World);
    FRPGCameraPose DesiredPose = ModeStack->GetPose();

    //避障
	PenetrationPreventer->UpdatePreventPenetration(DeltaTime, DesiredPose);

    DesiredView.Location = DesiredPose.Position;
    DesiredView.Rotation = DesiredPose.Rotation.Rotator();
    DesiredView.FOV      = DesiredPose.FOV;
}

// ========================================
// 镜头栈接口
// ========================================
FRPGCameraModeHandle URPGCameraComponent::PushMode(TSubclassOf<URPGCameraMode> ModeClass, URPGCameraModeConfig* Config)
{
    if (!ModeClass) return FRPGCameraModeHandle();

    URPGCameraMode* Mode = GetCameraModeInstance(ModeClass, Config);
    if (!Mode ||!Mode->VerifyConfig()|| !Mode->GetTag().IsValid())
    {
        UE_LOG(LogTemp, Warning, TEXT("[RPGCamera] PushMode failed: invalid mode or tag"));
        return FRPGCameraModeHandle();
    }

    return ModeStack->Push(Mode);
}

void URPGCameraComponent::PopMode(FRPGCameraModeHandle Handle)
{
    ModeStack->Pop(Handle);
}

FGameplayTag URPGCameraComponent::GetActiveTag() const
{
    return ModeStack->GetActiveTag();
}

bool URPGCameraComponent::IsModeActive(FGameplayTag Tag) const
{
	return ModeStack->IsModeActive(Tag);
}

// ========================================
// 辅助函数
// ========================================
URPGCameraMode* URPGCameraComponent::GetCameraModeInstance(TSubclassOf<URPGCameraMode> ModeClass, URPGCameraModeConfig* Config)
{
    for (URPGCameraMode* Mode : ModeInstances)
    {
        if (Mode && Mode->GetClass() == ModeClass)
        {
            return Mode;
        }
    }

    if (!Config) return nullptr;

	URPGCameraMode* NewMode = NewObject<URPGCameraMode>(this, ModeClass);
    if (NewMode)
    {
        ModeInstances.Add(NewMode);
    }
    NewMode->Config = Config;
	return NewMode;
}