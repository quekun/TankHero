// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "NiagaraComponent.h"
#include "NiagaraFunctionlibrary.h"

#include "GameFramework/ProjectileMovementComponent.h"

#include "Bullet.generated.h"

UCLASS()
class TANKHERO_API ABullet : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABullet();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* BulletMesh;

	UPROPERTY(EditAnywhere)
	float Damage;

	UPROPERTY(EditAnywhere)
	UNiagaraSystem* HitParticles;

	UPROPERTY(EditAnywhere)
	USoundBase* HitSound;

	UPROPERTY(EditAnywhere)
	USoundBase* LaunchSound;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UCameraShakeBase> HitCameraShakeClass;

	UFUNCTION()
	virtual void OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	UPROPERTY(EditAnywhere)
	int32 BounceFrequency = 1;

	UPROPERTY(EditAnywhere)
	UProjectileMovementComponent* ProjectileMovementComp;

	
public:
	// 标记当前子弹是否在池子中闲置可用
	bool bIsAvailable = true;

	// 记录初始的反弹次数，用于复活时重置
	int32 InitialBounceFrequency;

	// 激活子弹（从池子里拿出来时调用）
	virtual void Activate(FVector Location, FRotator Rotation, AActor* NewOwner);

	// 休眠子弹（打中东西后调用，代替 Destroy）
	virtual void Deactivate();

};
