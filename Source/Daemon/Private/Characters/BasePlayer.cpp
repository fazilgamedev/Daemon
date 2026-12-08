// Fill out your copyright notice in the Description page of Project Settings.


#include "Daemon/Public/Characters/BasePlayer.h"

#include "Components/CapsuleComponent.h"
#include "Components/PostProcessComponent.h"
#include "Net/UnrealNetwork.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "ActorComponents/Health/HealthComponent.h"
#include "ActorComponents/Movements/BasePlayerMovementComponent.h"
#include "Actors/Interactables/Interactable.h"
#include "Actors/Items/Item.h"
#include "AnimInstances/MannequinAnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/DecalComponent.h"
#include "Controllers/BasePlayerController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameModes/BaseGameMode.h"
#include "Kismet/GameplayStatics.h"

ABasePlayer::ABasePlayer(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer.SetDefaultSubobjectClass<UBasePlayerMovementComponent>(ACharacter::CharacterMovementComponentName))
{
	PrimaryActorTick.bCanEverTick = true;
	
	Tags.AddUnique(FName("Player"));
	
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(FName("CameraBoom"));
	CameraBoom->SetupAttachment(GetMesh(), FName("CamSocket"));
	CameraBoom->TargetArmLength = 0.f;
	CameraBoom->bUsePawnControlRotation = true;
		
	Camera = CreateDefaultSubobject<UCameraComponent>(FName("Camera"));
	Camera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	Camera->SetFieldOfView(120.f);
	Camera->bUsePawnControlRotation = true;

	// PPComp = CreateDefaultSubobject<UPostProcessComponent>(FName("PPComp"));
	// PPComp->bUnbound = false;
	
	HealthComponent = CreateDefaultSubobject<UHealthComponent>(FName("HealthComponent"));
	HealthComponent->bAutoDestroyOnOwnerDeath = false;
	
	CurrentItem = nullptr;
	
	DeathAnims.Init(nullptr, 3);
	
	GetMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
	
	AfterDeathDestroyDelay = 60.f;
	
}

void ABasePlayer::OnRep_bIsAiming()
{
	OnAimStateChanged.Broadcast(bIsAiming);
}

// Called when the game starts or when spawned
void ABasePlayer::BeginPlay()
{
	Super::BeginPlay();
	
	if (HasAuthority()) HealthComponent->OnDeathSignature.AddDynamic(this, &ABasePlayer::SR_OnDeath);
	
	PC_Ref = Cast<ABasePlayerController>(GetController());
	if (PC_Ref)
	{
		UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC_Ref->GetLocalPlayer());
		if (Subsystem || IMC_Default)
		{
			Subsystem->AddMappingContext(IMC_Default, 0);
		}
	}
	
	MannyAnimRef = Cast<UMannequinAnimInstance>(GetMesh()->GetAnimInstance());
	
	MoveComp = Cast<UBasePlayerMovementComponent>(GetCharacterMovement());
	
	GM_Ref = GetWorld()->GetAuthGameMode<ABaseGameMode>();
}

// Called every frame
void ABasePlayer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	float Speed = GetVelocity().Size2D();
	float TargetFreq = 0.f;
	FVector TargetAmp = FVector::ZeroVector;
	if(Speed > 400.f){
		TargetFreq = 13.96f;
		TargetAmp = FVector(2.f, 2.f, 2.f);
	}else if(Speed > 3.f){
		TargetFreq = 10.47f;
		TargetAmp = FVector(.5f, .5f, .5f);
	}else{
		TargetFreq = 3.14;
		TargetAmp = FVector(.12f, .12f, .12f);
	}
	CurrentAmp = FMath::VInterpTo(CurrentAmp, TargetAmp, DeltaTime, 5.f);
	CurrentPhase += DeltaTime * TargetFreq;
	if(CurrentPhase > 6.28f) CurrentPhase -= 6.28f;
	WalkVector = FVector(FMath::Sin(CurrentPhase) * CurrentAmp.X, FMath::Cos(CurrentPhase) * CurrentAmp.Y, FMath::Sin(CurrentPhase * 2.f) * CurrentAmp.Z);
	
}

