// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "NavesUSFX_012026GameMode.generated.h"

UCLASS(minimalapi)
class ANavesUSFX_012026GameMode : public AGameMode
{
	GENERATED_BODY()

public:
	ANavesUSFX_012026GameMode();

protected:
	virtual void BeginPlay() override;
};