// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemySpawnerActor.h"

#include "A01_TankGame.h"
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
		UE_LOG(LogEnemy, Display, TEXT("Enemy: %s spawned at location: %s"), *NewEnemy->GetName(), *NewEnemy->GetActorLocation().ToString());
		NewEnemy -> Target = EnemyTarget;
		UE_LOG(LogTurretDetection, Display, TEXT("Player detected by turret: %s"), *NewEnemy->GetName());
	}
}

// Called when the game starts or when spawned
void AEnemySpawnerActor::BeginPlay()
{
	Super::BeginPlay();

	EnemyTarget = GetWorld() -> GetFirstPlayerController() -> GetPawn();
	GetWorld() -> GetTimerManager().SetTimer(SpawnTimer, this, &AEnemySpawnerActor::SpawnEnemy, SpawningDelay, true);
}

// Called every frame
void AEnemySpawnerActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

