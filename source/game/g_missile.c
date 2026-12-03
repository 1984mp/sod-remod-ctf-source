/*
===========================================================================
Copyright (C) 1999-2005 Id Software, Inc.

This file is part of Quake III Arena source code.

Quake III Arena source code is free software; you can redistribute it
and/or modify it under the terms of the GNU General Public License as
published by the Free Software Foundation; either version 2 of the License,
or (at your option) any later version.

Quake III Arena source code is distributed in the hope that it will be
useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with Foobar; if not, write to the Free Software
Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
===========================================================================
*/
//
#include "g_local.h"

#define	MISSILE_PRESTEP_TIME	50
void G_ExplodeMissile( gentity_t *ent );
gentity_t *fire_grenade (gentity_t *self, vec3_t start, vec3_t dir);
/*
================
G_BounceMissile

================
*/
void G_BounceMissile( gentity_t *ent, trace_t *trace ) {
	vec3_t	velocity;
	float	dot;
	int		hitTime;

	// reflect the velocity on the trace plane
	hitTime = level.previousTime + ( level.time - level.previousTime ) * trace->fraction;
	BG_EvaluateTrajectoryDelta( &ent->s.pos, hitTime, velocity );
	dot = DotProduct( velocity, trace->plane.normal );
	VectorMA( velocity, -2*dot, trace->plane.normal, ent->s.pos.trDelta );

	if ( ent->s.eFlags & EF_BOUNCE_HALF ) {
		VectorScale( ent->s.pos.trDelta, 0.65, ent->s.pos.trDelta );
		// check for stop
		if ( trace->plane.normal[2] > 0.2 && VectorLength( ent->s.pos.trDelta ) < 40 ) {
			G_SetOrigin( ent, trace->endpos );
			return;
		}
	}

	VectorAdd( ent->r.currentOrigin, trace->plane.normal, ent->r.currentOrigin);
	VectorCopy( ent->r.currentOrigin, ent->s.pos.trBase );
	ent->s.pos.trTime = level.time;
}


/*
================
G_SodBfgPhysics
Unsuccessful SoD restoration, what it does: ground/wall sliding, interesting code.
================
*/

/* void G_SodBfgPhysics( gentity_t *ent, vec3_t origin,
                      vec3_t impactNormal ) {

    gentity_t *victim;
    usercmd_t *cmd;
    
    
    
    vec3_t bfgDir, reflectedDir, pullDir, pullNormal;
    float bfgDot;
    float pullStrength;

    vec3_t v;
    vec3_t forward;
    vec3_t flatAngles, cmdForward, cmdRight;
    vec3_t normal, zipDir, cmdDir, push_vec;

    float dist;
    float dot;
    float zipLength;
    float cmdStrength;
    float zipStrength;

    victim = ent->parent;

    if ( !victim || !victim->client ) {
        return;
    }

    // Check distance from explosion to shooter
    VectorSubtract( victim->r.currentOrigin, origin, v );
    dist = VectorLength( v );

    if ( dist >= 45.0f ) {
        return;
    }

    cmd = &victim->client->pers.cmd;

    // =====================================
    // CAMERA DIRECTION
    // =====================================

    AngleVectors(
        victim->client->ps.viewangles,
        forward,
        NULL,
        NULL
    );

    // =====================================
    // SURFACE NORMAL
    // =====================================

    VectorCopy( impactNormal, normal );

    if ( VectorNormalize( normal ) < 0.001f ) {
        return;
    }

    // =====================================
    // ZIP DIRECTION FROM CAMERA
    // =====================================

    VectorCopy( forward, zipDir );

    dot = DotProduct( zipDir, normal );

    VectorMA(
        zipDir,
        -dot,
        normal,
        zipDir
    );

    // =====================================
    // ZIP STRENGTH FROM CAMERA ANGLE
    // =====================================

    zipLength = VectorLength( zipDir );

    if ( zipLength > 1.0f ) {
        zipLength = 1.0f;
    }

    // Inverted angle strength
    // 0 degrees = 100%
    // 90 degrees = 0%

    zipStrength = 1.0f - zipLength;

    // =====================================
    // WASD DIRECTION
    // =====================================

    VectorCopy(
        victim->client->ps.viewangles,
        flatAngles
    );

    flatAngles[0] = 0;
    flatAngles[2] = 0;

    AngleVectors(
        flatAngles,
        cmdForward,
        cmdRight,
        NULL
    );

    VectorClear( cmdDir );

    // Inverted WASD
    VectorMA(
        cmdDir,
        -cmd->forwardmove / 127.0f,
        cmdForward,
        cmdDir
    );

    VectorMA(
        cmdDir,
        -cmd->rightmove / 127.0f,
        cmdRight,
        cmdDir
    );

    // Project WASD onto the surface
    dot = DotProduct( cmdDir, normal );

    VectorMA(
        cmdDir,
        -dot,
        normal,
        cmdDir
    );

    cmdStrength = VectorLength( cmdDir );

    // =====================================
    // COMBINE DIRECTIONS
    // =====================================

    // WASD changes direction only.
    // It does NOT change ZIP strength.

    if ( cmdStrength > 0.001f ) {
        VectorAdd( zipDir, cmdDir, zipDir );
    }

    if ( VectorNormalize( zipDir ) < 0.001f ) {
        return;
    }

    if ( zipStrength < 0.001f ) {
        return;
    }

    // =====================================
    // APPLY ZIP IMPULSE
    // =====================================

    VectorScale(
        zipDir,
        -2500.0f * zipStrength,
        push_vec
    );

    VectorAdd(
        victim->client->ps.velocity,
        push_vec,
        victim->client->ps.velocity
    );
    
    // Get actual BFG projectile direction
    VectorCopy( ent->s.pos.trDelta, bfgDir );
    
    if ( VectorNormalize( bfgDir ) > 0.001f ) {
        
        VectorCopy( impactNormal, pullNormal );
        
        if ( VectorNormalize( pullNormal ) > 0.001f ) {
            
            bfgDot = DotProduct( bfgDir, pullNormal );
            
            // Make normal face incoming BFG
            if ( bfgDot > 0.0f ) {
                VectorInverse( pullNormal );
                bfgDot = -bfgDot;
            }

            // Calculate reflected BFG direction
            VectorMA(
                bfgDir,
                -2.0f * bfgDot,
                pullNormal,
                reflectedDir
            );
            
            // Reverse reflected direction
            // Pull towards the surface
            VectorInverse( reflectedDir );
            VectorNormalize( reflectedDir );
            // Pull strength
            pullStrength = 1000.0f * -bfgDot;
            VectorScale(
                reflectedDir,
                pullStrength,
                pullDir
            );
            
            // Гасим встречную инерцию для резкости притяжения впритык
            victim->client->ps.velocity[0] *= 0.2f;
            victim->client->ps.velocity[1] *= 0.2f;
            
            
            // Apply additional impulse
            VectorAdd(
                victim->client->ps.velocity,
                pullDir,
                victim->client->ps.velocity
            );

            // ВАЖНО: Включаем кнокбэк и таймер, чтобы трение земли 
            // не обнуляло скорость на первой же миллисекунде!
            victim->client->ps.pm_time = 700;
            victim->client->ps.pm_flags |= PMF_TIME_KNOCKBACK;
        }
    }
}
 */
 
