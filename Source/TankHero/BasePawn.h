

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"

#include "Kismet/GameplayStatics.h"

#include "Bullet.h"
#include "NiagaraFunctionlibrary.h"

class UHealthComponent;
class UWidgetComponent;

#include "BasePawn.generated.h"

UCLASS()
class TANKHERO_API ABasePawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ABasePawn();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	

	UPROPERTY(VisibleAnywhere)
	class UCapsuleComponent* CapsuleComp;


	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* ChassisMesh;

	

	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* HatchMesh;

	

	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* wheelsMesh;

	UPROPERTY(EditAnywhere)
	USceneComponent* BulletSpawnPoint;

	UPROPERTY(EditAnywhere)
	TSubclassOf<ABullet> BulletClass;

	UPROPERTY(EditAnywhere)
	UNiagaraSystem* DeathParticles;

	UPROPERTY(EditAnywhere)
	USoundBase* DeathSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float FireRate = 1.f; 

	UPROPERTY(EditAnywhere)
	float Defense = 0.f;

	UPROPERTY(VisibleAnywhere)
	UWidgetComponent* HealthWidgetComp;

	UPROPERTY(VisibleAnywhere)
	UHealthComponent* HealthComp;

	class UHUDWidget* HealthWidget;

	bool bIsFiringCoolDown = false; // 是否正在冷却

	FTimerHandle FireTimerHandle;   //

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	virtual void Fire();

	void ResetFireCoolDown();

	void HandleDestruction();

	void OnHealthChanged(float CurrentHealth,float MaxHealth);

	// 用来控制血条隐藏的定时器句柄
	FTimerHandle HealthBarTimerHandle;

	// 隐藏血条的函数
	void HideHealthBar();

	
public:
	// 对象池数组（加 UPROPERTY 防止被虚幻垃圾回收机制误删）
	UPROPERTY()
	TArray<ABullet*> BulletPool;

	// 预先生成的池子大小
	UPROPERTY(EditAnywhere, Category = "Pool")
	int32 PoolSize = 20;

	// 初始化池子
	void InitializePool();

	// 从池子中获取一颗可用子弹
	ABullet* GetBulletFromPool();

};
