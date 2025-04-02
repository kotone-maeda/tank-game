// Fill out your copyright notice in the Description page of Project Settings.
#pragma once

#include "ItemObject.h"
#include "CoreMinimal.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "InventoryWidget.h"
#include "A01_TankGamePlayerPawn.generated.h"

UCLASS()
class A01_TANKGAME_API AA01_TankGamePlayerPawn : public APawn
{
	GENERATED_BODY()

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;
	
	/** MappingContext */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* DefaultMappingContext;

public:
	// Sets default values for this pawn's properties
	AA01_TankGamePlayerPawn();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UInventoryWidget> InventoryWidgetClass;

	UPROPERTY()
	UInventoryWidget* InventoryWidget;

	UItemObject* GetItemAtIndex(int32 Index);
	void DeleteItemAtIndex(int32 Index);

	UPROPERTY(EditAnywhere)
	UInputAction* MoveAction;

	UPROPERTY(EditAnywhere)
	UInputAction* InventoryAction;
	
	bool bIsInventoryOpen;
	FVector MovementAxis;

	UPROPERTY(EditAnywhere)
	float TankSpeed;

	UFUNCTION()
		void Move(const FInputActionValue& Value);
	UFUNCTION()
		void MoveEnd();
	UFUNCTION()
		void ToggleInventory();

	// For shooting action...
	UPROPERTY(EditAnywhere)
		UInputAction* ShootAction;
	UPROPERTY(EditAnywhere)
		UInputAction* TurnAction;
	UPROPERTY(EditAnywhere)
		UInputAction* RotateTurretAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		TSubclassOf<class AProjectile> ProjectileClass;
	UPROPERTY(EditAnywhere)
		USceneComponent* TankBarrelOffset;
	float TurnAxis;
	float RotateTurretAxis;
	UPROPERTY(EditAnywhere)
		float TurnSpeed;
	UFUNCTION()
		void Shoot();
	UFUNCTION()
		void Turn(const FInputActionValue& Value);
	UFUNCTION()
		void RotateTurret(const FInputActionValue& Value);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<class AOrbitingShields> OrbitingShieldsClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USceneComponent* ShieldsOffset;

	UPROPERTY()
	AOrbitingShields* Shields;

	UFUNCTION()
	void SpawnShields();

	UPROPERTY(EditAnywhere,Category = "Tank Meshes")
	UStaticMeshComponent* TankBody;
	
	UPROPERTY(EditAnywhere,Category = "Tank Meshes")
	UStaticMeshComponent* TankTurret;
	
	UPROPERTY(EditAnywhere,Category = "Tank Meshes")
	UStaticMeshComponent* TankBarrel;
	
	
	UPROPERTY(EditAnywhere, Category = "Tank Meshes")
	UStaticMeshComponent* WheelLeftOne;

	UPROPERTY(EditAnywhere,Category = "Tank Meshes")
	UStaticMeshComponent* WheelLeftTwo;
	
	UPROPERTY(EditAnywhere,Category = "Tank Meshes")
	UStaticMeshComponent* WheelLeftThree;
	
	UPROPERTY(EditAnywhere,Category = "Tank Meshes")
	UStaticMeshComponent* WheelLeftFour;
	
	
	UPROPERTY(EditAnywhere,Category = "Tank Meshes")
	UStaticMeshComponent* WheelRightOne;
	
	UPROPERTY(EditAnywhere,Category = "Tank Meshes")
	UStaticMeshComponent* WheelRightTwo;
	
	UPROPERTY(EditAnywhere,Category = "Tank Meshes")
	UStaticMeshComponent* WheelRightThree;
	
	UPROPERTY(EditAnywhere,Category = "Tank Meshes")
	UStaticMeshComponent* WheelRightFour;

	bool AddItem(UItemObject* NewItem);

	void UseItem(int32 Index);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CurrentHealth = 100;

	void DamageTank(float Damage);
		
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	// void CreateDefaultItems();
	// UPROPERTY()
	// 	TArray<UItemObject*> InventoryItems;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/** Returns CameraBoom subobject **/
	FORCEINLINE USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	/** Returns FollowCamera subobject **/
	FORCEINLINE UCameraComponent* GetFollowCamera() const { return FollowCamera; }

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory")
	class UInventoryActorComponent* InventoryComponent;

};
