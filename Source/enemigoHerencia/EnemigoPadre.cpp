#include "EnemigoPadre.h"
#include "Components/StaticMeshComponent.h"

AEnemigoPadre::AEnemigoPadre()
{
    PrimaryActorTick.bCanEverTick = true;
    MallaVisual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaVisual"));
    RootComponent = MallaVisual;

    // --- NUEVO: HACER QUE LA NAVE ATRAVIESE LOS MUROS ---
    MallaVisual->SetCollisionProfileName(TEXT("OverlapAll"));

    VelocidadMovimiento = 100.0f;
    TiempoAcumulado = 0.0f;
}

void AEnemigoPadre::BeginPlay()
{
    Super::BeginPlay();
    PosicionBase = GetActorLocation();
}

void AEnemigoPadre::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    
}


void AEnemigoPadre::Mover(float DeltaTime)
{
    
}