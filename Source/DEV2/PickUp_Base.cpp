// Fill out your copyright notice in the Description page of Project Settings.


#include "PickUp_Base.h"

#include "FPSCharacter.h"


// Sets default values
APickUp_Base::APickUp_Base()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

FOnPickedUpSignature APickUp_Base::isPickedUp;
FOnHealthPickedUpSignature APickUp_Base::healthPickedUp;
// Called when the game starts or when spawned
void APickUp_Base::BeginPlay()
{
	Super::BeginPlay();

	PickupSphereTrigger = Cast<USphereComponent>(GetDefaultSubobjectByName("Sphere")); // keep sphere collider called sphere on all pickups
	if(PickupSphereTrigger)
	{
		PickupSphereTrigger -> OnComponentBeginOverlap.AddDynamic(this, &APickUp_Base::OnBeginOverlap);
	}
	
}

void APickUp_Base::OnBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if(pickupType == 1)
	{
		
		isPickedUp.Broadcast(true);
		ammoDestroyed = true;
	}
	else if(pickupType == 2)
	{
		if(auto* const pc = Cast<AFPSCharacter>(OtherActor))
		{
			healthPickedUp.Broadcast(true);
		}
		
		healthDestroyed = true;
		UE_LOG(LogTemp, Warning, TEXT("broadcasting health pickup"))
		
		
	}
	
}

void APickUp_Base::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