/*
================
G_SodBfgCluster
Unsuccessful SoD restoration, what it does: ground/wall sliding, interesting code.
================
*/
/* void G_SodBfgCluster( gentity_t *ent, vec3_t origin ) {
	vec3_t		dir, spawnPoint, shrapnelVel;
	gentity_t	*gran;
	int			i;

	VectorCopy( ent->s.pos.trDelta, dir );
	VectorNormalize( dir );
	VectorMA( origin, -8, dir, spawnPoint );

	for ( i = 0; i < 4; i++ ) { // Вернули 4-6 гранат по тестам
		shrapnelVel[0] = crandom() * 400;
		shrapnelVel[1] = crandom() * 400;
		shrapnelVel[2] = 250 + ( random() * 250 );

		gran = fire_grenade( ent->parent, spawnPoint, shrapnelVel );
		if ( gran ) {
			gran->damage = 60;
			gran->splashDamage = 60;
			gran->nextthink = level.time + 600 + ( rand() % 400 );
		}
	}
	trap_SendServerCommand( -1, "cp \"SOD BFG TRICK & CLUSTER\n\"" );
}
*/

/*
================
G_ExplodeMissile

Explode a missile without an impact
================
*/

// SoD ReMoD CTF ROCKET VAMPIRISM
#define SOD_ROCKET_VAMPIRISM_PERCENT 50

void G_ExplodeMissile( gentity_t *ent ) {
	vec3_t		dir;
	vec3_t		origin;
    
    // SoD ReMoD CTF ROCKET VAMPIRISM
    gentity_t *owner;
    int heal;
    int maxHealth;
    
/*     // Debug
    int oldHealth;
    int vampHeal;
    int killBonus;
    int requestedHeal;
    int appliedHeal; */

	BG_EvaluateTrajectory( &ent->s.pos, level.time, origin );
	SnapVector( origin );
	G_SetOrigin( ent, origin );

	// we don't have a valid direction, so just point straight up
	dir[0] = dir[1] = 0;
	dir[2] = 1;

	ent->s.eType = ET_GENERAL;
	G_AddEvent( ent, EV_MISSILE_MISS, DirToByte( dir ) );
    
    // SoD ReMoD CTF (little hack) volume restoration for BFG fragments
    if ( (ent->flags & SOD_BFG_FRAGMENT_FLAG) && ent->count > 0 ) {
        static int sodBfgExplosionSound = 0;

        if ( !sodBfgExplosionSound ) {
            sodBfgExplosionSound = G_SoundIndex(
                "sound/weapons/rocket/rocklx1a.wav"
            );
        }

        if ( sodBfgExplosionSound ) {
            G_Sound( ent, CHAN_AUTO, sodBfgExplosionSound );
        }
    }

	ent->freeAfterEvent = qtrue;
    
    // SoD ReMoD CTF
    if ( ent->splashDamage ) {
        G_RadiusDamage(
            origin,
            ent->parent,
            ent,
            ent->splashDamage,
            ent->splashRadius,
            NULL,
            ent->splashMethodOfDeath
        );
    }
     
    // =====================================
    // SoD ReMoD CTF ROCKET VAMPIRISM REWARD
    // =====================================

    if (
        ent->s.weapon == WP_ROCKET_LAUNCHER &&
        ent->parent &&
        ent->parent->client
    ) {
        owner = ent->parent;

        if ( owner->health > 0 ) {

            // Vampirism from all enemies
            heal = ent->sodRocketVampDamage *
                SOD_ROCKET_VAMPIRISM_PERCENT / 100;

            // +150 HP for each enemy killed
             heal += ent->sodRocketKillCount * 150;

            if ( heal > 0 ) {

                maxHealth = owner->client->ps.stats[STAT_MAX_HEALTH];

                owner->health += heal;

                if ( owner->health > maxHealth ) {
                    owner->health = maxHealth;
                }

                owner->client->ps.stats[STAT_HEALTH] =
                    owner->health;
            }
        }
    }
    
/*     // =====================================
    // SoD ROCKET FINAL REWARD DEBUG
    // =====================================

    if (
        ent->s.weapon == WP_ROCKET_LAUNCHER &&
        ent->parent &&
        ent->parent->client
    ) {
        owner = ent->parent;

        if ( owner->health > 0 ) {

            oldHealth = owner->health;

            // Vampirism
            vampHeal = ent->sodRocketVampDamage *
                SOD_ROCKET_VAMPIRISM_PERCENT / 100;

            // Kill reward
            killBonus = ent->sodRocketKillCount * 150;

            requestedHeal = vampHeal + killBonus;

            maxHealth = owner->client->ps.stats[STAT_MAX_HEALTH];

            owner->health += requestedHeal;

            if ( owner->health > maxHealth ) {
                owner->health = maxHealth;
            }

            appliedHeal = owner->health - oldHealth;

            owner->client->ps.stats[STAT_HEALTH] =
                owner->health;

            G_Printf(
                "\n^2========== SOD ROCKET REWARD ==========^7\n"
                "Owner:             %d\n"
                "HP before:         %d\n"
                "Max HP:            %d\n"
                "Accumulated damage:%d\n"
                "Vampirism:         +%d HP\n"
                "Kills:             %d\n"
                "Kill bonus:        +%d HP\n"
                "Requested healing: +%d HP\n"
                "Actually restored: +%d HP\n"
                "HP after:          %d\n"
                "^2=======================================^7\n\n",
                owner->s.number,
                oldHealth,
                maxHealth,
                ent->sodRocketVampDamage,
                vampHeal,
                ent->sodRocketKillCount,
                killBonus,
                requestedHeal,
                appliedHeal,
                owner->health
            );
        }
    } */
    
	trap_LinkEntity( ent );
}


