#pragma once

#include "CoreMinimal.h"
#include "Configuration/ModConfiguration.h"
#include "OresBeExplodingConfig.generated.h"

/**
 * What to do with the deposits in range. The menu shows these names with spaces added
 * ("Loot All Except Uranium"); the stored value is the index.
 */
UENUM()
enum class EOresBeExplodingMode : uint8
{
	/** Auto Loot All! (Warning: Uranium) */
	LootAll,
	/** Auto Destroy All! (doesn't loot, just destroys) */
	DestroyAll,
	/** Auto Loot All - Except Uranium (leaves Uranium alone) */
	LootAllExceptUranium,
	/** Auto Loot All - Destroy Uranium */
	LootAllDestroyUranium,
};

/**
 * Shows up in the game's Mods -> Mod Configuration menu (main menu and pause menu).
 * SML saves it to FactoryGame/Configs/OresBeExploding.cfg.
 */
UCLASS()
class UOresBeExplodingConfig : public UModConfiguration
{
	GENERATED_BODY()

public:
	UOresBeExplodingConfig();

	/** Read-only line: whether auto-looting is active, and the hand-mined count. */
	static const FString StatusKey;
	static const FString EnabledKey;
	/** EOresBeExplodingMode as an integer. */
	static const FString ModeKey;
	/** Range in meters. */
	static const FString RangeKey;
	/** Deposits to mine out by hand (per save) before auto-looting starts. 0 = right away. */
	static const FString ManualFirstKey;

	static constexpr int32 DefaultMode = static_cast<int32>(EOresBeExplodingMode::LootAllExceptUranium);
	static constexpr int32 MinRange = 1;
	static constexpr int32 MaxRange = 500;
	static constexpr int32 DefaultRange = 50;
	/** In Loot All mode, Uranium is only looted this close, so a big range can't kill you with Uranium you never saw. */
	static constexpr int32 UraniumLootRange = 10;
	static constexpr int32 MaxManualFirst = 100;

	static FConfigId GetId();

	/**
	 * SML's C++ property classes have no menu widget (only its Blueprint subclasses do), so a
	 * config built in C++ shows up empty. Swaps the default object's properties for SML's
	 * BP_ConfigProperty* classes. Call before registering, once SML's content is loaded.
	 */
	static void UseMenuWidgets();
};
