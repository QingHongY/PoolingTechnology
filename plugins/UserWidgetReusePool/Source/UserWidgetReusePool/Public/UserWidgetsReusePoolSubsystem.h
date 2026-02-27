// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/UserWidgetPool.h"
#include "UserWidgetsReusePoolSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class USERWIDGETREUSEPOOL_API UUserWidgetsReusePoolSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

protected:
	UPROPERTY()
	TMap<TSubclassOf<UUserWidget>, UUserWidget*> WidgetMap;

	UPROPERTY()
	TMap<TSubclassOf<UUserWidget>, FUserWidgetPool> WidgetPool;
	
	virtual void Deinitialize() override;

private:
	FUserWidgetPool* GetOrAddWidgetPool(const TSubclassOf<UUserWidget>& WidgetClass);

public:
	//创建
	UFUNCTION(BlueprintCallable, meta=(DeterminesOutputType="InUserWidgetClass"))
	UUserWidget* GetOrCreateWidget(TSubclassOf<UUserWidget> InUserWidgetClass, bool bCreate = true);

	//使用控件池的控件
	UFUNCTION(BlueprintCallable, meta = (DeterminesOutputType = "InWidgetClass"))
	UUserWidget* RequestUserWidget(TSubclassOf<UUserWidget> InWidgetClass);

	//释放控件
	UFUNCTION(BlueprintCallable)
	void ReleaseUserWidget(UUserWidget* InUserWidget);

	//释放控件池
	UFUNCTION(BlueprintCallable)
	void ReleasePool(TSubclassOf<UUserWidget> Class);
};
