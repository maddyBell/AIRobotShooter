// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "StateBaseInterface.h"
#include "PlayerControllerBase.generated.h"


/**
 * 
 */
class UInputAction;
class UInputMappingContext;
class AFPSCharacter;
class UEnhancedInputComponent;

DECLARE_MULTICAST_DELEGATE_OneParam(FOnShootTriggeredSignature, bool isShotTaken);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnSwitchDefaultTriggeredSignature, bool isSwitchedDefault);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnSwitchSecondaryTriggeredSignature, bool isSwitchedSecondary);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnWeaponTypeActiveSignature, int WeaponType);

UCLASS(Abstract)
class DEV2_API APlayerControllerBase : public APlayerController, public IStateBaseInterface
{

public:
	void BeginPlay() override;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category= "PlayerInput/CharacterMovement")
	UInputAction * ActionMove = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category= "PlayerInput/CharacterMovement")
	UInputAction * ActionLook = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category= "PlayerInput/CharacterMovement")
	UInputAction * ActionJump = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category= "PlayerInput/CharacterMovement")
	UInputAction * ActionSprint = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category= "PlayerInput/CharacterMovement")
	UInputAction * ActionShoot = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category= "PlayerInput/CharacterMovement")
	UInputAction * ActionSwitchDefault = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category= "PlayerInput/CharacterMovement")
	UInputAction * ActionSwitchSecondary = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category= "PlayerInput/CharacterMovement")
	UInputMappingContext * InputMappingContext = nullptr;
	float sprintSpeed = 3000, walkSpeed = 500;
	bool isSprinting = false;

	static FOnShootTriggeredSignature ShootTriggered;
	static FOnSwitchDefaultTriggeredSignature SwitchDefaultTriggered;
	static FOnSwitchSecondaryTriggeredSignature SwitchSecondaryTriggered;
	static FOnWeaponTypeActiveSignature WeaponTypeActive;

	
	
	
	
	
protected:
	void HandleMove(const FInputActionValue& InputActionValue);
	void HandleLook(const FInputActionValue& InputActionValue);
	void HandleJump(const FInputActionValue& InputActionValue);
	void HandleSprint(const FInputActionValue& InputActionValue);
	void HandleShoot(const FInputActionValue& InputActionValue);
	void HandleSwitchToDefault(const FInputActionValue& InputActionValue);
	void HandleSwitchToSecondary(const FInputActionValue& InputActionValue);
	
	virtual void OnPossess(APawn* CharacterPawn) override;
	virtual void OnUnPossess() override;

	virtual FJumpSignature* GetJumpDelegate() override;

private:
	UPROPERTY()
	UEnhancedInputComponent * EnhancedInputComponent = nullptr;
	UPROPERTY()
	AFPSCharacter * PlayerCharacter = nullptr;
	GENERATED_BODY()
	FJumpSignature JumpDelegate;
	
};