// =====================================
// SoD ReMoD CTF SPAWN ONE FRAGMENT
// =====================================
static void G_SodBfgSpawnFragment(
    gentity_t *owner,
    vec3_t origin,
    vec3_t direction,
    int fragmentIndex // parameter for (little hack) volume restoration
) {
    gentity_t *frag;
    vec3_t dir;

    if ( !owner ) {
        return;
    }

    VectorCopy( direction, dir );

    if ( VectorNormalize( dir ) < 0.001f ) {
        return;
    }

    frag = G_Spawn();
    
    frag->count = fragmentIndex; // (little hack) volume restoration

    frag->classname = "grenade";

    frag->think = G_ExplodeMissile;
    frag->nextthink = level.time + 50;

    frag->s.eType = ET_MISSILE;
    frag->s.weapon = WP_GRENADE_LAUNCHER;

    frag->r.svFlags = SVF_USE_CURRENT_ORIGIN;
    frag->r.ownerNum = owner->s.number;

    frag->parent = owner;

    frag->flags |= SOD_BFG_FRAGMENT_FLAG;

    frag->clipmask = 0x06000001;

    frag->damage = 35;
    frag->splashDamage = 35;
    frag->splashRadius = 150;

    frag->methodOfDeath = MOD_BFG;
    frag->splashMethodOfDeath = MOD_BFG_SPLASH;

    // Original gravity trajectory
    frag->s.pos.trType = TR_GRAVITY;
    frag->s.pos.trTime = level.time - 50;

    VectorCopy( origin, frag->s.pos.trBase );
    VectorCopy( origin, frag->r.currentOrigin );

    VectorScale(
        dir,
        700.0f, // speed
        frag->s.pos.trDelta
    );

    trap_LinkEntity( frag );
}


// =====================================
// SoD ReMoD CTF FOUR-FRAGMENT CLUSTER
// =====================================
static void G_SodBfgCluster(
    gentity_t *ent,
    trace_t *trace
) {
    vec3_t dir;
    vec3_t normal;

    vec3_t reflectedDir;
    vec3_t right;
    vec3_t up;

    vec3_t fragmentDir[4];

    float dot;
    int impactTime;

    if ( !ent || !ent->parent || !trace ) {
        return;
    }

    // Calculate exact impact time
    impactTime = level.previousTime +
        (int)(
            (level.time - level.previousTime) *
            trace->fraction
        );

    // Actual BFG velocity at impact
    BG_EvaluateTrajectoryDelta(
        &ent->s.pos,
        impactTime,
        dir
    );

    if ( VectorNormalize( dir ) < 0.001f ) {
        return;
    }

    VectorCopy( trace->plane.normal, normal );

    if ( VectorNormalize( normal ) < 0.001f ) {
        return;
    }

    // reflection
    dot = DotProduct( dir, normal );

    VectorMA(
        dir,
        -1.3f * dot,
        normal,
        reflectedDir
    );

    if ( VectorNormalize( reflectedDir ) < 0.001f ) {
        return;
    }

    // Build surface basis
    MakeNormalVectors(
        normal,
        right,
        up
    );

    // Four fragment directions

    VectorCopy( reflectedDir, fragmentDir[0] );
    VectorMA( fragmentDir[0],  0.5f, right, fragmentDir[0] );

    VectorCopy( reflectedDir, fragmentDir[1] );
    VectorMA( fragmentDir[1],  0.5f, up, fragmentDir[1] );

    VectorCopy( reflectedDir, fragmentDir[2] );
    VectorMA( fragmentDir[2], -0.5f, right, fragmentDir[2] );

    VectorCopy( reflectedDir, fragmentDir[3] );
    VectorMA( fragmentDir[3], -0.5f, up, fragmentDir[3] );

    // Spawn four original fragments

    G_SodBfgSpawnFragment(
        ent->parent,
        trace->endpos,
        fragmentDir[0], 0 // counter for (little hack) volume restoration
    );

    G_SodBfgSpawnFragment(
        ent->parent,
        trace->endpos,
        fragmentDir[1], 1 // counter for (little hack) volume restoration
    );

    G_SodBfgSpawnFragment(
        ent->parent,
        trace->endpos,
        fragmentDir[2], 2 // counter for (little hack) volume restoration
    );

    G_SodBfgSpawnFragment(
        ent->parent,
        trace->endpos,
        fragmentDir[3], 3 // counter for (little hack) volume restoration
    );
}

