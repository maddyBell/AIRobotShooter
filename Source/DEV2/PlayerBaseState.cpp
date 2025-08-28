// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerBaseState.h"
#include "StateBaseInterface.h"
#include "Kismet/GameplayStatics.h"

void UPlayerBaseState::OnEnterState(AActor* OwnerRef)
{
	Super::OnEnterState(OwnerRef);

	// save player ref for later

	if (!PlayerRef)
	{
		PlayerRef =  Cast<AFPSCharacter>(PlayerRef);
	}

	// save player controller
	if (!PlayerController)
	{
		PlayerController = Cast<IStateBaseInterface>(UGameplayStatics::GetPlayerController(this, 0));
	}
	// bind jump delegate

	if (PlayerController)
	{
		PlayerController->GetJumpDelegate()->AddUObject(this, &UPlayerBaseState::PressJump);
	}
}

void UPlayerBaseState::OnExitState()
{
	PlayerController->GetJumpDelegate()->RemoveAll(this);
}

void UPlayerBaseState::PressJump()
{
}
