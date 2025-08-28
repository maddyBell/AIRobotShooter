// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PickUp_Base.h"
#include "GameFramework/Character.h"
#include "AICharacter_Base.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnWeaponTypeActiveSignature, int weaponType)
DECLARE_MULTICAST_DELEGATE_OneParam(FOnAIDeathSignature, bool isDead)
UCLASS()
class DEV2_API AAICharacter_Base : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AAICharacter_Base();
	void TargetDetected(AActor* target, bool isDetected);
	void PickupDetected(AActor* target, bool isDetected);

	UPROPERTY(BlueprintReadWrite)
	bool targetDetected = false;
	UPROPERTY(BlueprintReadWrite)
	bool pickupDetected = false;
	UPROPERTY(BlueprintReadWrite)
	bool isFighting = false;
	
	UPROPERTY(BlueprintReadWrite)
	AActor* targetActor;
	UPROPERTY(BlueprintReadWrite)
	APickUp_Base* pickupTarget;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="AI_Character/Details")
	int aiHealth;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="AI_Character/Details")
	int aiAmmoAmount;
	UPROPERTY(BlueprintReadWrite)
	int takeDamageAmount;
	void TakeDamageAmount(int damageTaken);

	UPROPERTY(BlueprintReadWrite)
	bool secondaryActive;
	UPROPERTY(BlueprintReadWrite)
	bool defaultActive;
	UPROPERTY(BlueprintReadWrite)
	int typeOfPickup;
	UPROPERTY(BlueprintReadWrite)
	FVector spawnLocation;
	void RespawnAI(FVector location);

	static FOnWeaponTypeActiveSignature WeaponTypeActive;
	static FOnAIDeathSignature AIIsDead;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:
	class UAIPerceptionStimuliSourceComponent* StimulusSource;
	void SetupStimulusSource();

	
};
