// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

// 关键字 类名
class MyDebugger
{
	// 类的成员
	// 变量/函数
	// 不加& 复制  加& 引用 const常量 不变的量
	// 默认参数 直接给参数赋值，如果省略则使用默认值
	// static 静态 在类里独一份 
	// 静态方法调用(可以通过类名调用) 
	// 创建对象后调用（MyDebugger debugger;  // 创建对象 debugger.PrintDebug("111", FColor::Blue);  // 通过对象调用）
	// 类中的默认访问权限为私有 Private
public:
	static void PrintDebug(const FString& Message, const FColor& Color = FColor::Cyan, const float& Duration = 3);
	static void PrintLog(const FString& Message, ELogVerbosity::Type Verbosity = ELogVerbosity::Log);
	static void PrintDialog(const FString& Message);
	static void PrintNotify(const FString& Message, const float& Duration = 3);
};


