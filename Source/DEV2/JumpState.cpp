// Fill out your copyright notice in the Description page of Project Settings.


#include "JumpState.h"

#include "GameFramework/CharacterMovementComponent.h"

void UJumpState::PressJump()
{
	GEngine->AddOnScreenDebugMessage(-1, 4.0f, FColor::Red, "Pressing Jump");
}

void UJumpState::TickState()
{ Super::TickState(); 
	if (PlayerRef->GetCharacterMovement()->IsMovingOnGround())
	{
		//PlayerRef->StateManager->SwitchStateByKey("Air");
		// This messes with the playability, but this is how we register that the state is jumping/in air
	}
}
