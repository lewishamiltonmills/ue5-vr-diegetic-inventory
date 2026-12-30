#include "XRPawnBase.h"
#include "PhoneActor.h"
#include "MotionControllerComponent.h"
#include "Components/BoxComponent.h"
#include "Components/PrimitiveComponent.h"

AXRPawnBase::AXRPawnBase()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AXRPawnBase::BeginPlay()
{
	Super::BeginPlay();

	TArray<UBoxComponent*> BoxComponents;
	GetComponents<UBoxComponent>(BoxComponents);

	UE_LOG(LogTemp, Warning, TEXT("=== PHONE SPAWN DEBUG ==="));
	UE_LOG(LogTemp, Log, TEXT("Pawn found %d total Box Components in hierarchy."), BoxComponents.Num());

	for (UBoxComponent* Box : BoxComponents)
	{
		if (Box)
		{
			UE_LOG(LogTemp, Log, TEXT("Checking Box Component named: %s"), *Box->GetName());

			if (Box->GetName().Contains(TEXT("PhonePocket")))
			{
				PhonePocketBox = Box;
				UE_LOG(LogTemp, Log, TEXT("SUCCESS: Found and matched PhonePocketBox!"));
				break;
			}
		}
	}

	TArray<UMotionControllerComponent*> MotionControllers;
	GetComponents<UMotionControllerComponent>(MotionControllers);
	for (UMotionControllerComponent* MC : MotionControllers)
	{
		if (MC->MotionSource == FName("Left"))
		{
			LeftController = MC;
		}
		else if (MC->MotionSource == FName("Right"))
		{
			RightController = MC;
		}
	}

	if (!PhoneClassToSpawn)
	{
		UE_LOG(LogTemp, Error, TEXT("CRITICAL ERROR: PhoneClassToSpawn is NULL! Check Class Defaults dropdown."));
	}
	if (!PhonePocketBox)
	{
		UE_LOG(LogTemp, Error, TEXT("CRITICAL ERROR: PhonePocketBox is NULL! Code never matched your box name."));
	}

	if (PhoneClassToSpawn && PhonePocketBox)
	{
		UE_LOG(LogTemp, Log, TEXT("Attempting World->SpawnActor for the phone class..."));

		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.Instigator = GetInstigator();
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		AActor* SpawnedPhone = GetWorld()->SpawnActor<AActor>(PhoneClassToSpawn, PhonePocketBox->GetComponentLocation(), PhonePocketBox->GetComponentRotation(), SpawnParams);
		if (SpawnedPhone)
		{
			UE_LOG(LogTemp, Log, TEXT("SUCCESS: Phone Actor instantiated in the world."));

			USceneComponent* PhoneRoot = SpawnedPhone->GetRootComponent();
			if (PhoneRoot)
			{
				ForceHolsterPhone(PhoneRoot);
				UE_LOG(LogTemp, Log, TEXT("SUCCESS: Phone attached to the physical pocket component!"));
			}
			else
			{
				UE_LOG(LogTemp, Error, TEXT("ERROR: Spawned Phone has no Root Component!"));
			}
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("ERROR: World->SpawnActor failed and returned NULL."));
		}
	}
	UE_LOG(LogTemp, Warning, TEXT("========================="));
}

void AXRPawnBase::HandleGrabPressed(bool bLeftHand)
{
	if (IsHoldingItem(bLeftHand))
	{
		return;
	}

	USceneComponent* PhoneComp = FindPhoneInPocket(bLeftHand);
	if (PhoneComp)
	{
		if (TryGrabComponent(PhoneComp, bLeftHand))
		{
			SetHeldComponent(bLeftHand, PhoneComp);
			bPocketGrabbed = true;
			HolsteredPhoneComp = nullptr;
			return;
		}
	}

	USceneComponent* HolsteredComp = FindHolsteredComponent(bLeftHand);
	if (HolsteredComp)
	{
		AActor* ItemOwner = HolsteredComp->GetOwner();
		if (ItemOwner && ItemOwner->IsA(APhoneActor::StaticClass()))
		{
			return;
		}

		if (TryGrabComponent(HolsteredComp, bLeftHand))
		{
			SetHeldComponent(bLeftHand, HolsteredComp);
			bPocketGrabbed = true;
			return;
		}
	}

	USceneComponent* WorldComp = FindGrabComponentNearController(bLeftHand);
	if (WorldComp)
	{
		if (TryGrabComponent(WorldComp, bLeftHand))
		{
			SetHeldComponent(bLeftHand, WorldComp);
			bPocketGrabbed = false;
		}
	}
}

