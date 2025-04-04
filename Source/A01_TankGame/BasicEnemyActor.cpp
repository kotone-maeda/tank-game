// Fill out your copyright notice in the Description page of Project Settings.


#include "BasicEnemyActor.h"

#include "A01_TankGame.h"
#include "A01_TankGamePlayerPawn.h"
#include "Projectile.h"
#include "Kismet/KismetMathLibrary.h"

// Sets default values
ABasicEnemyActor::ABasicEnemyActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Target = nullptr;
	DamageAmount = 50;
	EnemySpeed = 200;

	ShootingDelay = 2;
	ShootingSpeed = 2000;
	bCanShoot = false;
	FieldOfView = 45;
	ShootingRange = 400;
	ShootingDamageAmount = 20;
	AmmunitionCount = 12;

	// Create a Root Component to attach everything to
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root Component"));

	// Setup Tank Mesh Components
	TankBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Tank Body"));
	TankBody -> SetupAttachment(RootComponent);
	TankTurret = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Tank Turret"));
	TankTurret -> SetupAttachment(TankBody);
	TankBarrel = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Tank Barrel"));
	TankBarrel -> SetupAttachment(TankTurret);

	// Setup each of the wheels. These are attached to the tank body
	WheelLeftOne = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Left One"));
	WheelLeftTwo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Left Two"));
	WheelLeftThree = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Left Three"));
	WheelLeftFour = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Left Four"));
	
	WheelRightOne = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Right One"));
	WheelRightTwo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Right Two"));
	WheelRightThree = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Right Three"));
	WheelRightFour = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Right Four"));

	BulletOffset = CreateDefaultSubobject<USceneComponent>(TEXT("Bullet Offset"));
	BulletOffset -> SetupAttachment(RootComponent);

	WheelLeftOne -> SetupAttachment(TankBody);
	WheelLeftTwo -> SetupAttachment(TankBody);
	WheelLeftThree -> SetupAttachment(TankBody);
	WheelLeftFour -> SetupAttachment(TankBody);

	WheelRightOne -> SetupAttachment(TankBody);
	WheelRightTwo -> SetupAttachment(TankBody);
	WheelRightThree -> SetupAttachment(TankBody);
	WheelRightFour -> SetupAttachment(TankBody);
}

void ABasicEnemyActor::OnEnemyCollision(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this)
	{
		if (AA01_TankGamePlayerPawn* Character = Cast<AA01_TankGamePlayerPawn>(OtherActor))
		{
			Character -> DamageTank(DamageAmount);
		}
		Destroy();
	}
}

// Called when the game starts or when spawned
void ABasicEnemyActor::BeginPlay()
{
	Super::BeginPlay();

	TankBody -> OnComponentBeginOverlap.AddDynamic(this, &ABasicEnemyActor::OnEnemyCollision);
}

// Called every frame
void ABasicEnemyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!Target)
		return;
	FVector Direction = Target -> GetActorLocation() - GetActorLocation();
	Direction.Z = 0;
	Direction.Normalize();

	if (!bCanShoot)
	{
		ReloadTimer += DeltaTime;
		if (ReloadTimer >= ShootingDelay)
		{
			bCanShoot = true;
			ReloadTimer = 0;
		}
	}
	
	if (!ProjectileClass)
		return;

	if (FVector::Distance(GetActorLocation(), Target -> GetActorLocation()) <= ShootingRange && AmmunitionCount > 0)
	{
		FVector Forward = GetActorForwardVector();

		float RotationAngleRad = FMath::Acos(Forward.Dot(Direction));

		float RotationAngleDeg = FMath::RadiansToDegrees(RotationAngleRad);

		if (RotationAngleDeg <= FieldOfView)
		{
			FRotator XRotation = UKismetMathLibrary::MakeRotFromX(Direction);
			TankTurret -> SetRelativeRotation(XRotation - GetActorRotation());

			if (bCanShoot)
			{
				FActorSpawnParameters SpawnParameters = FActorSpawnParameters();
				SpawnParameters.bNoFail = false;
				SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

				FVector SpawnLocation = GetActorLocation() + BulletOffset->GetRelativeLocation();
				FRotator ProjectileRot = Direction.Rotation();

				if (AProjectile* Projectile = Cast<AProjectile>(GetWorld() -> SpawnActor(ProjectileClass, &SpawnLocation, &ProjectileRot, SpawnParameters)))
				{
					UE_LOG(LogEnemy, Display, TEXT("Enemy: %s shot at player from location: %s"), *GetName(), *GetActorLocation().ToString());
					Projectile->Parent = this;
					Projectile->DamageAmount = ShootingDamageAmount;
					Projectile->MovementSpeed = ShootingSpeed;
					AmmunitionCount--;
					bCanShoot = false;
				}
			}
		}
	} else {
		FVector NewLocation = GetActorLocation() + (Direction * EnemySpeed * DeltaTime);
		FRotator EnemyRotation = UKismetMathLibrary::MakeRotFromX(Direction);
		EnemyRotation.Pitch = 0;
		EnemyRotation.Roll = 0;
		SetActorLocationAndRotation(NewLocation, EnemyRotation);
	}
	
}

