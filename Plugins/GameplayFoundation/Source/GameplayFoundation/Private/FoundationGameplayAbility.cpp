#include "FoundationGameplayAbility.h"

#include "AbilitySystemComponent.h"

bool UFoundationGameplayAbility::ShouldCancelOnInputRelease() const
{
	return bCancelOnInputRelease;
}

bool UFoundationGameplayAbility::ShouldActivateOnceOnGranted() const
{
	return bActivateOnceOnGranted;
}

void UFoundationGameplayAbility::OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnGiveAbility(ActorInfo, Spec);

	if (ActorInfo && ShouldActivateOnceOnGranted() && !Spec.IsActive())
	{
		if (UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get())
		{
			ASC->TryActivateAbility(Spec.Handle);
		}
	}
}

void UFoundationGameplayAbility::EndAbility(FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	const bool bRemoveAfterEnd = ShouldActivateOnceOnGranted()
		&& IsEndAbilityValid(Handle, ActorInfo) && ActorInfo->IsNetAuthority();
	const TWeakObjectPtr<UAbilitySystemComponent> ASC = bRemoveAfterEnd ? ActorInfo->AbilitySystemComponent : nullptr;

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

	if (UAbilitySystemComponent* AbilitySystem = ASC.Get())
	{
		AbilitySystem->ClearAbility(Handle);
	}
}