// Called to bind functionality to input
void ABasePlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	UEnhancedInputComponent* EIC = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EIC) return;
	EIC->BindAction(IA_Jump, ETriggerEvent::Started, this, &ABasePlayer::StartJump);
	EIC->BindAction(IA_Jump, ETriggerEvent::Completed, this, &ABasePlayer::StopJumping);
	EIC->BindAction(IA_Move, ETriggerEvent::Triggered, this, &ABasePlayer::Move);
	EIC->BindAction(IA_Look, ETriggerEvent::Triggered, this, &ABasePlayer::Look);
	EIC->BindAction(IA_Interact, ETriggerEvent::Started, this, &ABasePlayer::SR_Interact);
	EIC->BindAction(IA_DropCurrent, ETriggerEvent::Triggered, this, &ABasePlayer::SR_DropCurrent);
	EIC->BindAction(IA_UseItem, ETriggerEvent::Started, this, &ABasePlayer::SR_Use);
	EIC->BindAction(IA_UseItem, ETriggerEvent::Completed, this, &ABasePlayer::SR_StopUse);
	EIC->BindAction(IA_Aim, ETriggerEvent::Started, this, &ABasePlayer::SR_ADS);
	EIC->BindAction(IA_Aim, ETriggerEvent::Completed, this, &ABasePlayer::SR_StopADS);
	EIC->BindAction(IA_Sprint, ETriggerEvent::Started, this, &ABasePlayer::StartSprint);
	EIC->BindAction(IA_Sprint, ETriggerEvent::Completed, this, &ABasePlayer::StopSprint);
	EIC->BindAction(IA_Crouch, ETriggerEvent::Started, this, &ABasePlayer::StartCrouch);
	EIC->BindAction(IA_Crouch, ETriggerEvent::Completed, this, &ABasePlayer::StopCrouch);
}

void ABasePlayer::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(ABasePlayer, CurrentItem);
	DOREPLIFETIME(ABasePlayer, bIsUsingCurrentItem);
	DOREPLIFETIME(ABasePlayer, bIsAiming);
}

void ABasePlayer::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	PC_Ref = Cast<ABasePlayerController>(NewController);
}

UMaterial* ABasePlayer::GetBloodSplatterDecal_Implementation()
{
	return IsValid(BloodSplatterDecal) ? BloodSplatterDecal : nullptr;
}

void ABasePlayer::Move(const FInputActionValue& Value)
{
	const FVector2D Vec = Value.Get<FVector2D>();
	const FRotator Yaw = FRotator(0.f, GetControlRotation().Yaw, 0.f);
	const FVector F = FRotationMatrix(Yaw).GetUnitAxis(EAxis::X);
	const FVector R = FRotationMatrix(Yaw).GetUnitAxis(EAxis::Y);
	AddMovementInput(F, Vec.Y);
	AddMovementInput(R, Vec.X);	
	if(MannyAnimRef) FrontMove = MannyAnimRef->AimAlpha > .5f ? Vec.Y * .2f : Vec.X;
	else FrontMove = Vec.Y;
	SideMove = Vec.X * 2.f;
}

void ABasePlayer::Look(const FInputActionValue& Value)
{
	const FVector2D Vec = Value.Get<FVector2D>();
	AddControllerPitchInput(-Vec.Y * VSen);
	AddControllerYawInput(Vec.X * HSen);
}

void ABasePlayer::StartJump()
{
	Jump();
}

void ABasePlayer::StopSprint()
{
	MoveComp->SetSprint(false);
}

void ABasePlayer::StartCrouch()
{
	if (MoveComp) MoveComp->SetCrouch(true);
}

void ABasePlayer::StopCrouch()
{
	if (MoveComp) MoveComp->SetCrouch(false);
}

