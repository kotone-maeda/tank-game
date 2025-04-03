// Fill out your copyright notice in the Description page of Project Settings.


#include "A01_TankGamePlayerPawn.h"

#include "A01_TankGame.h"
#include "InventoryActorComponent.h"
#include "Projectile.h"
#include "OrbitingShields.h"

// Sets default values
AA01_TankGamePlayerPawn::AA01_TankGamePlayerPawn()
{
	//Create a Root Component to attach everything to
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root Component"));
	
	// Setup Tank Mesh Components
	TankBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Tank Body"));
	TankBody->SetupAttachment(RootComponent);
	TankTurret = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Tank Turret"));
	TankTurret->SetupAttachment(TankBody);
	TankBarrel = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Tank Barrel"));
	TankBarrel->SetupAttachment(TankTurret);
	// Setup each of the wheels. These are attached to the tank body
	WheelLeftOne = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Left One"));
	WheelLeftTwo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Left Two"));
	WheelLeftThree = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Left Three"));
	WheelLeftFour = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Left Four"));
	WheelRightOne = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Right One"));
	WheelRightTwo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Right Two"));
	WheelRightThree = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Right Three"));
	WheelRightFour = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Right Four"));

	WheelLeftOne->SetupAttachment(TankBody);
	WheelLeftTwo->SetupAttachment(TankBody);
	WheelLeftThree->SetupAttachment(TankBody);
	WheelLeftFour->SetupAttachment(TankBody);
	WheelRightOne->SetupAttachment(TankBody);
	WheelRightTwo->SetupAttachment(TankBody);
	WheelRightThree->SetupAttachment(TankBody);
	WheelRightFour->SetupAttachment(TankBody);
	
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f; // The camera follows at this distance behind the character	
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	bIsInventoryOpen = false;

	InventoryComponent = CreateDefaultSubobject<UInventoryActorComponent>(TEXT("Inventory Component"));

	TankBarrelOffset = CreateDefaultSubobject<USceneComponent>(TEXT("Tank Barrel Offset"));
	TankBarrelOffset -> SetupAttachment(TankBarrel);
	TurnSpeed = 90;

	ShieldsOffset = CreateDefaultSubobject<USceneComponent>(TEXT("Shields Offset"));
	ShieldsOffset -> SetupAttachment(RootComponent);
}

UItemObject* AA01_TankGamePlayerPawn::GetItemAtIndex(int32 Index)
{
	return InventoryComponent -> GetItemAtIndex(Index);
}

void AA01_TankGamePlayerPawn::DeleteItemAtIndex(int32 Index)
{
	InventoryComponent -> DeleteItemAtIndex(Index);
	InventoryWidget -> RefreshInventory(InventoryComponent-> GetAllItems());
}

void AA01_TankGamePlayerPawn::Move(const FInputActionValue& Value)
{
	FVector2D InputAxis = Value.Get<FVector2D>();
    MovementAxis = FVector(InputAxis.X, InputAxis.Y, 0);
}

void AA01_TankGamePlayerPawn::MoveEnd()
{
    MovementAxis = FVector::Zero();
	TurnAxis = 0;
	RotateTurretAxis = 0;
}

void AA01_TankGamePlayerPawn::ToggleInventory()
{
	APlayerController* PlayerController = Cast<APlayerController>(Controller);

	if (!PlayerController)
		return;

	if (bIsInventoryOpen)
	{
		PlayerController -> SetInputMode(FInputModeGameOnly());
		InventoryWidget -> RemoveFromParent();
		PlayerController -> bShowMouseCursor = false;
	}
	else
	{
		InventoryWidget -> AddToViewport();
		InventoryWidget -> RefreshInventory(InventoryComponent -> GetAllItems());
		PlayerController -> SetInputMode(FInputModeGameAndUI());
		PlayerController -> bShowMouseCursor = true;
	}

	bIsInventoryOpen = !bIsInventoryOpen;
}

void AA01_TankGamePlayerPawn::Shoot()
{
	if (!ProjectileClass)
		return;

	FActorSpawnParameters SpawnParameters = FActorSpawnParameters();
	SpawnParameters.bNoFail = false;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	FRotator ProjectileRot = TankBarrel -> GetRightVector().Rotation();
	FVector BarrelOffsetLocation = TankBarrelOffset -> GetRelativeLocation();
	FVector OffsetLocation = FVector(BarrelOffsetLocation.Y, BarrelOffsetLocation.X, BarrelOffsetLocation.Z);
	OffsetLocation = ProjectileRot.RotateVector(OffsetLocation);
	FVector SpawnLocation = GetActorLocation() + OffsetLocation;

	AProjectile* Projectile = Cast<AProjectile>(GetWorld() -> SpawnActor(ProjectileClass, &SpawnLocation, &ProjectileRot,
		SpawnParameters));

	if (Projectile)
	{
		Projectile -> Parent = this;
	}
}

void AA01_TankGamePlayerPawn::Turn(const FInputActionValue& Value)
{
	float InputAxis = Value.Get<float>();
	TurnAxis = InputAxis;
}

