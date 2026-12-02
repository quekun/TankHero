// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TankHeroGameInstance.h"

#include "AchievementsWidget.generated.h"

/**
 * 
 */
UCLASS()
class TANKHERO_API UAchievementsWidget : public UUserWidget
{
	GENERATED_BODY()
	

protected:

    virtual void NativeConstruct() override; // 相当于蓝图的 BeginPlay

    UPROPERTY(meta = (BindWidget))
    class UButton* Btn_MainMenu;

    UPROPERTY(meta = (BindWidget))
    class UTextBlock* Txt_Flawless_Clear;

    UPROPERTY(meta = (BindWidget))
    class UTextBlock* Txt_Itemless_Clear;

    UPROPERTY(meta = (BindWidget))
    class UTextBlock* Txt_Speed_Run;

    UTankHeroGameInstance* GameInst;

    UFUNCTION()
    void OnMainMenuClicked();

private:
    // 辅助函数：判断存档里的记录数组是否全为1
    bool CheckIfAchievementUnlocked(const TArray<int32>& RecordsArray, int32 TotalLevels);

public:
    // 在蓝图中配置的选关界面类 (槽位)
    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<class UMainMenuWidget> MainMenuWidgetWidgetClass;
};
