#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "BaseItem.generated.h"

UCLASS()
class VRDIAGETICUI_API ABaseItem : public AActor
{
	GENERATED_BODY()

public:
	ABaseItem();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* ItemMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shop")
	int32 ItemPrice;

	UPROPERTY(BlueprintReadWrite, Category = "Shop")
	bool bIsPurchased;

protected:
	virtual void BeginPlay() override;
};