#pragma once

#include "AbilitySystemComponent.h"
#include "FoundationAbilitySystemComponent.generated.h"

UCLASS(ClassGroup = (Abilities), meta = (BlueprintSpawnableComponent))
class GAMEPLAYFOUNDATION_API UFoundationAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	UFoundationAbilitySystemComponent();

	UFUNCTION(BlueprintCallable, Category = "Abilities|Input")
	void OnAbilityInputPressed(FGameplayTag InputTag);

	UFUNCTION(BlueprintCallable, Category = "Abilities|Input")
	void OnAbilityInputRelease(FGameplayTag InputTag);

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Abilities|Tags")
	void AddReplicatedLooseTagIfAbsent(FGameplayTag Tag);

	// Removes a count previously added by AddReplicatedLooseTagIfAbsent.
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Abilities|Tags")
	void RemoveReplicatedLooseTagIfPresent(FGameplayTag Tag);

private:
	TSet<FGameplayTag> ManagedLooseTags;
};
