// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventoryManagerComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInventoryChanged, const TArray<FName>&, InventoryItems);


UCLASS(ClassGroup=(Inventory), meta=(BlueprintSpawnableComponent))
class VRDIAGETICUI_API UInventoryManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInventoryManagerComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	TArray<FName> InventoryArray;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Economy")
	int32 Balance;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void AddItemByID(FName ItemID);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool RemoveItemByID(FName ItemID);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Inventory")
	bool HasItem(FName ItemID) const;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Inventory")
	int32 GetItemCount() const;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void ClearInventory();

	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FOnInventoryChanged OnInventoryChanged;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool CanPocketActor(const AActor* TargetActor) const;
};
