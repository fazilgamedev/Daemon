// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/MainMenuChar.h"

#include "Camera/CameraComponent.h"
#include "Controllers/PCMainMenu.h"


// Sets default values
AMainMenuChar::AMainMenuChar()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	Camera = CreateDefaultSubobject<UCameraComponent>(FName("Camera"));
	Camera->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void AMainMenuChar::BeginPlay()
{
	Super::BeginPlay();
	
	if (APCMainMenu* tmp = Cast<APCMainMenu>(GetController()))
	{
		PCRef = tmp;
	}
	
}

// Called every frame
void AMainMenuChar::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void AMainMenuChar::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

