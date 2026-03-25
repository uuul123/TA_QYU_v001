// Copyright Epic Games, Inc. All Rights Reserved.

#include "MyTools.h"
#include "ContentBrowserModule.h"
#include "MyDebugger.h"
#include "EditorUtilityLibrary.h"
#include "EditorAssetLibrary.h"
#include "Materials/MaterialInstanceConstant.h"
#include "NiagaraSystem.h"
#include "AssetToolsModule.h"
#include "CustomTabWidget.h"

#define LOCTEXT_NAMESPACE "FMyToolsModule"

TMap<UClass*, FString> PrefixMap =
{
	{UBlueprint::StaticClass(),					"BP" },
	{UMaterial::StaticClass(),					"M"  },
	{UMaterialInstanceConstant::StaticClass(),	"MI" },
	{UTexture2D::StaticClass(),					"T"  },
	{UNiagaraSystem::StaticClass(),				"NS" },
	{UStaticMesh::StaticClass(),				"SM" },
	{USkeletalMesh::StaticClass(),				"SK" },
	{UWorld::StaticClass(),						"Map" },
};

TMap<UClass*, FString> FolderMap =
{
	{UBlueprint::StaticClass(),					"/Game/Blueprints" },
	{UMaterial::StaticClass(),					"/Game/Materials"  },
	{UMaterialInstanceConstant::StaticClass(),	"/Game/Materials/Instances" },
	{UTexture2D::StaticClass(),					"/Game/Textures"  },
	{UNiagaraSystem::StaticClass(),				"/Game/NiagaraSystems" },
	{UStaticMesh::StaticClass(),				"/Game/Meshes/StaticMeshes" },
	{USkeletalMesh::StaticClass(),				"/Game/Meshes/SkeletalMeshes" },
	{UWorld::StaticClass(),						"/Game/Maps" },
};

void FMyToolsModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
	InitContentBrowserMenuExtension();
	RegisterCustomTab();
}

void FMyToolsModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
	UnregisterCustomTab();
}

#pragma region ContentBrowserMenu

void FMyToolsModule::InitContentBrowserMenuExtension()
{
	// 为资源浏览器中的文件夹添加右键菜单
	// 1 获取资源浏览器模快
	//                                      模块管理器       读取模块函数           要读取的模块类型         模块名
	FContentBrowserModule& ContentBrowser = FModuleManager::LoadModuleChecked<FContentBrowserModule>("ContentBrowser");
	
	// 2 拿到文件夹的菜单扩展
	TArray<FContentBrowserMenuExtender_SelectedPaths>& MenuExtenders = ContentBrowser.GetAllPathViewContextMenuExtenders();

	// 3 往里面添加自己的菜单
	//                委托 Delegate   函数指针 指向一个函数
	MenuExtenders.Add(FContentBrowserMenuExtender_SelectedPaths::CreateRaw(this, &FMyToolsModule::CustomMenuExtender));

}

TSharedRef<FExtender> FMyToolsModule::CustomMenuExtender(const TArray<FString>& SelectedPaths)
{
	// 创建菜单
	TSharedRef<FExtender> MenuExtender(new FExtender);

	MenuExtender->AddMenuExtension(
		FName("AddToFavorites"),// 要连接的菜单名
		EExtensionHook::After,// 连接位置
		TSharedPtr<FUICommandList>(), // 快捷键（不设置 构造空的）
		FMenuExtensionDelegate::CreateRaw(this, &FMyToolsModule::MenuEntry) // 创建菜单的具体操作

	);

	SelectedFolders = SelectedPaths; // 跨函数调用这个文件夹路径

	return MenuExtender;
}

void FMyToolsModule::MenuEntry(FMenuBuilder& MenuBuilder)  // 添加菜单
{
	// 配置菜单
	MenuBuilder.AddMenuEntry(
		FText::FromString("AddPrefix"),// 菜单名
		FText::FromString("AddPrefix for all assets in this folder"),// 菜单描述
		FSlateIcon(),// 图标（暂时为空）
		FExecuteAction::CreateRaw(this, &FMyToolsModule::OnAddPrefixMenuClicked)
		);


	// 在同个位置再添加一个菜单
	MenuBuilder.AddMenuEntry(
		FText::FromString("Classify"),// 菜单名
		FText::FromString(""),// 菜单描述
		FSlateIcon(),// 图标（暂时为空）
		FExecuteAction::CreateRaw(this, &FMyToolsModule::OnClassifyMenuClicked)
	);

	// 在同个位置再添加一个菜单
	MenuBuilder.AddMenuEntry(
		FText::FromString("ClearEmptyFolders"),// 菜单名
		FText::FromString(""),// 菜单描述
		FSlateIcon(),// 图标（暂时为空）
		FExecuteAction::CreateRaw(this, &FMyToolsModule::OnClearEmptyFoldersMenuClicked) // 点击菜单时执行的函数
	);

	// 在同个位置再添加一个菜单
	MenuBuilder.AddMenuEntry(
		FText::FromString("OpenCustomTab"),// 菜单名
		FText::FromString(""),// 菜单描述
		FSlateIcon(),// 图标（暂时为空）
		FExecuteAction::CreateLambda([] { FGlobalTabmanager::Get()->TryInvokeTab(FName("CustomTab"));  })// 点击菜单时执行的函数
	);
	
	// Labmda 表达式 匿名函数
	// 一般用于比较简单的 且不会复用的函数
	// [捕获列表]{参数列表} -> {函数体}
	// 最简形式 []{}
}

