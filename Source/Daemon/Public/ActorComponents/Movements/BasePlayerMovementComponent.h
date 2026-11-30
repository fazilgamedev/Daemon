// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "BasePlayerMovementComponent.generated.h"

/**
 * 
 */
UCLASS(Blueprintable)
class DAEMON_API UBasePlayerMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()
	
	class FSavedMove : public FSavedMove_Character
	{
	public:
		typedef FSavedMove_Character Super;
		
		uint8 bSavedSprint : 1;
		uint8 bSavedSlide : 1;
		FVector SavedSlideDirection = FVector::ZeroVector;
		
		virtual bool CanCombineWith(const FSavedMovePtr& NewMove, ACharacter* InCharacter, float MaxDelta) const override;
		virtual void Clear() override;
		virtual uint8 GetCompressedFlags() const override;
		virtual void SetMoveFor(ACharacter* C, float InDeltaTime, FVector const& NewAccel, class FNetworkPredictionData_Client_Character& ClientData) override;
		virtual void PrepMoveFor(ACharacter* C) override;
	};
	
	class FClientPredictionData : public FNetworkPredictionData_Client_Character
	{
	public:
		typedef FNetworkPredictionData_Client_Character Super;
		
		FClientPredictionData(const UCharacterMovementComponent& ClientMovementComponent);
		
		virtual FSavedMovePtr AllocateNewMove() override;
	};
	
public:
	
	UBasePlayerMovementComponent();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sprint")
	float WalkSpeed = 600.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sprint")
	float SprintSpeed = 1000.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Slide")
	float SlideSpeed = 1200.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Slide")
	float MinSlideStartSpeed = 600.f;
	
private:
	 
	UPROPERTY()
	bool bWantsSprint;
	
	UPROPERTY(Replicated)
	bool bWantsSlide;
	
	UPROPERTY()
	bool bHoldingCrouch;
	
	UPROPERTY()
	FVector SlideDirection = FVector::ZeroVector;	
	
public:
	
	virtual float GetMaxSpeed() const override;
	
	virtual void UpdateCharacterStateBeforeMovement(float DeltaSeconds) override;
	
	// virtual void CalcVelocity(float DeltaTime, float Friction, bool bFluid, float BrakingDeceleration) override;
	
	virtual void UpdateFromCompressedFlags(uint8 Flags) override;
	
	virtual FNetworkPredictionData_Client* GetPredictionData_Client() const override;
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	UFUNCTION(BlueprintCallable, Category = "Sprint")
	void SetSprint(bool bEnable);
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Sprint")
	bool IsSprinting() const { return bWantsSprint; }
	
	UFUNCTION(BlueprintCallable, Category = "Sliding")
	void SetCrouch(bool bEnable);
	
	UFUNCTION(BlueprintCallable, Category = "Sliding")
	void StopSlide();
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Sliding")
	bool IsSliding() const { return bWantsSlide; }
	
	
};
