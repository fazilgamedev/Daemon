// Fill out your copyright notice in the Description page of Project Settings.


#include "Controllers/PCMainMenu.h"

#include "EnhancedInputSubsystems.h"
#include "Characters/MainMenuChar.h"
#include "HUDs/UI/MainMenu.h"


void APCMainMenu::AcknowledgePossession(class APawn* P)
{
	Super::AcknowledgePossession(P);
	
	if (!IsLocalController()) return;
	if (AMainMenuChar* CharRef = Cast<AMainMenuChar>(P))
	{
		CharRef->PCRef = this;
		FInputModeUIOnly IMUIOnly;
		SetInputMode(IMUIOnly);
		bShowMouseCursor = true;
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			if (CharRef->IMC_PreGame)
			{
				Subsystem->RemoveMappingContext(CharRef->IMC_PreGame);
				Subsystem->AddMappingContext(CharRef->IMC_PreGame, 0);
			}
		}
		if (!MainMenu && MainMenuClass)
		{
			MainMenu = CreateWidget<UMainMenu>(this, MainMenuClass);
			if (MainMenu) MainMenu->AddToViewport();
		}
		if (MainMenu)
		{
			MainMenu->InitMainMenu(this);
		}
	}
	
}
