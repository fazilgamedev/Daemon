// Fill out your copyright notice in the Description page of Project Settings.


#include "GameModes/BaseGameMode.h"


void ABaseGameMode::Logout(AController* Exiting)
{
	if (FTimerHandle* H = RespawnHandles.Find(Exiting))
	{
		GetWorldTimerManager().ClearTimer(*H);
		RespawnHandles.Remove(Exiting);
	}
	Super::Logout(Exiting);
}

void ABaseGameMode::AutoRespawn(AController* C)
{
	if (!HasAuthority() || !IsValid(C)) return;
	if (FTimerHandle* H = RespawnHandles.Find(C)) GetWorldTimerManager().ClearTimer(*H);
	FTimerHandle N;
	FTimerDelegate D = FTimerDelegate::CreateUObject(this, &ABaseGameMode::RespawnPlayer, C);
	GetWorldTimerManager().SetTimer(N, D, RespawnDelay, false);
	RespawnHandles.Add(C, N);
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
	if (C->GetPawn()) C->UnPossess();
	RestartPlayer(C);
}
