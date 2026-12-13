// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MM_HostOptions.generated.h"

class UTextBlock;
class UButton;
class UEditableText;
class UVerticalBox;
/**
 * 
 */
UCLASS()
class DAEMON_API UMM_HostOptions : public UUserWidget
{
	GENERATED_BODY()
	
public:	
	
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UVerticalBox* VertBox;
	
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UEditableText* EditText;
	
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UButton* CreateBtn;
	
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UTextBlock* CreateText;
	
	virtual void NativeConstruct() override;
	
	UFUNCTION()
	void OnCreateBtnClicked();
	
};
