// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorComponents/Movements/BasePlayerMovementComponent.h"

#include "GameFramework/Character.h"
#include "Net/UnrealNetwork.h"

bool UBasePlayerMovementComponent::FSavedMove::CanCombineWith(const FSavedMovePtr& NewMove, ACharacter* InCharacter,
                                                              float MaxDelta) const
{
	const FSavedMove* NextMove = static_cast<const FSavedMove*>(NewMove.Get());
	if (bSavedSprint != NextMove->bSavedSprint || bSavedSlide != NextMove->bSavedSlide) return false;
	return FSavedMove_Character::CanCombineWith(NewMove, InCharacter, MaxDelta);
}

void UBasePlayerMovementComponent::FSavedMove::Clear()
{
	Super::Clear();
	bSavedSprint = false;
	bSavedSlide = false;
	SavedSlideDirection = FVector::ZeroVector;
}

uint8 UBasePlayerMovementComponent::FSavedMove::GetCompressedFlags() const
{
	uint8 Result = FSavedMove_Character::GetCompressedFlags();
	if (bSavedSprint) Result |= FLAG_Custom_0;
	if (bSavedSlide) Result |= FLAG_Custom_1;
	return Result;
}

void UBasePlayerMovementComponent::FSavedMove::SetMoveFor(ACharacter* C, float InDeltaTime, FVector const& NewAccel,
	class FNetworkPredictionData_Client_Character& ClientData)
{
	Super::SetMoveFor(C, InDeltaTime, NewAccel, ClientData);
	if (const UBasePlayerMovementComponent* MovComp = Cast<UBasePlayerMovementComponent>(C->GetCharacterMovement()))
	{
		bSavedSprint = MovComp->bWantsSprint;
		bSavedSlide = MovComp->bWantsSlide;
		SavedSlideDirection = MovComp->SlideDirection;
	}
}

void UBasePlayerMovementComponent::FSavedMove::PrepMoveFor(ACharacter* C)
{
	Super::PrepMoveFor(C);
	if (UBasePlayerMovementComponent* MovComp = Cast<UBasePlayerMovementComponent>(C->GetCharacterMovement()))
	{
		MovComp->bWantsSprint = bSavedSprint;
		MovComp->bWantsSlide = bSavedSlide;
		MovComp->SlideDirection = SavedSlideDirection;
	}
}

UBasePlayerMovementComponent::FClientPredictionData::FClientPredictionData(
	const UCharacterMovementComponent& ClientMovementComponent) : Super(ClientMovementComponent)
{
	
}

FSavedMovePtr UBasePlayerMovementComponent::FClientPredictionData::AllocateNewMove()
{
	return MakeShared<FSavedMove>();
}

UBasePlayerMovementComponent::UBasePlayerMovementComponent()
{
	SetIsReplicatedByDefault(true);
	GetNavAgentPropertiesRef().bCanCrouch = true;
	MaxWalkSpeed = WalkSpeed;
	bWantsSprint = false;
	bWantsSlide = false;
}

float UBasePlayerMovementComponent::GetMaxSpeed() const
{
	if (bWantsSlide && MovementMode == MOVE_Walking) return SlideSpeed;
	if (bWantsSprint && MovementMode == EMovementMode::MOVE_Walking && !IsCrouching()) return SprintSpeed;
	return Super::GetMaxSpeed();
}

void UBasePlayerMovementComponent::UpdateCharacterStateBeforeMovement(float DeltaSeconds)
{
	if (bWantsSlide && MovementMode != MOVE_Walking) StopSlide();
	if (!bWantsSlide) SlideDirection = FVector::ZeroVector;
	else
	{
		if (SlideDirection.IsNearlyZero())
		{
			SlideDirection = Velocity.GetSafeNormal2D();
			if (SlideDirection.IsNearlyZero() && UpdatedComponent) SlideDirection = UpdatedComponent->GetForwardVector();
		}
		Acceleration = SlideDirection * GetMaxAcceleration();
		AnalogInputModifier = 1.f;
	}
	Super::UpdateCharacterStateBeforeMovement(DeltaSeconds);
}

// void UBasePlayerMovementComponent::CalcVelocity(float DeltaTime, float Friction, bool bFluid, float BrakingDeceleration)
// {
// 	if (bWantsSlide && MovementMode == MOVE_Walking) Acceleration = SlideDirection * GetMaxAcceleration();
// 	Super::CalcVelocity(DeltaTime, Friction, bFluid, BrakingDeceleration);
// }

void UBasePlayerMovementComponent::UpdateFromCompressedFlags(uint8 Flags)
{
	Super::UpdateFromCompressedFlags(Flags);
	
	bWantsSprint = (Flags & FSavedMove_Character::FLAG_Custom_0) != 0;
	bWantsSlide = (Flags & FSavedMove_Character::FLAG_Custom_1) != 0;
}

FNetworkPredictionData_Client* UBasePlayerMovementComponent::GetPredictionData_Client() const
{
	if (!ClientPredictionData)
	{
		UBasePlayerMovementComponent* MutableThis = const_cast<UBasePlayerMovementComponent*>(this);
		MutableThis->ClientPredictionData = new FClientPredictionData(*this);
	}
	return ClientPredictionData;
}

void UBasePlayerMovementComponent::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME_CONDITION(UBasePlayerMovementComponent, bWantsSlide, COND_SimulatedOnly);
}

void UBasePlayerMovementComponent::SetSprint(bool bEnable)
{
	bWantsSprint = bEnable;
}

void UBasePlayerMovementComponent::SetCrouch(bool bEnable)
{
	bHoldingCrouch = bEnable;
	if (bEnable)
	{
		bWantsToCrouch = true;
		if (!bWantsSlide && (bWantsSprint || Velocity.Size2D() >= MinSlideStartSpeed) && MovementMode == MOVE_Walking)
		{
			bWantsSlide = true;
		}
	}else if (!bWantsSlide)
	{
		bWantsToCrouch = false;
	}	
}

void UBasePlayerMovementComponent::StopSlide()
{
	bWantsSlide = false;
	bWantsToCrouch = bHoldingCrouch;
	SlideDirection = FVector::ZeroVector;
}
