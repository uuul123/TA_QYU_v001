// Fill out your copyright notice in the Description page of Project Settings.


#include "CustomTabWidget.h"

void SCustomTabWidget::Construct(const FArguments& InArgs)
{
	//FSlateFontInfo Font = FCoreStyle::Get().GetFontStyle(FName("EmbossedText")); // 设置字体格式
	//Font.Size = 50; // 尺寸
	//Font.TypefaceFontName = "BoldItalic"; // 在蓝图上怎么改就怎么写 加粗倾斜

	//ChildSlot
	//	.HAlign(HAlign_Center) // 左右居中 设置水平对齐方式
	//	.VAlign(VAlign_Center) // 上下居中 设置垂直对齐方式
	//	[
	//		SNew(STextBlock) // 链式调用
	//			.Text(FText::FromString("Hello")) // 文字内容
	//			.ColorAndOpacity(FColor::Red) 
	//			.Font(Font)
	//	];

	// 保存传入的参数
	SelectedFolders = InArgs._SelectedFolders;

	ChildSlot
	[
		SNew(SVerticalBox)
		// 下拉菜单
		+ SVerticalBox::Slot()
		.AutoHeight()
		[
			ComboBox()
		]

		// 列表视图
		+ SVerticalBox::Slot()
		[
			ListView()
		]

		// 按钮
		+ SVerticalBox::Slot()
		.AutoHeight()
		[
			Buttons()
		]
	];
}

TSharedRef<SWidget> SCustomTabWidget::ComboBox()
{
	return SNew(STextBlock).Text(FText::FromString("ComboBox"));
}

TSharedRef<SWidget> SCustomTabWidget::ListView()
{
	return SNew(STextBlock).Text(FText::FromString("ListView"));

}

TSharedRef<SWidget> SCustomTabWidget::Buttons()
{
	return SNew(STextBlock).Text(FText::FromString("Buttons"));

}
