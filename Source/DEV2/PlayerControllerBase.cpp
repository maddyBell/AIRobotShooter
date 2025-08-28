// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerControllerBase.h"

#include <iostream>

#include "FPSCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PawnMovementComponent.h"

FOnShootTriggeredSignature APlayerControllerBase::ShootTriggered;
FOnSwitchDefaultTriggeredSignature APlayerControllerBase::SwitchDefaultTriggered;
FOnSwitchSecondaryTriggeredSignature APlayerControllerBase::SwitchSecondaryTriggered;
FOnWeaponTypeActiveSignature APlayerControllerBase::WeaponTypeActive;

void APlayerControllerBase::BeginPlay()
{
	Super::BeginPlay();
	
}

void APlayerControllerBase::HandleMove(const FInputActionValue& InputActionValue)
{
	UCharacterMovementComponent * CharacterMovementComponent = PlayerCharacter -> GetCharacterMovement();
	CharacterMovementComponent -> MaxWalkSpeed;

	if(isSprinting)
	{
		CharacterMovementComponent -> MaxWalkSpeed = sprintSpeed;
	}
	else
	{
		CharacterMovementComponent -> MaxWalkSpeed = walkSpeed;
	}
	
	FVector2D MovementVector = InputActionValue.Get<FVector2D>();
	
	if(PlayerCharacter != nullptr)
	{
		PlayerCharacter->AddMovementInput(PlayerCharacter->GetActorForwardVector(),MovementVector.Y);
		PlayerCharacter->AddMovementInput(PlayerCharacter->GetActorRightVector(),MovementVector.X);
		
	}
}

void APlayerControllerBase::HandleLook(const FInputActionValue& InputActionValue)
{
	FVector2D LookAxisVector = InputActionValue.Get<FVector2D>();

	if(PlayerCharacter != nullptr)
	{
		PlayerCharacter-> AddControllerYawInput(LookAxisVector.X);
		PlayerCharacter-> AddControllerPitchInput(LookAxisVector.Y);
	}
	
	
}

void APlayerControllerBase::HandleJump(const FInputActionValue& InputActionValue)
{
	if(PlayerCharacter != nullptr)
	{
		PlayerCharacter-> Jump();
	}

	if (JumpDelegate.IsBound())
	{
		JumpDelegate.Broadcast();
	}
}

void APlayerControllerBase::HandleSprint(const FInputActionValue& InputActionValue)
{
	if(isSprinting)
	{
		isSprinting = false;
	}
	else
	{
		isSprinting = true;
	}

}

void APlayerControllerBase::HandleShoot(const FInputActionValue& InputActionValue)
{
	ShootTriggered.Broadcast(true);
	
}

void APlayerControllerBase::HandleSwitchToDefault(const FInputActionValue& InputActionValue)
{
	SwitchDefaultTriggered.Broadcast(true);
	WeaponTypeActive.Broadcast(0);
}

void APlayerControllerBase::HandleSwitchToSecondary(const FInputActionValue& InputActionValue)
{
	SwitchSecondaryTriggered.Broadcast(true);
	WeaponTypeActive.Broadcast(1);
}


void APlayerControllerBase::OnPossess(APawn* CharacterPawn)
{
	Super::OnPossess(CharacterPawn);
	PlayerCharacter = Cast<AFPSCharacter>(CharacterPawn);
	checkf(PlayerCharacter,TEXT("A Character derived base should only possess A character derived pawn"));
	
	EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);
	checkf(EnhancedInputComponent, TEXT("Unable to get a reference to EnhancedInputComponent"));
	
	UEnhancedInputLocalPlayerSubsystem * InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	checkf(InputSubsystem, TEXT("Cant get a reference to UEnhancedInputLocalPlayerSubsystem"));
	
	checkf(InputMappingContext, TEXT("Input mapping context wasnt specified"));
	
	InputSubsystem -> ClearAllMappings();
	InputSubsystem -> AddMappingContext(InputMappingContext, 0);

	if(ActionMove)
	{
		EnhancedInputComponent -> BindAction(ActionMove, ETriggerEvent::Triggered, this, &APlayerControllerBase::HandleMove);	
	}
	if(ActionLook)
	{
		EnhancedInputComponent -> BindAction(ActionLook, ETriggerEvent::Triggered, this, &APlayerControllerBase::HandleLook);	
	}
	if(ActionJump)
	{
		EnhancedInputComponent -> BindAction(ActionJump, ETriggerEvent::Triggered, this, &APlayerControllerBase::HandleJump);	
	}
	if(ActionSprint)
	{
		EnhancedInputComponent -> BindAction(ActionSprint, ETriggerEvent::Triggered, this, &APlayerControllerBase::HandleSprint);	
	}
	if(ActionShoot)
	{
		EnhancedInputComponent -> BindAction(ActionShoot, ETriggerEvent::Triggered, this, &APlayerControllerBase::HandleShoot);	
	}
	if (ActionSwitchDefault)
	{
		EnhancedInputComponent -> BindAction(ActionShoot, ETriggerEvent::Triggered, this, &APlayerControllerBase::HandleSwitchToDefault);	
	}
	if (ActionSwitchSecondary)
	{
		EnhancedInputComponent -> BindAction(ActionShoot, ETriggerEvent::Triggered, this, &APlayerControllerBase::HandleSwitchToSecondary);	
	}
	

	
}

void APlayerControllerBase::OnUnPossess()
{
	Super::OnUnPossess();
}

FJumpSignature* APlayerControllerBase::GetJumpDelegate()
{
	return &JumpDelegate;
}
