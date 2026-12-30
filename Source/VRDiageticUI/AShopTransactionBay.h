#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "Components/TextRenderComponent.h"
#include "AShopTransactionBay.generated.h"

UENUM(BlueprintType)
enum class EBayType : uint8
{
	BuyMode     UMETA(DisplayName = "Buy Bay"),
	SellMode    UMETA(DisplayName = "Sell Bay")
};

UCLASS()
class VRDIAGETICUI_API AShopTransactionBay : public AActor
{
	GENERATED_BODY()

public:
	AShopTransactionBay();

	UFUNCTION(BlueprintPure, Category = "Shop")
	float GetPendingTotal() const { return PendingTotal; }

	UFUNCTION(BlueprintCallable, Category = "Shop")
	void ClearBayItems();

	UFUNCTION(BlueprintCallable, Category = "Shop")
	void ReleaseBayItems();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shop")
	EBayType BayType = EBayType::BuyMode;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBoxComponent* ScanZone;

	UFUNCTION(BlueprintImplementableEvent, Category = "Shop")
	float GetItemPriceFromDatabase(AActor* TargetItem);

	UFUNCTION(BlueprintImplementableEvent, Category = "Shop")
	void OnReceiptUpdated(const TArray<AActor*>& CurrentItems, float CurrentTotal);

private:
	UFUNCTION()
	void OnComponentBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnComponentEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	void RecalculateTotal();

	UPROPERTY()
	TArray<AActor*> TrackedItems;

	UPROPERTY()
	TMap<AActor*, UTextRenderComponent*> ActivePriceTags;

	float PendingTotal = 0.0f;
};