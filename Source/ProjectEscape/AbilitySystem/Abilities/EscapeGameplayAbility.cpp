// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/EscapeGameplayAbility.h"
#include "AbilitySystem/EscapeAbilitySystemComponent.h"
#include "Components/Combat/PawnCombatComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "EscapeDebugHelper.h"


bool UEscapeGameplayAbility::ShouldActivateOnceOnGranted() const
{
	return AbilityActivationPolicy == EEscapeAbilityActivationPolicy::OnGiven || Super::ShouldActivateOnceOnGranted();
}

UPawnCombatComponent* UEscapeGameplayAbility::GetPawnCombatComponentFromActorInfo() const
{
	return GetAvatarActorFromActorInfo()->FindComponentByClass<UPawnCombatComponent>();
}

UEscapeAbilitySystemComponent* UEscapeGameplayAbility::GetEscapeAbilitySystemComponentFromActorInfo() const
{
	return Cast<UEscapeAbilitySystemComponent>(CurrentActorInfo->AbilitySystemComponent);
}

FActiveGameplayEffectHandle UEscapeGameplayAbility::NativeApplyEffectSpecHandleToTarget(AActor* TargetActor, const FGameplayEffectSpecHandle& InSpecHandle)
{
	UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);

	check(TargetASC && InSpecHandle.IsValid());

	return GetEscapeAbilitySystemComponentFromActorInfo()->ApplyGameplayEffectSpecToTarget(*InSpecHandle.Data, TargetASC);
}

FActiveGameplayEffectHandle UEscapeGameplayAbility::BP_ApplyEffectSpecHandleToTarget(AActor* TargetActor, const FGameplayEffectSpecHandle& InSpecHandle, EEscapeSuccessType& OutSuccessType)
{
	FActiveGameplayEffectHandle ActiveGameplayEffectHandle = NativeApplyEffectSpecHandleToTarget(TargetActor, InSpecHandle);

	OutSuccessType = ActiveGameplayEffectHandle.WasSuccessfullyApplied() ? EEscapeSuccessType::Successful : EEscapeSuccessType::Failed;

	return ActiveGameplayEffectHandle;
}
