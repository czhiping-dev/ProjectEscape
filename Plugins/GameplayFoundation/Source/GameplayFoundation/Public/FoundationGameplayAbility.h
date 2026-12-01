#pragma once

#include "Abilities/GameplayAbility.h"
#include "FoundationGameplayAbility.generated.h"

UCLASS(Abstract, Blueprintable)
class GAMEPLAYFOUNDATION_API UFoundationGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	virtual bool ShouldCancelOnInputRelease() const;

protected:
	virtual bool ShouldActivateOnceOnGranted() const;
	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	virtual void EndAbility(FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

	UPROPERTY(EditDefaultsOnly, Category = "Ability")
	bool bActivateOnceOnGranted = false;

	UPROPERTY(EditDefaultsOnly, Category = "Ability|Input")
	bool bCancelOnInputRelease = false;
};
