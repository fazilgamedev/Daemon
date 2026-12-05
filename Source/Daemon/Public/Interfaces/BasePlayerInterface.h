// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "BasePlayerInterface.generated.h"

// This class does not need to be modified.
UINTERFACE()
class UBasePlayerInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class DAEMON_API IBasePlayerInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	UMaterial* GetBloodSplatterDecal();
};
