#include "AShopTransactionBay.h"
#include "Engine/DataTable.h"
#include "Kismet/GameplayStatics.h"

AShopTransactionBay::AShopTransactionBay()
{
	PrimaryActorTick.bCanEverTick = true;

	ScanZone = CreateDefaultSubobject<UBoxComponent>(TEXT("ScanZone"));
	RootComponent = ScanZone;
	ScanZone->SetCollisionProfileName(TEXT("Trigger"));
}

void AShopTransactionBay::BeginPlay()
{
	Super::BeginPlay();

	ScanZone->OnComponentBeginOverlap.AddDynamic(this, &AShopTransactionBay::OnComponentBeginOverlap);
	ScanZone->OnComponentEndOverlap.AddDynamic(this, &AShopTransactionBay::OnComponentEndOverlap);

	TArray<AActor*> InitiallyOverlappingActors;
	ScanZone->GetOverlappingActors(InitiallyOverlappingActors);

	for (AActor* Actor : InitiallyOverlappingActors)
	{
		OnComponentBeginOverlap(nullptr, Actor, nullptr, 0, false, FHitResult());
	}
}

void AShopTransactionBay::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	APlayerCameraManager* CamManager = UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0);
	if (CamManager)
	{
		FVector CamLoc = CamManager->GetCameraLocation();

		for (auto& Elem : ActivePriceTags)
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

void AShopTransactionBay::OnComponentBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this && !TrackedItems.Contains(OtherActor))
	{
		bool bIsValidForBay = false;

		if (BayType == EBayType::BuyMode && !OtherActor->Tags.Contains(TEXT("Purchased")))
		{
			bIsValidForBay = true;
		}
		else if (BayType == EBayType::SellMode && OtherActor->Tags.Contains(TEXT("Purchased")))
		{
			bIsValidForBay = true;
		}

		if (bIsValidForBay)
		{
			float ActualPrice = GetItemPriceFromDatabase(OtherActor);
			if (ActualPrice > 0.0f)
			{
				TrackedItems.Add(OtherActor);

				TArray<UTextRenderComponent*> ExistingTags;
				OtherActor->GetComponents<UTextRenderComponent>(ExistingTags);
				for (UTextRenderComponent* ExistingTag : ExistingTags)
				{
					ExistingTag->SetVisibility(false);
				}

				UTextRenderComponent* PriceTag = NewObject<UTextRenderComponent>(OtherActor);
				if (PriceTag)
				{
					PriceTag->RegisterComponent();
					PriceTag->AttachToComponent(OtherActor->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
					PriceTag->SetRelativeLocation(FVector(0.0f, 0.0f, 30.0f));
					PriceTag->SetHorizontalAlignment(EHorizTextAligment::EHTA_Center);
					PriceTag->SetWorldScale3D(FVector(1.4f));

					if (BayType == EBayType::BuyMode)
					{
						PriceTag->SetTextRenderColor(FColor::Yellow);
						PriceTag->SetText(FText::FromString(FString::Printf(TEXT("£%.2f"), ActualPrice)));
					}
					else
					{
						PriceTag->SetTextRenderColor(FColor::Green);
						PriceTag->SetText(FText::FromString(FString::Printf(TEXT("+£%.2f"), ActualPrice)));
					}

					ActivePriceTags.Add(OtherActor, PriceTag);
				}

				RecalculateTotal();
			}
		}
	}
}

void AShopTransactionBay::OnComponentEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor && TrackedItems.Contains(OtherActor))
	{
		TrackedItems.Remove(OtherActor);

		if (ActivePriceTags.Contains(OtherActor))
		{
			if (UTextRenderComponent* Tag = ActivePriceTags[OtherActor])
			{
				Tag->DestroyComponent();
			}
			ActivePriceTags.Remove(OtherActor);
		}

		TArray<UTextRenderComponent*> ExistingTags;
		OtherActor->GetComponents<UTextRenderComponent>(ExistingTags);
		for (UTextRenderComponent* ExistingTag : ExistingTags)
		{
			ExistingTag->SetVisibility(true);
		}

		RecalculateTotal();
	}
}

void AShopTransactionBay::RecalculateTotal()
{
	PendingTotal = 0.0f;

	for (AActor* Item : TrackedItems)
	{
		if (Item)
		{
			PendingTotal += GetItemPriceFromDatabase(Item);
		}
	}

	OnReceiptUpdated(TrackedItems, PendingTotal);

	if (GEngine)
	{
		FString ModeStr = (BayType == EBayType::BuyMode) ? TEXT("BUY") : TEXT("SELL");
		GEngine->AddOnScreenDebugMessage(1, 5.f, FColor::Cyan, FString::Printf(TEXT("%s Bay Pending Total: £%.2f"), *ModeStr, PendingTotal));
	}
}

void AShopTransactionBay::ClearBayItems()
{
	TArray<AActor*> ItemsToDestroy = TrackedItems;

	for (auto& Elem : ActivePriceTags)
	{
		if (Elem.Value) Elem.Value->DestroyComponent();
	}
	ActivePriceTags.Empty();

	TrackedItems.Empty();
	PendingTotal = 0.0f;

	OnReceiptUpdated(TrackedItems, PendingTotal);

	for (AActor* Item : ItemsToDestroy)
	{
		if (Item && Item->IsValidLowLevel())
		{
			Item->Destroy();
		}
	}
}

void AShopTransactionBay::ReleaseBayItems()
{
	for (AActor* Item : TrackedItems)
	{
		if (Item)
		{
			Item->Tags.Add(FName("Purchased"));

			TArray<UTextRenderComponent*> TextComps;
			Item->GetComponents<UTextRenderComponent>(TextComps);
			for (UTextRenderComponent* Tag : TextComps)
			{
				if (Tag) Tag->DestroyComponent();
			}
		}
	}

	ActivePriceTags.Empty();
	TrackedItems.Empty();
	PendingTotal = 0.0f;

	OnReceiptUpdated(TrackedItems, PendingTotal);
}