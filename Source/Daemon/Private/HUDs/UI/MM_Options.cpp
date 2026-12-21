// Fill out your copyright notice in the Description page of Project Settings.


#include "HUDs/UI/MM_Options.h"

#include "Components/Button.h"
#include "HUDs/UI/MM_HostOptions.h"
#include "HUDs/UI/MM_JoinOptions.h"
#include "Kismet/KismetSystemLibrary.h"

void UMM_Options::NativeConstruct()
{
	Super::NativeConstruct();
	
	bIsFocusable = true;
	
	HostBtn->OnClicked.AddDynamic(this, &UMM_Options::OnHostBtnClicked);
	JoinBtn->OnClicked.AddDynamic(this, &UMM_Options::OnJoinBtnClicked);
	ExitBtn->OnClicked.AddDynamic(this, &UMM_Options::OnExitBtnClicked);
	
}

void UMM_Options::OnHostBtnClicked()
{
	if (JoinOpt) JoinOpt->SetVisibility(ESlateVisibility::Collapsed);
	if (HostOpt){
		if (HostOpt->GetVisibility() != ESlateVisibility::Visible) HostOpt->SetVisibility(ESlateVisibility::Visible);
		else HostOpt->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UMM_Options::OnJoinBtnClicked()
{
	if (HostOpt) HostOpt->SetVisibility(ESlateVisibility::Collapsed);
	if (JoinOpt){
		if (JoinOpt->GetVisibility() != ESlateVisibility::Visible) JoinOpt->SetVisibility(ESlateVisibility::Visible);
		else JoinOpt->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UMM_Options::OnExitBtnClicked()
{
	UKismetSystemLibrary::QuitGame(GetWorld(), GetOwningPlayer(), EQuitPreference::Quit, false);
}
