#pragma once
static const unsigned int SCREEN_WIDTH = 1280;
static const unsigned int SCREEN_HEIGHT = 720;

static const unsigned int WORLD_WIDTH = 3840;
static const unsigned int WORLD_HEIGHT = 2160;

static const unsigned int NB_BASE_BULLET = 20;
static const float BASE_BULLET_SPEED = 600.f;
static const float BASE_BULLET_RECOIL = 0.167f;
static const unsigned int NB_BLAST_BULLET = 10;
static const float BLAST_BULLET_SPEED = 500.f;
static const float BLAST_BULLET_RECOIL = 0.333f;

static const unsigned int PLAYER_INITIAL_LIVES = 5;

static const unsigned int NB_POWERUPS = 6;

static const unsigned int NB_ALIEN = 60;
static const unsigned int SPAWN_DISTANCE = 100;
static const float SPAWN_DURATION = 1.f;
static const float DELAY_BETWEEN_ALIEN_SPAWN = 0.333f;

static const float BONUS_SCORE_LIFE_TIME = 1.f;
static const unsigned int BASE_SCORE = 100;
static const unsigned int SCORE_INCREMENT = 10;
static const unsigned int MAX_SCORE = 500;
static const unsigned int EXTRA_LIFE_THRESHOLD = 50000;