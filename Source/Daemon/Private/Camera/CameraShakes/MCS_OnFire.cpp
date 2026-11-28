// Fill out your copyright notice in the Description page of Project Settings.


#include "Camera/CameraShakes/MCS_OnFire.h"

UMCS_OnFire::UMCS_OnFire()
{
	OscillationDuration = 0.25f;
	OscillationBlendInTime = 0.05f;
	OscillationBlendOutTime = 0.05f;

	RotOscillation.Roll.Amplitude = FMath::FloatSelect(FMath::RandBool(), -0.5f, 0.5f);
	RotOscillation.Roll.Frequency = 60.f;   
}
