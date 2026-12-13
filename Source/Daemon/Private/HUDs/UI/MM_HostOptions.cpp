// Fill out your copyright notice in the Description page of Project Settings.


#include "HUDs/UI/MM_HostOptions.h"

#include "Components/Button.h"
#include "HUDs/UI/MainMenu.h"
#include "Kismet/GameplayStatics.h"

void UMM_HostOptions::NativeConstruct()
{
	Super::NativeConstruct();
	
	CreateBtn->OnClicked.AddDynamic(this, &UMM_HostOptions::OnCreateBtnClicked);
}

void UMM_HostOptions::OnCreateBtnClicked()
{
	UGameplayStatics::OpenLevel(GetWorld(), FName("L_Test"), true, TEXT("listen"));
}
