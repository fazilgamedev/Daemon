// Fill out your copyright notice in the Description page of Project Settings.


#include "Controllers/BasePlayerController.h"

#include "EnhancedInputSubsystems.h"
#include "Characters/BasePlayer.h"
#include "GameModes/BaseGameMode.h"
#include "HUDs/UI/CurrentPossession.h"
#include "HUDs/UI/DeathScreen.h"
#include "HUDs/UI/GameHUD.h"
#include "HUDs/UI/HealthBar.h"


void ABasePlayerController::AcknowledgePossession(class APawn* P)
{
	Super::AcknowledgePossession(P);
	
	if (!IsLocalController()) return;
	CT_RemoveDeathScreen();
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
			GameHUD->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
			if (GameHUD->HealthBar && PlayerRef->HealthComponent) GameHUD->HealthBar->InitHealthBar(PlayerRef->HealthComponent);
			if (GameHUD->CurrentPossession) GameHUD->CurrentPossession->InitCurrentPossession(PlayerRef);
		}
	}
}

void ABasePlayerController::SR_RequestRespawn_Implementation()
{
	if (!GetWorld()) return;
	if (ABaseGameMode* GM = GetWorld()->GetAuthGameMode<ABaseGameMode>()) GM->ManualRespawn(this);
}

void ABasePlayerController::CT_ShowDeathScreen_Implementation(int32 DelayTime)
{
	if (!IsLocalController() || !DeathScreenClass) return;
	CT_RemoveDeathScreen();
	if (GameHUD) GameHUD->SetVisibility(ESlateVisibility::Collapsed);
	DeathScreen = CreateWidget<UDeathScreen>(this, DeathScreenClass);
	if (DeathScreen)
	{
		DeathScreen->AddToViewport(5);
		DeathScreen->InitDeathScreen(DelayTime);
		FInputModeUIOnly IMUIOnly;
		IMUIOnly.SetWidgetToFocus(DeathScreen->TakeWidget());
		IMUIOnly.SetLockMouseToViewportBehavior(EMouseLockMode::LockInFullscreen);
		SetInputMode(IMUIOnly);
		bShowMouseCursor = true;
		DeathScreen->SetKeyboardFocus();
	}
}

void ABasePlayerController::CT_RemoveDeathScreen_Implementation()
{
	if (DeathScreen)
	{
		DeathScreen->RemoveFromViewport();
		DeathScreen = nullptr;
	}
}
