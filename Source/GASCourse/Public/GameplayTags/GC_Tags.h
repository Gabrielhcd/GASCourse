#pragma once

#include "CoreMinimal.h"
#include "NativeGameplayTags.h"

namespace GCTags
{
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(None);
	namespace SetByCaller
	{
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Projectile);
	}
	namespace GCAbilities
	{
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Primary);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Secondary);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Tertiary);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Death);

		namespace GCEnemy
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attack);
		}

		namespace GCActions
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(ActivateOnGiven);
		}
		
	}

	namespace GCEvents
	{
		namespace GCPlayer
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(HitReact);
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Death);
		}
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(KillScored);
		namespace GCEnemy
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(HitReact);
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(EndAttack);
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(MeleeTraceHit);
		}		
	}
	
}
