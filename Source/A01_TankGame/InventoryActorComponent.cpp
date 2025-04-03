// Fill out your copyright notice in the Description page of Project Settings.


#include "InventoryActorComponent.h"

#include "A01_TankGame.h"

// Sets default values for this component's properties
UInventoryActorComponent::UInventoryActorComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;
	InventorySize = 12;

	// ...
}

TArray<UItemObject*> UInventoryActorComponent::GetAllItems()
{
	return InventoryItems;
}

UItemObject* UInventoryActorComponent::GetItemAtIndex(int32 Index)
{
	if ( Index >= InventoryItems.Num() || Index < 0)
	{
		return nullptr;
	}
	return InventoryItems[Index];
}

bool UInventoryActorComponent::UseItemAtIndex(int32 Index, AA01_TankGamePlayerPawn* Pawn)
{
	if (Index >= InventoryItems.Num() || Index < 0)
	{
		return false;
	}
	UItemObject* UsedItem = InventoryItems[Index];
	UsedItem -> UseItem(Pawn);
	InventoryItems.RemoveAt(Index);
	return true;
}

bool UInventoryActorComponent::DeleteItemAtIndex(int32 Index)
{
	if(Index >= InventoryItems.Num() || Index <0)
    {
		return false;
    }
	UE_LOG(LogItemUsage, Display, TEXT("Item deleted: %s"), *InventoryItems[Index]->GetName());
    InventoryItems.RemoveAt(Index);
    return true;
}

bool UInventoryActorComponent::AddItem(UItemObject* NewItem)
{
	if(InventoryItems.Num() >= InventorySize)
	{
		return false;
	}
	InventoryItems.Add(NewItem);
	return true;
}

void UInventoryActorComponent::CreateDefaultItems()
{
	UItemObject* TempItem;
	TempItem = NewObject<UItemObject>();
	TempItem -> SetName("Health");
	TempItem ->SetDescription("A potion to recover lost health");
	InventoryItems.Add(TempItem);
	TempItem = NewObject<UItemObject>();
	TempItem -> SetName("Speed");
	TempItem -> SetDescription("Makes you faster for 10 seconds");
	InventoryItems.Add(TempItem);
	TempItem = NewObject<UItemObject>();
	TempItem -> SetName("Shrink");
	TempItem -> SetDescription("Makes you shrink for 10 seconds");
	InventoryItems.Add(TempItem);
	TempItem = NewObject<UItemObject>();
	TempItem -> SetName("Freeze");
	TempItem -> SetDescription("Makes you freeze time for 10 seconds");
	InventoryItems.Add(TempItem);
	// InventoryWidget -> RefreshInventory(InventoryItems);
}


// Called when the game starts
void UInventoryActorComponent::BeginPlay()
{
	Super::BeginPlay();
	CreateDefaultItems();

	// ...
}

