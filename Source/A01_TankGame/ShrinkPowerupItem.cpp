// Fill out your copyright notice in the Description page of Project Settings.


#include "ShrinkPowerupItem.h"
#include "A01_TankGamePlayerPawn.h"

UShrinkPowerupItem::UShrinkPowerupItem()
{
	ItemName = "Shrink";
	ItemDescription = "A mysterious rune. Said to make you shrink";
	ShrinkScale = 0.5f;
	ShrinkDuration = 5.f;
	bIsShrink = false;
}

void UShrinkPowerupItem::UseItem(AA01_TankGamePlayerPawn* Character)
{
	Super::UseItem(Character);

	if (Character && !bIsShrink)
	{
		bIsShrink = true;
		AffectedCharacter = Character;
		FVector NewScale = Character -> GetActorScale3D() * ShrinkScale;
		Character -> SetActorScale3D(NewScale);
		Character -> GetWorld() -> GetTimerManager().SetTimer(ShrinkTimer, this, &UShrinkPowerupItem::OnShrinkPowerupEnd, ShrinkDuration, false);
		
	}
}

void UShrinkPowerupItem::OnShrinkPowerupEnd()
{
	if (AffectedCharacter)
	{
		bIsShrink = false;
		FVector NewScale = AffectedCharacter -> GetActorScale3D() / ShrinkScale;
		AffectedCharacter -> SetActorScale3D(NewScale);
		AffectedCharacter = nullptr;
	}
}
