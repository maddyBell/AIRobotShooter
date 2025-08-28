// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AICharacter_Base.h"
#include "AIController.h"
#include "Perception/AIPerceptionTypes.h"
#include "AIController_Base.generated.h"

/**
 * 
 */
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnTargetSpottedSignature, AActor* target, bool isSpotted);
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnPickupSpottedSignature, AActor* target, bool isSpotted);
UCLASS()
class DEV2_API AAIController_Base : public AAIController
{
	GENERATED_BODY()

public :

	explicit  AAIController_Base(FObjectInitializer const& ObjectInitializer);
	static FOnTargetSpottedSignature TargetSpotted;
	static FOnPickupSpottedSignature PickupSpotted;

protected:

	virtual void OnPossess(APawn* InPawn) override;

private:
	class UAISenseConfig_Sight * SightConfig;
	void SetupPerceptionSystem();
	UFUNCTION()
	void OnTargetDetected(AActor * Actor, FAIStimulus const Stimulus);
	AAICharacter_Base* AiCharacter = nullptr;
};
