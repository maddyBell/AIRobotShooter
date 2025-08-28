// Fill out your copyright notice in the Description page of Project Settings.


#include "FPSGunBase.h"

#include "PickUp_Base.h"
#include "PlayerControllerBase.h"

// Sets default values
AFPSGunBase::AFPSGunBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	

}

// Called when the game starts or when spawned
void AFPSGunBase::BeginPlay()
{
	Super::BeginPlay();
	APlayerControllerBase::ShootTriggered.AddUObject(this, &AFPSGunBase::ShotFired);
	APickUp_Base::isPickedUp.AddUObject(this, &AFPSGunBase::gunPickedUp);
	APlayerControllerBase::SwitchDefaultTriggered.AddUObject(this, &AFPSGunBase::SwitchedDefault);
	APlayerControllerBase::SwitchSecondaryTriggered.AddUObject(this, &AFPSGunBase::SwitchedSecondary);
	
}
void AFPSGunBase::ShotFired(bool isShot)
{
	gunShot = true;

	if(gunAmmo == 100)
	{
		isDefault = true;
	}

}

void AFPSGunBase::SwitchedDefault(bool isSwitched)
{
	defaultActive = true;
	secondaryActive = false;
}

void AFPSGunBase::SwitchedSecondary(bool isSwitched)
{
	defaultActive = false;
	secondaryActive = true;
}

void AFPSGunBase::gunPickedUp(bool isPickedup)
{
	ammoPickedup = true;
	isDefault = false;
	if(firstGunpickup)
	{
		gunAmmo = 20;
		firstGunpickup = false;
	}
}

// Called every frame
void AFPSGunBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

