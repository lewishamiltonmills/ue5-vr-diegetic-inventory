#include "CardReader.h"
#include "Kismet/GameplayStatics.h"
#include "XRPawnBase.h"

ACardReader::ACardReader()
{
	PrimaryActorTick.bCanEverTick = false;

	ReaderMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ReaderMesh"));
	RootComponent = ReaderMesh;

	TapZone = CreateDefaultSubobject<UBoxComponent>(TEXT("TapZone"));
	TapZone->SetupAttachment(RootComponent);
	TapZone->SetCollisionProfileName(TEXT("Trigger"));
}

void ACardReader::BeginPlay()
{
	Super::BeginPlay();
	TapZone->OnComponentBeginOverlap.AddDynamic(this, &ACardReader::OnTapZoneBeginOverlap);
}

void ACardReader::OnTapZoneBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bIsOnCooldown || !OtherActor) return;

	// STRICT FILTER: Only execute if the actor's class type explicitly contains "Phone"
	if (OtherActor->GetClass()->GetName().Contains(TEXT("Phone")))
	{
		AXRPawnBase* PlayerPawn = Cast<AXRPawnBase>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
		if (!PlayerPawn) return;

		bool bTransactionMade = false;

		if (LinkedSellBay && LinkedSellBay->GetPendingTotal() > 0.0f)
		{
			PlayerPawn->AddFunds(LinkedSellBay->GetPendingTotal());
			LinkedSellBay->ClearBayItems();
			bTransactionMade = true;
		}

		if (LinkedBuyBay && LinkedBuyBay->GetPendingTotal() > 0.0f)
		{
			float Cost = LinkedBuyBay->GetPendingTotal();
			if (PlayerPawn->SpendFunds(Cost))
			{
				LinkedBuyBay->ReleaseBayItems();
				bTransactionMade = true;
			}
		}

		if (bTransactionMade)
		{
			bIsOnCooldown = true;
			GetWorldTimerManager().SetTimer(CooldownTimerHandle, this, &ACardReader::ResetCooldown, 1.5f, false);

			if (TransactionSound)
			{
				UGameplayStatics::PlaySoundAtLocation(GetWorld(), TransactionSound, GetActorLocation());
			}
		}
	}
}

void ACardReader::ResetCooldown()
{
	bIsOnCooldown = false;
}