#ifdef MISSIONPACK
/*
================
ProximityMine_Explode
================
*/
static void ProximityMine_Explode( gentity_t *mine ) {
	G_ExplodeMissile( mine );
	// if the prox mine has a trigger free it
	if (mine->activator) {
		G_FreeEntity(mine->activator);
		mine->activator = NULL;
	}
}

/*
================
ProximityMine_Die
================
*/
static void ProximityMine_Die( gentity_t *ent, gentity_t *inflictor, gentity_t *attacker, int damage, int mod ) {
	ent->think = ProximityMine_Explode;
	ent->nextthink = level.time + 1;
}

/*
================
ProximityMine_Trigger
================
*/
void ProximityMine_Trigger( gentity_t *trigger, gentity_t *other, trace_t *trace ) {
	vec3_t		v;
	gentity_t	*mine;

	if( !other->client ) {
		return;
	}

	// trigger is a cube, do a distance test now to act as if it's a sphere
	VectorSubtract( trigger->s.pos.trBase, other->s.pos.trBase, v );
	if( VectorLength( v ) > trigger->parent->splashRadius ) {
		return;
	}


	if ( g_gametype.integer >= GT_TEAM ) {
		// don't trigger same team mines
		if (trigger->parent->s.generic1 == other->client->sess.sessionTeam) {
			return;
		}
	}

	// ok, now check for ability to damage so we don't get triggered thru walls, closed doors, etc...
	if( !CanDamage( other, trigger->s.pos.trBase ) ) {
		return;
	}

	// trigger the mine!
	mine = trigger->parent;
	mine->s.loopSound = 0;
	G_AddEvent( mine, EV_PROXIMITY_MINE_TRIGGER, 0 );
	mine->nextthink = level.time + 500;

	G_FreeEntity( trigger );
}

/*
================
ProximityMine_Activate
================
*/
static void ProximityMine_Activate( gentity_t *ent ) {
	gentity_t	*trigger;
	float		r;

	ent->think = ProximityMine_Explode;
	ent->nextthink = level.time + g_proxMineTimeout.integer;

	ent->takedamage = qtrue;
	ent->health = 1;
	ent->die = ProximityMine_Die;

	ent->s.loopSound = G_SoundIndex( "sound/weapons/proxmine/wstbtick.wav" );

	// build the proximity trigger
	trigger = G_Spawn ();

	trigger->classname = "proxmine_trigger";

	r = ent->splashRadius;
	VectorSet( trigger->r.mins, -r, -r, -r );
	VectorSet( trigger->r.maxs, r, r, r );

	G_SetOrigin( trigger, ent->s.pos.trBase );

	trigger->parent = ent;
	trigger->r.contents = CONTENTS_TRIGGER;
	trigger->touch = ProximityMine_Trigger;

	trap_LinkEntity (trigger);

	// set pointer to trigger so the entity can be freed when the mine explodes
	ent->activator = trigger;
}

/*
================
ProximityMine_ExplodeOnPlayer
================
*/
static void ProximityMine_ExplodeOnPlayer( gentity_t *mine ) {
	gentity_t	*player;

	player = mine->enemy;
	player->client->ps.eFlags &= ~EF_TICKING;

	if ( player->client->invulnerabilityTime > level.time ) {
		G_Damage( player, mine->parent, mine->parent, vec3_origin, mine->s.origin, 1000, DAMAGE_NO_KNOCKBACK, MOD_JUICED );
		player->client->invulnerabilityTime = 0;
		G_TempEntity( player->client->ps.origin, EV_JUICED );
	}
	else {
		G_SetOrigin( mine, player->s.pos.trBase );
		// make sure the explosion gets to the client
		mine->r.svFlags &= ~SVF_NOCLIENT;
		mine->splashMethodOfDeath = MOD_PROXIMITY_MINE;
		G_ExplodeMissile( mine );
	}
}

/*
================
ProximityMine_Player
================
*/
static void ProximityMine_Player( gentity_t *mine, gentity_t *player ) {
	if( mine->s.eFlags & EF_NODRAW ) {
		return;
	}

	G_AddEvent( mine, EV_PROXIMITY_MINE_STICK, 0 );

	if( player->s.eFlags & EF_TICKING ) {
		player->activator->splashDamage += mine->splashDamage;
		player->activator->splashRadius *= 1.50;
		mine->think = G_FreeEntity;
		mine->nextthink = level.time;
		return;
	}

	player->client->ps.eFlags |= EF_TICKING;
	player->activator = mine;

	mine->s.eFlags |= EF_NODRAW;
	mine->r.svFlags |= SVF_NOCLIENT;
	mine->s.pos.trType = TR_LINEAR;
	VectorClear( mine->s.pos.trDelta );

	mine->enemy = player;
	mine->think = ProximityMine_ExplodeOnPlayer;
	if ( player->client->invulnerabilityTime > level.time ) {
		mine->nextthink = level.time + 2 * 1000;
	}
	else {
		mine->nextthink = level.time + 10 * 1000;
	}
}
#endif

