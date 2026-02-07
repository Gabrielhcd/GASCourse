// Copyright VanHoemhein


#include "AbilitySystem/Notify/GC_Melee_Attack.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "KismetTraceUtils.h"
#include "Characters/GC_PlayerCharacter.h"
#include "GameplayTags/GC_Tags.h"
#include "Kismet/KismetMathLibrary.h"

void UGC_Melee_Attack::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime,
                                  const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);

	if (!IsValid(MeshComp)) return;
	if (!IsValid(MeshComp->GetOwner())) return;

	TArray<FHitResult> HitResults = PerformSphereTrace(MeshComp);
	SendEventsToActors(HitResults, MeshComp);
}

TArray<FHitResult> UGC_Melee_Attack::PerformSphereTrace(USkeletalMeshComponent* MeshComp) const
{
	TArray<FHitResult> OutHits;
	const FTransform MeshTransform = MeshComp->GetSocketTransform(SocketName, RTS_World);
	const FVector Start = MeshTransform.GetLocation();

	const FVector ExtendedSocketDuration = UKismetMathLibrary::GetForwardVector(MeshTransform.GetRotation().Rotator()) * SocketExtensionOffset;

	const FVector End = Start - ExtendedSocketDuration;

	UWorld* World = GEngine->GetWorldFromContextObjectChecked(MeshComp);
	if (!IsValid(World)) return OutHits;
	
	FQuat Rot = FQuat::Identity;
	
	FCollisionShape CollisionShape = FCollisionShape::MakeSphere(SphereTraceRadius);
	FCollisionQueryParams CollisionParams;
	CollisionParams.AddIgnoredActor(MeshComp->GetOwner());

	FCollisionResponseParams ResponseParams;
	ResponseParams.CollisionResponse.SetAllChannels(ECR_Ignore);
	ResponseParams.CollisionResponse.SetResponse(ECC_Pawn, ECR_Block);
	
	bool bHit = World->SweepMultiByChannel(
		OutHits,
		Start,
		End,
		Rot,
		ECC_Visibility,
		CollisionShape,
		CollisionParams,
		ResponseParams
		);

	if (bDrawDebugs)
	{
		DrawDebugSphereTraceMulti(
			World,
			Start,
			End,
			SphereTraceRadius,
			EDrawDebugTrace::None,
			bHit,
			OutHits,
			FLinearColor::Red,
			FLinearColor::Green,
			DrawDebugTime
			);
	}
	
	return OutHits;
}

void UGC_Melee_Attack::SendEventsToActors(TArray<FHitResult> HitTargets, USkeletalMeshComponent* MeshComp)
{
	for (const auto& Hit : HitTargets)
	{
		AGC_PlayerCharacter* PlayerCharacter = Cast<AGC_PlayerCharacter>(Hit.GetActor());
		if (!IsValid(PlayerCharacter)) continue;
		if (!PlayerCharacter->GetIsAlive()) continue;
		UAbilitySystemComponent* PlayerASC = PlayerCharacter->GetAbilitySystemComponent();
		if (!IsValid(PlayerASC)) continue;

		FGameplayEffectContextHandle ContextHandle = PlayerASC->MakeEffectContext();
		ContextHandle.AddHitResult(Hit);

		FGameplayEventData Payload;
		Payload.Target = PlayerCharacter;
		Payload.ContextHandle = ContextHandle;
		Payload.Instigator = MeshComp->GetOwner();

		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(MeshComp->GetOwner(), GCTags::GCEvents::GCEnemy::MeleeTraceHit, Payload);;
	}
}
