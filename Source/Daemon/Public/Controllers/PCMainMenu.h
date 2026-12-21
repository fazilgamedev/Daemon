// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PCMainMenu.generated.h"

class UMainMenu;
/**
 * 
 */
UCLASS()
class DAEMON_API APCMainMenu : public APlayerController
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY()
	UMainMenu* MainMenu;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	TSubclassOf<UMainMenu> MainMenuClass;

	virtual void AcknowledgePossession(class APawn* P) override;
	
	
	
};
