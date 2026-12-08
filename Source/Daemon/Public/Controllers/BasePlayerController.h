// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "BasePlayerController.generated.h"

class UDeathScreen;
class UGameHUD;

/**
 * 
 */
UCLASS()
class DAEMON_API ABasePlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY()
	UGameHUD* GameHUD;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	TSubclassOf<UGameHUD> GameHUDClass;
	
	UPROPERTY()
	UDeathScreen* DeathScreen;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UDeathScreen> DeathScreenClass;
		
	virtual void AcknowledgePossession(class APawn* P) override;
	
	UFUNCTION(Client, Reliable)
	void CT_ShowDeathScreen(int32 DelayTime);
	
	UFUNCTION(Client, Reliable)
	void CT_RemoveDeathScreen();

	UFUNCTION(Server, Reliable)
	void SR_RequestRespawn();
	
};
