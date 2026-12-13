// Fill out your copyright notice in the Description page of Project Settings.


#include "HUDs/UI/MM_Options.h"

#include "Components/Button.h"
#include "HUDs/UI/MM_HostOptions.h"
#include "HUDs/UI/MM_JoinOptions.h"
#include "Kismet/KismetSystemLibrary.h"

void UMM_Options::NativeConstruct()
{
	Super::NativeConstruct();
	
	HostBtn->OnClicked.AddDynamic(this, &UMM_Options::OnHostBtnClicked);
	JoinBtn->OnClicked.AddDynamic(this, &UMM_Options::OnJoinBtnClicked);
	ExitBtn->OnClicked.AddDynamic(this, &UMM_Options::OnExitBtnClicked);
	
}

void UMM_Options::OnHostBtnClicked()
{
	if (JoinOpt) JoinOpt->SetVisibility(ESlateVisibility::Collapsed);
	if (HostOpt) HostOpt->SetVisibility(ESlateVisibility::Visible);
}

void UMM_Options::OnJoinBtnClicked()
{
	if (HostOpt) HostOpt->SetVisibility(ESlateVisibility::Collapsed);
	if (JoinOpt) JoinOpt->SetVisibility(ESlateVisibility::Visible);
}

void UMM_Options::OnExitBtnClicked()
{
	UKismetSystemLibrary::QuitGame(GetWorld(), GetOwningPlayer(), EQuitPreference::Quit, false);
}