void ABasePlayer::SR_OnDeathAnimEnded_Implementation()
{
	if (!GM_Ref) GM_Ref = GetWorld()->GetAuthGameMode<ABaseGameMode>();
	if (GM_Ref) GM_Ref->AutoRespawn(GetController(), AfterDeathDestroyDelay);	
}

void ABasePlayer::MC_SpawnBloodPool_Implementation(FVector_NetQuantize L, FVector_NetQuantizeNormal N)
{
	if (!GetMesh() || !BloodPoolDecal) return;
	UDecalComponent* D = UGameplayStatics::SpawnDecalAttached(BloodPoolDecal, FVector(1.f, 50.f, 50.f), GetMesh(), FName("pelvis"), L, N.Rotation(), EAttachLocation::KeepWorldPosition, 0.f);
	if (!D) return;
	TWeakObjectPtr<UWorld> WeakWorld = GetWorld();
	TWeakObjectPtr<UMaterialInstanceDynamic> WeakloodPoolMID = D->CreateDynamicMaterialInstance();
	float El = 0.f;
	FTimerHandle BloodPoolTimerHandle;
	GetWorldTimerManager().SetTimer(BloodPoolTimerHandle, [WeakWorld, WeakloodPoolMID, El, BloodPoolTimerHandle]() mutable 
	{
		if (!WeakloodPoolMID.IsValid())
		{
			if (WeakWorld.IsValid()) WeakWorld->GetTimerManager().ClearTimer(BloodPoolTimerHandle);
			return;
		}
		El += .02f;
		float Phase = FMath::Clamp(El / 4.f, 0.f, .99f);
		WeakloodPoolMID->SetScalarParameterValue(FName("AnimPhase"), Phase);
		if (Phase >= .99f) WeakWorld->GetTimerManager().ClearTimer(BloodPoolTimerHandle);
	}, .02f, true);
}

void ABasePlayer::SR_SpawnBloodPool_Implementation()
{
	if (!GetMesh() || !BloodPoolDecal) return;
	FVector S = GetMesh()->GetSocketLocation(FName("pelvis"));
	FVector E = S - FVector(0.f, 0.f, 100.f);
	if (!GetWorld()) return;
	FHitResult OutHit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	if (const bool bHit = GetWorld()->LineTraceSingleByChannel(OutHit, S, E, ECC_Visibility, Params))
	{
		if (!OutHit.GetActor()) return;
		MC_SpawnBloodPool(OutHit.ImpactPoint, OutHit.ImpactNormal);
	}
}

void ABasePlayer::StartSprint()
{
	MoveComp->SetSprint(true);
}

void ABasePlayer::SR_StopADS_Implementation()
{
	bIsAiming = false;
	if (HasAuthority()) OnRep_bIsAiming(); 
}

void ABasePlayer::SR_ADS_Implementation()
{
	if (!(CurrentItem && CurrentItem->ItemType == EItemType::Weapon)) return;
	bIsAiming = true;
	if (HasAuthority()) OnRep_bIsAiming();
}

void ABasePlayer::OnRep_CurrentItem()
{
	OnCurrentItemChangedSignature.Broadcast();
}

void ABasePlayer::OnRep_bIsUsingCurrentItem()
{
	if (!CurrentItem) return;
	if (bIsUsingCurrentItem) CurrentItem->Use(this);
	else CurrentItem->StopUse();
	
}

void ABasePlayer::SR_StopUse_Implementation()
{
	if (!CurrentItem) return;
	bIsUsingCurrentItem = false;
	if (HasAuthority()) OnRep_bIsUsingCurrentItem();
}

void ABasePlayer::SR_Use_Implementation()
{
	if (!CurrentItem) return;
	bIsUsingCurrentItem = true;
	if (HasAuthority()) OnRep_bIsUsingCurrentItem();
}

