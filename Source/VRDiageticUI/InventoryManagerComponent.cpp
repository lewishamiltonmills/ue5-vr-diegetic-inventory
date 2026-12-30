// Fill out your copyright notice in the Description page of Project Settings.

#include "InventoryManagerComponent.h"

UInventoryManagerComponent::UInventoryManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	Balance = 500;
}

void UInventoryManagerComponent::AddItemByID(FName ItemID)
{
	if (ItemID.IsNone())
	{
		return;
	}

	InventoryArray.Add(ItemID);
	OnInventoryChanged.Broadcast(InventoryArray);
}

bool UInventoryManagerComponent::RemoveItemByID(FName ItemID)
{
	const int32 Index = InventoryArray.Find(ItemID);
	if (Index == INDEX_NONE)
	{
		return false;
	}

	InventoryArray.RemoveAt(Index);
	OnInventoryChanged.Broadcast(InventoryArray);
	return true;
}

bool UInventoryManagerComponent::HasItem(FName ItemID) const
{
	return InventoryArray.Contains(ItemID);
}

int32 UInventoryManagerComponent::GetItemCount() const
{
	return InventoryArray.Num();
}

void UInventoryManagerComponent::ClearInventory()
{
	if (InventoryArray.Num() == 0)
	{
		return;
	}

	InventoryArray.Reset();
	OnInventoryChanged.Broadcast(InventoryArray);
}

bool UInventoryManagerComponent::CanPocketActor(const AActor* TargetActor) const
{
	if (!TargetActor)
	{
		return false;
	}

	if (!TargetActor->Tags.Contains(TEXT("Purchased")))
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Orange, TEXT("CANNOT POCKET: You must purchase this item first!"));
		}
		return false;
	}

	return true;
}
