#include "MuroMovil.h"
#include "UObject/ConstructorHelpers.h"

AMuroMovil::AMuroMovil()
{
    // Asignar la malla visual (ejemplo: un cubo)
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaCubo(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Cube.Shape_Cube'"));
    if (MallaCubo.Succeeded())
    {
        MallaVisual->SetStaticMesh(MallaCubo.Object);
    }
}

void AMuroMovil::BeginPlay()
{
    Super::BeginPlay();
    // Establecer el color rojo al iniciar el juego
    EstablecerColor(FLinearColor::Red);
}

void AMuroMovil::Actuar(float DeltaTime)
{
    if (!bActivo) return;

    TiempoAcumulado += DeltaTime;

    // Cuando el movimiento completa un ciclo de ida y vuelta (2 * PI)
    if (TiempoAcumulado * 2.0f >= 2.0f * PI)
    {
        bActivo = false; // Se apaga
        TiempoAcumulado = 0.0f; // Reinicia el cronómetro
        SetActorLocation(PosicionBase); // Lo forzamos a quedar exactamente en su posición original
        return; // Salimos de la función
    }

    FVector NuevaPosicion = PosicionBase;
    NuevaPosicion.Y += FMath::Sin(TiempoAcumulado * 2.0f) * 300.0f;
    SetActorLocation(NuevaPosicion);
}