void ABasePlayer::SR_OnDeath_Implementation()
{
	HealthComponent->Health = 0.f;
	if (CurrentItem)
	{
		CurrentItem->StopUse();
		SR_DropCurrent();
	}
	GetCharacterMovement()->DisableMovement();
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GetMesh()->SetCollisionResponseToAllChannels(ECR_Ignore);
	GetMesh()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	MC_OnDeath(FMath::RandRange(0, DeathAnims.Num() - 1));
	// FTimerHandle FDeathDestroyHandle;
	// GetWorldTimerManager().SetTimer(FDeathDestroyHandle,    FTimerDelegate::CreateWeakLambda(this, [this]()
	// {
	// 	Destroy();
	// }), AfterDeathDestroyDelay, false);
	// if (!GM_Ref) GM_Ref = GetWorld()->GetAuthGameMode<ABaseGameMode>();
	// if (GM_Ref) GM_Ref->AutoRespawn(GetController(), AfterDeathDestroyDelay);
}

void ABasePlayer::MC_OnDeath_Implementation(int32 AnimIndex)
{
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GetMesh()->SetCollisionResponseToAllChannels(ECR_Ignore);
	GetMesh()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	if (DeathAnims.Num() > 0 && DeathAnims.IsValidIndex(AnimIndex) && DeathAnims[AnimIndex]) GetMesh()->PlayAnimation(DeathAnims[AnimIndex], false);
	if (IsLocallyControlled())
	{
		CameraBoom->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, FName("root"));
		Camera->AttachToComponent(CameraBoom, FAttachmentTransformRules::SnapToTargetNotIncludingScale, USpringArmComponent::SocketName);
		CameraBoom->SetRelativeLocation(FVector::ZeroVector);
		Camera->SetRelativeLocation(FVector::ZeroVector);
		Camera->SetRelativeRotation(FRotator::ZeroRotator);
		CameraBoom->bUsePawnControlRotation = false;
		Camera->bUsePawnControlRotation = false;
		CameraBoom->bDoCollisionTest = false;
		TWeakObjectPtr<ABasePlayer> WeakSelf(this);
		UWorld* W = GetWorld();
		GetWorldTimerManager().SetTimer(CamRotTimerHandle, [WeakSelf, W]()
		{
			if (!WeakSelf.IsValid() || !WeakSelf->CameraBoom) return;
			FRotator Curr = WeakSelf->CameraBoom->GetRelativeRotation();
			WeakSelf->CameraBoom->SetRelativeRotation(FMath::RInterpTo(Curr, FRotator(-90.f, 0.f, 0.f), W->GetDeltaSeconds(), 3.f));
			if (WeakSelf->CameraBoom->GetRelativeRotation().Equals(FRotator(-90.f, 0.f, 0.f), .1f)) WeakSelf->GetWorldTimerManager().ClearTimer(WeakSelf->CamRotTimerHandle);
		}, .01f, true);
		GetWorldTimerManager().SetTimer(CamExtendTimerHandle, [WeakSelf, W]()
		{
			if (!WeakSelf.IsValid() || !WeakSelf->CameraBoom || !WeakSelf->Camera) return;
			WeakSelf->CameraBoom->TargetArmLength = FMath::FInterpTo(WeakSelf->CameraBoom->TargetArmLength, 300.f, W->GetDeltaSeconds(), 2.f);
			if (FMath::IsNearlyEqual(WeakSelf->CameraBoom->TargetArmLength, 300.f, 1.f)) WeakSelf->GetWorldTimerManager().ClearTimer(WeakSelf->CamExtendTimerHandle);
		}, .01f, true);
	}
}

void ABasePlayer::SR_Interact_Implementation()
{
	TArray<AActor*> Actors;
	GetOverlappingActors(Actors, AInteractable::StaticClass());
	if (Actors.Num() < 1 || !IsValid(Actors[0])) return;
	AInteractable* New= Cast<AInteractable>(Actors[0]);
	New->OnInteract(this);
}

void ABasePlayer::SR_DropCurrent_Implementation()
{
	if (CurrentItem) { 
		CurrentItem->OnDetach(this, 500.f);
		CurrentItem = nullptr;
		if (HasAuthority()) OnRep_CurrentItem();
	}
}
