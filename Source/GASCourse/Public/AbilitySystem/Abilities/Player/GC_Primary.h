// Copyright VanHoemhein

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/GC_GameplayAbility.h"
#include "GC_Primary.generated.h"

/**
 * 
 */
UCLASS()
class GASCOURSE_API UGC_Primary : public UGC_GameplayAbility
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="GASCourse|Abilities")
	void SendHitReactEventToActors(const TArray<AActor*>& ActorsHit);

protected:
	//HitBox stats
	UPROPERTY(BlueprintReadOnly, Category="GASCourse|Abilities")
	float HitBoxRadius = 100.f;

	UPROPERTY(BlueprintReadOnly, Category="GASCourse|Abilities")
	float HitBoxForwardOffset = 200.f;

	UPROPERTY(BlueprintReadOnly, Category="GASCourse|Abilities")
	float HitBoxElevationOffset = 20.f;
	
	
};
