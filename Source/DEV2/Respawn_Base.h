// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Respawn_Base.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnPlayerRespawnSignature, FVector locationPlayerSpawn)
DECLARE_MULTICAST_DELEGATE_OneParam(FOnAIRespawnSignature, FVector locationAISpawn)
UCLASS()
class DEV2_API ARespawn_Base : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARespawn_Base();
	void GenerateRandomRespawn(bool isDead);
	int randomLocationSeletor;

	UPROPERTY(BlueprintReadWrite)
	FVector SpawnLocation1;
	UPROPERTY(BlueprintReadWrite)
	FVector SpawnLocation2;
	UPROPERTY(BlueprintReadWrite)
	FVector SpawnLocation3;
	
	UPROPERTY(BlueprintReadOnly)
	FVector locationToSpawn;

	static FOnPlayerRespawnSignature locationPlayerSpawn;
	static FOnAIRespawnSignature LocationAISpawn;

protected:                   
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
