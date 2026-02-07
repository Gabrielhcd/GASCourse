// Copyright VanHoemhein

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GC_PlayerController.generated.h"

class UInputMappingContext;
class UInputAction;

struct FInputActionValue;
struct FGameplayTag;

UCLASS()
class GASCOURSE_API AGC_PlayerController : public APlayerController
{
	GENERATED_BODY()

protected:

	virtual void SetupInputComponent() override;

private:

	//Movement IA Functions
	void Jump();
	void StopJumping();
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);

	//Abilities IA Functions
	void Primary();
	void Secondary();
	void Tertiary();

	//Ability handling
	void ActivateAbility(const FGameplayTag& AbilityTag) const;

	bool IsAlive() const;

	//Movement IA Variables
	UPROPERTY(EditDefaultsOnly, Category = "GASCourse|Input")
	TArray<TObjectPtr<UInputMappingContext>> InputMappingContexts;

	UPROPERTY(EditDefaultsOnly, Category = "GASCourse|Input|Movement")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditDefaultsOnly, Category = "GASCourse|Input|Movement")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "GASCourse|Input|Movement")
	TObjectPtr<UInputAction> LookAction;

	//Abilities IA Variables
	UPROPERTY(EditDefaultsOnly, Category = "GASCourse|Input|Abilities")
	TObjectPtr<UInputAction> PrimaryAction;

	UPROPERTY(EditDefaultsOnly, Category = "GASCourse|Input|Abilities")
	TObjectPtr<UInputAction> SecondaryAction;

	UPROPERTY(EditDefaultsOnly, Category = "GASCourse|Input|Abilities")
	TObjectPtr<UInputAction> TertiaryAction;
};
