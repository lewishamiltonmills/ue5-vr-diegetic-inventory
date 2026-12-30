#include "Rifle.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "InputAction.h"
#include "Haptics/HapticFeedbackEffect_Base.h"
#include "UObject/UnrealType.h"

ARifle::ARifle()
{
	PrimaryActorTick.bCanEverTick = false;

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	RootComponent = MeshComp;

	MuzzleLocation = CreateDefaultSubobject<USceneComponent>(TEXT("MuzzleLocation"));
	MuzzleLocation->SetupAttachment(MeshComp);

	ItemRowID = FName(TEXT("Rifle"));
}

void ARifle::BeginPlay()
{
	Super::BeginPlay();

	TArray<UActorComponent*> Components;
	GetComponents(Components);
	for (UActorComponent* Comp : Components)
	{
		if (Comp && Comp->FindFunction(TEXT("GetHeldByHand")))
		{
			GrabComponentSnap = Comp;
			break;
		}
	}

	if (GrabComponentSnap)
	{
		auto BindDelegateSafely = [this](UActorComponent* TargetComp, FName PropertyName, FName FunctionToBind)
			{
				if (!TargetComp) return;

				if (FProperty* Prop = TargetComp->GetClass()->FindPropertyByName(PropertyName))
				{
					FScriptDelegate Delegate;
					Delegate.BindUFunction(this, FunctionToBind);

					if (FMulticastInlineDelegateProperty* InlineProp = CastField<FMulticastInlineDelegateProperty>(Prop))
					{
						if (FMulticastScriptDelegate* ScriptDelegate = InlineProp->GetPropertyValuePtr_InContainer(TargetComp))
						{
							ScriptDelegate->AddUnique(Delegate);
						}
					}
					else if (FMulticastSparseDelegateProperty* SparseProp = CastField<FMulticastSparseDelegateProperty>(Prop))
					{
						SparseProp->AddDelegate(Delegate, TargetComp, SparseProp->ContainerPtrToValuePtr<void>(TargetComp));
					}
				}
			};

		BindDelegateSafely(GrabComponentSnap, TEXT("OnGrabbed"), GET_FUNCTION_NAME_CHECKED(ARifle, HandleGrabbed));
		BindDelegateSafely(GrabComponentSnap, TEXT("OnDropped"), GET_FUNCTION_NAME_CHECKED(ARifle, HandleDropped));
	}
}

void ARifle::HandleGrabbed()
{
	APlayerController* PC = GetPlayerController();
	if (!PC) return;

	EnableInput(PC);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		EnhancedInputComponent->BindAction(IA_Shoot_Left, ETriggerEvent::Started, this, &ARifle::OnShootLeft);
		EnhancedInputComponent->BindAction(IA_Shoot_Right, ETriggerEvent::Started, this, &ARifle::OnShootRight);
	}

	EControllerHand CurrentHand = GetCurrentHand();
	bool bIsRightHand = (CurrentHand == EControllerHand::Right);

	AActor* PawnRef = GetHoldingPawn();
	if (PawnRef)
	{
		struct FHideUnhideHandParams
		{
			bool bHide;
			bool bRightHand;
		};
		FHideUnhideHandParams Params;
		Params.bHide = true;
		Params.bRightHand = bIsRightHand;

		UFunction* Func = PawnRef->FindFunction(TEXT("HideUnhideHand"));
		if (Func)
		{
			PawnRef->ProcessEvent(Func, &Params);
		}
	}

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
	{
		UInputMappingContext* SelectedIMC = bIsRightHand ? IMC_Weapon_Right : IMC_Weapon_Left;
		if (SelectedIMC)
		{
			Subsystem->AddMappingContext(SelectedIMC, 1);
		}
	}
}

void ARifle::HandleDropped()
{
	APlayerController* PC = GetPlayerController();
	if (!PC) return;

	EControllerHand CurrentHand = GetCurrentHand();
	bool bIsRightHand = (CurrentHand == EControllerHand::Right);

	AActor* PawnRef = GetHoldingPawn();
	if (PawnRef)
	{
		struct FHideUnhideHandParams
		{
			bool bHide;
			bool bRightHand;
		};
		FHideUnhideHandParams Params;
		Params.bHide = false;
		Params.bRightHand = bIsRightHand;

		UFunction* Func = PawnRef->FindFunction(TEXT("HideUnhideHand"));
		if (Func)
		{
			PawnRef->ProcessEvent(Func, &Params);
		}
	}

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
	{
		UInputMappingContext* SelectedIMC = bIsRightHand ? IMC_Weapon_Right : IMC_Weapon_Left;
		if (SelectedIMC)
		{
			Subsystem->RemoveMappingContext(SelectedIMC);
		}
	}

	DisableInput(PC);
}

void ARifle::OnShootLeft()
{
	if (GetCurrentHand() == EControllerHand::Left)
	{
		ExecuteFireSequence(EControllerHand::Left);
	}
}

void ARifle::OnShootRight()
{
	if (GetCurrentHand() == EControllerHand::Right)
	{
		ExecuteFireSequence(EControllerHand::Right);
	}
}

void ARifle::ExecuteFireSequence(EControllerHand Hand)
{
	if (!ProjectileClass || !MuzzleLocation) return;

	FVector Location = MuzzleLocation->GetComponentLocation();
	FRotator Rotation = MuzzleLocation->GetComponentRotation();
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.Instigator = Cast<APawn>(GetHoldingPawn());
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::Undefined;

	GetWorld()->SpawnActor<AActor>(ProjectileClass, Location, Rotation, SpawnParams);

	if (APlayerController* PC = GetPlayerController())
	{
		PC->PlayHapticEffect(RifleFireHapticEffect, Hand, 1.0f, false);
	}
}

APlayerController* ARifle::GetPlayerController() const
{
	return UGameplayStatics::GetPlayerController(GetWorld(), 0);
}

EControllerHand ARifle::GetCurrentHand() const
{
	if (!GrabComponentSnap) return EControllerHand::Left;

	EControllerHand HandResult = EControllerHand::Left;
	UFunction* Func = GrabComponentSnap->FindFunction(TEXT("GetHeldByHand"));
	if (Func)
	{
		GrabComponentSnap->ProcessEvent(Func, &HandResult);
	}
	return HandResult;
}

AActor* ARifle::GetHoldingPawn() const
{
	if (!GrabComponentSnap) return nullptr;

	UActorComponent* MotionControllerComponent = nullptr;
	UFunction* Func = GrabComponentSnap->FindFunction(TEXT("GetMotionControllerRef"));
	if (Func)
	{
		GrabComponentSnap->ProcessEvent(Func, &MotionControllerComponent);
	}

	if (MotionControllerComponent)
	{
		return MotionControllerComponent->GetOwner();
	}
	return nullptr;
}