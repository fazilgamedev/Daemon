// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MainMenu.generated.h"

class UMM_JoinOptions;
class UMM_HostOptions;
class UMM_Options;
class APCMainMenu;
/**
 * 
 */
UCLASS()
class DAEMON_API UMainMenu : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UMM_Options* Opt;
	
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UMM_HostOptions* HostOpt;
	
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UMM_JoinOptions* JoinOpt;
	
	virtual void NativeConstruct() override;
	
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;
	
	UFUNCTION(BlueprintCallable)
	void InitMainMenu(APCMainMenu* C);
	
};
