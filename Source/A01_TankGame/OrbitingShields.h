// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OrbitingShields.generated.h"

UCLASS()
class A01_TANKGAME_API AOrbitingShields : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AOrbitingShields();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float OrbitDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float OrbitSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AActor* Parent;

	FVector Center;

	UPROPERTY(EditAnywhere, Category="Shield")
	UStaticMeshComponent* ShieldOne;
	UPROPERTY(EditAnywhere, Category="Shield")
	UStaticMeshComponent* ShieldTwo;
	UPROPERTY(EditAnywhere, Category="Shield")
	UStaticMeshComponent* ShieldThree;
	UPROPERTY(EditAnywhere, Category="Shield")
	UStaticMeshComponent* ShieldFour;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	void UpdateShieldPositions(float DeltaTime);
	float AccumulatedAngle;

};