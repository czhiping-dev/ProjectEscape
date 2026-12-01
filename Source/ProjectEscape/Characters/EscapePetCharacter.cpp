#include "Characters/EscapePetCharacter.h"

#include "AIController.h"
#include "Animation/AnimSequence.h"
#include "AnimInstances/EscapePetAnimInstance.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

AEscapePetCharacter::AEscapePetCharacter()
{
	bReplicates = true;
	AIControllerClass = AAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	bUseControllerRotationYaw = false;

	GetCapsuleComponent()->InitCapsuleSize(22.f, 30.f);

	UCharacterMovementComponent* Movement = GetCharacterMovement();
	Movement->MaxWalkSpeed = 200.f;
	Movement->MaxAcceleration = 400.f;
	Movement->BrakingDecelerationWalking = 450.f;
	Movement->bUseSeparateBrakingFriction = true;
	Movement->BrakingFriction = 0.f;
	Movement->bOrientRotationToMovement = true;
	Movement->RotationRate = FRotator(0.f, 360.f, 0.f);
	Movement->GetNavMovementProperties()->bUseAccelerationForPaths = true;

	static const ConstructorHelpers::FObjectFinder<USkeletalMesh> CatMesh(
		TEXT("/Game/Assets/StylizedCreaturesBundle/Meshes/Cat/SK_Cat.SK_Cat"));
	static const ConstructorHelpers::FObjectFinder<UMaterialInterface> CatMaterial(
		TEXT("/Game/Assets/StylizedCreaturesBundle/Materials/Instances/Cat/MI_Cat_Rd.MI_Cat_Rd"));
	static const ConstructorHelpers::FObjectFinder<UAnimSequence> CatIdle(
		TEXT("/Game/Assets/StylizedCreaturesBundle/Animations/Cat/A_Cat_idle.A_Cat_idle"));
	static const ConstructorHelpers::FObjectFinder<UAnimSequence> CatWalk(
		TEXT("/Game/Assets/StylizedCreaturesBundle/Animations/Cat/A_Cat_Walk_Forward.A_Cat_Walk_Forward"));

	IdleAnimation = CatIdle.Object;
	WalkAnimation = CatWalk.Object;

	if (CatMesh.Succeeded())
	{
		GetMesh()->SetSkeletalMeshAsset(CatMesh.Object);
		GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight()));
		GetMesh()->SetMaterial(0, CatMaterial.Object);
		GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		GetMesh()->SetAnimInstanceClass(UEscapePetAnimInstance::StaticClass());
	}
}
