// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/EscapeAbilitySystemComponent.h"
#include "AbilitySystem/Abilities/EscapeSurvivorGameplayAbility.h"

void UEscapeAbilitySystemComponent::GrantSurvivorWeaponAbility(const TArray<FEscapeSurvivorAbilitySet>& InDefaultWeaponAbilities, int32 ApplyLevel, TArray<FGameplayAbilitySpecHandle>& OutGrantedAbilitySpecHandles)
{
	if (!GetOwner()->HasAuthority())
	{
		return;
	}

	if (InDefaultWeaponAbilities.IsEmpty())
	{
		return;
	}
	
	for (const FEscapeSurvivorAbilitySet& AbilitySet : InDefaultWeaponAbilities)
	{
		if (!AbilitySet.IsValid()) continue;


		if (HasAbilityOfTag(AbilitySet.InputTag))
		{
			//Debug::Print(FString::Printf(TEXT("Skipping ability %s, already granted"), *AbilitySet.InputTag.ToString()));
			continue;
		}

		FGameplayAbilitySpec AbilitySpec(AbilitySet.AbilityToGrant);
		AbilitySpec.SourceObject = GetAvatarActor();
		AbilitySpec.Level = ApplyLevel;
		AbilitySpec.GetDynamicSpecSourceTags().AddTag(AbilitySet.InputTag);

		OutGrantedAbilitySpecHandles.AddUnique(GiveAbility(AbilitySpec));

		//Debug::Print(FString::Printf(TEXT("AbilityToGrant %s has been triggered %s"), *AbilitySpec.GetDynamicSpecSourceTags().ToString(), GetOwner()->HasAuthority() ? TEXT("Server") : TEXT("Client")));
	}
}

void UEscapeAbilitySystemComponent::RemoveGrantedSurvivorWeaponAbility(UPARAM(ref)TArray<FGameplayAbilitySpecHandle>& InSpecHandlesToRemove)
{
	if (InSpecHandlesToRemove.IsEmpty())
	{
		return;
	}

	for (const FGameplayAbilitySpecHandle& SpecHandle : InSpecHandlesToRemove)
	{
		if (SpecHandle.IsValid())
		{
			ClearAbility(SpecHandle);
		}
	}

	InSpecHandlesToRemove.Empty();
}

bool UEscapeAbilitySystemComponent::TryActivateAbilityByTag(FGameplayTag AbilityTagToActivate)
{
	check(AbilityTagToActivate.IsValid());
	
	TArray<FGameplayAbilitySpec*> FoundAbilitySpecs;

	 GetActivatableGameplayAbilitySpecsByAllMatchingTags(AbilityTagToActivate.GetSingleTagContainer(), FoundAbilitySpecs);

	 if (!FoundAbilitySpecs.IsEmpty())
	 {
		 const int32 RandomAbilityIndex = FMath::RandRange(0, FoundAbilitySpecs.Num() - 1);
		 FGameplayAbilitySpec* SpecToActivate = FoundAbilitySpecs[RandomAbilityIndex];

		 check(SpecToActivate);

		 if (!SpecToActivate->IsActive())
		 {
			 return TryActivateAbility(SpecToActivate->Handle);
		 }
	 }
	 return false; 
}

bool UEscapeAbilitySystemComponent::HasAbilityOfTag(const FGameplayTag& InTag)
{
	for (const FGameplayAbilitySpec& AbilitySpec : ActivatableAbilities.Items) 
	{
		if (AbilitySpec.GetDynamicSpecSourceTags().HasTagExact(InTag))
		{
			return true; 
		}
	}
	return false;
}
