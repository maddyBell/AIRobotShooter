// Fill out your copyright notice in the Description page of Project Settings.


#include "AIController_Base.h"

#include "AICharacter_Base.h"
#include "FPSCharacter.h"
#include "PickUp_Base.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AIPerceptionComponent.h"

AAIController_Base::AAIController_Base(FObjectInitializer const& ObjectInitializer)
{
	SetupPerceptionSystem();
}

FOnTargetSpottedSignature AAIController_Base::TargetSpotted;
FOnPickupSpottedSignature AAIController_Base::PickupSpotted;


void AAIController_Base::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	AiCharacter = Cast<AAICharacter_Base>(InPawn);
	checkf(AiCharacter,TEXT("A Character derived base should only possess A character derived pawn"));
}

void AAIController_Base::SetupPerceptionSystem()
{
	/* MrCxx.2023. UE5 c++ AI series Part 7: Adding Sight Perception to the NPC and Player.[Youtube] Accessed at https://www.youtube.com/watch?v=c3DxMukF8UI&t=195s&ab_channel=MrCxx
	 * [Accessed on 29 October 2024].*/
	
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("Sight Config"));

	if(SightConfig)
	{
		SetPerceptionComponent(*CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("Perception Component")));
		SightConfig -> SightRadius = 3000.f;
		SightConfig -> LoseSightRadius = SightConfig->SightRadius + 25.f;
		SightConfig-> PeripheralVisionAngleDegrees = 90.f;
		SightConfig -> SetMaxAge(5.f);
		SightConfig -> AutoSuccessRangeFromLastSeenLocation = 520.f;
		SightConfig -> DetectionByAffiliation.bDetectEnemies = true;
		SightConfig -> DetectionByAffiliation.bDetectFriendlies = true;
		SightConfig -> DetectionByAffiliation.bDetectNeutrals = true;

		GetPerceptionComponent() -> SetDominantSense(*SightConfig-> GetSenseImplementation());
		GetPerceptionComponent() -> OnTargetPerceptionUpdated.AddDynamic(this, &AAIController_Base::OnTargetDetected);
		GetPerceptionComponent() -> ConfigureSense(*SightConfig);
	}
}

void AAIController_Base::OnTargetDetected(AActor* Actor, FAIStimulus const Stimulus)
{
	if(auto* const ch = Cast<AFPSCharacter>(Actor))
	{
		TargetSpotted.Broadcast(Actor, Stimulus.WasSuccessfullySensed());
	}
	if( auto* const npc = Cast<AAICharacter_Base>(Actor))
	{
		TargetSpotted.Broadcast(Actor, Stimulus.WasSuccessfullySensed());	
	}
	if(auto* const pu = Cast<APickUp_Base>(Actor))
	{
		PickupSpotted.Broadcast(Actor, Stimulus.WasSuccessfullySensed());
		UE_LOG(LogTemp, Warning, TEXT("Testing if event fires"))
	}
	
	
}
