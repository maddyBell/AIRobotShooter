// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PlayerBaseState.h"
#include "JumpState.generated.h"

/**
 * 
 */
UCLASS()
class DEV2_API UJumpState : public UPlayerBaseState
{
	GENERATED_BODY()
protected:
	virtual void PressJump() override;
	virtual void TickState() override;
};

