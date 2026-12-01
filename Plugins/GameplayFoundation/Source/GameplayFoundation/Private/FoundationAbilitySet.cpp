#include "FoundationAbilitySet.h"

#include "AbilitySystemComponent.h"
#include "Abilities/GameplayAbility.h"
#include "GameplayEffect.h"

void UFoundationAbilitySet::GiveToAbilitySystem(UAbilitySystemComponent* AbilitySystem, int32 Level) const
{
	if (AbilitySystem && AbilitySystem->IsOwnerActorAuthoritative())
	{
		GrantTo(*AbilitySystem, Level);
	}
}

void UFoundationAbilitySet::GrantTo(UAbilitySystemComponent& AbilitySystem, int32 Level) const
{
	for (const FFoundationAbilityGrant& Entry : Abilities)
	{
		GrantAbility(AbilitySystem, Entry.Ability, Level, Entry.InputTag);
	}

	ApplyEffects(AbilitySystem, Effects, Level);
}

void UFoundationAbilitySet::GrantAbility(UAbilitySystemComponent& AbilitySystem, TSubclassOf<UGameplayAbility> Ability,
	int32 Level, FGameplayTag InputTag)
{
	if (!Ability)
	{
		return;
	}

	FGameplayAbilitySpec Spec(Ability, Level, INDEX_NONE, AbilitySystem.GetAvatarActor());
	if (InputTag.IsValid())
	{
		Spec.GetDynamicSpecSourceTags().AddTag(InputTag);
	}
	AbilitySystem.GiveAbility(Spec);
}

void UFoundationAbilitySet::ApplyEffects(UAbilitySystemComponent& AbilitySystem,
	const TArray<TSubclassOf<UGameplayEffect>>& Effects, int32 Level)
{
	for (const TSubclassOf<UGameplayEffect>& Effect : Effects)
	{
		if (Effect)
		{
			AbilitySystem.ApplyGameplayEffectToSelf(Effect.GetDefaultObject(), Level, AbilitySystem.MakeEffectContext());
		}
	}
}