/*
================
G_MissileImpact
================
*/
void G_MissileImpact( gentity_t *ent, trace_t *trace ) {
	gentity_t		*other;
	qboolean		hitClient = qfalse;
#ifdef MISSIONPACK
	vec3_t			forward, impactpoint, bouncedir;
	int				eFlags;
#endif
	other = &g_entities[trace->entityNum];

	// check for bounce
	if ( !other->takedamage &&
		( ent->s.eFlags & ( EF_BOUNCE | EF_BOUNCE_HALF ) ) ) {
		G_BounceMissile( ent, trace );
		G_AddEvent( ent, EV_GRENADE_BOUNCE, 0 );
		return;
	}

    // SoD ReMoD CTF
    if ( ent->s.weapon == WP_BFG ) {

        G_SodBfgCluster(
            ent,
            trace
        );
    }

#ifdef MISSIONPACK
	if ( other->takedamage ) {
		if ( ent->s.weapon != WP_PROX_LAUNCHER ) {
			if ( other->client && other->client->invulnerabilityTime > level.time ) {
				//
				VectorCopy( ent->s.pos.trDelta, forward );
				VectorNormalize( forward );
				if (G_InvulnerabilityEffect( other, forward, ent->s.pos.trBase, impactpoint, bouncedir )) {
					VectorCopy( bouncedir, trace->plane.normal );
					eFlags = ent->s.eFlags & EF_BOUNCE_HALF;
					ent->s.eFlags &= ~EF_BOUNCE_HALF;
					G_BounceMissile( ent, trace );
					ent->s.eFlags |= eFlags;
				}
				ent->target_ent = other;
				return;
			}
		}
	}
#endif
	// impact damage
	if (other->takedamage) {
		// FIXME: wrong damage direction?
		if ( ent->damage ) {
			vec3_t	velocity;

			if( LogAccuracyHit( other, &g_entities[ent->r.ownerNum] ) ) {
				g_entities[ent->r.ownerNum].client->accuracy_hits++;
				hitClient = qtrue;
			}
			BG_EvaluateTrajectoryDelta( &ent->s.pos, level.time, velocity );
			if ( VectorLength( velocity ) == 0 ) {
				velocity[2] = 1;	// stepped on a grenade
			}
			G_Damage (other, ent, &g_entities[ent->r.ownerNum], velocity,
				ent->s.origin, ent->damage, 
				0, ent->methodOfDeath);
		}
	}

#ifdef MISSIONPACK
	if( ent->s.weapon == WP_PROX_LAUNCHER ) {
		if( ent->s.pos.trType != TR_GRAVITY ) {
			return;
		}

		// if it's a player, stick it on to them (flag them and remove this entity)
		if( other->s.eType == ET_PLAYER && other->health > 0 ) {
			ProximityMine_Player( ent, other );
			return;
		}

		SnapVectorTowards( trace->endpos, ent->s.pos.trBase );
		G_SetOrigin( ent, trace->endpos );
		ent->s.pos.trType = TR_STATIONARY;
		VectorClear( ent->s.pos.trDelta );

		G_AddEvent( ent, EV_PROXIMITY_MINE_STICK, trace->surfaceFlags );

		ent->think = ProximityMine_Activate;
		ent->nextthink = level.time + 2000;

		vectoangles( trace->plane.normal, ent->s.angles );
		ent->s.angles[0] += 90;

		// link the prox mine to the other entity
		ent->enemy = other;
		ent->die = ProximityMine_Die;
		VectorCopy(trace->plane.normal, ent->movedir);
		VectorSet(ent->r.mins, -4, -4, -4);
		VectorSet(ent->r.maxs, 4, 4, 4);
		trap_LinkEntity(ent);

		return;
	}
#endif

	if (!strcmp(ent->classname, "hook")) {
		gentity_t *nent;
		vec3_t v;

		nent = G_Spawn();
		if ( other->takedamage && other->client ) {

			G_AddEvent( nent, EV_MISSILE_HIT, DirToByte( trace->plane.normal ) );
			nent->s.otherEntityNum = other->s.number;

			ent->enemy = other;

			v[0] = other->r.currentOrigin[0] + (other->r.mins[0] + other->r.maxs[0]) * 0.5;
			v[1] = other->r.currentOrigin[1] + (other->r.mins[1] + other->r.maxs[1]) * 0.5;
			v[2] = other->r.currentOrigin[2] + (other->r.mins[2] + other->r.maxs[2]) * 0.5;

			SnapVectorTowards( v, ent->s.pos.trBase );	// save net bandwidth
		} else {
			VectorCopy(trace->endpos, v);
			G_AddEvent( nent, EV_MISSILE_MISS, DirToByte( trace->plane.normal ) );
			ent->enemy = NULL;
		}

		SnapVectorTowards( v, ent->s.pos.trBase );	// save net bandwidth

		nent->freeAfterEvent = qtrue;
		// change over to a normal entity right at the point of impact
		nent->s.eType = ET_GENERAL;
		ent->s.eType = ET_GRAPPLE;

		G_SetOrigin( ent, v );
		G_SetOrigin( nent, v );

		ent->think = Weapon_HookThink;
		ent->nextthink = level.time + FRAMETIME;

		ent->parent->client->ps.pm_flags |= PMF_GRAPPLE_PULL;
		VectorCopy( ent->r.currentOrigin, ent->parent->client->ps.grapplePoint);

		trap_LinkEntity( ent );
		trap_LinkEntity( nent );

		return;
	}

	// is it cheaper in bandwidth to just remove this ent and create a new
	// one, rather than changing the missile into the explosion?

	if ( other->takedamage && other->client ) {
		G_AddEvent( ent, EV_MISSILE_HIT, DirToByte( trace->plane.normal ) );
		ent->s.otherEntityNum = other->s.number;
	} else if( trace->surfaceFlags & SURF_METALSTEPS ) {
		G_AddEvent( ent, EV_MISSILE_MISS_METAL, DirToByte( trace->plane.normal ) );
	} else {
		G_AddEvent( ent, EV_MISSILE_MISS, DirToByte( trace->plane.normal ) );
	}
	ent->freeAfterEvent = qtrue;

	// change over to a normal entity right at the point of impact
	ent->s.eType = ET_GENERAL;

	SnapVectorTowards( trace->endpos, ent->s.pos.trBase );	// save net bandwidth

	G_SetOrigin( ent, trace->endpos );
	
    // SoD ReMoD CTF Splash damage
    if ( ent->splashDamage ) {
        if ( G_RadiusDamage(
            trace->endpos,              // 1. origin
            ent->parent,                // 2. attacker
            ent,                        // 3. inflictor
            ent->splashDamage,          // 4. damage
            ent->splashRadius,          // 5. radius
            other,                      // 6. ignore
            ent->splashMethodOfDeath    // 7. mod
        ) ) {
            if ( !hitClient ) {
                g_entities[ent->r.ownerNum].client->accuracy_hits++;
            }
        }
    }

	trap_LinkEntity( ent );
}

