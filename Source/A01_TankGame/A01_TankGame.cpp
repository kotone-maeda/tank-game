// Copyright Epic Games, Inc. All Rights Reserved.

#include "A01_TankGame.h"
#include "Modules/ModuleManager.h"

IMPLEMENT_PRIMARY_GAME_MODULE( FDefaultGameModuleImpl, A01_TankGame, "A01_TankGame" );

// Moving Enemies (Horizontal, Movable, Loop, Reversing)
DEFINE_LOG_CATEGORY(LogMovingEnemies);

// Item Usage (Pickup, Used, Deleted)
DEFINE_LOG_CATEGORY(LogItemUsage);

// Player Damage
DEFINE_LOG_CATEGORY(LogPlayerDamage);

// Turret Detection
DEFINE_LOG_CATEGORY(LogTurretDetection);

// Speed Boost
DEFINE_LOG_CATEGORY(LogSpeedBoost);

// Enemy
DEFINE_LOG_CATEGORY(LogEnemy);