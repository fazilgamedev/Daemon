// Fill out your copyright notice in the Description page of Project Settings.


#include "HUDs/UI/MainMenu.h"

#include "HUDs/UI/MM_Options.h"

FReply UMainMenu::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.GetKey() == EKeys::Escape) return FReply::Unhandled();
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void UMainMenu::InitMainMenu()
{
	Opt->HostOpt = HostOpt;
	Opt->JoinOpt = JoinOpt;
}
