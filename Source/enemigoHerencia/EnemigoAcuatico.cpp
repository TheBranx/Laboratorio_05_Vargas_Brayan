#include "EnemigoAcuatico.h"
#include "UObject/ConstructorHelpers.h"

AEnemigoAcuatico::AEnemigoAcuatico()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaCilindro(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Cylinder.Shape_Cylinder'"));
    if (MallaCilindro.Succeeded()) {
        MallaVisual->SetStaticMesh(MallaCilindro.Object);
    }
    MallaVisual->SetRelativeRotation(FRotator(90.0f, 0.0f, 0.0f));
}

void AEnemigoAcuatico::Mover(float DeltaTime)
{
    TiempoAcumulado += DeltaTime;

    FVector NuevaPosicion = PosicionBase;

    NuevaPosicion.X += FMath::Sin(TiempoAcumulado * 0.5f) * 600.0f;

    NuevaPosicion.Y += FMath::Sin(TiempoAcumulado * 4.0f) * 100.0f;

    SetActorLocation(NuevaPosicion);
}