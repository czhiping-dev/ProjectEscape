#include "FoundationAbilitySystemComponent.h"

#include "FoundationGameplayAbility.h"

UFoundationAbilitySystemComponent::UFoundationAbilitySystemComponent()
{
	SetIsReplicatedByDefault(true);
}

void UFoundationAbilitySystemComponent::OnAbilityInputPressed(FGameplayTag InputTag)
{
	if (!InputTag.IsValid())
	{
		return;
	}

	ABILITYLIST_SCOPE_LOCK();
	for (const FGameplayAbilitySpec& Spec : GetActivatableAbilities())
	{
		if (!Spec.IsActive() && Spec.GetDynamicSpecSourceTags().HasTagExact(InputTag))
		{
			TryActivateAbility(Spec.Handle);
		}
	}
}

void UFoundationAbilitySystemComponent::OnAbilityInputRelease(FGameplayTag InputTag)
{
	if (!InputTag.IsValid())
	{
		return;
	}

	ABILITYLIST_SCOPE_LOCK();
	for (const FGameplayAbilitySpec& Spec : GetActivatableAbilities())
	{
		const UFoundationGameplayAbility* Ability = Cast<UFoundationGameplayAbility>(Spec.Ability);
		if (Ability && Ability->ShouldCancelOnInputRelease() && Spec.IsActive()
			&& Spec.GetDynamicSpecSourceTags().HasTagExact(InputTag))
		{
			CancelAbilityHandle(Spec.Handle);
		}
	}
}

void UFoundationAbilitySystemComponent::AddReplicatedLooseTagIfAbsent(FGameplayTag Tag)
{
	if (IsOwnerActorAuthoritative() && Tag.IsValid() && !HasMatchingGameplayTag(Tag))
	{
		ManagedLooseTags.Add(Tag);
		AddLooseGameplayTag(Tag, 1, EGameplayTagReplicationState::TagAndCountToAll);
	}
}

void UFoundationAbilitySystemComponent::RemoveReplicatedLooseTagIfPresent(FGameplayTag Tag)
{
	if (IsOwnerActorAuthoritative() && ManagedLooseTags.Remove(Tag) > 0)
	{
		RemoveLooseGameplayTag(Tag, 1, EGameplayTagReplicationState::TagAndCountToAll);
	}
}
