#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "shared/entity.h"


#define MW_MINE_WIDTH 			48
#define MW_MINE_HEIGHT 			48
#define MW_MINES_PER_SET 		5
#define MW_MINE_SETS	   	 	4
#define MW_WORLD_MINE_COUNT 	(MW_MINES_PER_SET * MW_MINE_SETS)


typedef enum{

	TILE_WALL,
	TILE_FLOOR

} mw_tile_t;

typedef enum{

	MW_BIOME_STANDARD,
	MW_BIOME_FIRE,
	MW_BIOME_CRYSTAL,
	MW_BIOME_MIST

} mw_biome_t;

typedef struct{

	uint64_t seed;
	// TODO

} mw_mine_gen_params_t;

typedef struct{

	mw_tile_t tiles[MW_MINE_HEIGHT][MW_MINE_WIDTH];
	mw_biome_t biome;
	mw_entity_t entities[MW_MAX_ENTITIES];

} mw_mine_t;

typedef struct{

	uint64_t seed;
	uint8_t current_break_room;
	mw_mine_t mines[MW_WORLD_MINE_COUNT];

} mw_world_t;