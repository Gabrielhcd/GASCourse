#include "GameplayTags/GC_Tags.h"

namespace GCTags
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(None, "GCTags.None", "None");
	namespace SetByCaller
	{
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Projectile, "GCTags.SetByCaller.Projectile", "Tag for SetByCaller for Projectiles");
	}
	namespace GCAbilities
	{
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Primary, "GCTags.GCAbilities.Primary", "Tag for primary ability");
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Secondary, "GCTags.GCAbilities.Secondary", "Tag for secondary ability");
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Tertiary, "GCTags.GCAbilities.Tertiary", "Tag for tertiary ability");
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Death, "GCTags.GCAbilities.Death", "Tag for character death");

		namespace GCEnemy
		{
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attack, "GCTags.GCAbilities.GCEnemy.Attack", "Enemy attack tag");
		}

		namespace GCActions
		{
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(ActivateOnGiven, "GCTags.GCAbilities.GCActions.ActivateOnGiven", "Tag for abilities that activate immediately once given");
		}
	}
	namespace GCEvents
	{
		namespace GCPlayer
		{
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(HitReact, "GCTags.GCEvents.GCPlayer.HitReact", "Tag to mark when player react when hit");
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(Death, "GCTags.GCEvents.GCPlayer.Death", "Tag to mark the death of player");
		}
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(KillScored, "GCTags.GCEvents.KillScored", "Tag to mark killscored event");
		namespace GCEnemy
		{
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(HitReact, "GCTags.GCEvents.GCEnemy.HitReact", "Tag to mark when enemies react when hit");
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(EndAttack, "GCTags.GCEvents.GCEnemy.EndAttack", "Tag to mark the end of attack");
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(MeleeTraceHit, "GCTags.GCEvents.GCEnemy.MeleeTraceHit", "Tag for melee trace hit");
		}		
	}
}