/*
================
G_RunMissile
================
*/
void G_RunMissile( gentity_t *ent ) {
	vec3_t		origin;
	trace_t		tr;
	int			passent;

	// get current position
	BG_EvaluateTrajectory( &ent->s.pos, level.time, origin );

	// if this missile bounced off an invulnerability sphere
	if ( ent->target_ent ) {
		passent = ent->target_ent->s.number;
	}
#ifdef MISSIONPACK
	// prox mines that left the owner bbox will attach to anything, even the owner
	else if (ent->s.weapon == WP_PROX_LAUNCHER && ent->count) {
		passent = ENTITYNUM_NONE;
	}
#endif
	else {
		// ignore interactions with the missile owner
		passent = ent->r.ownerNum;
	}
	// trace a line from the previous position to the current position
	trap_Trace( &tr, ent->r.currentOrigin, ent->r.mins, ent->r.maxs, origin, passent, ent->clipmask );

	if ( tr.startsolid || tr.allsolid ) {
		// make sure the tr.entityNum is set to the entity we're stuck in
		trap_Trace( &tr, ent->r.currentOrigin, ent->r.mins, ent->r.maxs, ent->r.currentOrigin, passent, ent->clipmask );
		tr.fraction = 0;
	}
	else {
		VectorCopy( tr.endpos, ent->r.currentOrigin );
	}

	trap_LinkEntity( ent );

	if ( tr.fraction != 1 ) {
		// never explode or bounce on sky
		if ( tr.surfaceFlags & SURF_NOIMPACT ) {
			// If grapple, reset owner
			if (ent->parent && ent->parent->client && ent->parent->client->hook == ent) {
				ent->parent->client->hook = NULL;
			}
			G_FreeEntity( ent );
			return;
		}
		G_MissileImpact( ent, &tr );
		if ( ent->s.eType != ET_MISSILE ) {
			return;		// exploded
		}
	}
#ifdef MISSIONPACK
	// if the prox mine wasn't yet outside the player body
	if (ent->s.weapon == WP_PROX_LAUNCHER && !ent->count) {
		// check if the prox mine is outside the owner bbox
		trap_Trace( &tr, ent->r.currentOrigin, ent->r.mins, ent->r.maxs, ent->r.currentOrigin, ENTITYNUM_NONE, ent->clipmask );
		if (!tr.startsolid || tr.entityNum != ent->r.ownerNum) {
			ent->count = 1;
		}
	}
#endif
	// check think function after bouncing
	G_RunThink( ent );
}


//=============================================================================

/*
=================
fire_plasma

=================
*/
gentity_t *fire_plasma (gentity_t *self, vec3_t start, vec3_t dir) {
	gentity_t	*bolt;

	VectorNormalize (dir);

	bolt = G_Spawn();
	bolt->classname = "plasma";
	bolt->nextthink = level.time + 10000;
	bolt->think = G_ExplodeMissile;
	bolt->s.eType = ET_MISSILE;
	bolt->r.svFlags = SVF_USE_CURRENT_ORIGIN;
	bolt->s.weapon = WP_PLASMAGUN;
	bolt->r.ownerNum = self->s.number;
	bolt->parent = self;
	bolt->damage = 20;
	bolt->splashDamage = 15;
	bolt->splashRadius = 20;
	bolt->methodOfDeath = MOD_PLASMA;
	bolt->splashMethodOfDeath = MOD_PLASMA_SPLASH;
	bolt->clipmask = MASK_SHOT;
	bolt->target_ent = NULL;

	bolt->s.pos.trType = TR_LINEAR;
	bolt->s.pos.trTime = level.time - MISSILE_PRESTEP_TIME;		// move a bit on the very first frame
	VectorCopy( start, bolt->s.pos.trBase );
	VectorScale( dir, 2000, bolt->s.pos.trDelta );
	SnapVector( bolt->s.pos.trDelta );			// save net bandwidth

	VectorCopy (start, bolt->r.currentOrigin);

	return bolt;
}	

//=============================================================================


