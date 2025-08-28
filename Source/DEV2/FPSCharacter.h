// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "FPSCharacter.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnPlayerDeathSignature, bool isDead);
UCLASS()
class DEV2_API AFPSCharacter : public ACharacter
{
	GENERATED_BODY()
	virtual void BeginPlay() override;

public:
	// Sets default values for this character's properties
	AFPSCharacter();
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "PlayerDetails/ Health")
	int playerHealth = 100;
	UPROPERTY(BlueprintReadWrite)
	bool addHealth = false;
	UPROPERTY(BlueprintReadWrite)
	FVector spawnLocation;
	UPROPERTY(BlueprintReadWrite)
	bool playerDead;
	int StateManager;
	void playerAddHealth(bool healthPickedup);
	void damageTaken(int weaponType);
	void playerRespawn(FVector location);

	UPROPERTY(BlueprintReadWrite)
	int damageAmount;
	static FOnPlayerDeathSignature PlayerIsDead;


protected:
	// Called when the game starts or when spawned
	

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
