#include "PetLocomotionLibrary.h"

#include "AIController.h"
#include "AITypes.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Modules/ModuleManager.h"

IMPLEMENT_MODULE(FDefaultModuleImpl, PetLocomotion)

TEnumAsByte<EPathFollowingRequestResult::Type> UPetLocomotionLibrary::WalkToLocation(
	ACharacter* Character, FVector Destination, float AcceptanceRadius,
	float MaxWalkSpeed, float MaxAcceleration, float BrakingDeceleration)
{
	if (!IsValid(Character) || !Character->HasAuthority() || Destination.ContainsNaN() ||
		!FMath::IsFinite(AcceptanceRadius) || AcceptanceRadius < 0.f ||
		!FMath::IsFinite(MaxWalkSpeed) || MaxWalkSpeed <= 0.f ||
		!FMath::IsFinite(MaxAcceleration) || MaxAcceleration <= 0.f ||
		!FMath::IsFinite(BrakingDeceleration) || BrakingDeceleration <= 0.f)
	{
		return EPathFollowingRequestResult::Failed;
	}

	AAIController* Controller = Cast<AAIController>(Character->GetController());
	UCharacterMovementComponent* Movement = Character->GetCharacterMovement();
	if (!IsValid(Controller) || !IsValid(Movement))
	{
		return EPathFollowingRequestResult::Failed;
	}

	Movement->MaxWalkSpeed = MaxWalkSpeed;
	Movement->MaxAcceleration = MaxAcceleration;
	Movement->BrakingDecelerationWalking = BrakingDeceleration;
	Movement->bUseSeparateBrakingFriction = true;
	Movement->BrakingFriction = 0.f;
	Movement->GetNavMovementProperties()->bUseAccelerationForPaths = true;

	FAIMoveRequest Request(Destination);
	Request.SetAcceptanceRadius(AcceptanceRadius);
	Request.SetReachTestIncludesAgentRadius(false);
	Request.SetUsePathfinding(true);
	Request.SetProjectGoalLocation(true);
	Request.SetAllowPartialPath(false);
	return Controller->MoveTo(Request).Code;
}
