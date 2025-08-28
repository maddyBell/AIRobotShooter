// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PlayerBaseState.h"
#include "IdlePlayerState.generated.h"

/**
 * 
 */
UCLASS()
class DEV2_API UIdlePlayerState : public UPlayerBaseState
{
	GENERATED_BODY()

public:
private:
protected:
	virtual void PressJump() override;
	virtual void TickState() override;
	
};
