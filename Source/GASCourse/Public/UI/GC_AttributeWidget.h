// Copyright VanHoemhein

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/GC_AttributeSet.h"
#include "Blueprint/UserWidget.h"
#include "GC_AttributeWidget.generated.h"

/**
 * 
 */
UCLASS()
class GASCOURSE_API UGC_AttributeWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GASCourse|Attributes")
	FGameplayAttribute Attribute;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GASCourse|Attributes")
	FGameplayAttribute MaxAttribute;

	void OnAttributeChange(const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair, UGC_AttributeSet* AttributeSet, float OldValue);
	bool MatchesAttributes(const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair) const;

	UFUNCTION(BlueprintImplementableEvent, meta=(DisplayName = "On Attribute Change"))
	void BP_OnAttributeChange(float NewValue, float NewMaxValue, float OldValue);

	UPROPERTY(BlueprintReadOnly, Category = "GASCourse|Attributes")
	TWeakObjectPtr<AActor> AvatarActor;
};
