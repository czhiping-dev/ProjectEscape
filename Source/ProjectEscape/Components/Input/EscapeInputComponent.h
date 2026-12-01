// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FoundationInputComponent.h"
#include "DataAssets/Input/DataAsset_InputConfig.h"

#include "EscapeInputComponent.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTESCAPE_API UEscapeInputComponent : public UFoundationInputComponent
{
	GENERATED_BODY()
	
public:

	template<class UserObject,typename CallbackFunc>
	void BindNativeInputAction(const UDataAsset_InputConfig* InInputConfig, const FGameplayTag& InInputTag, ETriggerEvent TriggerEvent, UserObject* ContextObject, CallbackFunc Func);

	template<class UserObject, typename CallbackFunc>
	void BindAbilityInputAction(const UDataAsset_InputConfig* InInputConfig, UserObject* ContextObject, CallbackFunc InputPressedFunc, CallbackFunc InputReleaseFunc);
};

template<class UserObject, typename CallbackFunc>
inline void UEscapeInputComponent::BindNativeInputAction(const UDataAsset_InputConfig* InInputConfig, const FGameplayTag& InInputTag, ETriggerEvent TriggerEvent, UserObject* ContextObject, CallbackFunc Func)
{
	checkf(InInputConfig, TEXT("Missing InputConfig reference"));

	if (UInputAction* FoundAction = InInputConfig->FindNativeInputActionByTag(InInputTag))
	{
		BindAction(FoundAction, TriggerEvent, ContextObject, Func);
	}
}

template<class UserObject, typename CallbackFunc>
inline void UEscapeInputComponent::BindAbilityInputAction(const UDataAsset_InputConfig* InInputConfig, UserObject* ContextObject, CallbackFunc InputPressedFunc, CallbackFunc InputReleaseFunc)
{
	checkf(InInputConfig, TEXT("Missing InputConfig reference"));

	for (const FEscapeInputActionConfig& AbilityInputActionConfig : InInputConfig->AbilityInputActions)
	{
		BindTaggedAbilityInput(AbilityInputActionConfig.InputAction, AbilityInputActionConfig.InputTag,
			ContextObject, InputPressedFunc, InputReleaseFunc);
	}
}
