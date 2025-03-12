// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "A01_TankGamePlayerPawn.h"
#include "ItemObject.h"

#include "InventoryActorComponent.generated.h"
// #include "ItemObject.h"
// #include "A01_TankGamePlayerPawn.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class A01_TANKGAME_API UInventoryActorComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UInventoryActorComponent();
	
	TArray<UItemObject*> GetAllItems();
	UItemObject* GetItemAtIndex(int32 Index);
	bool UseItemAtIndex(int32 Index, AA01_TankGamePlayerPawn* Pawn);
	bool DeleteItemAtIndex(int32 Index);
	bool AddItem(UItemObject* NewItem);
	void CreateDefaultItems();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Inventory")
	int32 InventorySize;
	UPROPERTY()
	TArray<UItemObject*> InventoryItems;

public:	
	// Called every frame
	// virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
