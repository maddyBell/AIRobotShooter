// Fill out your copyright notice in the Description page of Project Settings.


#include "AICharacter_Base.h"
#include "AIController_Base.h"
#include "PickUp_Base.h"
#include "PlayerControllerBase.h"
#include "Respawn_Base.h"
#include "Perception/AIPerceptionStimuliSourceComponent.h"
#include "Perception/AISense_Sight.h"

// Sets default values
AAICharacter_Base::AAICharacter_Base()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	SetupStimulusSource();

}

FOnWeaponTypeActiveSignature AAICharacter_Base::WeaponTypeActive;
FOnAIDeathSignature AAICharacter_Base::AIIsDead;


void AAICharacter_Base::TakeDamageAmount(int damageTaken)
{
	if(damageTaken == 0)
	{
		takeDamageAmount = 3;
	}
	else if(damageTaken == 1)
	{
		takeDamageAmount = 12;
	}
	
}

void AAICharacter_Base::RespawnAI(FVector location)
{
	spawnLocation = location;
}

// Called when the game starts or when spawned
void AAICharacter_Base::BeginPlay()
{
	Super::BeginPlay();
	AAIController_Base::TargetSpotted.AddUObject(this, &AAICharacter_Base::TargetDetected);
	AAIController_Base::PickupSpotted.AddUObject(this, &AAICharacter_Base::PickupDetected);
	APlayerControllerBase::WeaponTypeActive.AddUObject(this,&AAICharacter_Base::TakeDamageAmount);
	ARespawn_Base::LocationAISpawn.AddUObject(this, &AAICharacter_Base::RespawnAI);
	
}
void AAICharacter_Base::TargetDetected(AActor* target, bool isDetected)
{
	if(!isDetected)
	{
		return;
	}
	targetDetected = true;
	targetActor = target;
	if(defaultActive)
	{
		WeaponTypeActive.Broadcast(0);
	}
	else
	{
		WeaponTypeActive.Broadcast(1);
	}
}

void AAICharacter_Base::PickupDetected(AActor* target, bool isDetected)
{
	if(!isDetected)
	{
		return;
	}

	pickupDetected = true;
	pickupTarget = Cast<APickUp_Base>(target);
	typeOfPickup = pickupTarget->pickupType;
	
}

// Called every frame
void AAICharacter_Base::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if(aiHealth == 0)
	{
		AIIsDead.Broadcast(true);
	}
	

}

// Called to bind functionality to input
void AAICharacter_Base::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

//Sets up the AiCharacter to be detecteed as a stimulus for the sight perception
void AAICharacter_Base::SetupStimulusSource()
{
	StimulusSource = CreateDefaultSubobject<UAIPerceptionStimuliSourceComponent>(TEXT("Stimulus"));
	if(StimulusSource)
	{
		StimulusSource -> RegisterForSense(TSubclassOf<UAISense_Sight>());
		StimulusSource -> RegisterWithPerceptionSystem();
	}
}

