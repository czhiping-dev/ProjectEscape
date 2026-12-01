#pragma once

#include "Animation/AnimInstance.h"
#include "EscapePetAnimInstance.generated.h"

UCLASS(Transient)
class PROJECTESCAPE_API UEscapePetAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

protected:
	virtual FAnimInstanceProxy* CreateAnimInstanceProxy() override;
	virtual void DestroyAnimInstanceProxy(FAnimInstanceProxy* InProxy) override;
};
