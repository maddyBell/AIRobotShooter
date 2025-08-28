// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/SphereComponent.h" 
#include "PickUp_Base.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnPickedUpSignature, bool isPickedUp);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnHealthPickedUpSignature, bool healthPickedUp);

UCLASS()
class DEV2_API APickUp_Base : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APickUp_Base();
	TObjectPtr<USphereComponent> PickupSphereTrigger = nullptr;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Pickup/Type")
	int pickupType;
	UPROPERTY(BlueprintReadWrite)
	bool healthDestroyed;
	UPROPERTY(BlueprintReadWrite)
	bool ammoDestroyed;

	static FOnPickedUpSignature isPickedUp;
	static FOnHealthPickedUpSignature healthPickedUp;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:

	UFUNCTION()
	void OnBeginOverlap(UPrimitiveComponent * OverlappedComponent, AActor* OtherActor, UPrimitiveComponent * OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	virtual void Tick(float DeltaTime) override;

};