void AXRPawnBase::HandleGrabReleased(bool bLeftHand)
{
	USceneComponent* Held = GetHeldComponent(bLeftHand);
	bDidHolster = false;

	if (Held)
	{
		bool bOverHolster = IsHandOverHolster(bLeftHand);
		bool bOverPhonePocket = IsHandOverPhonePocket(bLeftHand);
		AActor* ItemOwner = Held->GetOwner();
		bool bIsPhone = ItemOwner && ItemOwner->IsA(APhoneActor::StaticClass());

		TryReleaseComponent(Held, bLeftHand);

		if (bIsPhone)
		{
			if (bOverPhonePocket)
			{
				if (HolsterPhoneComponent(Held))
				{
					bDidHolster = true;
				}
			}

			if (!bDidHolster)
			{
				ForceHolsterPhone(Held);
				bDidHolster = true;
			}
		}
		else
		{
			if (bOverHolster)
			{
				if (HolsterComponent(Held, bLeftHand))
				{
					bDidHolster = true;
				}
			}
		}

		if (!bDidHolster)
		{
			AActor* ItemOwnerRef = Held->GetOwner();
			if (ItemOwnerRef)
			{
				UPrimitiveComponent* ItemMesh = Cast<UPrimitiveComponent>(ItemOwnerRef->GetComponentByClass(UPrimitiveComponent::StaticClass()));
				if (ItemMesh)
				{
					ItemMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
				}
			}
		}
	}

	SetHeldComponent(bLeftHand, nullptr);
}

USceneComponent* AXRPawnBase::GetHeldComponent(bool bLeftHand) const
{
	return bLeftHand ? HeldComponentLeft : HeldComponentRight;
}

bool AXRPawnBase::IsHoldingItem(bool bLeftHand) const
{
	return GetHeldComponent(bLeftHand) != nullptr;
}

void AXRPawnBase::SetHeldComponent(bool bLeftHand, USceneComponent* Component)
{
	if (bLeftHand)
	{
		HeldComponentLeft = Component;
	}
	else
	{
		HeldComponentRight = Component;
	}
}

bool AXRPawnBase::HolsterComponent_Implementation(USceneComponent* GrabComponent, bool bLeftHand)
{
	if (!GrabComponent)
	{
		return false;
	}

	AActor* ItemActor = GrabComponent->GetOwner();
	if (!ItemActor)
	{
		return false;
	}

	if (!ItemActor->Tags.Contains(TEXT("Purchased")))
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Orange, TEXT("CANNOT POCKET: You must purchase this item first!"));
		}
		return false;
	}

	UMotionControllerComponent* TargetController = bLeftHand ? LeftController : RightController;
	FVector TrackingLocation = TargetController ? TargetController->GetComponentLocation() : GrabComponent->GetComponentLocation();

	USceneComponent* BestSlot = nullptr;
	float BestDistance = 15.0f;

	TArray<USceneComponent*> AllSceneComponents;
	GetComponents<USceneComponent>(AllSceneComponents);

	for (USceneComponent* Comp : AllSceneComponents)
	{
		if (Comp && Comp->GetName().Contains(TEXT("Slot_")))
		{
			float CurrentDistance = FVector::Dist(TrackingLocation, Comp->GetComponentLocation());
			if (CurrentDistance < BestDistance)
			{
				BestDistance = CurrentDistance;
				BestSlot = Comp;
			}
		}
	}

	if (BestSlot)
	{
		UPrimitiveComponent* ItemMesh = Cast<UPrimitiveComponent>(ItemActor->GetRootComponent());
		if (ItemMesh)
		{
			ItemMesh->SetSimulatePhysics(false);
			ItemMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		}

		ItemActor->AttachToComponent(BestSlot, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
		return true;
	}

	return false;
}

bool AXRPawnBase::IsHandOverPhonePocket(bool bLeftHand)
{
	UMotionControllerComponent* TargetController = bLeftHand ? LeftController : RightController;
	if (!TargetController || !PhonePocketBox)
	{
		return false;
	}

	float Distance = FVector::Dist(TargetController->GetComponentLocation(), PhonePocketBox->GetComponentLocation());
	return Distance <= 12.0f;
}

bool AXRPawnBase::HolsterPhoneComponent(USceneComponent* GrabComponent)
{
	if (!GrabComponent || !PhonePocketBox)
	{
		return false;
	}
	AActor* ComponentOwner = GrabComponent->GetOwner();
	if (!ComponentOwner)
	{
		return false;
	}
	ComponentOwner->AttachToComponent(PhonePocketBox, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
	HolsteredPhoneComp = GrabComponent;
	return true;
}

void AXRPawnBase::ForceHolsterPhone(USceneComponent* GrabComponent)
{
	if (!GrabComponent || !PhonePocketBox)
	{
		return;
	}
	AActor* ComponentOwner = GrabComponent->GetOwner();
	if (!ComponentOwner)
	{
		return;
	}
	ComponentOwner->AttachToComponent(PhonePocketBox, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
	HolsteredPhoneComp = GrabComponent;
}

USceneComponent* AXRPawnBase::FindPhoneInPocket(bool bLeftHand)
{
	if (IsHandOverPhonePocket(bLeftHand) && HolsteredPhoneComp)
	{
		return HolsteredPhoneComp;
	}
	return nullptr;
}

void AXRPawnBase::AddFunds(float Amount)
{
	if (Amount > 0.0f)
	{
		PlayerBalance += Amount;

		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(TEXT("Funds Added! New Balance: £%.2f"), PlayerBalance));
		}
	}
}

bool AXRPawnBase::SpendFunds(float Amount)
{
	if (Amount <= 0.0f)
	{
		return false;
	}

	if (PlayerBalance >= Amount)
	{
		PlayerBalance -= Amount;

		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, FString::Printf(TEXT("Funds Spent! New Balance: £%.2f"), PlayerBalance));
		}
		return true;
	}

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Orange, TEXT("Transaction Declined: Insufficient Funds!"));
	}
	return false;
}