#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Components/SceneComponent.h"
#include "Components/BoxComponent.h"
#include "XRPawnBase.generated.h"

class UInventoryManagerComponent;
class UMotionControllerComponent;

UCLASS(Abstract)
class VRDIAGETICUI_API AXRPawnBase : public APawn
{
	GENERATED_BODY()

public:
	AXRPawnBase();

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Inventory")
	TObjectPtr<UInventoryManagerComponent> InventoryManager;

	UPROPERTY(BlueprintReadWrite, Category = "Grab")
	USceneComponent* HeldComponentLeft;

	UPROPERTY(BlueprintReadWrite, Category = "Grab")
	USceneComponent* HeldComponentRight;

	UPROPERTY(BlueprintReadWrite, Category = "Holster")
	bool bPocketGrabbed = false;

	UPROPERTY(BlueprintReadWrite, Category = "Holster")
	bool bDidHolster = false;

	UPROPERTY(BlueprintReadWrite, Category = "Holster")
	UBoxComponent* PhonePocketBox;

	UPROPERTY(BlueprintReadWrite, Category = "Holster")
	USceneComponent* HolsteredPhoneComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Holster")
	TSubclassOf<AActor> PhoneClassToSpawn;

	UFUNCTION(BlueprintCallable, Category = "Grab")
	void HandleGrabPressed(bool bLeftHand);

	UFUNCTION(BlueprintCallable, Category = "Grab")
	void HandleGrabReleased(bool bLeftHand);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Grab")
	USceneComponent* GetHeldComponent(bool bLeftHand) const;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Grab")
	bool IsHoldingItem(bool bLeftHand) const;

	UFUNCTION(BlueprintPure, Category = "Economy")
	float GetPlayerBalance() const { return PlayerBalance; }

	UFUNCTION(Exec, BlueprintCallable, Category = "Economy")
	void AddFunds(float Amount);

	UFUNCTION(Exec, BlueprintCallable, Category = "Economy")
	bool SpendFunds(float Amount);

protected:
	virtual void BeginPlay() override;

	void SetHeldComponent(bool bLeftHand, USceneComponent* Component);

	UFUNCTION(BlueprintImplementableEvent, Category = "Grab|Hooks")
	USceneComponent* FindGrabComponentNearController(bool bLeftHand);

	UFUNCTION(BlueprintImplementableEvent, Category = "Grab|Hooks")
	bool TryGrabComponent(USceneComponent* GrabComponent, bool bLeftHand);

	UFUNCTION(BlueprintImplementableEvent, Category = "Grab|Hooks")
	bool TryReleaseComponent(USceneComponent* GrabComponent, bool bLeftHand);

	UFUNCTION(BlueprintImplementableEvent, Category = "Holster|Hooks")
	USceneComponent* FindHolsteredComponent(bool bLeftHand);

	UFUNCTION(BlueprintImplementableEvent, Category = "Holster|Hooks")
	bool IsHandOverHolster(bool bLeftHand);

	UFUNCTION(BlueprintNativeEvent, Category = "Holster|Hooks")
	bool HolsterComponent(USceneComponent* GrabComponent, bool bLeftHand);

	UFUNCTION(BlueprintImplementableEvent, Category = "Holster|Hooks")
	FName GetItemIDForComponent(USceneComponent* GrabComponent);

	USceneComponent* FindPhoneInPocket(bool bLeftHand);
	bool IsHandOverPhonePocket(bool bLeftHand);
	bool HolsterPhoneComponent(USceneComponent* GrabComponent);
	void ForceHolsterPhone(USceneComponent* GrabComponent);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Economy")
	float PlayerBalance = 500.0f;

private:
	UPROPERTY()
	UMotionControllerComponent* LeftController;

	UPROPERTY()
	UMotionControllerComponent* RightController;
};