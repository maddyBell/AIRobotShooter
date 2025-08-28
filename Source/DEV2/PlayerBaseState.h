// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FPSCharacter.h"
#include "StateBase.h"
#include "StateBaseInterface.h"
#include "PlayerBaseState.generated.h"

/**
 * 
 */
UCLASS()
class DEV2_API UPlayerBaseState : public UStateBase
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly)
	AFPSCharacter* PlayerRef = nullptr;

	IStateBaseInterface* PlayerController = nullptr;
	virtual void OnEnterState(AActor* OwnerRef) override;
	virtual void OnExitState() override;

protected:
	virtual void PressJump();
};
