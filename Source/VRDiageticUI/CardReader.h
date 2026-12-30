#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "AShopTransactionBay.h"
#include "CardReader.generated.h"

UCLASS()
class VRDIAGETICUI_API ACardReader : public AActor
{
	GENERATED_BODY()

public:
	ACardReader();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* ReaderMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBoxComponent* TapZone;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shop Link")
	AShopTransactionBay* LinkedBuyBay;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shop Link")
	AShopTransactionBay* LinkedSellBay;

	UPROPERTY(EditAnywhere, Category = "Audio")
	USoundBase* TransactionSound;

private:
	UFUNCTION()
	void OnTapZoneBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	bool bIsOnCooldown = false;
	void ResetCooldown();
	FTimerHandle CooldownTimerHandle;
};