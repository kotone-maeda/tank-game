// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemySpawnerActor.h"
#include "BasicEnemyActor.h"
#include "OrbitingShields.h"

// Sets default values
AEnemySpawnerActor::AEnemySpawnerActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SpawnerMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Spawn Mesh"));
	SpawnerMesh -> SetupAttachment(RootComponent);
	ShieldsOffset = CreateDefaultSubobject<USceneComponent>(TEXT("Shields Offset"));
	ShieldsOffset -> SetupAttachment(RootComponent);
	
	SpawningDelay = 5;
	SpawnRadius = 800;
}

void AEnemySpawnerActor::SpawnEnemy()
{
	if (!EnemyTarget)
		return;

	FVector RandomSpawn = FVector(GetActorLocation().X + FMath::RandRange(-SpawnRadius, SpawnRadius),
		GetActorLocation().Y + FMath::RandRange(-SpawnRadius, SpawnRadius), GetActorLocation().Z);

	FActorSpawnParameters SpawnParameters = FActorSpawnParameters();
	SpawnParameters.bNoFail = false;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::DontSpawnIfColliding;
	SpawnParameters.Owner = this;

	ABasicEnemyActor* NewEnemy = Cast<ABasicEnemyActor>(GetWorld() -> SpawnActor(EnemyClass, &RandomSpawn, &FRotator::ZeroRotator,
		SpawnParameters));

	if (NewEnemy)
	{
		NewEnemy -> Target = EnemyTarget;
	}
}

void AEnemySpawnerActor::SpawnShields()
{
	if (!ShieldsOffset)
	{
		UE_LOG(LogTemp, Error, TEXT("Enemy ShieldsOffset is nullptr!"));
		return;
	}
	if (Shields)
	{
		return;
	}
	FActorSpawnParameters SpawnParams = FActorSpawnParameters();
	SpawnParams.bNoFail = false;
	SpawnParams.Owner = this;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	FVector SpawnLocation = GetActorLocation() + ShieldsOffset->GetRelativeLocation();
	
	Shields = Cast<AOrbitingShields>(GetWorld()->SpawnActor(OrbitingShieldsClass, &SpawnLocation, &FRotator::ZeroRotator, SpawnParams));
	
	if (Shields)
	{
		Shields->Parent = this;
		FVector Offset = ShieldsOffset->GetRelativeLocation();
		UE_LOG(LogTemp, Warning, TEXT("ShieldsOffset location: X=%f, Y=%f, Z=%f"), Offset.X, Offset.Y, Offset.Z);
		UE_LOG(LogTemp, Warning, TEXT("Spawn Location: X=%f, Y=%f, Z=%f"), SpawnLocation.X, SpawnLocation.Y, SpawnLocation.Z);
	}
}

// Called when the game starts or when spawned
void AEnemySpawnerActor::BeginPlay()
{
	Super::BeginPlay();

	SpawnShields();

	EnemyTarget = GetWorld() -> GetFirstPlayerController() -> GetPawn();
	GetWorld() -> GetTimerManager().SetTimer(SpawnTimer, this, &AEnemySpawnerActor::SpawnEnemy, SpawningDelay, true);
}

// Called every frame
void AEnemySpawnerActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

