// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DeathScreen.generated.h"

class UBackgroundBlur;
class UTextBlock;
/**
 * 
 */
UCLASS()
class DAEMON_API UDeathScreen : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UTextBlock* PromptText;
	
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UTextBlock* CmdText;
		
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UTextBlock* CountDownText;
	
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	UBackgroundBlur* Blur;
	
	UPROPERTY()
	int32 CountDown;
	
	UPROPERTY()
	bool bRequestedRespawn;
	
	virtual void NativeConstruct() override;
	
	virtual void NativeDestruct() override;
	
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;
	
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	
	UFUNCTION()
	void InitDeathScreen(int32 DelayTime);
	
	UFUNCTION()
	void RequestRespawn();
	
private:
	
	UPROPERTY()
	FTimerHandle CountDownTimerHandle;
	
	
	
};