void FMyToolsModule::OnAddPrefixMenuClicked()
{
	// 获取选中的文件夹
	/*TArray<FString> SelectedFolders = UEditorUtilityLibrary::GetSelectedFolderPaths();*/ // 获取的文件夹路径前面多了 /All

	// 获取文件夹中的所有文件
	TArray<FString> AssetPaths;
	// for (元素类型 元素变量 : 容器) 每次循环将容器中的一个元素赋值给变量 Path（类型为 FString）；然后执行循环体内的代码
	for (FString Path : SelectedFolders)
	{
		AssetPaths.Append(UEditorAssetLibrary::ListAssets(Path));
	}
	for (FString AssetPath : AssetPaths)
	{
		// 把路径后面.后的重复内容删除
		FString SimplePath = "";
		AssetPath.Split(".",&SimplePath,nullptr,ESearchCase::IgnoreCase,ESearchDir::FromEnd);

		// 通过路径拿到AssetData
		FAssetData AssetData = UEditorAssetLibrary::FindAssetData(SimplePath);

		// 分辨资产类型
		UClass* Class = AssetData.GetAsset()->GetClass();
		// 根据类型选择前缀
		FString* Prefix = PrefixMap.Find(Class);
		if (!Prefix) // 使用指针之前一定要判空！空指针隐式转换为布尔值false ！取反
		{
			//找不到前缀 就不加前缀
			//跳过本次循环
			//                   格式化字符串     TEXT不可省略（将char转换成wchar）
			MyDebugger::PrintLog(FString::Printf(TEXT("Not found prefix of type [%s]."), *Class->GetName()),ELogVerbosity::Error);
			continue; //continue 是循环控制语句，不是条件语句的一部分，continue 会让程序流直接跳出当前循环迭代的所有后续代码
		}
		//判断资产是否已经添加正确前缀 避免重复添加
		FString OldName = AssetData.AssetName.ToString();
		if (OldName.StartsWith(*Prefix))
		{
			// 删除材质实例后缀
			if (*Prefix == TEXT("MI") && OldName.EndsWith("_Inst"))
			{
				OldName.RemoveFromEnd(TEXT("_Inst"));
				FString NewName = OldName;
				UEditorUtilityLibrary::RenameAsset(AssetData.GetAsset(), NewName);
			}
			continue;
		}
		if (*Prefix == TEXT("MI"))
		{
			if (OldName.EndsWith("_Inst"))
			{
				OldName.RemoveFromEnd(TEXT("_Inst"));
			}

			if (OldName.StartsWith(TEXT("M_")))
			{
				OldName.RemoveFromStart(TEXT("M_"));
			}
		}
		// 将前缀加在原名称之前
						  // 获取指针指向的对象 在指针前面加 *
		FString NewName = *Prefix + '_' + OldName;

		//判断新文件名是否在项目中已包含     文件路径
		// & 取地址 （获取指针）
		FString Path = "";
		//                         分割字符串函数   分隔符 左半储存 右半空舍弃 搜索方式（忽略大小写）    搜索方向
		AssetData.GetAsset()->GetPathName().Split("/", &Path, nullptr, ESearchCase::IgnoreCase, ESearchDir::FromEnd);
		//                              / 用来把两个字符串用/相连
		int index = 1;
		// 不知道循环次数用while 循环，知道循环次数用for 循环
		while (UEditorAssetLibrary::DoesAssetExist(Path / NewName))
		{
			NewName = *Prefix + '_' + OldName + FString::FromInt(index++);
		}
		// 用新的名称重命名资产
		UEditorUtilityLibrary::RenameAsset(AssetData.GetAsset(), NewName);

		MyDebugger::PrintDebug(AssetData.AssetName.ToString());
	}
}

