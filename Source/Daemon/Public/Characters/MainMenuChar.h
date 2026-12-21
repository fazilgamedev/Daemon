// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MainMenuChar.generated.h"

class UInputAction;
class UInputMappingContext;
class APCMainMenu;
class UCameraComponent;

UCLASS()
class DAEMON_API AMainMenuChar : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AMainMenuChar();
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UInputMappingContext* IMC_PreGame;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UInputAction* IA_SelectLoadout;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UCameraComponent* Camera;
	
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly)
	APCMainMenu* PCRef;
	

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};
