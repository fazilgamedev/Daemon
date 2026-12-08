// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "Interfaces/BasePlayerInterface.h"
#include "BasePlayer.generated.h"

class ABaseGameMode;
class UBasePlayerMovementComponent;
class UHealthComponent;
class UMannequinAnimInstance;
class UPostProcessComponent;
class AItem;
class AInteractable;
class UInputAction;
class UInputMappingContext;
class UCameraComponent;
class USpringArmComponent;
class ABasePlayerController;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCurrentItemChangedSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAimStateChangedSignature, bool, bADS);

UCLASS()
class DAEMON_API ABasePlayer : public ACharacter, public IBasePlayerInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ABasePlayer(const FObjectInitializer& ObjectInitializer);
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UInputMappingContext* IMC_Default;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UInputAction* IA_Move;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UInputAction* IA_Look;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UInputAction* IA_Jump;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UInputAction* IA_Interact;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UInputAction* IA_DropCurrent;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UInputAction* IA_UseItem;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UInputAction* IA_Aim;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UInputAction* IA_Sprint;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UInputAction* IA_Crouch;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USpringArmComponent* CameraBoom;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCameraComponent* Camera;
	
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly)
	ABasePlayerController* PC_Ref;
	
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly)
	ABaseGameMode* GM_Ref;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	float DefaultFOV;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UPostProcessComponent* PPComp;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UHealthComponent* HealthComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UBasePlayerMovementComponent* MoveComp;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	float VSen;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	float HSen;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, ReplicatedUsing = OnRep_CurrentItem)
	AItem* CurrentItem;
	
	UFUNCTION()
	void OnRep_CurrentItem();
	
	UPROPERTY()
	FOnCurrentItemChangedSignature OnCurrentItemChangedSignature;
	
	UPROPERTY(ReplicatedUsing = OnRep_bIsUsingCurrentItem)
	bool bIsUsingCurrentItem;
	
	UFUNCTION()
	void OnRep_bIsUsingCurrentItem();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UMannequinAnimInstance* MannyAnimRef;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, ReplicatedUsing = OnRep_bIsAiming)
	bool bIsAiming;

	UFUNCTION()
	void OnRep_bIsAiming();
	
	UPROPERTY()
	FOnAimStateChangedSignature OnAimStateChanged;
	
	UPROPERTY()
	float FrontMove;

	UPROPERTY()
	float SideMove;
	
	UPROPERTY()
	FVector WalkVector;
	
	UPROPERTY()
	float CurrentPhase;

	UPROPERTY()
	FVector CurrentAmp;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UMaterial* BloodSplatterDecal;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UMaterial* BloodPoolDecal;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	TArray<UAnimSequence*> DeathAnims;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	float AfterDeathDestroyDelay;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
private:
	
	UPROPERTY()
	FTimerHandle CamRotTimerHandle;
	
	UPROPERTY()
	FTimerHandle CamExtendTimerHandle;
	
public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	virtual void PossessedBy(AController* NewController) override;
	
	virtual UMaterial* GetBloodSplatterDecal_Implementation() override;
	
	UFUNCTION(BlueprintCallable)
	void Move(const FInputActionValue& Value);
	
	UFUNCTION(BlueprintCallable)
	void Look(const FInputActionValue& Value);
	
	UFUNCTION(BlueprintCallable)
	void StartJump();
	
	UFUNCTION(BlueprintCallable)
	void StartSprint();
	
	UFUNCTION(BlueprintCallable)
	void StopSprint();
	
	UFUNCTION(BlueprintCallable)
	void StartCrouch();
	
	UFUNCTION(BlueprintCallable)
	void StopCrouch();
	
	
protected:
		
	UFUNCTION(Server, Reliable)
	void SR_Interact();
	
	UFUNCTION(Server, Reliable)
	void SR_DropCurrent();
	
	UFUNCTION(Server, Reliable)
	void SR_OnDeath();
	
	UFUNCTION(NetMulticast, Reliable)
	void MC_OnDeath(int32 AnimIndex);
	
	UFUNCTION(Server, Reliable, BlueprintCallable)
	void SR_OnDeathAnimEnded();

	UFUNCTION(Server, Reliable)
	void SR_Use();
	
	UFUNCTION(Server, Reliable)
	void SR_StopUse();
	
	UFUNCTION(Server, Reliable)
	void SR_ADS();
	
	UFUNCTION(Server, Reliable)
	void SR_StopADS();

	UFUNCTION(BlueprintCallable, Server, Reliable)
	void SR_SpawnBloodPool();
	
	UFUNCTION(BlueprintCallable, NetMulticast, Reliable)
	void MC_SpawnBloodPool(FVector_NetQuantize L, FVector_NetQuantizeNormal N);
	
};
