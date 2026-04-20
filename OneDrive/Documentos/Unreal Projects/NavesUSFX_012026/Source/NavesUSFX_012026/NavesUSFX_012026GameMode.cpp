// Copyright Epic Games, Inc. All Rights Reserved.

#include "NavesUSFX_012026GameMode.h"
#include "NavesUSFX_012026Pawn.h"
#include "Enemigo.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/World.h"

ANavesUSFX_012026GameMode::ANavesUSFX_012026GameMode()
{
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnClassFinder(TEXT("/Game/Blueprints/ShipBP"));
	DefaultPawnClass = PlayerPawnClassFinder.Class;
}

void ANavesUSFX_012026GameMode::BeginPlay()
{
	Super::BeginPlay();

	UWorld* Mundo = GetWorld();
	if (Mundo)
	{
		TArray<FVector> Posiciones;
		Posiciones.Add(FVector(0.f, 0.f, 200.f));
		Posiciones.Add(FVector(300.f, 200.f, 200.f));
		Posiciones.Add(FVector(-300.f, -200.f, 200.f));
		Posiciones.Add(FVector(500.f, -300.f, 200.f));

		for (const FVector& Posicion : Posiciones)
		{
			Mundo->SpawnActor<AEnemigo>(
				AEnemigo::StaticClass(),
				Posicion,
				FRotator::ZeroRotator
			);
		}
	}
}