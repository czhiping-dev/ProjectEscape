// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/StartUpData/DataAsset_StartUpDataBase.h"
#include "AbilitySystem/EscapeAbilitySystemComponent.h"
#include "AbilitySystem/Abilities/EscapeGameplayAbility.h"

void UDataAsset_StartUpDataBase::GrantTo(UAbilitySystemComponent& AbilitySystem, int32 Level) const
{
	Super::GrantTo(AbilitySystem, Level);
	GiveToAbilitySystemComponent(CastChecked<UEscapeAbilitySystemComponent>(&AbilitySystem), Level);
}

void UDataAsset_StartUpDataBase::GiveToAbilitySystemComponent(UEscapeAbilitySystemComponent* InASCToGive, int32 ApplyLevel) const
{
	GrantAbilities(ActivateOnGivenAbilities, *InASCToGive, ApplyLevel);
	GrantAbilities(ReactiveAbilities, *InASCToGive, ApplyLevel);
	ApplyEffects(*InASCToGive, StartUpGameplayEffects, ApplyLevel);
}

void UDataAsset_StartUpDataBase::GrantAbilities(const TArray<TSubclassOf<UEscapeGameplayAbility>>& Abilities,
	UEscapeAbilitySystemComponent& AbilitySystem, int32 Level)
{
	for (const TSubclassOf<UEscapeGameplayAbility>& Ability : Abilities)
	{
		GrantAbility(AbilitySystem, Ability, Level);
	}
}
