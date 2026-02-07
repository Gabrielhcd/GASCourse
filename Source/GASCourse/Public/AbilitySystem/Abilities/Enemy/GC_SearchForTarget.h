// Copyright VanHoemhein

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/GC_GameplayAbility.h"
#include "GC_SearchForTarget.generated.h"

namespace EPathFollowingResult
{
	enum Type : int;
}

class AGC_BaseCharacter;
class AAIController;
class AGC_EnemyCharacter;
class UGC_WaitGameplayEvent;
class UAbilityTask_WaitDelay;
class UAITask_MoveTo;

UCLASS()
class GASCOURSE_API UGC_SearchForTarget : public UGC_GameplayAbility
{
	GENERATED_BODY()

public:
	UGC_SearchForTarget();

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	TWeakObjectPtr<AGC_EnemyCharacter> OwningEnemy;
	TWeakObjectPtr<AAIController> OwningAIController;
	TWeakObjectPtr<AGC_BaseCharacter> TargetBaseCharacter;

private:
	UPROPERTY()
	TObjectPtr<UGC_WaitGameplayEvent> WaitGameplayEventTask;

	UPROPERTY()
	TObjectPtr<UAbilityTask_WaitDelay> SearchDelayTask;

	UPROPERTY()
	TObjectPtr<UAbilityTask_WaitDelay> AttackDelayTask;

	UPROPERTY()
	TObjectPtr<UAITask_MoveTo> MoveToLocationOrActorTask;
	
	void StartSearch();

	UFUNCTION()
	void EndAttackEventReceived(FGameplayEventData Payload);

	UFUNCTION()
	void Search();

	UFUNCTION()
	void MoveToTargetAndAttack();

	UFUNCTION()
	void AttackTarget(TEnumAsByte<EPathFollowingResult::Type> Result, AAIController* Controller);

	UFUNCTION()
	void Attack();

};
