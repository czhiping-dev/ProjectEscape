#include "FoundationCharacter.h"

#include "FoundationAbilitySet.h"
#include "FoundationAbilitySystemComponent.h"

AFoundationCharacter::AFoundationCharacter(const FObjectInitializer& ObjectInitializer)
	: AFoundationCharacter(ObjectInitializer, TEXT("AbilitySystemComponent"))
{
}

AFoundationCharacter::AFoundationCharacter(const FObjectInitializer& ObjectInitializer, FName AbilitySystemName)
	: Super(ObjectInitializer)
{
	bReplicates = true;
	FoundationAbilitySystem = CreateDefaultSubobject<UFoundationAbilitySystemComponent>(AbilitySystemName);
}

UAbilitySystemComponent* AFoundationCharacter::GetAbilitySystemComponent() const
{
	return FoundationAbilitySystem;
}

UFoundationAbilitySystemComponent* AFoundationCharacter::GetFoundationAbilitySystem() const
{
	return FoundationAbilitySystem;
}

void AFoundationCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	FoundationAbilitySystem->InitAbilityActorInfo(this, this);
	GrantStartupAbilitySet(StartupAbilitySet);
}

void AFoundationCharacter::UnPossessed()
{
	Super::UnPossessed();
	FoundationAbilitySystem->RefreshAbilityActorInfo();
}

void AFoundationCharacter::OnRep_Controller()
{
	FoundationAbilitySystem->RefreshAbilityActorInfo();
	Super::OnRep_Controller();
}

void AFoundationCharacter::PawnClientRestart()
{
	FoundationAbilitySystem->RefreshAbilityActorInfo();
	Super::PawnClientRestart();
}

void AFoundationCharacter::GrantStartupAbilitySet(const UFoundationAbilitySet* AbilitySet)
{
	if (HasAuthority() && GetController() && AbilitySet && !bGrantedStartupAbilitySet)
	{
		bGrantedStartupAbilitySet = true;
		AbilitySet->GiveToAbilitySystem(FoundationAbilitySystem);
	}
}
