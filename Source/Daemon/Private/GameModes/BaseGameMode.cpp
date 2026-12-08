// Fill out your copyright notice in the Description page of Project Settings.


#include "GameModes/BaseGameMode.h"

#include "Controllers/BasePlayerController.h"


void ABaseGameMode::Logout(AController* Exiting)
{
	if (FTimerHandle* H = RespawnHandles.Find(Exiting))
	{
		GetWorldTimerManager().ClearTimer(*H);
		RespawnHandles.Remove(Exiting);
	}
	Super::Logout(Exiting);
}

void ABaseGameMode::AutoRespawn(AController* C, float RespawnDelay)
{
	if (!HasAuthority() || !IsValid(C)) return;
	if (FTimerHandle* H = RespawnHandles.Find(C)) GetWorldTimerManager().ClearTimer(*H);
	const float SD = FMath::Max(1.f, RespawnDelay);
	FTimerHandle N;
	FTimerDelegate D = FTimerDelegate::CreateUObject(this, &ABaseGameMode::RespawnPlayer, C);
	GetWorldTimerManager().SetTimer(N, D, RespawnDelay, false);
	RespawnHandles.Add(C, N);
	if (ABasePlayerController* PC = Cast<ABasePlayerController>(C)) PC->CT_ShowDeathScreen(FMath::RoundToInt(SD));
}

void ABaseGameMode::ManualRespawn(AController* C)
{
	if (!HasAuthority() || !IsValid(C)) return;
	FTimerHandle* H = RespawnHandles.Find(C);
	if (!H) return;
	GetWorldTimerManager().ClearTimer(*H);
	RespawnPlayer(C);
}

void ABaseGameMode::RespawnPlayer(AController* C)
{
	if (!HasAuthority()) return;
	RespawnHandles.Remove(C);
	if (!IsValid(C)) return;
	if (APawn* OldPawn = C->GetPawn())
	{
		C->UnPossess();
		OldPawn->Destroy();
	}
	RestartPlayer(C);
	if (ABasePlayerController* PC = Cast<ABasePlayerController>(C)) PC->CT_RemoveDeathScreen();
}
