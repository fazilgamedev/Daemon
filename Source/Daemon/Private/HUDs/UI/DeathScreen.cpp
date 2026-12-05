// Fill out your copyright notice in the Description page of Project Settings.


#include "HUDs/UI/DeathScreen.h"

void UDeathScreen::NativeConstruct()
{
	Super::NativeConstruct();
}

FReply UDeathScreen::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.IsRepeat()) return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
	RequestRespawn();
	return FReply::Handled();
}

FReply UDeathScreen::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	RequestRespawn();
	return FReply::Handled();
}

void UDeathScreen::RequestRespawn()
{
	if (bRequestedRespawn) return;
	bRequestedRespawn = true;
	
}
