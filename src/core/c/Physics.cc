#include "../Physics.h"
#include <Camera.h>

static const float GRAVITY    = -20.f;
static const float EYE_HEIGHT =   1.8f;
static const float GROUND_Y   =   0.f;

void applyGravity(float dt) {
    Camera.velY   += GRAVITY * dt;
    Camera.pos.y  += Camera.velY * dt;

    if (Camera.pos.y <= GROUND_Y + EYE_HEIGHT) {
        Camera.pos.y   = GROUND_Y + EYE_HEIGHT;
        Camera.velY    = 0.f;
        Camera.onGround = true;
    } else {
        Camera.onGround = false;
    }
}
