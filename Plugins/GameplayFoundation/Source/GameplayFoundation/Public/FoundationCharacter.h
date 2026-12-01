#pragma once

#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "FoundationCharacter.generated.h"

class UFoundationAbilitySet;
class UFoundationAbilitySystemComponent;

UCLASS(Blueprintable)
class GAMEPLAYFOUNDATION_API AFoundationCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	explicit AFoundationCharacter(const FObjectInitializer& ObjectInitializer);

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	UFUNCTION(BlueprintPure, Category = "Abilities")
	UFoundationAbilitySystemComponent* GetFoundationAbilitySystem() const;

protected:
	AFoundationCharacter(const FObjectInitializer& ObjectInitializer, FName AbilitySystemName);

	virtual void PossessedBy(AController* NewController) override;
	virtual void UnPossessed() override;
	virtual void OnRep_Controller() override;
	virtual void PawnClientRestart() override;

	void GrantStartupAbilitySet(const UFoundationAbilitySet* AbilitySet);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Abilities")
	TObjectPtr<UFoundationAbilitySet> StartupAbilitySet;

private:
	UPROPERTY()
	TObjectPtr<UFoundationAbilitySystemComponent> FoundationAbilitySystem;

	bool bGrantedStartupAbilitySet = false;
};
