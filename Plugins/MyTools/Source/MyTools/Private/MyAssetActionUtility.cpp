// Fill out your copyright notice in the Description page of Project Settings.

//#include 包含
#include "MyAssetActionUtility.h"
#include "MyDebugger.h"
#include "EditorUtilityLibrary.h"
#include "Materials/MaterialInstanceConstant.h"
#include "NiagaraSystem.h"
#include "EditorAssetLibrary.h"


// 字典 里面储存键值对（键 key value KeyValuePair）适合保存一一对应的关系
//TMap<UClass*, FString> PrefixMap =
//{
//	{UBlueprint::StaticClass(),					"BP" },
//	{UMaterial::StaticClass(),					"M"  },
//	{UMaterialInstanceConstant::StaticClass(),	"MI" },
//	{UTexture2D::StaticClass(),					"T"  },
//	{UNiagaraSystem::StaticClass(),				"NS" },
//	{UStaticMesh::StaticClass(),				"SM" },
//	{USkeletalMesh::StaticClass(),				"SK" },
//};

//函数的实现
//::作用域限定符
//函数属于 这个类 UMyAssetActionUtility
void UMyAssetActionUtility::TestDebug()
{
	//函数体
	//函数的调用 函数名（参数）；
	
	//在屏幕上打印
	//                               key duration color 
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "Hello world!");
	MyDebugger::PrintDebug("Debug!");

	//在Log中打印文字
	//     分类     修饰  内容（必须用TEXT()包起来）
	//UE_LOG(LogTemp, Log, TEXT("Hello World!"));
	//UE_LOG(LogTemp, Warning, TEXT("Hello World!"));
	//UE_LOG(LogTemp, Error, TEXT("Hello World!"));
	MyDebugger::PrintLog("Log!", ELogVerbosity::Error);

	//弹窗
	//                                    将字符串类型转换成Text类型
	//EAppReturnType::Type ReturnType = FMessageDialog::Open(EAppMsgType::YesNo, FText::FromString("Hello World!"));
	////if(条件){如果条件为真 则会执行里面的内容}
	//// == 判断
	//if (ReturnType == EAppReturnType::Yes)
	//{
	//	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "Yes!");
	//}
	//else
	//{
	//	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Yellow, "No!");
	//}
	MyDebugger::PrintDialog("Dialog!");

	////通知
	//FNotificationInfo NotificationInfo(FText::FromString("Hello World!"));
	////= 赋值运算符 将符号右边的值 赋予 符号左边的变量
	//NotificationInfo.ExpireDuration = 3;
	//FSlateNotificationManager::Get().AddNotification(NotificationInfo);
	MyDebugger::PrintNotify("Notify!",10);

	//基本数据类型
	//void int float bool(真假) string(一定用""包住字符串)
	
	//Variable 变量
	//类型 名称；
	//int NewVar; //声明一个整型的变量
}

void UMyAssetActionUtility::PrintInfo()
{
	// 如何获取选中的资产
	TArray<FAssetData> AssetDataList = UEditorUtilityLibrary::GetSelectedAssetData();
	// Array 数组
	// TArray<int> b; // 数组存多个整数
	// 循环 重复执行相同的逻辑，对象不同
	// for(对象类型 对象名称 ：容器) {相同的逻辑}
	// 变量 直接使用 函数 通过（）调用
	// 变量后面有*符号 代表它是个指针
	// 通过对象去调用函数 用 .
	// 通过指针去调用函数 用 ->
	for (FAssetData AssetData : AssetDataList) 
	{
		MyDebugger::PrintDebug(AssetData.GetAsset()->GetPathName());
		MyDebugger::PrintDebug(AssetData.AssetName.ToString());
		MyDebugger::PrintDebug(AssetData.GetAsset()->GetClass()->GetName());
		MyDebugger::PrintDebug(FString::FromInt( AssetData.GetAsset()->GetResourceSizeBytes(EResourceSizeMode::EstimatedTotal)));
		// FString::FromInt(Num) 将数字转换成字符串
		MyDebugger::PrintDebug("==============================");
		// 打印换行
	}
}

void UMyAssetActionUtility::AddPrefixes()
{
	TArray<FAssetData> AssetDataList = UEditorUtilityLibrary::GetSelectedAssetData();
	// 对每一个选中资产做前缀处理
	for (FAssetData AssetData : AssetDataList)
	{
		//// 分辨资产类型
		//UClass* Class = AssetData.GetAsset()->GetClass();
		//// 根据类型选择前缀
		//FString* Prefix = PrefixMap.Find(Class);
		//if (!Prefix) // 使用指针之前一定要判空！空指针隐式转换为布尔值false ！取反
		//{
		//	//找不到前缀 就不加前缀
		//	//跳过本次循环
		//	continue; //continue 是循环控制语句，不是条件语句的一部分，continue 会让程序流直接跳出当前循环迭代的所有后续代码
		//}
		////判断资产是否已经添加正确前缀 避免重复添加
		//FString OldName = AssetData.AssetName.ToString();
		//if (OldName.StartsWith(*Prefix))
		//{
		//	// 删除材质实例后缀
		//	if (*Prefix == TEXT("MI") && OldName.EndsWith("_Inst"))
		//	{
		//		OldName.RemoveFromEnd(TEXT("_Inst"));
		//		FString NewName = OldName;
		//		UEditorUtilityLibrary::RenameAsset(AssetData.GetAsset(), NewName);
		//	}
		//	continue;
		//}
		//if (*Prefix == TEXT("MI"))
		//{
		//	if (OldName.EndsWith("_Inst"))
		//	{
		//		OldName.RemoveFromEnd(TEXT("_Inst"));
		//	}
		//	
		//	if (OldName.StartsWith(TEXT("M_")))
		//	{
		//		OldName.RemoveFromStart(TEXT("M_"));
		//	}
		//}
		//// 将前缀加在原名称之前
		//                  // 获取指针指向的对象 在指针前面加 *
		//FString NewName = *Prefix + '_' + OldName;

		////判断新文件名是否在项目中已包含     文件路径
		//// & 取地址 （获取指针）
		//FString Path="";
		////                         分割字符串函数   分隔符 左半储存 右半空舍弃 搜索方式（忽略大小写）    搜索方向
		//AssetData.GetAsset()->GetPathName().Split("/", &Path, nullptr, ESearchCase::IgnoreCase, ESearchDir::FromEnd);
		////                              / 用来把两个字符串用/相连
		//int index = 1;
		//// 不知道循环次数用while 循环，知道循环次数用for 循环
		//while (UEditorAssetLibrary::DoesAssetExist(Path / NewName))
		//{
		//	NewName = *Prefix + '_' + OldName + FString::FromInt(index++);
		//}
		//// 用新的名称重命名资产
		//UEditorUtilityLibrary::RenameAsset(AssetData.GetAsset(), NewName);
	}
}

void UMyAssetActionUtility::TestInput(int Num, FString Message)
{
	/*for (size_t i = 0; i < Num; i++)
	{
		MyDebugger::PrintDebug( Message+ "_" + FString::FromInt(i) );
	}*/

	// 三目运算符
	// 条件 ？ 当条件为真时的结果 ：条件为假时的结果
	/*bool Exsit = UEditorAssetLibrary::DoesAssetExist(Message);
	MyDebugger::PrintDebug(Exsit ? "True" : "False");*/
}


