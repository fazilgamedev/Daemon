// Fill out your copyright notice in the Description page of Project Settings.


#include "Controllers/BasePlayerController.h"

#include "EnhancedInputSubsystems.h"
#include "Characters/BasePlayer.h"
#include "HUDs/UI/CurrentPossession.h"
#include "HUDs/UI/GameHUD.h"
#include "HUDs/UI/HealthBar.h"


void ABasePlayerController::AcknowledgePossession(class APawn* P)
{
	Super::AcknowledgePossession(P);
	
	if (!IsLocalController()) return;
	if (ABasePlayer* PlayerRef = Cast<ABasePlayer>(P))
	{
		PlayerRef->PC_Ref = this;
		FInputModeGameOnly IMGameOnly;
		SetInputMode(IMGameOnly);
		bShowMouseCursor = false;
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			if (PlayerRef->IMC_Default)
			{
				Subsystem->RemoveMappingContext(PlayerRef->IMC_Default);
				Subsystem->AddMappingContext(PlayerRef->IMC_Default, 0);
			}
		}
	
		if (!GameHUD && GameHUDClass)
		{
			GameHUD = CreateWidget<UGameHUD>(this, GameHUDClass);
			if (GameHUD) GameHUD->AddToViewport();
		}
		if (GameHUD)
		{
			if (GameHUD->HealthBar && PlayerRef->HealthComponent) GameHUD->HealthBar->InitHealthBar(PlayerRef->HealthComponent);
			if (GameHUD->CurrentPossession) GameHUD->CurrentPossession->InitCurrentPossession(PlayerRef);
		}
	}
}