void AA01_TankGamePlayerPawn::RotateTurret(const FInputActionValue& Value)
{
	float InputAxis = Value.Get<float>();
	RotateTurretAxis = InputAxis;
}

void AA01_TankGamePlayerPawn::SpawnShields()
{
	if (!ShieldsOffset)
	{
		UE_LOG(LogTemp, Error, TEXT("Pawn ShieldsOffset is nullptr!"));
		return;
	}
	if (!OrbitingShieldsClass)
	{
		UE_LOG(LogTemp, Error, TEXT("OrbitingShieldsClass is nullptr!"));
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

//void AA01_TankGamePlayerPawn::ShrinkTankScale(FVector Scale)
//{
//	TankBodySetActorScale3D(Scale);
//}

bool AA01_TankGamePlayerPawn::AddItem(UItemObject* NewItem)
{
	return InventoryComponent -> AddItem(NewItem);
}

void AA01_TankGamePlayerPawn::UseItem(int32 Index)
{
	InventoryComponent -> UseItemAtIndex(Index, this);
	InventoryWidget -> RefreshInventory(InventoryComponent -> GetAllItems());
}

void AA01_TankGamePlayerPawn::DamageTank(float Damage)
{
	CurrentHealth -= Damage;
	UE_LOG(LogPlayerDamage, Display, TEXT("Player health changed to: %f"), CurrentHealth);

	if (CurrentHealth <= 0)
	{
		APlayerController* PlayerController = Cast<APlayerController>(GetController());
		PlayerController -> RestartLevel();
	}
}

// Called when the game starts or when spawned
void AA01_TankGamePlayerPawn::BeginPlay()
{
	Super::BeginPlay();

	// Force the RootComponent to be movable (?)
	RootComponent->SetMobility(EComponentMobility::Type::Movable);

	//Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}

		if (InventoryWidgetClass)
		{
			InventoryWidget = CreateWidget<UInventoryWidget>(PlayerController, InventoryWidgetClass);
			// InventoryWidget->AddToViewport();
			InventoryWidget->Owner = this; 
		}
		// CreateDefaultItems();
	}
	UE_LOG(LogTemp, Warning, TEXT("Shields are called!"));
	SpawnShields();
}

// Called every frame
void AA01_TankGamePlayerPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (MovementAxis.Size() > 0) {
		FVector MovementAmount = MovementAxis;
		MovementAmount.Normalize();
		MovementAmount = GetActorForwardVector().Rotation().RotateVector(MovementAmount);
		MovementAmount *= TankSpeed * DeltaTime;
		SetActorLocation(MovementAmount + GetActorLocation());
	}

	if (TurnAxis != 0)
	{
		float RotationAmount = TurnSpeed * DeltaTime * TurnAxis;
		FRotator CurrentRotation = GetActorRotation();
		FRotator NewRotation = CurrentRotation + FRotator(0, RotationAmount, 0);
		SetActorRotation(NewRotation);
		GetController() -> SetControlRotation(NewRotation);
	}

	if (RotateTurretAxis != 0)
	{
		FRotator CurrentRotation = TankTurret -> GetRelativeRotation();
		float RotationAmount = TurnSpeed * DeltaTime * RotateTurretAxis;
		FRotator NewRotation = CurrentRotation + FRotator(0, RotationAmount, 0);
		TankTurret -> SetRelativeRotation(NewRotation);
	}

	if (GEngine)
	{
		GEngine -> AddOnScreenDebugMessage(1, 2.0f, FColor::Yellow,
			FString::Printf(TEXT("Tank Pawn's Current Health is %f"), CurrentHealth));
	}
}

// Called to bind functionality to input
void AA01_TankGamePlayerPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Moving
		EnhancedInputComponent -> BindAction(MoveAction, ETriggerEvent::Triggered, this, &AA01_TankGamePlayerPawn::Move);
		EnhancedInputComponent -> BindAction(MoveAction, ETriggerEvent::Completed, this, &AA01_TankGamePlayerPawn::MoveEnd);

		// Open/ Close Inventory
		EnhancedInputComponent -> BindAction(InventoryAction, ETriggerEvent::Started, this, &AA01_TankGamePlayerPawn::ToggleInventory);

		EnhancedInputComponent -> BindAction(ShootAction, ETriggerEvent::Started, this, &AA01_TankGamePlayerPawn::Shoot);
		EnhancedInputComponent -> BindAction(TurnAction, ETriggerEvent::Triggered, this, &AA01_TankGamePlayerPawn::Turn);
		EnhancedInputComponent -> BindAction(TurnAction, ETriggerEvent::Completed, this, &AA01_TankGamePlayerPawn::MoveEnd);
		EnhancedInputComponent -> BindAction(RotateTurretAction, ETriggerEvent::Triggered, this, &AA01_TankGamePlayerPawn::RotateTurret);
		EnhancedInputComponent -> BindAction(RotateTurretAction, ETriggerEvent::Completed, this, &AA01_TankGamePlayerPawn::MoveEnd);

	}
}