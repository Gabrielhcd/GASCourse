// Copyright VanHoemhein

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "GC_BaseCharacter.generated.h"

namespace GASTags
{
	extern GASCOURSE_API const FName Player;
}

struct FOnAttributeChangeData;
class UAttributeSet;
class UGameplayEffect;
class UGameplayAbility;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FASCInitialize, UAbilitySystemComponent*, ASC, UAttributeSet*, AS);

UCLASS(Abstract)
class GASCOURSE_API AGC_BaseCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AGC_BaseCharacter();
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	//Getters and setters
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual UAttributeSet* GetAttributeSet() const {return nullptr;	};
	bool GetIsAlive() const {return bIsAlive; }
	void SetIsAlive(bool bAliveStatus) {bIsAlive = bAliveStatus;}

	UPROPERTY(BlueprintAssignable)
	FASCInitialize OnASCInitialize;

	UFUNCTION(BlueprintCallable, Category = "GASCourse|Death")
	virtual void HandleRespawn();

	UFUNCTION(BLueprintCallable, Category = "GASCourse|Attributes")
	void ResetAttributes();

	UFUNCTION(BlueprintImplementableEvent)
	void RotateToTarget(AActor* RotateTarget);

	UPROPERTY(EditAnywhere, Category = "GASCourse|AI")
	float SearchRange{1000.f};
	
protected:
	void GiveStartupAbilities();
	void InitializeAttributes() const;
	void OnHealthChange(const FOnAttributeChangeData& AttributeChangeData);
	virtual void HandleDeath();
private:

	UPROPERTY(EditAnywhere, Category = "GASCourse|Abilities")
	TArray<TSubclassOf<UGameplayAbility>> StartupAbilities;

	UPROPERTY(EditAnywhere, Category = "GASCourse|Effects")
	TSubclassOf<UGameplayEffect> InitializeAttributesEffect;

	UPROPERTY(BlueprintReadOnly, meta=(AllowPrivateAccess = "true"), Replicated)
	bool bIsAlive = true;

	UPROPERTY(EditDefaultsOnly, Category = "GASCourse|Effects")
	TSubclassOf<UGameplayEffect> ResetAttributesEffect;
	
};
