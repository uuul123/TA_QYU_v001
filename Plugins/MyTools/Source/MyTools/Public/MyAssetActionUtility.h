// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AssetActionUtility.h"
#include "MyAssetActionUtility.generated.h"

// 类 抽象的概念
// 实例化 将抽象的概念变成实际存在的东西 
// 实例化出来的是对象
// 构造 将类实例化的过程
// 指针 指向对象所在内存的地址
UCLASS()
class MYTOOLS_API UMyAssetActionUtility : public UAssetActionUtility
{
	GENERATED_BODY()
	
	//UFUNCTION 是 宏 标记（在前面写）了这个宏的函数 能够被蓝图所识别到
	UFUNCTION(CallInEditor)
	//函数 一个操作
	//返回类型 函数名（参数列表）;
	void TestDebug(); //声明一个函数
	//void 空类型

	// 1 什么时候触发（时机）
	// 2 对谁（如何获取操作对象）
	// 3 做什么（具体逻辑）
	UFUNCTION(CallInEditor)
	void PrintInfo();

	UFUNCTION(CallInEditor)
	void AddPrefixes();

	UFUNCTION(CallInEditor)
	void TestInput(int Num, FString Message);
	
};
