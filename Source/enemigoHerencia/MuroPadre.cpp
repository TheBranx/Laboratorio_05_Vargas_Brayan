#include "MuroPadre.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"
#include "EnemigoPadre.h"

AMuroPadre::AMuroPadre()
{
    PrimaryActorTick.bCanEverTick = false;
    bActivo = false;

    // 1. Crear y configurar la Malla Visual
    MallaVisual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaVisual"));
    RootComponent = MallaVisual;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaCubo(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Cube.Shape_Cube'"));
    if (MallaCubo.Succeeded())
    {
        MallaVisual->SetStaticMesh(MallaCubo.Object);
    }

    // 2. Crear y configurar el Área de Colisión
    AreaColision = CreateDefaultSubobject<UBoxComponent>(TEXT("AreaColision"));
    AreaColision->SetupAttachment(RootComponent);

    // SOLUCIÓN A: Hacer la caja más grande que el cubo (el cubo estándar mide 100, así que extent de 50. Le damos 75).
    AreaColision->SetBoxExtent(FVector(75.0f, 75.0f, 75.0f));

    // SOLUCIÓN B: Obligar al motor a registrar el evento de "tocar" (Overlap)
    AreaColision->SetGenerateOverlapEvents(true);
    AreaColision->SetCollisionProfileName(TEXT("Trigger")); // Lo convierte en un gatillo

    // Suscribirse al evento de colisión
    AreaColision->OnComponentBeginOverlap.AddDynamic(this, &AMuroPadre::AlInteractuar);
}

void AMuroPadre::BeginPlay()
{
    Super::BeginPlay();
    PosicionBase = GetActorLocation();
}

void AMuroPadre::AlInteractuar(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult)
{
    if (OtherActor && (OtherActor != this))
    {
        // 1. Verificamos si es otro muro
        AMuroPadre* MuroChocado = Cast<AMuroPadre>(OtherActor);

        // 2. Verificamos si es una de tus naves enemigas
        // (Gracias a la herencia, esto detecta automáticamente a los Acuáticos, Terrestres y Aéreos)
        AEnemigoPadre* NaveEnemiga = Cast<AEnemigoPadre>(OtherActor);

        // Si NO es un muro Y TAMPOCO es una nave enemiga, entonces eres tú (el Jugador).
        if (MuroChocado == nullptr && NaveEnemiga == nullptr)
        {
            bActivo = true; // ¡Se activa la trampa!
        }
    }
}

void AMuroPadre::EstablecerColor(FLinearColor Color)
{
    UMaterialInstanceDynamic* DynMaterial = MallaVisual->CreateDynamicMaterialInstance(0);
    if (DynMaterial)
    {
        DynMaterial->SetVectorParameterValue("Color", Color);
    }
}

void AMuroPadre::Actuar(float DeltaTime) { /* Base vacía */ }