void FMyToolsModule::OnClassifyMenuClicked()
{
	// 获取文件夹中的所有文件
	TArray<FString> AssetPaths;
	    // for (元素类型 元素变量 : 容器) 每次循环将容器中的一个元素赋值给变量 Path（类型为 FString）；然后执行循环体内的代码
	for (FString Path : SelectedFolders)
	{
		AssetPaths.Append(UEditorAssetLibrary::ListAssets(Path));
	}
	// 根据每一个文件做相同操作
	// 模块只需要获取一次就可以
	FAssetToolsModule& AssetTools = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools");
	for (FString AssetPath : AssetPaths)
	{
		// 把路径后面.后的重复内容删除
		FString SimplePath = "";
		AssetPath.Split(".", &SimplePath, nullptr, ESearchCase::IgnoreCase, ESearchDir::FromEnd);

		// 通过路径拿到AssetData 根据路径获取文件信息
		FAssetData AssetData = UEditorAssetLibrary::FindAssetData(SimplePath);
		// 如果没有找到AssetData 则跳过本次循环
		if(!AssetData.IsValid())
		{
			continue;
		}
		// 文件分类逻辑
		// 1 判断文件类型
		                // 分辨资产类型
		UClass* Class = AssetData.GetAsset()->GetClass();
		// 2 根据文件类型 决定它应该分类进哪个文件夹
		FString* Folder = FolderMap.Find(Class);
		// 3 找这个文件夹 （判断文件夹是否存在 创建文件夹）
		if (!Folder) 		// 在字典Map中找不到对应文件种类
		{
			//跳过本次循环
			//                   格式化字符串     TEXT不可省略（将char转换成wchar）
			MyDebugger::PrintLog(FString::Printf(TEXT("Not found folder of type [%s]."), *Class->GetName()), ELogVerbosity::Error);
			continue; //continue 是循环控制语句，不是条件语句的一部分，continue 会让程序流直接跳出当前循环迭代的所有后续代码
		}
		// （判断文件夹是否存在 不存在创建文件夹）
		if (!UEditorAssetLibrary::DoesDirectoryExist(*Folder))
		{
			UEditorAssetLibrary::MakeDirectory(*Folder);
		}
		// 4 将文件移动至对应文件夹中
		/*FAssetToolsModule& AssetTools = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools");*/
		// 判断目标文件夹中是否存在同名文件
		FString OldName = AssetData.GetAsset()->GetName();
		FString NewName = OldName;
		int index = 1;
		while (UEditorAssetLibrary::DoesAssetExist(*Folder / NewName))
		{
			NewName = OldName + FString::FromInt(index++);
		}
		//                             文件本身            目标文件夹     新文件名（单纯移动 不修改）
		FAssetRenameData RenameData(AssetData.GetAsset(), *Folder, NewName);
		//         因为函数需要数组作为参数 {} 将对象直接转换成数组，相当于创建了一个数组
		AssetTools.Get().RenameAssets({ RenameData });
	}
}

void FMyToolsModule::OnClearEmptyFoldersMenuClicked()
{
	// 找到当前选中的文件夹中的空文件夹
	// 拿到所有的文件夹
	// 获取文件夹中的所有文件
	TArray<FString> FolderPaths;
	for (FString SelectedFolder : SelectedFolders)
	{
		//          列出文件夹中的所有文件                     文件夹路径 是否递归查找 是否包含文件夹
		TArray<FString> AllPaths = UEditorAssetLibrary::ListAssets(SelectedFolder, true, true);
		for (FString Path : AllPaths)
		{
			if (Path.EndsWith("/"))  // 将文件夹从各种文件对象中过滤出来
			{
				FolderPaths.Add(Path);
			}
		}
	}
	TArray<FString> DeleteList;
	for(FString Folder : FolderPaths)
	{
		MyDebugger::PrintDebug(Folder);
		// 判断文件夹是否为空
		bool IsEmpty = !UEditorAssetLibrary::DoesDirectoryHaveAssets(Folder);
		if (IsEmpty)
		{
			DeleteList.Add(Folder); // 将空文件夹添加到待删除数组中
		}

	}
	
	// 删除空文件夹
	for (FString EmptyFolder : DeleteList)
	{
		UEditorAssetLibrary::DeleteDirectory(EmptyFolder); // 删除文件夹
	}
}


#pragma endregion


#pragma region CustomTab
void FMyToolsModule::RegisterCustomTab()
{
	// 注册自定义标签页
	FGlobalTabmanager::Get()->RegisterNomadTabSpawner(
		FName("CustomTab"),// TabID
		FOnSpawnTab::CreateRaw(this, &FMyToolsModule::OnSpawnCustomTab) // 创建标签页具体要做什么

	);
}

void FMyToolsModule::UnregisterCustomTab()
{
	// 取消注册
	FGlobalTabmanager::Get()->UnregisterNomadTabSpawner(FName("CustomTab"));
}

TSharedRef<SDockTab> FMyToolsModule::OnSpawnCustomTab(const FSpawnTabArgs& SpawnTabArgs)
{
	TSharedRef<SDockTab> Tab =
		SNew(SDockTab)
		[
			SNew(SCustomTabWidget)
				.SelectedFolders(SelectedFolders) // 将选中的文件夹路径出去
		];
	return Tab;
}

#pragma endregion

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FMyToolsModule, MyTools)