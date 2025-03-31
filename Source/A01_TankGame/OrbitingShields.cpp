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

void AOrbitingShields::UpdateShieldPositions(float DeltaTime)
{
	if (!Target) return;

	FVector Center = Target->GetActorLocation();
	// float Time = GetWorld()->GetTimeSeconds();

	float AngleOffset = 90.0f;

	for (int i = 0; i < 4; ++i)
	{
		float Angle = (OrbitSpeed * DeltaTime) + FMath::DegreesToRadians(i * AngleOffset);
		float X = OrbitDistance * FMath::Cos(Angle);
		float Y = OrbitDistance * FMath::Sin(Angle);
		FVector NewLocation = Center + FVector(X, Y, 0);

		switch (i)
		{
		case 0:
			ShieldOne->SetWorldLocation(NewLocation);
			break;
		case 1:
			ShieldTwo->SetWorldLocation(NewLocation);
			break;
		case 2:
			ShieldThree->SetWorldLocation(NewLocation);
			break;
		case 3:
			ShieldFour->SetWorldLocation(NewLocation);
			break;
		}
	}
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

	UpdateShieldPositions(DeltaTime);
}