/*
=================
fire_grenade
=================
*/
gentity_t *fire_grenade (gentity_t *self, vec3_t start, vec3_t dir) {
	gentity_t	*bolt;

	VectorNormalize (dir);

	bolt = G_Spawn();
	bolt->classname = "grenade";
	bolt->nextthink = level.time + 2500;
	bolt->think = G_ExplodeMissile;
	bolt->s.eType = ET_MISSILE;
	bolt->r.svFlags = SVF_USE_CURRENT_ORIGIN;
	bolt->s.weapon = WP_GRENADE_LAUNCHER;
    // SoD ReMoD CTF
	// bolt->s.eFlags = EF_BOUNCE_HALF; // bounce off
	bolt->r.ownerNum = self->s.number;
	bolt->parent = self;
	bolt->damage = 150; // SoD ReMoD CTF
	bolt->splashDamage = 150; // SoD ReMoD CTF
	bolt->splashRadius = 150; // SoD ReMoD CTF
	bolt->methodOfDeath = MOD_GRENADE;
	bolt->splashMethodOfDeath = MOD_GRENADE_SPLASH;
	bolt->clipmask = MASK_SHOT;
	bolt->target_ent = NULL;

	bolt->s.pos.trType = TR_GRAVITY;
	bolt->s.pos.trTime = level.time - MISSILE_PRESTEP_TIME;		// move a bit on the very first frame
	VectorCopy( start, bolt->s.pos.trBase );
	VectorScale( dir, 700, bolt->s.pos.trDelta );
	SnapVector( bolt->s.pos.trDelta );			// save net bandwidth

	VectorCopy (start, bolt->r.currentOrigin);

	return bolt;
}

//=============================================================================


/*
=================
fire_bfg
=================
*/
gentity_t *fire_bfg (gentity_t *self, vec3_t start, vec3_t dir) {
	gentity_t	*bolt;

	VectorNormalize (dir);

	bolt = G_Spawn();
	bolt->classname = "bfg";
	bolt->nextthink = level.time + 10000;
	bolt->think = G_ExplodeMissile;
	bolt->s.eType = ET_MISSILE;
	bolt->r.svFlags = SVF_USE_CURRENT_ORIGIN;
	bolt->s.weapon = WP_BFG;
	bolt->r.ownerNum = self->s.number;
	bolt->parent = self;
	bolt->damage = 75; // SoD ReMoD CTF
	bolt->splashDamage = 50; // SoD ReMoD CTF
	bolt->splashRadius = 120;
	bolt->methodOfDeath = MOD_BFG;
	bolt->splashMethodOfDeath = MOD_BFG_SPLASH;
	bolt->clipmask = MASK_SHOT;
	bolt->target_ent = NULL;

	bolt->s.pos.trType = TR_LINEAR;
	bolt->s.pos.trTime = level.time - MISSILE_PRESTEP_TIME;		// move a bit on the very first frame
	VectorCopy( start, bolt->s.pos.trBase );
	VectorScale( dir, 2000, bolt->s.pos.trDelta );
	SnapVector( bolt->s.pos.trDelta );			// save net bandwidth
	VectorCopy (start, bolt->r.currentOrigin);

	return bolt;
}

//=============================================================================


/*
=================
fire_rocket
=================
*/
/* gentity_t *fire_rocket (gentity_t *self, vec3_t start, vec3_t dir) {
	gentity_t	*bolt;

	VectorNormalize (dir);

	bolt = G_Spawn();
	bolt->classname = "rocket";
	bolt->nextthink = level.time + 15000;
	bolt->think = G_ExplodeMissile;
	bolt->s.eType = ET_MISSILE;
	bolt->r.svFlags = SVF_USE_CURRENT_ORIGIN;
	bolt->s.weapon = WP_ROCKET_LAUNCHER;
	bolt->r.ownerNum = self->s.number;
	bolt->parent = self;
	bolt->damage = 100;
	bolt->splashDamage = 100;
	bolt->splashRadius = 120;
	bolt->methodOfDeath = MOD_ROCKET;
	bolt->splashMethodOfDeath = MOD_ROCKET_SPLASH;
	bolt->clipmask = MASK_SHOT;
	bolt->target_ent = NULL;

	bolt->s.pos.trType = TR_LINEAR;
	bolt->s.pos.trTime = level.time - MISSILE_PRESTEP_TIME;		// move a bit on the very first frame
	VectorCopy( start, bolt->s.pos.trBase );
	VectorScale( dir, 100, bolt->s.pos.trDelta ); //стандарт 900
	SnapVector( bolt->s.pos.trDelta );			// save net bandwidth
	VectorCopy (start, bolt->r.currentOrigin);

	return bolt;
} */


// SoD ReMoD CTF Historic Rocket!
gentity_t *fire_rocket (gentity_t *self, vec3_t start, vec3_t dir) {
    gentity_t *bolt;

    VectorNormalize(dir);

    bolt = G_Spawn();
    
    // SoD ReMoD CTF ROCKET VAMPIRISM
    bolt->sodRocketVampDamage = 0;
    bolt->sodRocketKillCount = 0;
    
    // SoD ReMoD CTF Smart Rocket Knockback
    bolt->sodRocketHitEnemy = qfalse;

    bolt->classname = "rocket";

    // Original Sod: immediate explosion
    bolt->nextthink = level.time;
    bolt->think = G_ExplodeMissile;

    bolt->s.eType = ET_MISSILE;
    bolt->r.svFlags = SVF_USE_CURRENT_ORIGIN;

    bolt->s.weapon = WP_ROCKET_LAUNCHER;

    bolt->r.ownerNum = self->s.number;
    bolt->parent = self;

    // Original Sod damage
    bolt->damage = 100; // прямой урон при столкновении с целью, не вызывается
    bolt->splashDamage = 75; // 100
    bolt->splashRadius = 120; // 120

    bolt->methodOfDeath = MOD_ROCKET;
    bolt->splashMethodOfDeath = MOD_ROCKET_SPLASH;

    bolt->clipmask = MASK_SHOT;
    bolt->target_ent = NULL;

    // Original Sod trajectory
    bolt->s.pos.trType = TR_LINEAR;
    bolt->s.pos.trTime = level.time - 50;

    VectorCopy(start, bolt->s.pos.trBase);

    // Original Sod: almost zero velocity
    VectorScale(dir, 1.0f, bolt->s.pos.trDelta);
    SnapVector(bolt->s.pos.trDelta);

    VectorCopy(start, bolt->r.currentOrigin);

    return bolt;
}

