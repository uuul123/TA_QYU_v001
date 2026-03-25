// Fill out your copyright notice in the Description page of Project Settings.


#include "MyDebugger.h"
#include "Framework/Notifications/NotificationManager.h"
#include "Widgets/Notifications/SNotificationList.h"

// 定义宏
// 宏是纯替换
#define PI 3.1415926
#define SUM(a,b) a+b
int Sum(int a, int b) { return a + b; }

// 函数的封装
void MyDebugger::PrintDebug(const FString& Message, const FColor& Color, const float& Duration)
{
	GEngine->AddOnScreenDebugMessage(-1, Duration, Color, Message);
}

void MyDebugger::PrintLog(const FString& Message, ELogVerbosity::Type Verbosity)
{
	//switch(条件)
	switch (Verbosity)
	{
	case ELogVerbosity::Error :
		UE_LOG(LogTemp, Error, TEXT("%s"), *Message);
		break; // 当前case结束，跳出case
	case ELogVerbosity::Warning:
		UE_LOG(LogTemp, Warning, TEXT("%s"), *Message);
		break;
	case ELogVerbosity::Log:
		UE_LOG(LogTemp, Log, TEXT("%s"), *Message);
		break;
	}
	//if (Verbosity == ELogVerbosity::Error) {
	//	UE_LOG(LogTemp, Error, TEXT("%s"),*Message); //* 将UE字符串转换为C字符串 %s 代表 C字符串
	//}
	//else if(Verbosity == ELogVerbosity::Warning)
	//{
	//	UE_LOG(LogTemp, Warning, TEXT("%s"), *Message);
	//}
	//else if(Verbosity == ELogVerbosity::Log) {
	//	UE_LOG(LogTemp, Log, TEXT("%s"), *Message);
	//}
}

void MyDebugger::PrintDialog(const FString& Message)
{
	FMessageDialog::Open(EAppMsgType::Ok, FText::FromString(Message));
}

void MyDebugger::PrintNotify(const FString& Message,const float& Duration)
{
	FNotificationInfo NotificationInfo(FText::FromString(Message));
	NotificationInfo.ExpireDuration = Duration;
	FSlateNotificationManager::Get().AddNotification(NotificationInfo);
}
