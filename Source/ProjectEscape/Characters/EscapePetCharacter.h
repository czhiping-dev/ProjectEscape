#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EscapePetCharacter.generated.h"

class UAnimSequence;

UCLASS()
class PROJECTESCAPE_API AEscapePetCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AEscapePetCharacter();

	UAnimSequence* GetIdleAnimation() const { return IdleAnimation; }
	UAnimSequence* GetWalkAnimation() const { return WalkAnimation; }
	float GetWalkAnimationSpeed() const { return WalkAnimationSpeed; }
	float GetSpeedInterpRate() const { return SpeedInterpRate; }

private:
	UPROPERTY(EditDefaultsOnly, Category = "Pet|Locomotion")
	TObjectPtr<UAnimSequence> IdleAnimation;

	UPROPERTY(EditDefaultsOnly, Category = "Pet|Locomotion")
	TObjectPtr<UAnimSequence> WalkAnimation;

	/** Ground speed in cm/s at which the walk clip plays at its authored rate. */
	UPROPERTY(EditAnywhere, Category = "Pet|Locomotion", meta = (ClampMin = "1", Units = "cm/s"))
	float WalkAnimationSpeed = 200.f;

	/** How quickly the animation follows actual ground speed. Zero snaps to the current speed. */
	UPROPERTY(EditAnywhere, Category = "Pet|Locomotion", meta = (ClampMin = "0"))
	float SpeedInterpRate = 10.f;
};
