// Fill out your copyright notice in the Description page of Project Settings.


#include "Bullet.h"

#include "Kismet/GameplayStatics.h"
#include "Tank.h"
#include "FlexibleWall.h"


#define ECC_EnemyBullet ECC_GameTraceChannel2  

// Sets default values
ABullet::ABullet()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	BulletMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BulletMesh"));
	RootComponent = BulletMesh;
	ProjectileMovementComp = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovementComp_New"));
}

// Called when the game starts or when spawned
void ABullet::BeginPlay()
{
	Super::BeginPlay();
	BulletMesh->OnComponentHit.AddDynamic(this, &ABullet::OnHit);
	InitialBounceFrequency = BounceFrequency;
	
}

// Called every frame
void ABullet::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ABullet::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (!OtherActor)
	{
		return;
	}
	if (!BounceFrequency)
	{
		Deactivate();
	}
	if (OtherActor->ActorHasTag(FName("Enemy"))|| OtherActor->ActorHasTag(FName("Tank")))
	{
		if (OtherActor->ActorHasTag(FName("Tank")))
		{
			ATank* Tank = Cast<ATank>(OtherActor);
			Tank->Flawless = false;
		}
		AActor* MyOwner = GetOwner();
		if (MyOwner && OtherActor != this)
		{
			UGameplayStatics::ApplyDamage(OtherActor, Damage, MyOwner->GetInstigatorController(),
				this, UDamageType::StaticClass());

			if (HitParticles&& HitSound)
			{
				UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), HitParticles,
					GetActorLocation(), GetActorRotation());

				UGameplayStatics::PlaySoundAtLocation(GetWorld(), HitSound, GetActorLocation());
			}
			if (HitCameraShakeClass)
			{
				APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
				if (PlayerController)
				{
					PlayerController->ClientStartCameraShake(HitCameraShakeClass);
				}
			}
		}
		if (!this->ActorHasTag(FName("Sonic")))
		{
			Deactivate();
		}
		return;
	}
	//后续就是墙壁，红墙不用考虑，与子弹不会接触
	else if (OtherActor->ActorHasTag(FName("NormalWall")))
	{
		if (!this->ActorHasTag(FName("Sonic")))//不是音波子弹就进行后续
		{
			--BounceFrequency;
		}
	}
	else if (OtherActor->ActorHasTag(FName("BlueLaserWall")))
	{
		if (!this->ActorHasTag(FName("Sonic")))//不是音波子弹就进行后续
		{
			--BounceFrequency;
		}
	}
	else if (OtherActor->ActorHasTag(FName("FlexibleWall")))
	{
		if (!this->ActorHasTag(FName("Sonic")))//不是音波子弹就进行后续
		{
			AFlexibleWall* Flexible = Cast<AFlexibleWall>(OtherActor);
			if (Flexible&& !Flexible->IsLower)//此时没有下降
			{
				Flexible->LowerWall();
				--BounceFrequency;
			}
		}
	}
}


void ABullet::Activate(FVector Location, FRotator Rotation, AActor* NewOwner)
{
	bIsAvailable = false;
	SetOwner(NewOwner);
	SetActorLocationAndRotation(Location, Rotation);

	//动态修改碰撞通道
	if (NewOwner)
	{
		if (NewOwner->ActorHasTag(FName("Enemy")))
		{
			// 如果是敌人开火，把子弹变成“敌人子弹通道”
			BulletMesh->SetCollisionObjectType(ECC_EnemyBullet);
		}
		else
		{
			// 如果是玩家开火，恢复成普通的动态物体
			BulletMesh->SetCollisionObjectType(ECC_WorldDynamic);
		}
	}

	// 恢复状态
	SetActorHiddenInGame(false);
	SetActorEnableCollision(true);
	SetActorTickEnabled(true);

	// 重置反弹次数
	BounceFrequency = InitialBounceFrequency;

	// 恢复物理运动组件
	if (ProjectileMovementComp)
	{
		ProjectileMovementComp->SetComponentTickEnabled(true);
		ProjectileMovementComp->Activate(true); // 重新激活组件
		// 赋予初始速度，方向为当前朝向
		ProjectileMovementComp->Velocity = Rotation.Vector() * ProjectileMovementComp->InitialSpeed;
	}

	// 播放开火音效
	if (LaunchSound)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), LaunchSound, GetActorLocation());
	}
}

void ABullet::Deactivate()
{
	bIsAvailable = true; // 标记为回收到池子中了

	// 隐藏并关闭物理与碰撞
	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);
	SetActorTickEnabled(false);

	// 停止物理运动组件
	if (ProjectileMovementComp)
	{
		ProjectileMovementComp->StopMovementImmediately();
		ProjectileMovementComp->SetComponentTickEnabled(false);
		ProjectileMovementComp->Deactivate();
	}
}


