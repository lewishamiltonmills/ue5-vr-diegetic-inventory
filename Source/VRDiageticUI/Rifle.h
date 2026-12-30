#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InputCoreTypes.h"
#include "Rifle.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class UHapticFeedbackEffect_Base;
class UInputMappingContext;
class UInputAction;
class APlayerController;

UCLASS()
class VRDIAGETICUI_API ARifle : public AActor
{
	GENERATED_BODY()

public:
	ARifle();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UStaticMeshComponent* MeshComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	USceneComponent* MuzzleLocation;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UActorComponent* GrabComponentSnap;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon Data")
	TSubclassOf<AActor> ProjectileClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon Data")
	UHapticFeedbackEffect_Base* RifleFireHapticEffect;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputMappingContext* IMC_Weapon_Left;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputMappingContext* IMC_Weapon_Right;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputAction* IA_Shoot_Left;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputAction* IA_Shoot_Right;

	UPROPERTY(BlueprintReadOnly, Category = "Identity")
	FName ItemRowID;

	UFUNCTION()
	void HandleGrabbed();

	UFUNCTION()
	void HandleDropped();

	void OnShootLeft();
	void OnShootRight();
	void ExecuteFireSequence(EControllerHand Hand);
	APlayerController* GetPlayerController() const;
	AActor* GetHoldingPawn() const;
	EControllerHand GetCurrentHand() const;
};