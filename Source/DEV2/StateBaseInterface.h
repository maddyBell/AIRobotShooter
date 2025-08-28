// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "StateBaseInterface.generated.h"

DECLARE_MULTICAST_DELEGATE(FJumpSignature);

UINTERFACE(MinimalAPI)
class UStateBaseInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class DEV2_API IStateBaseInterface
{
	GENERATED_BODY()



public:
	virtual FJumpSignature* GetJumpDelegate() = 0;
};
