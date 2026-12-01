#include "FoundationInputComponent.h"

#include "FoundationAbilitySystemComponent.h"

void UFoundationInputComponent::BindAbilityInputs(const TArray<FFoundationAbilityInputBinding>& Bindings,
	UFoundationAbilitySystemComponent* AbilitySystem)
{
	for (const FFoundationAbilityInputBinding& Binding : Bindings)
	{
		BindTaggedAbilityInput(Binding.Action, Binding.InputTag, AbilitySystem,
			&UFoundationAbilitySystemComponent::OnAbilityInputPressed,
			&UFoundationAbilitySystemComponent::OnAbilityInputRelease);
	}
}
