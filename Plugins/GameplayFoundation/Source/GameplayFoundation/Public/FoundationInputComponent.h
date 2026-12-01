#pragma once

#include "EnhancedInputComponent.h"
#include "GameplayTagContainer.h"
#include "FoundationInputComponent.generated.h"

class UFoundationAbilitySystemComponent;

USTRUCT(BlueprintType)
struct GAMEPLAYFOUNDATION_API FFoundationAbilityInputBinding
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> Action;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	FGameplayTag InputTag;
};

UCLASS()
class GAMEPLAYFOUNDATION_API UFoundationInputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()

public:
	// Call from SetupPlayerInputComponent. The host controls mapping context lifetime.
	void BindAbilityInputs(const TArray<FFoundationAbilityInputBinding>& Bindings,
		UFoundationAbilitySystemComponent* AbilitySystem);

protected:
	template<class UserObject, class PressedFunc, class ReleasedFunc>
	void BindTaggedAbilityInput(const UInputAction* Action, FGameplayTag InputTag, UserObject* Context,
		PressedFunc OnPressed, ReleasedFunc OnReleased)
	{
		if (Action && InputTag.IsValid() && Context)
		{
			BindAction(Action, ETriggerEvent::Started, Context, OnPressed, InputTag);
			BindAction(Action, ETriggerEvent::Completed, Context, OnReleased, InputTag);
			BindAction(Action, ETriggerEvent::Canceled, Context, OnReleased, InputTag);
		}
	}
};
