#include "EnemigoTerrestre.h"
#include "UObject/ConstructorHelpers.h"

AEnemigoTerrestre::AEnemigoTerrestre()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaCubo(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Cube.Shape_Cube'"));
    if (MallaCubo.Succeeded()) {
        MallaVisual->SetStaticMesh(MallaCubo.Object);
    }
    VelocidadMovimiento = 200.0f;
}

void AEnemigoTerrestre::Mover(float DeltaTime)
{
    TiempoAcumulado += DeltaTime;
    FVector NuevaPosicion = PosicionBase;
    NuevaPosicion.X += FMath::Sin(TiempoAcumulado * 2.0f) * VelocidadMovimiento;
    SetActorLocation(NuevaPosicion);
}