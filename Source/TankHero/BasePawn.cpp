// Fill out your copyright notice in the Description page of Project Settings.


#include "BasePawn.h"

#include "Bullet.h"

#include "Tank.h"

#include "Components/WidgetComponent.h"

#include "HUDWidget.h"
#include "HealthComponent.h"
#include "Components/CapsuleComponent.h"



ABasePawn::ABasePawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

    CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComp"));
    
    ChassisMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ChassisMesh"));
    
    HatchMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HatchMesh"));
    
    wheelsMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("heels_02_Mesh"));
    
    BulletSpawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("BulletSpawnPoint"));

    HealthWidgetComp = CreateDefaultSubobject<UWidgetComponent>(TEXT("HealthWidgetComp"));
    
    HealthComp = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComp"));

    SetRootComponent(CapsuleComp);
    wheelsMesh->SetupAttachment(RootComponent);
    HealthWidgetComp->SetupAttachment(RootComponent);

}

// Called when the game starts or when spawned
void ABasePawn::BeginPlay()
{
    Super::BeginPlay();
    if (HealthWidgetComp)
    {
        // 从组件中获取真正生成的 UI 实例，并转为你自己的 UHUDWidget 类
        HealthWidget = Cast<UHUDWidget>(HealthWidgetComp->GetUserWidgetObject());

        HealthWidgetComp->SetVisibility(false);
    }

    //初始化子弹对象池
    InitializePool();
}

// Called every frame
void ABasePawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ABasePawn::Fire()
{
    bIsFiringCoolDown = true; // 别忘了在这里设为 true 开始冷却！

    FVector SpawnLocation = BulletSpawnPoint->GetComponentLocation();
    FRotator SpawnRotation = BulletSpawnPoint->GetComponentRotation();

    // 从对象池中获取子弹
    ABullet* Bullet = GetBulletFromPool();
    if (Bullet)
    {
        // 处理特殊 BUFF 逻辑
        if (this->ActorHasTag(FName("BounceUp")))
        {
            // 在 Activate 前修改 InitialBounceFrequency，这样重置时就会以新的为准
            Bullet->InitialBounceFrequency++;
        }

        // 调用激活函数
        Bullet->Activate(SpawnLocation, SpawnRotation, this);
    }

    // 冷却为真放在子类
    GetWorldTimerManager().SetTimer(
        FireTimerHandle,	// 计时器句柄
        this,				// 当前对象
        &ABasePawn::ResetFireCoolDown, // 冷却结束调用的函数
        FireRate,			// 间隔时间（秒）
        false				// 不循环
    );
}

void ABasePawn::ResetFireCoolDown()
{
    bIsFiringCoolDown = false;
}

void ABasePawn::HandleDestruction()
{
    if (DeathParticles&& DeathSound)
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), DeathParticles, GetActorLocation(),
            GetActorRotation());

        UGameplayStatics::PlaySoundAtLocation(GetWorld(), DeathSound, GetActorLocation());
    }
}

void ABasePawn::OnHealthChanged(float CurrentHealth, float MaxHealth)
{
    if (HealthWidget)
    {
        // 调用之前在 UHUDWidget 里写好的变色+更新进度条的函数
        HealthWidget->SetHealthBarPercent(CurrentHealth, MaxHealth);
    }

    // 【新增】血条显示与 2 秒倒计时隐藏逻辑
    if (HealthWidgetComp)
    {
        // 1. 只要血量改变，立刻把血条组件显示出来
        HealthWidgetComp->SetVisibility(true);

        // 2. 开启/重置定时器。
        // 如果之前已经有一个 2 秒定时器在跑，再次调用 SetTimer 会自动刷新倒计时回到 2 秒。
        GetWorldTimerManager().SetTimer(
            HealthBarTimerHandle,    // 计时器句柄
            this,                    // 当前对象
            &ABasePawn::HideHealthBar, // 2秒后执行隐藏函数
            2.0f,                    // 间隔时间（秒）
            false                    // 不循环
        );
    }
}

void ABasePawn::HideHealthBar()
{
    if (HealthWidgetComp)
    {
        HealthWidgetComp->SetVisibility(false);
    }
}


void ABasePawn::InitializePool()
{
    if (!BulletClass) return;

    for (int32 i = 0; i < PoolSize; i++)
    {
        // 统一在世界原点生成子弹
        ABullet* NewBullet = GetWorld()->SpawnActor<ABullet>(BulletClass, FVector::ZeroVector, FRotator::ZeroRotator);
        if (NewBullet)
        {
            // 生成后立刻让它“休眠”隐身
            NewBullet->Deactivate();
            // 加入池子管理
            BulletPool.Add(NewBullet);
        }
    }
}

ABullet* ABasePawn::GetBulletFromPool()
{
    // 遍历池子，找出一颗处于休眠状态的子弹
    for (ABullet* Bullet : BulletPool)
    {
        if (Bullet && Bullet->bIsAvailable)
        {
            return Bullet;
        }
    }

    // 如果池子里的子弹全都打光了（比如射速太快），自动扩容（再生成一颗新的）
    if (BulletClass)
    {
        ABullet* NewBullet = GetWorld()->SpawnActor<ABullet>(BulletClass, FVector::ZeroVector, FRotator::ZeroRotator);
        if (NewBullet)
        {
            NewBullet->Deactivate();
            BulletPool.Add(NewBullet);
            return NewBullet;
        }
    }
    return nullptr;
}


