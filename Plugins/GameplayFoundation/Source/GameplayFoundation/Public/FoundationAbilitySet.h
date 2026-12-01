#pragma once

#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "FoundationAbilitySet.generated.h"

class UAbilitySystemComponent;
class UGameplayAbility;
class UGameplayEffect;

USTRUCT(BlueprintType)
struct GAMEPLAYFOUNDATION_API FFoundationAbilityGrant
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Abilities")
	TSubclassOf<UGameplayAbility> Ability;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Abilities")
	FGameplayTag InputTag;
};

UCLASS(BlueprintType, Blueprintable)
class GAMEPLAYFOUNDATION_API UFoundationAbilitySet : public UDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Abilities")
	void GiveToAbilitySystem(UAbilitySystemComponent* AbilitySystem, int32 Level = 1) const;

protected:
	virtual void GrantTo(UAbilitySystemComponent& AbilitySystem, int32 Level) const;

	static void GrantAbility(UAbilitySystemComponent& AbilitySystem, TSubclassOf<UGameplayAbility> Ability,
		int32 Level, FGameplayTag InputTag = FGameplayTag());
	static void ApplyEffects(UAbilitySystemComponent& AbilitySystem,
		const TArray<TSubclassOf<UGameplayEffect>>& Effects, int32 Level);

	UPROPERTY(EditDefaultsOnly, Category = "Foundation Startup")
	TArray<FFoundationAbilityGrant> Abilities;

	UPROPERTY(EditDefaultsOnly, Category = "Foundation Startup")
	TArray<TSubclassOf<UGameplayEffect>> Effects;
};
