// Copyright VanHoemhein

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "GC_Melee_Attack.generated.h"

/**
 * 
 */
UCLASS()
class GASCOURSE_API UGC_Melee_Attack : public UAnimNotifyState
{
	GENERATED_BODY()

public:
	virtual void NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;

private:
	UFUNCTION()
	TArray<FHitResult> PerformSphereTrace(USkeletalMeshComponent* MeshComp) const;

	UFUNCTION()
	void SendEventsToActors(TArray<FHitResult> HitTargets, USkeletalMeshComponent* MeshComp);

	UPROPERTY(EditAnywhere, Category="GAS|Debugs")
	bool bDrawDebugs = true;

	UPROPERTY(EditAnywhere, Category="GAS|Debugs")
	float DrawDebugTime{5.f};

	UPROPERTY(EditAnywhere, Category="GAS|Socket")
	FName SocketName{"FX_Trail_01_R"};

	UPROPERTY(EditAnywhere, Category="GAS|Socket")
	float SocketExtensionOffset{40.f};

	UPROPERTY(EditAnywhere, Category="GAS|Socket")
	float SphereTraceRadius{60.f};
};
