# TankHero
核心技术点展示：弹药对象池与自定义碰撞矩阵

```cpp

------------------------BasePawn.cpp----------------------

void ABasePawn::BeginPlay()
{
    ....
    InitializePool();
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
    .....
}

void ABasePawn::InitializePool()
{
    .....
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

-------------------------------------------------


-----------------Bullet.cpp-------------------

#define ECC_EnemyBullet ECC_GameTraceChannel2

void ABullet::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
 	 ..........
	if (!BounceFrequency)
	{
		Deactivate();
	}
	if (OtherActor->ActorHasTag(FName("Enemy"))|| OtherActor->ActorHasTag(FName("Tank")))
	{
		if (!this->ActorHasTag(FName("Sonic")))
		{
			Deactivate();
		}
		return;
	}
  	...........
}

void ABullet::Activate(FVector Location, FRotator Rotation, AActor* NewOwner)
{
  	.......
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
  	........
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

--------------------------------------------


----------------------Tank.cpp---------------------

void ATank::SetNewBullet(TSubclassOf<ABullet> NewBullet)
{
    // 如果吃到的子弹和当前的一样，就什么都不做
    if (BulletClass == NewBullet) return;
    // 更新子弹类型
    BulletClass = NewBullet;
    //销毁旧的对象池
    for (ABullet* OldBullet : BulletPool)
    {
        if (OldBullet)
        {
            OldBullet->Destroy(); 
        }
    }
    BulletPool.Empty(); // 清空数组
    // 调用父类的初始化函数，为新武器生成一池子新子弹！
    InitializePool();
}

------------------------------------------------


----------------------Enemy.cpp---------------------

void AEnemy::HandleDestruction()
{
    Super::HandleDestruction();
    // 敌人在被销毁前，抹杀池子里休眠的子弹
    for (ABullet* PoolBullet : BulletPool)
    {
        if (PoolBullet)
        {
            PoolBullet->Destroy();
        }
    }
    BulletPool.Empty(); // 清空数组引用
    Destroy();
}

-------------------------------------------------

```
