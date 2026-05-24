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

    AreaColision = CreateDefaultSubobject<UBoxComponent>(TEXT("AreaColision"));
    AreaColision->SetupAttachment(RootComponent);

    AreaColision->SetBoxExtent(FVector(75.0f, 75.0f, 75.0f));

    AreaColision->SetGenerateOverlapEvents(true);
    AreaColision->SetCollisionProfileName(TEXT("Trigger")); 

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
        AMuroPadre* MuroChocado = Cast<AMuroPadre>(OtherActor);

        AEnemigoPadre* NaveEnemiga = Cast<AEnemigoPadre>(OtherActor);

        if (MuroChocado == nullptr && NaveEnemiga == nullptr)
        {
            bActivo = true;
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

void AMuroPadre::Actuar(float DeltaTime) { }