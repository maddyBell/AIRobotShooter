// Fill out your copyright notice in the Description page of Project Settings.


#include "Respawn_Base.h"

#include "AICharacter_Base.h"
#include "FPSCharacter.h"

// Sets default values
ARespawn_Base::ARespawn_Base()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}
FOnPlayerRespawnSignature ARespawn_Base::locationPlayerSpawn;
FOnAIRespawnSignature ARespawn_Base::LocationAISpawn;

void ARespawn_Base::GenerateRandomRespawn(bool isDead)
{
	 randomLocationSeletor = FMath::RandRange(1, 3);

	if(randomLocationSeletor == 1)
	{
		locationToSpawn = SpawnLocation1;
	}
	else if(randomLocationSeletor == 2)
	{
		locationToSpawn = SpawnLocation2;
		locationPlayerSpawn.Broadcast(locationToSpawn);
		LocationAISpawn.Broadcast(locationToSpawn);
	}
	else
	{
		locationToSpawn = SpawnLocation3;
	}

	locationPlayerSpawn.Broadcast(locationToSpawn);
	LocationAISpawn.Broadcast(locationToSpawn);
}

// Called when the game starts or when spawned
void ARespawn_Base::BeginPlay()
{
	Super::BeginPlay();
	AAICharacter_Base::AIIsDead.AddUObject(this, &ARespawn_Base::GenerateRandomRespawn);
	AFPSCharacter::PlayerIsDead.AddUObject(this, &ARespawn_Base::GenerateRandomRespawn);

	
	
	
}

// Called every frame
void ARespawn_Base::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

