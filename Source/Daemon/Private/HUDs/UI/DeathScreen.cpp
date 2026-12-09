// Fill out your copyright notice in the Description page of Project Settings.


#include "HUDs/UI/DeathScreen.h"
#include "Controllers/BasePlayerController.h"
#include "Components/TextBlock.h"

void UDeathScreen::NativeConstruct()
{
	Super::NativeConstruct();
	
	bIsFocusable = true;
	
	if (PromptText)
		PromptText->SetText(FText::FromString(TEXT("You've been killed ^_^")));
	if (CmdText) 
	{
		CmdText->SetVisibility(ESlateVisibility::Visible);
		CmdText->SetText(FText::FromString(TEXT("Press any key to Respawn")));
	}
}

void UDeathScreen::NativeDestruct()
{
	if (UWorld* W = GetWorld()) W->GetTimerManager().ClearTimer(CountDownTimerHandle);
	Super::NativeDestruct();
}

FReply UDeathScreen::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.GetKey() == EKeys::Escape) return FReply::Unhandled();
	if (InKeyEvent.IsRepeat()) return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
	RequestRespawn();
	return FReply::Handled();
}

FReply UDeathScreen::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	RequestRespawn();
	return FReply::Handled();
}

void UDeathScreen::InitDeathScreen(int32 DelayTime)
{
	bRequestedRespawn = false;
	CountDown = FMath::Max(1, DelayTime);
	if (CountDownText) CountDownText->SetText(FText::AsNumber(CountDown));
	TWeakObjectPtr<UDeathScreen> WeakSelf = this;
	if (UWorld* W = GetWorld())
	{	
		TWeakObjectPtr<UWorld> WeakWorld = W;
		W->GetTimerManager().ClearTimer(CountDownTimerHandle);
		WeakWorld->GetTimerManager().ClearTimer(CountDownTimerHandle);
		WeakWorld->GetTimerManager().SetTimer(CountDownTimerHandle, [WeakSelf, WeakWorld]()
		{
			if (!WeakSelf.IsValid()) return;
			WeakSelf->CountDown = FMath::Max(0, WeakSelf->CountDown - 1);
			if (WeakSelf->CountDownText) WeakSelf->CountDownText->SetText(FText::AsNumber((WeakSelf->CountDown)));
			if (WeakSelf->CountDown <= 0) if (WeakWorld.IsValid()) WeakWorld->GetTimerManager().ClearTimer(WeakSelf->CountDownTimerHandle);
		}, 1.f, true);
	}
}

void UDeathScreen::RequestRespawn()
{
	if (bRequestedRespawn) return;
	bRequestedRespawn = true;
	if (PromptText) PromptText->SetText(FText::FromString(TEXT("Respawning.....")));
	if (CmdText) CmdText->SetVisibility(ESlateVisibility::Collapsed);
	if (ABasePlayerController* PC = Cast<ABasePlayerController>(GetOwningPlayer())) PC->SR_RequestRespawn();
}
