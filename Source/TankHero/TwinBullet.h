// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Bullet.h"

#include "GameFramework/ProjectileMovementComponent.h"

#include "TwinBullet.generated.h"

/**
 * 
 */
UCLASS()
class TANKHERO_API ATwinBullet : public ABullet
{
	GENERATED_BODY()
public:
	ATwinBullet();
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;


};
