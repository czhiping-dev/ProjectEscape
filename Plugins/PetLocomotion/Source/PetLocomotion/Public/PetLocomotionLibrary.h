#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "Navigation/PathFollowingComponent.h"
#include "PetLocomotionLibrary.generated.h"

class ACharacter;

UCLASS()
class PETLOCOMOTION_API UPetLocomotionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/** Apply walking settings and request an AI path to a world-space destination.
	 * Request Successful means the move has started. Bind the controller's MoveCompleted delegate to observe arrival.
	 */
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Pet|Locomotion",
		meta = (AdvancedDisplay = "MaxWalkSpeed,MaxAcceleration,BrakingDeceleration"))
	static TEnumAsByte<EPathFollowingRequestResult::Type> WalkToLocation(
		ACharacter* Character, FVector Destination, float AcceptanceRadius = 10.f,
		float MaxWalkSpeed = 200.f, float MaxAcceleration = 200.f, float BrakingDeceleration = 250.f);
};
