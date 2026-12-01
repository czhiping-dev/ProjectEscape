// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FoundationAbilitySystemComponent.h"
#include "EscapeTypes/EscapeStructTypes.h"

#include "EscapeAbilitySystemComponent.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTESCAPE_API UEscapeAbilitySystemComponent : public UFoundationAbilitySystemComponent
{
	GENERATED_BODY()
	
public:

	UFUNCTION(BlueprintCallable, Category = "Ability", meta = (ApplyLevel = "1"))
	void GrantSurvivorWeaponAbility(const TArray<FEscapeSurvivorAbilitySet>& InDefaultWeaponAbilities, int32 ApplyLevel, TArray<FGameplayAbilitySpecHandle>& OutGrantedAbilitySpecHandles);

	UFUNCTION(BlueprintCallable, Category = "Ability")
	void RemoveGrantedSurvivorWeaponAbility(UPARAM(ref) TArray<FGameplayAbilitySpecHandle>& InSpecHandlesToRemove);

	UFUNCTION(BlueprintCallable, Category = "Ability")
	bool TryActivateAbilityByTag(FGameplayTag AbilityTagToActivate);

private:
	UFUNCTION()
	bool HasAbilityOfTag(const FGameplayTag& InTag);
};
