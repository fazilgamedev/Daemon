// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MM_Options.generated.h"

class UMM_JoinOptions;
class UMM_HostOptions;
class UTextBlock;
class UButton;
class UVerticalBox;
/**
 * 
 */
UCLASS()
class DAEMON_API UMM_Options : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UVerticalBox* VertBox;
	
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UButton* HostBtn;
	
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UButton* JoinBtn;
	
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UButton* ExitBtn;
	
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UTextBlock* HostText;
	
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UTextBlock* JoinText;
	
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UTextBlock* ExitText;
	
	UPROPERTY()
	UMM_HostOptions* HostOpt;
	
	UPROPERTY()
	UMM_JoinOptions* JoinOpt;
	
	virtual void NativeConstruct() override;
	
	UFUNCTION()
	void OnHostBtnClicked();
	
	UFUNCTION()
	void OnJoinBtnClicked();
	
	UFUNCTION()
	void OnExitBtnClicked();
};
