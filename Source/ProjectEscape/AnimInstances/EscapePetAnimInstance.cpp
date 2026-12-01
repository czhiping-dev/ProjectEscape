#include "AnimInstances/EscapePetAnimInstance.h"

#include "Animation/AnimInstanceProxy.h"
#include "Animation/AnimNode_SequencePlayer.h"
#include "Animation/AnimSequence.h"
#include "AnimNodes/AnimNode_TwoWayBlend.h"
#include "Characters/EscapePetCharacter.h"

namespace
{
class FEscapePetAnimProxy final : public FAnimInstanceProxy
{
public:
	explicit FEscapePetAnimProxy(UAnimInstance* AnimInstance)
		: FAnimInstanceProxy(AnimInstance)
	{
		LocomotionBlend.A.SetLinkNode(&IdlePlayer);
		LocomotionBlend.B.SetLinkNode(&WalkPlayer);
	}

	virtual void Initialize(UAnimInstance* AnimInstance) override
	{
		FAnimInstanceProxy::Initialize(AnimInstance);

		const AEscapePetCharacter* Pet = Cast<AEscapePetCharacter>(AnimInstance->GetOwningActor());
		IdlePlayer.SetSequence(Pet ? Pet->GetIdleAnimation() : nullptr);
		WalkPlayer.SetSequence(Pet ? Pet->GetWalkAnimation() : nullptr);
		SmoothedSpeed = Pet ? Pet->GetVelocity().Size2D() : 0.f;
	}

	virtual void PreUpdate(UAnimInstance* AnimInstance, float DeltaSeconds) override
	{
		FAnimInstanceProxy::PreUpdate(AnimInstance, DeltaSeconds);

		const AEscapePetCharacter* Pet = Cast<AEscapePetCharacter>(AnimInstance->GetOwningActor());
		if (!Pet)
		{
			return;
		}

		const float GroundSpeed = Pet->GetVelocity().Size2D();
		SmoothedSpeed = FMath::FInterpTo(SmoothedSpeed, GroundSpeed, DeltaSeconds, Pet->GetSpeedInterpRate());

		const float SpeedRatio = SmoothedSpeed / FMath::Max(Pet->GetWalkAnimationSpeed(), 1.f);
		// Use the lower end of the speed range for the idle transition, then vary the cadence.
		LocomotionBlend.Alpha = FMath::Clamp(SpeedRatio / 0.3f, 0.f, 1.f);
		WalkPlayer.SetPlayRate(SpeedRatio);
	}

	virtual FAnimNode_Base* GetCustomRootNode() override
	{
		return &LocomotionBlend;
	}

private:
	FAnimNode_SequencePlayer_Standalone IdlePlayer;
	FAnimNode_SequencePlayer_Standalone WalkPlayer;
	FAnimNode_TwoWayBlend LocomotionBlend;
	float SmoothedSpeed = 0.f;
};
}

FAnimInstanceProxy* UEscapePetAnimInstance::CreateAnimInstanceProxy()
{
	return new FEscapePetAnimProxy(this);
}

void UEscapePetAnimInstance::DestroyAnimInstanceProxy(FAnimInstanceProxy* InProxy)
{
	delete InProxy;
}
