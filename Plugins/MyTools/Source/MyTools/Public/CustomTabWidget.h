// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Widgets/SCompoundWidget.h"
#include "CoreMinimal.h"

class SCustomTabWidget : public SCompoundWidget // SCustomTabWidget 自定义的类名
{
	SLATE_BEGIN_ARGS(SCustomTabWidget) {}
		              // 参数类型        赋值函数的名称
		SLATE_ARGUMENT(TArray<FString>, SelectedFolders) 
	SLATE_END_ARGS()
	
public:
	void Construct(const FArguments& InArgs);

private:
	TSharedRef<SWidget>  ComboBox(); // 黄色函数
	TSharedRef<SWidget>  ListView();
	TSharedRef<SWidget>  Buttons();

private:
	TArray<FString> SelectedFolders; // 白色变量

};
