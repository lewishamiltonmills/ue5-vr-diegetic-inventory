// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "ItemIdentityInterface.generated.h"

/**
 * Implemented by any actor that represents a pickupable item.
 * C++ port of the BPI_ItemIdentity Blueprint interface.
 */
UINTERFACE(MinimalAPI, Blueprintable)
class UItemIdentityInterface : public UInterface
{
	GENERATED_BODY()
};

class VRDIAGETICUI_API IItemIdentityInterface
{
	GENERATED_BODY()

public:
	/**
	 * Returns the DataTable row id (e.g. from DT_ItemDataBase) that identifies this item.
	 * Implement in C++ via GetItemIdentity_Implementation, or override the event in a Blueprint.
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Item")
	FName GetItemIdentity();
};
