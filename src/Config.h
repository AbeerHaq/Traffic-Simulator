#ifndef CONFIG_H
#define CONFIG_H

const int MAX_NODES = 20;
const int MAX_ROADS = 40;
const int MAX_REQUESTS = 50;

const int MAP_WIDTH = 900;
const int MAP_HEIGHT = 690;

const int LEVEL_FREE = 0;
const int LEVEL_BUSY = 1;
const int LEVEL_JAMMED = 2;

enum RequestType { AMBULANCE, FIRE, POLICE };

inline float levelFactor(int level)
{
    if (level == LEVEL_BUSY) return 1.5f;
    if (level == LEVEL_JAMMED) return 2.5f;
    return 1.0f;
}

#endif
