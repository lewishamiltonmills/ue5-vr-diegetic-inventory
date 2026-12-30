// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "ItemData.generated.h"

/**
 * Row format for the item database (DT_ItemDataBase).
 * The DataTable's row name is the item's identity (FName) used throughout the
 * inventory + holster systems. Extend / align these fields with your existing
 * DT_ItemDataBase columns as needed.
 */
USTRUCT(BlueprintType)
struct VRDIAGETICUI_API FItemData : public FTableRowBase
{
	GENERATED_BODY()

	/** Human-readable name shown in UI. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	FText DisplayName;

	/** Longer description for tooltips / diegetic UI. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	FText Description;

	/** Actor class spawned when this item is created in the world. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	TSoftClassPtr<AActor> ItemActorClass;

	/** Optional display mesh (e.g. for an inventory preview). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	TSoftObjectPtr<UStaticMesh> PreviewMesh;

	/** Optional icon for 2D UI. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	TSoftObjectPtr<UTexture2D> Icon;
};
