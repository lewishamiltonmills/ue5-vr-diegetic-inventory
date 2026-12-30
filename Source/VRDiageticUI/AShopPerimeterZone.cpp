#include "AShopPerimeterZone.h"
#include "Kismet/GameplayStatics.h"
#include "XRPawnBase.h"

AShopPerimeterZone::AShopPerimeterZone()
{
	PrimaryActorTick.bCanEverTick = true;

	PerimeterBounds = CreateDefaultSubobject<UBoxComponent>(TEXT("PerimeterBounds"));
	RootComponent = PerimeterBounds;
	PerimeterBounds->SetCollisionProfileName(TEXT("Trigger"));

	ReturnTargetActor = nullptr;
}

void AShopPerimeterZone::BeginPlay()
{
	Super::BeginPlay();

	PerimeterBounds->OnComponentBeginOverlap.AddDynamic(this, &AShopPerimeterZone::OnPerimeterBeginOverlap);
	PerimeterBounds->OnComponentEndOverlap.AddDynamic(this, &AShopPerimeterZone::OnPerimeterEndOverlap);

	FTimerHandle SetupTimerHandle;
	GetWorldTimerManager().SetTimer(SetupTimerHandle, this, &AShopPerimeterZone::CheckInitialOverlap, 0.1f, false);
}

void AShopPerimeterZone::CheckInitialOverlap()
{
	TArray<AActor*> InitialOverlappingActors;
	PerimeterBounds->GetOverlappingActors(InitialOverlappingActors);

	for (AActor* Actor : InitialOverlappingActors)
	{
		OnPerimeterBeginOverlap(nullptr, Actor, nullptr, 0, false, FHitResult());
	}
}

void AShopPerimeterZone::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	APlayerCameraManager* CamManager = UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0);
	if (CamManager)
	{
		FVector CamLoc = CamManager->GetCameraLocation();

		for (auto& Elem : PerimeterPriceTags)
		{
			if (Elem.Value && Elem.Value->IsVisible())
			{
				FVector TagLoc = Elem.Value->GetComponentLocation();
				FRotator LookRot = (CamLoc - TagLoc).Rotation();
				Elem.Value->SetWorldRotation(FRotator(0.0f, LookRot.Yaw, 0.0f));
			}
		}
	}
}

void AShopPerimeterZone::OnPerimeterBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || OtherActor == this || OtherActor->Tags.Contains(TEXT("Purchased"))) return;

	float ItemPrice = GetPriceForPerimeterItem(OtherActor);
	if (ItemPrice > 0.0f)
	{
		if (!ShopStock.Contains(OtherActor))
		{
			ShopStock.Add(OtherActor);
		}

		if (!PerimeterPriceTags.Contains(OtherActor))
		{
			UTextRenderComponent* PersistentTag = NewObject<UTextRenderComponent>(OtherActor);
			if (PersistentTag)
			{
				PersistentTag->RegisterComponent();
				PersistentTag->AttachToComponent(OtherActor->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
				PersistentTag->SetRelativeLocation(FVector(0.0f, 0.0f, 25.0f));
				PersistentTag->SetHorizontalAlignment(EHorizTextAligment::EHTA_Center);
				PersistentTag->SetWorldScale3D(FVector(1.2f));
				PersistentTag->SetTextRenderColor(FColor::Orange);
				PersistentTag->SetText(FText::FromString(FString::Printf(TEXT("£%.2f"), ItemPrice)));

				PerimeterPriceTags.Add(OtherActor, PersistentTag);
			}
		}
	}
}

void AShopPerimeterZone::OnPerimeterEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor && PerimeterPriceTags.Contains(OtherActor))
	{
		if (UTextRenderComponent* Tag = PerimeterPriceTags[OtherActor])
		{
			Tag->DestroyComponent();
		}
		PerimeterPriceTags.Remove(OtherActor);
	}

	if (OtherActor && ShopStock.Contains(OtherActor) && !OtherActor->Tags.Contains(TEXT("Purchased")))
	{
		AXRPawnBase* PlayerPawn = Cast<AXRPawnBase>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
		if (PlayerPawn)
		{
			if (PlayerPawn->GetHeldComponent(true) && PlayerPawn->GetHeldComponent(true)->GetOwner() == OtherActor)
			{
				PlayerPawn->HandleGrabReleased(true);
			}
			if (PlayerPawn->GetHeldComponent(false) && PlayerPawn->GetHeldComponent(false)->GetOwner() == OtherActor)
			{
				PlayerPawn->HandleGrabReleased(false);
			}
		}

		if (ReturnTargetActor)
		{
			OtherActor->SetActorLocation(ReturnTargetActor->GetActorLocation());

			UPrimitiveComponent* PhysComp = Cast<UPrimitiveComponent>(OtherActor->GetRootComponent());
			if (PhysComp)
			{
				PhysComp->SetPhysicsLinearVelocity(FVector::ZeroVector);
				PhysComp->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
			}

			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("SECURITY LOCKDOWN: Unpurchased item returned to shop shelf!"));
			}
		}
	}
}