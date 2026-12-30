#include "PhoneScreenWidget.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Pawn.h"
#include "InventoryManagerComponent.h"

void UPhoneScreenWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (!Txt_Balance)
	{
		return;
	}

	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (!PlayerPawn)
	{
		return;
	}

	UActorComponent* FoundComp = PlayerPawn->GetComponentByClass(UInventoryManagerComponent::StaticClass());
	UInventoryManagerComponent* InventoryComp = Cast<UInventoryManagerComponent>(FoundComp);

	if (InventoryComp)
	{
		FText BalanceText = FText::Format(FText::FromString(TEXT("£{0}")), FText::AsNumber(InventoryComp->Balance));
		Txt_Balance->SetText(BalanceText);
	}
}