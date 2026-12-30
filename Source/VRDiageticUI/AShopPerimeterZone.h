#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "Components/TextRenderComponent.h"
#include "AShopPerimeterZone.generated.h"

UCLASS()
class VRDIAGETICUI_API AShopPerimeterZone : public AActor
{
	GENERATED_BODY()

public:
	AShopPerimeterZone();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBoxComponent* PerimeterBounds;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Security")
	AActor* ReturnTargetActor;

	UFUNCTION(BlueprintImplementableEvent, Category = "Shop")
	float GetPriceForPerimeterItem(AActor* TargetItem);

	void CheckInitialOverlap();

private:
	UFUNCTION()
	void OnPerimeterBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnPerimeterEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UPROPERTY()
	TArray<AActor*> ShopStock;

	UPROPERTY()
	TMap<AActor*, UTextRenderComponent*> PerimeterPriceTags;
};