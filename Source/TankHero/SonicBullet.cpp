#include "SonicBullet.h"
#include "Kismet/GameplayStatics.h"

#define ECC_Enemy ECC_GameTraceChannel1

ASonicBullet::ASonicBullet()
{
    PrimaryActorTick.bCanEverTick = true;
    Damage = 50.f;
}

void ASonicBullet::BeginPlay()
{
    Super::BeginPlay();
    this->Tags.AddUnique(FName("Sonic"));

    // 记录生成时的初始大小
    InitialScale = BulletMesh->GetRelativeScale3D();

    // 假设你的敌人是 Pawn 类型（如果是有自定义通道，可以把 ECC_Pawn 换成你的通道）
    if (BulletMesh)
    {
        BulletMesh->SetCollisionResponseToChannel(ECC_Enemy, ECR_Overlap);

        // 【关键2】：绑定重叠事件！当重叠发生时，调用 OnSonicOverlap
        BulletMesh->OnComponentBeginOverlap.AddDynamic(this, &ASonicBullet::OnSonicOverlap);
    }
}


void ASonicBullet::OnSonicOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    // 防止打到自己或者发射者（玩家自己）
    if (!OtherActor || OtherActor == this || OtherActor == GetOwner())
    {
        return;
    }

    // 既然只有玩家发射，那它只管对“Enemy”造成伤害就行了！
    if (OtherActor->ActorHasTag(FName("Enemy")))
    {
        UE_LOG(LogTemp, Warning, TEXT("%s"), *OtherActor->GetActorNameOrLabel());
        AActor* MyOwner = GetOwner();
        if (MyOwner)
        {
            // 造成伤害
            UGameplayStatics::ApplyDamage(OtherActor, Damage, MyOwner->GetInstigatorController(), this, UDamageType::StaticClass());

            // 播放特效和声音
            if (HitParticles && HitSound)
            {
                UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), HitParticles, OtherActor->GetActorLocation(), GetActorRotation());
                UGameplayStatics::PlaySoundAtLocation(GetWorld(), HitSound, OtherActor->GetActorLocation());
            }

            // 屏幕震动
            if (HitCameraShakeClass)
            {
                APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
                if (PlayerController)
                {
                    PlayerController->ClientStartCameraShake(HitCameraShakeClass);
                }
            }
        }
    }
}

void ASonicBullet::Activate(FVector Location, FRotator Rotation, AActor* NewOwner)
{
    if (BulletMesh)
    {
        BulletMesh->SetRelativeScale3D(InitialScale);
    }

    //重置寿命计数器
    LifeSpan = 0.0f;

    // 【第二步】：现在它是安全的原始小尺寸了，再去调用父类激活位置、碰撞和速度
    Super::Activate(Location, Rotation, NewOwner);
}

void ASonicBullet::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    LifeSpan += DeltaTime;

    if (LifeSpan >= MaxLifeSpan)
    {
        // 回到池子
        Deactivate();
        return;
    }

    float SideMultiplier = FMath::Pow(ExpandSpeed, LifeSpan);

    FVector NewRelativeScale = InitialScale;
    NewRelativeScale.Y = InitialScale.Y * SideMultiplier;

    BulletMesh->SetRelativeScale3D(NewRelativeScale);
}

