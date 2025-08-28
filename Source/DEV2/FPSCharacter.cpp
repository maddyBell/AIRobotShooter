// Fill out your copyright notice in the Description page of Project Settings.


#include "FPSCharacter.h"

#include "AIController_Base.h"
#include "PickUp_Base.h"
#include "Respawn_Base.h"
#include "GameFramework/CharacterMovementComponent.h"

FOnPlayerDeathSignature AFPSCharacter::PlayerIsDead;
// Sets default values
AFPSCharacter::AFPSCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AFPSCharacter::BeginPlay()
{
	Super::BeginPlay();
	if(GetMovementComponent())
	{
		GetMovementComponent() -> GetNavAgentPropertiesRef().bCanCrouch = true;
	}

	APickUp_Base::healthPickedUp.AddUObject(this, &AFPSCharacter::playerAddHealth);
	AAICharacter_Base::WeaponTypeActive.AddUObject(this, &AFPSCharacter::damageTaken);
	ARespawn_Base::locationPlayerSpawn.AddUObject(this, &AFPSCharacter::playerRespawn);
		
}

void AFPSCharacter::playerAddHealth(bool healthPickedup)
{
		addHealth = true;
		UE_LOG(LogTemp, Warning, TEXT("add health = true"));
	
}

void AFPSCharacter::damageTaken(int weaponType)
{
	if(weaponType == 0)
	{
		damageAmount = 03;
	}
	else if(weaponType ==1)
	{
		damageAmount = 12;
	}
	
}

void AFPSCharacter::playerRespawn(FVector location)
{
	spawnLocation = location;
}

// Called every frame
void AFPSCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if(playerDead)
	{
		PlayerIsDead.Broadcast(true);
	}

}

// Called to bind functionality to input
void AFPSCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

