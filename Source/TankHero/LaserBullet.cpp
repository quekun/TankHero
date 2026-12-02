#include "LaserBullet.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "Kismet/GameplayStatics.h"


ALaserBullet::ALaserBullet()
{
	//关闭 Tick
	PrimaryActorTick.bCanEverTick = false;
	Damage = 50.f;

	
}

void ALaserBullet::BeginPlay()
{
	Super::BeginPlay();
	this->Tags.AddUnique(FName("Laser"));

	if (BulletMesh)
	{
		BulletMesh->SetVisibility(false);
		BulletMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}


void ALaserBullet::Activate(FVector Location, FRotator Rotation, AActor* NewOwner)
{
	
	Super::Activate(Location, Rotation, NewOwner);

	// 父类 Activate 会打开网格体和物理组件，再次关掉
	if (BulletMesh)
	{
		BulletMesh->SetVisibility(false);
		BulletMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	if (ProjectileMovementComp)
	{
		ProjectileMovementComp->StopMovementImmediately();
		ProjectileMovementComp->Deactivate();
	}

	
	ExecuteLaserBounce();

	// 用定时器
	GetWorldTimerManager().SetTimer(
		ReturnToPoolTimer,
		this,
		&ALaserBullet::Deactivate,
		1.0f, // 1秒后回收
		false
	);
}


void ALaserBullet::Deactivate()
{
	Super::Deactivate();

	// 清除可能残留的定时器
	GetWorldTimerManager().ClearTimer(ReturnToPoolTimer);
}

void ALaserBullet::ExecuteLaserBounce()
{
	UWorld* World = GetWorld();
	if (!World) return;

	FVector CurrentStart = GetActorLocation();
	FVector CurrentDirection = GetActorForwardVector();
	if (HitParticles && HitSound)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), HitParticles,
			GetActorLocation(), GetActorRotation());

		UGameplayStatics::PlaySoundAtLocation(GetWorld(), HitSound, GetActorLocation());
	}
	for (int32 i = 0; i <= BounceFrequency; ++i)
	{
		FVector CurrentEnd = CurrentStart + (CurrentDirection * LaserRange);
		FHitResult Hit;

		FCollisionQueryParams QueryParams;
		QueryParams.AddIgnoredActor(this);
		if (GetOwner())
		{
			QueryParams.AddIgnoredActor(GetOwner());
		}

		bool bHit = World->LineTraceSingleByChannel(Hit, CurrentStart, CurrentEnd, ECC_Visibility, QueryParams);
		FVector BeamEnd = bHit ? Hit.ImpactPoint : CurrentEnd;

		if (LaserBeamEffect)
		{
			UNiagaraComponent* BeamComp = UNiagaraFunctionLibrary::SpawnSystemAtLocation(World, LaserBeamEffect, CurrentStart);
			if (BeamComp)
			{
				BeamComp->SetVectorParameter(FName("BeamStart"), CurrentStart);
				BeamComp->SetVectorParameter(FName("BeamEnd"), BeamEnd);
			}
		}

		if (bHit)
		{
			AActor* HitActor = Hit.GetActor();
			if (HitActor)
			{
				UGameplayStatics::ApplyDamage(HitActor, Damage, GetInstigatorController(), this, UDamageType::StaticClass());
			}

			CurrentDirection = FMath::GetReflectionVector(CurrentDirection, Hit.ImpactNormal);
			CurrentDirection.Normalize();
			CurrentStart = Hit.ImpactPoint + (Hit.ImpactNormal * 1.0f);
		}
		else
		{
			break;
		}
	}
}
