#include "PhoneActor.h"

APhoneActor::APhoneActor()
{
	PrimaryActorTick.bCanEverTick = false;

	PhoneMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PhoneMesh"));
	RootComponent = PhoneMesh;

	ScreenWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("ScreenWidget"));
	ScreenWidget->SetupAttachment(RootComponent);
}

void APhoneActor::BeginPlay()
{
	Super::BeginPlay();
}