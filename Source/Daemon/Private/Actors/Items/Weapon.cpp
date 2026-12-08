// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/Items/Weapon.h"

#include "Controllers/BasePlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"
#include "AnimInstances/MannequinAnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Camera/CameraShakes/MCS_OnFire.h"
#include "Characters/BasePlayer.h"
#include "Components/DecalComponent.h"


// Sets default values
AWeapon::AWeapon()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	RecoilVals.Init(0.f, 9);
	
}

// Called when the game starts or when spawned
void AWeapon::BeginPlay()
{
	Super::BeginPlay();
	
	RecoilVals[0] = VerticalRecoil;
	RecoilVals[1] = HorizontalRecoil;
	RecoilVals[2] = SideRecoil;
	RecoilVals[3] = FrontRecoil;
	RecoilVals[4] = RightRecoil;
	RecoilVals[5] = UpRecoil;
	RecoilVals[6] = Recoil_Vertical;
	RecoilVals[7] = Recoil_Horizontal_Left;
	RecoilVals[8] = Recoil_Horizontal_Right;
	
}

// Called every frame
void AWeapon::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AWeapon::Use_Implementation(ABasePlayer* User)
{
	Super::Use_Implementation(User);
	
	if (!User || !HasAuthority()) return;
	UseDelegate.BindUObject(this, &AWeapon::LineTrace, User);
	switch (WeaponType)
	{
	case EWeaponType::None:
		break;
	case EWeaponType::Melee:
		// for now
		break;
	case EWeaponType::Projectile:
		switch (FireSelect)
		{
		case EFireSelect::None:
			break;
		case EFireSelect::SemiAuto:
			GetWorldTimerManager().SetTimer(UseHandle, UseDelegate, 1.f / FireRate, false, 0.f);
			break;
		case EFireSelect::FullAuto:
			GetWorldTimerManager().SetTimer(UseHandle, UseDelegate, 1.f / FireRate, true, 0.f);
			break;
		}
		break;
	}
}

void AWeapon::StopUse_Implementation()
{
	Super::StopUse_Implementation();
	
	GetWorldTimerManager().ClearTimer(UseHandle);
}

void AWeapon::LineTrace(ABasePlayer* User)
{
	if (!(User && GetOwner()))
	{
		StopUse();
		return;
	}
	FCollisionQueryParams Params;
	Params.ClearIgnoredActors();
	Params.AddIgnoredActor(this);
	Params.AddIgnoredActor(User);
	FVector S = User->Camera->GetComponentLocation();
	FVector F = User->Camera->GetForwardVector();
	FVector E = F * Range + S;
	if (bTraceDebug) DrawDebugLine(GetWorld(), S, E, FColor::Red, false, 2.f, 0, 1.f);
	const bool bHit = GetWorld()->LineTraceSingleByChannel(OutHit1, S, E, ECC_Visibility, Params);
	AActor* HitActor1 = nullptr;
	AActor* HitActor2 = nullptr;
	if (bHit)
	{
		HitActor1 = OutHit1.GetActor();
		if (HitActor1)
		{
			UGameplayStatics::ApplyDamage(HitActor1, Damage, User->PC_Ref, User, UDamageType::StaticClass());
			if (bTraceDebug) DrawDebugLine(GetWorld(), S, E, FColor::Green, false, 2.f, 0, 1.f);
			Params.AddIgnoredActor(HitActor1);
			const bool bHitSec = GetWorld()->LineTraceSingleByChannel(OutHit2, OutHit1.ImpactPoint, F * 500 + OutHit1.ImpactPoint, ECC_Visibility, Params);
			if (bHitSec)
			{
				HitActor2 = OutHit2.GetActor();
				if (HitActor2)
				{
				}
			}
		}
	}
	MC_Fire(User, HitActor1, HitActor2, OutHit1.ImpactPoint, OutHit1.ImpactNormal, OutHit2.ImpactPoint, OutHit2.ImpactNormal);
}

void AWeapon::AddRecoil(ABasePlayer* User)
{
	if (!(User && User->IsLocallyControlled())) return;
	User->AddControllerPitchInput(-RecoilVals[6]);
	User->AddControllerYawInput(FMath::RandRange(-RecoilVals[7], RecoilVals[8]));
}

TArray<float> AWeapon::GetRecoilVals_Implementation()
{
	return RecoilVals;
}

float AWeapon::GetSightOffset_Implementation()
{
	return SightOffset;
}

float AWeapon::GetAimedFOV_Implementation()
{
	return AimedFOV;
}

void AWeapon::MC_Fire_Implementation(ABasePlayer* User, AActor* Hit1, AActor* Hit2, FVector_NetQuantize L1, FVector_NetQuantizeNormal N1, FVector_NetQuantize L2, FVector_NetQuantizeNormal
                                     N2)
{
	if (!User) return;
	if (User->MannyAnimRef) User->MannyAnimRef->Firing();
	if (User->IsLocallyControlled() &&  User->PC_Ref) User->PC_Ref->ClientStartCameraShake(UMCS_OnFire::StaticClass(), 1.3f);
	AddRecoil(User);
	UWorld* W = GetWorld();
	if (Hit1)
	{
		if (HitDecal.Num() > 0 && GetWorld()) if (UDecalComponent* D = UGameplayStatics::SpawnDecalAtLocation(W, HitDecal[0], FVector(1.f, 5.f, 5.f), L1, N1.Rotation(), 10.f)) D->SetFadeScreenSize(0.f); 
		if (HitEfx.Num() > 0 && W)
		{
			if (Hit1->ActorHasTag(FName("Player")) && HitEfx[1]) UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), HitEfx[1], L1, N1.Rotation());
			else UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), HitEfx[0], L1, N1.Rotation());
		}
	}
	if (IsValid(Hit2) && IsValid(Hit1) && Hit1->Implements<UBasePlayerInterface>())
	{
		FRotator R = FRotationMatrix::MakeFromXY(-N2, (L2 - L1).GetSafeNormal()).Rotator();
		R.Roll += 180;
		UMaterial* M = IBasePlayerInterface::Execute_GetBloodSplatterDecal(Hit1);
		if (Hit1->ActorHasTag(FName("Player")) && M && W)
		{
			if (UDecalComponent* D = UGameplayStatics::SpawnDecalAtLocation(W, M, FVector(1.f, 100.f, 100.f), L2, R, 10.f))
			{
				D->SetFadeScreenSize(0.f);
			}
		}
	}
}

