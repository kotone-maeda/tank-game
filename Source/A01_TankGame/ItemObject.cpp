// Fill out your copyright notice in the Description page of Project Settings.


#include "ItemObject.h"

#include "A01_TankGame.h"

UItemObject::UItemObject()
{
	ItemName = FString("None");
	ItemDescription = FString("A default description");
}

void UItemObject::SetName(FString Name)
{
	ItemName = Name;
}

void UItemObject::SetDescription(FString Description)
{
	ItemDescription = Description;
}

FString UItemObject::GetName()
{
	return ItemName;
}

FString UItemObject::GetDescription()
{
	return ItemDescription;
}

void UItemObject::UseItem(AA01_TankGamePlayerPawn* Character)
{
	UE_LOG(LogItemUsage, Display, TEXT("Item used: %s"), *GetName());
}
