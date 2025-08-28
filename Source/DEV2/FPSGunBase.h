// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ArrowComponent.h"
#include "GameFramework/Actor.h"
#include "FPSGunBase.generated.h"

UCLASS()
class DEV2_API AFPSGunBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AFPSGunBase();
	AFPSGunBase * gunBase;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category= "Gun Details")
	int gunAmmo;
	UPROPERTY(BlueprintReadWrite)
	bool gunShot;
	UPROPERTY(BlueprintReadWrite)
	bool hasAmmo = true;
	UPROPERTY(BlueprintReadWrite)
	bool isDefault = false;
	UPROPERTY(BlueprintReadWrite)
	bool hasSecondary = false;
	UPROPERTY(BlueprintReadWrite)
	bool ammoPickedup = false;
	UPROPERTY(BlueprintReadWrite)
	bool defaultActive = false;
	UPROPERTY(BlueprintReadWrite)
	bool secondaryActive = false;
	bool firstGunpickup = true;

	void gunPickedUp(bool isPickedup);
	void ShotFired(bool isShot);
	void SwitchedDefault(bool isSwitched);
	void SwitchedSecondary(bool isSwitched);
	

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
