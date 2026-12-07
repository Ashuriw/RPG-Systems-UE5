// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/RPGCharacter.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "Combat/TargetSelect/TargetSelectorComponent.h"
#include "Combat/LockOn/LockOnComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
ARPGCharacter::ARPGCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	TargetSelectorComponent = CreateDefaultSubobject<UTargetSelectorComponent>(TEXT("TargetSelectorComponent"));
	check(TargetSelectorComponent);

	LockOnComponent = CreateDefaultSubobject<ULockOnComponent>(TEXT("LockOnComponent"));
	check(LockOnComponent);
	LockOnComponent->SetTargetSelector(TargetSelectorComponent);

	CameraComponent = CreateDefaultSubobject<URPGCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->SetupAttachment(RootComponent); 

	GetCharacterMovement()->bUseControllerDesiredRotation = false;
}

// Called when the game starts or when spawned
void ARPGCharacter::BeginPlay()
{
	Super::BeginPlay();

}

// Called every frame
void ARPGCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ARPGCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);


	const APlayerController* PC = GetController<APlayerController>();
	check(PC);
	const ULocalPlayer* LP = PC->GetLocalPlayer();
	check(LP);
	UEnhancedInputLocalPlayerSubsystem* Subsystem = LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	check(Subsystem);

	UInputAction* MoveAction = LoadObject<UInputAction>(nullptr, TEXT("/Game/Input/IA_Move.IA_Move"));
	UInputAction* JumpAction = LoadObject<UInputAction>(nullptr, TEXT("/Game/Input/IA_Jump.IA_Jump"));
	UInputAction* LookAction = LoadObject<UInputAction>(nullptr, TEXT("/Game/Input/IA_Look.IA_Look"));
	UInputAction* LockOnAction = LoadObject<UInputAction>(nullptr, TEXT("/Game/Input/IA_LockOn.IA_LockOn"));
	UInputAction* SwitchTargetAction = LoadObject<UInputAction>(nullptr, TEXT("/Game/Input/IA_SwitchTarget.IA_SwitchTarget"));
	UInputAction* MouseSwitchTargetActionLeft = LoadObject<UInputAction>(nullptr, TEXT("/Game/Input/IA_MouseSwitchTargetLeft.IA_MouseSwitchTargetLeft"));
	UInputAction* MouseSwitchTargetActionRight = LoadObject<UInputAction>(nullptr, TEXT("/Game/Input/IA_MouseSwitchTargetRight.IA_MouseSwitchTargetRight"));

	Subsystem->AddMappingContext(LoadObject<UInputMappingContext>(nullptr, TEXT("/Game/Input/IMC_Default.IMC_Default")), 0);

	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);

	EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ARPGCharacter::Move);
	EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Triggered, this, &ARPGCharacter::Jump);
	EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ARPGCharacter::Look);
	EnhancedInputComponent->BindAction(LockOnAction, ETriggerEvent::Started, this, &ARPGCharacter::LockOn);
	EnhancedInputComponent->BindAction(SwitchTargetAction, ETriggerEvent::Triggered, this, &ARPGCharacter::SwitchTarget);
	EnhancedInputComponent->BindAction(MouseSwitchTargetActionLeft, ETriggerEvent::Started, this, &ARPGCharacter::MouseSwitchTargetLeft);
	EnhancedInputComponent->BindAction(MouseSwitchTargetActionRight, ETriggerEvent::Started, this, &ARPGCharacter::MouseSwitchTargetRight);
}

void ARPGCharacter::Move(const FInputActionValue& Value)
{
	// Handle movement input
	const FVector2D MovementVector = Value.Get<FVector2D>();

	if (IsLockedOn())
	{
		FVector Direction = LockOnComponent->GetLockOnMoveDirection(MovementVector);
		if (!Direction.IsNearlyZero())
		{
			AddMovementInput(Direction, 1.0f);
		}
		return; // 锁定模式走这里，不走下面
	}

	APlayerController* PlayerController = CastChecked<APlayerController>(GetController());
	check(PlayerController);

	const FRotator MovementRotation(0.0, PlayerController->GetControlRotation().Yaw, 0.0);

	if (MovementVector.X != 0.0f)
	{
		const FVector Direction = MovementRotation.RotateVector(FVector::RightVector);
		AddMovementInput(Direction, MovementVector.X);
	}
	if (MovementVector.Y != 0.0f)
	{
		const FVector Direction = MovementRotation.RotateVector(FVector::ForwardVector);
		AddMovementInput(Direction, MovementVector.Y);
	}
}

void ARPGCharacter::Jump(const FInputActionValue& Value)
{
	// Handle jump input
	if (Value.Get<bool>())
	{
		ACharacter::Jump();
	}
	else
	{
		ACharacter::StopJumping();
	}
}

void ARPGCharacter::Look(const FInputActionValue& Value)
{
	if (IsLockedOn())return;

	// Handle look input
	const FVector2D LookVector = Value.Get<FVector2D>();
	AddControllerYawInput(LookVector.X);
	AddControllerPitchInput(LookVector.Y);
}

void ARPGCharacter::LockOn(const FInputActionValue& Value)
{
	// Handle lock-on input
	if (Value.Get<bool>())
	{
		// Implement lock-on logic here
		LockOnComponent->EnableLockOn(!IsLockedOn());
	}
}

void ARPGCharacter::SwitchTarget(const FInputActionValue& Value)
{
	if (!IsLockedOn()) return;
	float V = Value.Get<float>();
	if (FMath::IsNearlyZero(V)) return;

	ETargetSwitchDirection Dir = V > 0
		? ETargetSwitchDirection::Right
		: ETargetSwitchDirection::Left;

	LockOnComponent->SwitchTarget(Dir, FMath::Abs(V));
}

void ARPGCharacter::MouseSwitchTargetLeft(const FInputActionValue& Value)
{
	if (!IsLockedOn()) return;
	LockOnComponent->SwitchTarget(ETargetSwitchDirection::Left, 0.f);
}

void ARPGCharacter::MouseSwitchTargetRight(const FInputActionValue& Value)
{
	if (!IsLockedOn()) return;
	LockOnComponent->SwitchTarget(ETargetSwitchDirection::Right, 0.f);
}

bool ARPGCharacter::IsLockedOn()const
{
	return LockOnComponent && LockOnComponent->IsLockOnEnabled();
}