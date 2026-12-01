// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FoundationAbilitySet.h"
#include "DataAsset_StartUpDataBase.generated.h"

class UEscapeGameplayAbility;
class UEscapeAbilitySystemComponent;
class UGameplayEffect;
/**
 * 
 */
UCLASS()
class PROJECTESCAPE_API UDataAsset_StartUpDataBase : public UFoundationAbilitySet
{
	GENERATED_BODY()

protected:

	virtual void GrantTo(UAbilitySystemComponent& AbilitySystem, int32 Level) const override;
	virtual void GiveToAbilitySystemComponent(UEscapeAbilitySystemComponent* InASCToGive, int32 ApplyLevel) const;

	UPROPERTY(EditDefaultsOnly, Category = "StartUpData")
	TArray<TSubclassOf<UEscapeGameplayAbility>> ActivateOnGivenAbilities;

	UPROPERTY(EditDefaultsOnly, Category = "StartUpData")
	TArray<TSubclassOf<UEscapeGameplayAbility>> ReactiveAbilities;

	UPROPERTY(EditDefaultsOnly, Category = "StartUpData")
	TArray<TSubclassOf<UGameplayEffect>> StartUpGameplayEffects;

	static void GrantAbilities(const TArray<TSubclassOf<UEscapeGameplayAbility>>& Abilities,
		UEscapeAbilitySystemComponent& AbilitySystem, int32 Level);
};