/*
=================
fire_grapple
=================
*/
gentity_t *fire_grapple (gentity_t *self, vec3_t start, vec3_t dir) {
	gentity_t	*hook;

	VectorNormalize (dir);

	hook = G_Spawn();
	hook->classname = "hook";
	hook->nextthink = level.time + 10000;
	hook->think = Weapon_HookFree;
	hook->s.eType = ET_MISSILE;
	hook->r.svFlags = SVF_USE_CURRENT_ORIGIN;
	hook->s.weapon = WP_GRAPPLING_HOOK;
	hook->r.ownerNum = self->s.number;
	hook->methodOfDeath = MOD_GRAPPLE;
	hook->clipmask = MASK_SHOT;
	hook->parent = self;
	hook->target_ent = NULL;

	hook->s.pos.trType = TR_LINEAR;
	hook->s.pos.trTime = level.time - MISSILE_PRESTEP_TIME;		// move a bit on the very first frame
	hook->s.otherEntityNum = self->s.number; // use to match beam in client
	VectorCopy( start, hook->s.pos.trBase );
	VectorScale( dir, 800, hook->s.pos.trDelta );
	SnapVector( hook->s.pos.trDelta );			// save net bandwidth
	VectorCopy (start, hook->r.currentOrigin);

	self->client->hook = hook;

	return hook;
}


#ifdef MISSIONPACK
/*
=================
fire_nail
=================
*/
#define NAILGUN_SPREAD	500

gentity_t *fire_nail( gentity_t *self, vec3_t start, vec3_t forward, vec3_t right, vec3_t up ) {
	gentity_t	*bolt;
	vec3_t		dir;
	vec3_t		end;
	float		r, u, scale;

	bolt = G_Spawn();
	bolt->classname = "nail";
	bolt->nextthink = level.time + 10000;
	bolt->think = G_ExplodeMissile;
	bolt->s.eType = ET_MISSILE;
	bolt->r.svFlags = SVF_USE_CURRENT_ORIGIN;
	bolt->s.weapon = WP_NAILGUN;
	bolt->r.ownerNum = self->s.number;
	bolt->parent = self;
	bolt->damage = 20;
	bolt->methodOfDeath = MOD_NAIL;
	bolt->clipmask = MASK_SHOT;
	bolt->target_ent = NULL;

	bolt->s.pos.trType = TR_LINEAR;
	bolt->s.pos.trTime = level.time;
	VectorCopy( start, bolt->s.pos.trBase );

	r = random() * M_PI * 2.0f;
	u = sin(r) * crandom() * NAILGUN_SPREAD * 16;
	r = cos(r) * crandom() * NAILGUN_SPREAD * 16;
	VectorMA( start, 8192 * 16, forward, end);
	VectorMA (end, r, right, end);
	VectorMA (end, u, up, end);
	VectorSubtract( end, start, dir );
	VectorNormalize( dir );

	scale = 555 + random() * 1800;
	VectorScale( dir, scale, bolt->s.pos.trDelta );
	SnapVector( bolt->s.pos.trDelta );

	VectorCopy( start, bolt->r.currentOrigin );

	return bolt;
}


/*
=================
fire_prox
=================
*/
gentity_t *fire_prox( gentity_t *self, vec3_t start, vec3_t dir ) {
	gentity_t	*bolt;

	VectorNormalize (dir);

	bolt = G_Spawn();
	bolt->classname = "prox mine";
	bolt->nextthink = level.time + 3000;
	bolt->think = G_ExplodeMissile;
	bolt->s.eType = ET_MISSILE;
	bolt->r.svFlags = SVF_USE_CURRENT_ORIGIN;
	bolt->s.weapon = WP_PROX_LAUNCHER;
	bolt->s.eFlags = 0;
	bolt->r.ownerNum = self->s.number;
	bolt->parent = self;
	bolt->damage = 0;
	bolt->splashDamage = 100;
	bolt->splashRadius = 150;
	bolt->methodOfDeath = MOD_PROXIMITY_MINE;
	bolt->splashMethodOfDeath = MOD_PROXIMITY_MINE;
	bolt->clipmask = MASK_SHOT;
	bolt->target_ent = NULL;
	// count is used to check if the prox mine left the player bbox
	// if count == 1 then the prox mine left the player bbox and can attack to it
	bolt->count = 0;

	//FIXME: we prolly wanna abuse another field
	bolt->s.generic1 = self->client->sess.sessionTeam;

	bolt->s.pos.trType = TR_GRAVITY;
	bolt->s.pos.trTime = level.time - MISSILE_PRESTEP_TIME;		// move a bit on the very first frame
	VectorCopy( start, bolt->s.pos.trBase );
	VectorScale( dir, 700, bolt->s.pos.trDelta );
	SnapVector( bolt->s.pos.trDelta );			// save net bandwidth

	VectorCopy (start, bolt->r.currentOrigin);

	return bolt;
}
#endif
