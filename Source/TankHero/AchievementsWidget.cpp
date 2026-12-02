// Fill out your copyright notice in the Description page of Project Settings.


#include "AchievementsWidget.h"
#include "Components/TextBlock.h"
#include "TankHeroSaveGame.h" 
#include "Components/Button.h"
#include "MainMenuWidget.h"

void UAchievementsWidget::NativeConstruct()
{
	Super::NativeConstruct();

	GameInst = Cast<UTankHeroGameInstance>(GetGameInstance());

	if (GameInst)
	{
		// 定义未解锁（灰色）和已解锁（蓝色）的颜色
		FSlateColor LockedColor = FSlateColor(FLinearColor::Black); // 黑色

		FSlateColor UnlockedColor = FSlateColor(FLinearColor::Blue); // 蓝色

		// 默认状态为未解锁
		bool bFlawlessUnlocked = false;
		bool bItemlessUnlocked = false;
		bool bSpeedRunUnlocked = false;

		// 总关卡数通过 GameInstance 的 LevelList 获取
		int32 TotalLevels = GameInst->LevelList.Num();

		// 从 CurrentSaveGame 里面读取数组
		if (GameInst->CurrentSaveGame)
		{
			bFlawlessUnlocked = CheckIfAchievementUnlocked(GameInst->CurrentSaveGame->FlawlessLevels, TotalLevels);
			bItemlessUnlocked = CheckIfAchievementUnlocked(GameInst->CurrentSaveGame->NoItemLevels, TotalLevels);
			bSpeedRunUnlocked = CheckIfAchievementUnlocked(GameInst->CurrentSaveGame->SpeedrunLevels, TotalLevels);
		}


		if (Btn_MainMenu)
			Btn_MainMenu->OnClicked.AddDynamic(this, &UAchievementsWidget::OnMainMenuClicked);

		// 设置三个文本块的颜色
		if (Txt_Flawless_Clear)
		{
			Txt_Flawless_Clear->SetColorAndOpacity(bFlawlessUnlocked ? UnlockedColor : LockedColor);
		}

		if (Txt_Itemless_Clear)
		{
			Txt_Itemless_Clear->SetColorAndOpacity(bItemlessUnlocked ? UnlockedColor : LockedColor);
		}

		if (Txt_Speed_Run)
		{
			Txt_Speed_Run->SetColorAndOpacity(bSpeedRunUnlocked ? UnlockedColor : LockedColor);
		}
	}
}

void UAchievementsWidget::OnMainMenuClicked()
{
	if (MainMenuWidgetWidgetClass)
	{
		// 2. 创建选关界面的实例
		UMainMenuWidget* MainMenuMenu = CreateWidget<UMainMenuWidget>(GetWorld(), MainMenuWidgetWidgetClass);

		if (MainMenuMenu)
		{
			// 3. 把选关界面添加到屏幕上
			MainMenuMenu->AddToViewport();

			// 4. 把当前的主界面自己从屏幕上销毁掉
			this->RemoveFromParent();
		}
	}
}

// 辅助函数实现
bool UAchievementsWidget::CheckIfAchievementUnlocked(const TArray<int32>& RecordsArray, int32 TotalLevels)
{
	// 如果总关卡数为0（没配置关卡），或者存档数组的记录还没有总关卡数量多，肯定没全解锁
	if (TotalLevels <= 0 || RecordsArray.Num() < TotalLevels)
	{
		return false;
	}

	// 遍历数组，只要发现有一关没完成(是 0)，就没解锁
	for (int32 i = 0; i < TotalLevels; i++)
	{
		if (!RecordsArray[i])
		{
			return false;
		}
	}
	return true;
}