// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "BaseGameMode.generated.h"

/**
 * 
 */
UCLASS()
class DAEMON_API ABaseGameMode : public AGameMode
{
	GENERATED_BODY()
	
public:

	virtual void Logout(AController* Exiting) override;
	
	UFUNCTION(BlueprintCallable, Category = "Player Respawn")
	void AutoRespawn(AController* C, float RespawnDelay);

	UFUNCTION(BlueprintCallable, Category = "Player Respawn")
	void ManualRespawn(AController* C);
	
private:
	
	UFUNCTION()
	void RespawnPlayer(AController* C);
	
	UPROPERTY()
	TMap<AController*, FTimerHandle> RespawnHandles;
	
	
};
