// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/StartUpData/DataAsset_EnemyStartUpData.h"
#include "AbilitySystem/EscapeAbilitySystemComponent.h"
#include "AbilitySystem/Abilities/EscapeEnemyGameplayAbility.h"


void UDataAsset_EnemyStartUpData::GiveToAbilitySystemComponent(UEscapeAbilitySystemComponent* InASCToGive, int32 ApplyLevel) const
{
	Super::GiveToAbilitySystemComponent(InASCToGive, ApplyLevel);
	for (const TSubclassOf<UEscapeEnemyGameplayAbility>& Ability : EnemyCombatAbilities)
	{
		GrantAbility(*InASCToGive, Ability, ApplyLevel);
	}
}
