// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemigo.h"
#include "UObject/ConstructorHelpers.h"

AEnemigo::AEnemigo()
{
    PrimaryActorTick.bCanEverTick = true;

    MallaEnemigo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaEnemigo"));
    RootComponent = MallaEnemigo;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaCubo(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (MallaCubo.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(MallaCubo.Object);
    }

    SetActorScale3D(FVector(0.5f, 1.5f, 0.3f));

    Velocidad = 250.0f;
    IndicePuntoActual = 0;
}

void AEnemigo::BeginPlay()
{
    Super::BeginPlay();

    PosicionInicial = GetActorLocation();
    CargarRuta();
}

void AEnemigo::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    Mover(DeltaTime);
}

void AEnemigo::CargarRuta()
{
    PuntosRuta.Empty();

    PuntosRuta.Add(PosicionInicial + FVector(0.f, 0.f, 0.f));
    PuntosRuta.Add(PosicionInicial + FVector(400.f, 300.f, 0.f));
    PuntosRuta.Add(PosicionInicial + FVector(800.f, 0.f, 0.f));
    PuntosRuta.Add(PosicionInicial + FVector(400.f, -300.f, 0.f));
}

void AEnemigo::Mover(float DeltaTime)
{
    if (PuntosRuta.Num() == 0) return;

    FVector Destino = PuntosRuta[IndicePuntoActual];

    FVector NuevaPos = FMath::VInterpConstantTo(
        GetActorLocation(),
        Destino,
        DeltaTime,
        Velocidad
    );

    SetActorLocation(NuevaPos);

    if (FVector::Dist(GetActorLocation(), Destino) < 10.f)
    {
        IndicePuntoActual = (IndicePuntoActual + 1) % PuntosRuta.Num();
    }
}


