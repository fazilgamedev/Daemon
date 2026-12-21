// Fill out your copyright notice in the Description page of Project Settings.


#include "HUDs/UI/MainMenu.h"

#include "HUDs/UI/MM_Options.h"
#include "Controllers/PCMainMenu.h"


void UMainMenu::NativeConstruct()
{
	Super::NativeConstruct();
		
	bIsFocusable = true;
	
}

FReply UMainMenu::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.GetKey() == EKeys::Escape) return FReply::Handled();
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void UMainMenu::InitMainMenu(APCMainMenu* C)
{
	SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	FInputModeUIOnly IMUIOnly;
	IMUIOnly.SetWidgetToFocus(TakeWidget());
	IMUIOnly.SetLockMouseToViewportBehavior(EMouseLockMode::LockInFullscreen);
	if (C)
	{
		C->bShowMouseCursor = true;
		C->SetInputMode(IMUIOnly);
	}
	if (Opt){
		Opt->HostOpt = HostOpt;
		Opt->JoinOpt = JoinOpt;
	}
	SetKeyboardFocus();
}
