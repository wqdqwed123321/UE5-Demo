#include "Actor/LootManager.h"

#include "Actor/LootSpawnPoint.h"
#include "Actor/PickupItem.h"
#include "Engine/DataTable.h"
#include "EngineUtils.h"
#include "Object/BackpackItemDefinition.h"
#include "Object/BackpackItemFragment_Ammo.h"
#include "Object/BackpackItemFragment_Weapon.h"

ALootManager::ALootManager()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;
	bReplicates = false;
	SetActorHiddenInGame(true);
}

void ALootManager::BeginPlay()
{
	Super::BeginPlay();

	if (!HasAuthority()) return;

	SpawnLoot();
}

void ALootManager::SpawnLoot()
{
	if (!DT_LootTable)
	{
		return;
	}

	for (TActorIterator<ALootSpawnPoint> It(GetWorld()); It; ++It)
	{
		if (*It) PendingPoints.Add(*It);
	}

	if (PendingPoints.Num() > 0)
	{
		SetActorTickEnabled(true);
	}
}

void ALootManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!HasAuthority())
	{
		SetActorTickEnabled(false);
		return;
	}

	const double StartSeconds = FPlatformTime::Seconds();
	const int32 End = FMath::Min(SpawnCursor + SpawnsPerTick, PendingPoints.Num());
	for (; SpawnCursor < End; ++SpawnCursor)
	{
		if ((FPlatformTime::Seconds() - StartSeconds) * 1000.0 > SpawnTimeBudgetMs) break;

		ALootSpawnPoint* Point = PendingPoints[SpawnCursor];
		if (!Point) continue;

		if (FMath::FRand() > Point->GetSpawnChance()) { ++SkippedByChance; continue; }

		const FLootTableRow* Row = RollLootRow(Point->GetCategoryFilter(), Point->GetGoodLootBias());
		if (!Row || !Row->ItemDefinition) { ++BadRowCount; continue; }

		const int32 Quantity = FMath::RandRange(Row->MinQuantity, FMath::Max(Row->MinQuantity, Row->MaxQuantity));

		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		if (APickupItem* Pickup = GetWorld()->SpawnActor<APickupItem>(APickupItem::StaticClass(), Point->GetActorLocation(), Point->GetActorRotation(), SpawnParams))
		{
			Pickup->InitItemData(Row->ItemDefinition, Quantity);
			++SpawnedCount;

			if (Row->Category == EItemType::Weapon && FMath::FRand() <= WeaponAmmoChance)
			{
				SpawnMatchingAmmo(Row->ItemDefinition, Point->GetActorLocation());
			}
		}
	}

	if (SpawnCursor >= PendingPoints.Num())
	{
		UE_LOG(LogTemp, Warning, TEXT("PUBGLoot: spawn done netmode=%d spawned=%d skippedByChance=%d badRow=%d points=%d"),
			static_cast<int32>(GetNetMode()), SpawnedCount, SkippedByChance, BadRowCount, PendingPoints.Num());
		PendingPoints.Empty();
		SetActorTickEnabled(false);
	}
}

void ALootManager::SpawnMatchingAmmo(TSubclassOf<UBackpackItemDefinition> WeaponDefinition, const FVector& NearLocation)
{
	UBackpackItemFragment_Weapon* WeaponFragment = Cast<UBackpackItemFragment_Weapon>(
		UBackpackItemDefinition::FindBackpackItemFragmentByClass(WeaponDefinition, UBackpackItemFragment_Weapon::StaticClass()));
	if (!WeaponFragment) return;

	TArray<const FLootTableRow*> AmmoRows;
	for (const TPair<FName, uint8*>& Pair : DT_LootTable->GetRowMap())
	{
		const FLootTableRow* Row = reinterpret_cast<const FLootTableRow*>(Pair.Value);
		if (!Row || Row->Category != EItemType::Ammo || !Row->ItemDefinition) continue;

		UBackpackItemFragment_Ammo* AmmoFragment = Cast<UBackpackItemFragment_Ammo>(
			UBackpackItemDefinition::FindBackpackItemFragmentByClass(Row->ItemDefinition, UBackpackItemFragment_Ammo::StaticClass()));
		if (AmmoFragment && AmmoFragment->AmmoType == WeaponFragment->WeaponAmmoType)
		{
			AmmoRows.Add(Row);
		}
	}
	if (AmmoRows.IsEmpty()) return;

	const int32 StackCount = FMath::RandRange(AmmoStackMin, FMath::Max(AmmoStackMin, AmmoStackMax));
	for (int32 Index = 0; Index < StackCount; ++Index)
	{
		const FLootTableRow* AmmoRow = AmmoRows[FMath::RandRange(0, AmmoRows.Num() - 1)];
		const int32 Quantity = FMath::RandRange(AmmoRow->MinQuantity, FMath::Max(AmmoRow->MinQuantity, AmmoRow->MaxQuantity));
		const FVector Offset(FMath::FRandRange(-60.f, 60.f), FMath::FRandRange(-60.f, 60.f), 0.f);

		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		if (APickupItem* Pickup = GetWorld()->SpawnActor<APickupItem>(APickupItem::StaticClass(), NearLocation + Offset, FRotator::ZeroRotator, SpawnParams))
		{
			Pickup->InitItemData(AmmoRow->ItemDefinition, Quantity);
		}
	}
}

const FLootTableRow* ALootManager::RollLootRow(EItemType CategoryFilter, float GoodLootBias) const
{
	TArray<const FLootTableRow*> Candidates;
	TArray<float> Weights;
	float TotalWeight = 0.f;

	for (const TPair<FName, uint8*>& Pair : DT_LootTable->GetRowMap())
	{
		const FLootTableRow* Row = reinterpret_cast<const FLootTableRow*>(Pair.Value);
		if (!Row || !Row->ItemDefinition || Row->Weight <= 0.f) continue;
		if (CategoryFilter != EItemType::None && Row->Category != CategoryFilter) continue;

		float W = Row->Weight;
		if (GoodLootBias > 0.f
			&& (Row->Category == EItemType::Weapon
				|| Row->Category == EItemType::Equipment
				|| Row->Category == EItemType::Attachment))
		{
			W *= 1.f + GoodLootBias;
		}

		Candidates.Add(Row);
		Weights.Add(W);
		TotalWeight += W;
	}

	if (Candidates.IsEmpty() || TotalWeight <= 0.f) return nullptr;

	float Roll = FMath::FRandRange(0.f, TotalWeight);
	for (int32 i = 0; i < Candidates.Num(); ++i)
	{
		Roll -= Weights[i];
		if (Roll <= 0.f) return Candidates[i];
	}

	return Candidates.Last();
}
