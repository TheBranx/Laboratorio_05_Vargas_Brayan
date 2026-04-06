#include "EnemigoAereo.h"
#include "UObject/ConstructorHelpers.h"

AEnemigoAereo::AEnemigoAereo()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaCono(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Cone.Shape_Cone'"));
    if (MallaCono.Succeeded()) {
        MallaVisual->SetStaticMesh(MallaCono.Object);
    }
}

void AEnemigoAereo::Mover(float DeltaTime)
{
    TiempoAcumulado += DeltaTime;
    FVector NuevaPosicion = PosicionBase;
    NuevaPosicion.Z += FMath::Sin(TiempoAcumulado * 3.0f) * 150.0f;
    SetActorLocation(NuevaPosicion);
}