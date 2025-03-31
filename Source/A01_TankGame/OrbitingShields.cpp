// Fill out your copyright notice in the Description page of Project Settings.


#include "OrbitingShields.h"

// Sets default values
AOrbitingShields::AOrbitingShields()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	OrbitDistance = 200;
	OrbitSpeed = 100;
	Target = nullptr;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root Component"));
	ShieldOne = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Shield One"));
	ShieldOne -> SetupAttachment(RootComponent);
	ShieldTwo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Shield Two"));
	ShieldTwo -> SetupAttachment(RootComponent);
	ShieldThree = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Shield Three"));
	ShieldThree -> SetupAttachment(RootComponent);
	ShieldFour = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Shield Four"));
	ShieldFour -> SetupAttachment(RootComponent);

}

// Called when the game starts or when spawned
void AOrbitingShields::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AOrbitingShields::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	
}

