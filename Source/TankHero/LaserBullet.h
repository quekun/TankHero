#pragma once

#include "CoreMinimal.h"
#include "Bullet.h"

class UNiagaraSystem;

#include "LaserBullet.generated.h"

UCLASS()
class TANKHERO_API ALaserBullet : public ABullet
{
	GENERATED_BODY()
public:
	ALaserBullet();

protected:
	virtual void BeginPlay() override;

private:
	// 内部执行函数
	void ExecuteLaserBounce();

	// 用来延迟回收激光管理器的定时器
	FTimerHandle ReturnToPoolTimer;

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Laser")
	float LaserRange = 10000.f;

	UPROPERTY(EditDefaultsOnly, Category = "Laser")
	UNiagaraSystem* LaserBeamEffect;

	virtual void Activate(FVector Location, FRotator Rotation, AActor* NewOwner) override;
	virtual void Deactivate() override;
};
