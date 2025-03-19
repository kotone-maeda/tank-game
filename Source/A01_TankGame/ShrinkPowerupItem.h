// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemObject.h"
#include "ShrinkPowerupItem.generated.h"

/**
 * 
 */
UCLASS()
class A01_TANKGAME_API UShrinkPowerupItem : public UItemObject
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ShrinkScale;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ShrinkDuration;

	bool bIsShrink;

	FTimerHandle ShrinkTimer;

	UPROPERTY(EditAnywhere)
	AA01_TankGamePlayerPawn* AffectedCharacter;

public:
	UShrinkPowerupItem();
	virtual void UseItem(AA01_TankGamePlayerPawn* Character) override;
	
	UFUNCTION()
		void OnShrinkPowerupEnd();
};
