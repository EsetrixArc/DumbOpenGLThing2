
#include "../Physics.h"
#include <Camera.h>
#include <globals.h>
#include <glm/glm.hpp>
#include <algorithm>

static const float GRAVITY       = -20.f;
static const float EYE_HEIGHT    =   1.8f;
static const float GROUND_Y      =   0.f;
static const float PLAYER_RADIUS =   0.3f;

void applyGravity(float dt) {
    float prevY = Camera.pos.y;

    Camera.velY  += GRAVITY * dt;
    Camera.pos.y += Camera.velY * dt;

    float prevFeetY = prevY        - EYE_HEIGHT;
    float feetY     = Camera.pos.y - EYE_HEIGHT;

    Camera.onGround = false;

    // --- Vertical: find the highest surface the player just landed on ---
    float bestTop = -1e9f;

    for (auto& [name, obj] : Objects) {
        float hx     = obj.scale.x * 0.5f;
        float hy     = obj.scale.y * 0.5f;
        float hz     = obj.scale.z * 0.5f;
        float objTop = obj.pos.y + hy;

        bool inX = (Camera.pos.x + PLAYER_RADIUS > obj.pos.x - hx)
                && (Camera.pos.x - PLAYER_RADIUS < obj.pos.x + hx);
        bool inZ = (Camera.pos.z + PLAYER_RADIUS > obj.pos.z - hz)
                && (Camera.pos.z - PLAYER_RADIUS < obj.pos.z + hz);

        if (inX && inZ && Camera.velY <= 0.f && prevFeetY >= objTop && feetY <= objTop)
            if (objTop > bestTop) bestTop = objTop;
    }

    if (bestTop > -1e9f) {
        Camera.pos.y    = bestTop + EYE_HEIGHT;
        Camera.velY     = 0.f;
        Camera.onGround = true;
    }

    if (Camera.pos.y <= GROUND_Y + EYE_HEIGHT) {
        Camera.pos.y    = GROUND_Y + EYE_HEIGHT;
        Camera.velY     = 0.f;
        Camera.onGround = true;
    }

    // --- Horizontal: push player out of walls ---
    feetY = Camera.pos.y - EYE_HEIGHT;

    for (auto& [name, obj] : Objects) {
        float hx = obj.scale.x * 0.5f;
        float hy = obj.scale.y * 0.5f;
        float hz = obj.scale.z * 0.5f;

        // Skip flat surfaces (e.g. ground plane) — height is negligible vs footprint
        if (obj.scale.y < glm::min(obj.scale.x, obj.scale.z) * 0.1f) continue;

        float objMinY = obj.pos.y - hy;
        float objMaxY = obj.pos.y + hy;

        // Only push if the player body vertically overlaps the object's wall region.
        // feetY >= objMaxY - epsilon means we're standing on top → skip (top-collision handles it).
        if (feetY >= objMaxY - 0.01f || Camera.pos.y <= objMinY) continue;

        // Closest point on the object's XZ AABB to the player centre
        float closestX = glm::clamp(Camera.pos.x, obj.pos.x - hx, obj.pos.x + hx);
        float closestZ = glm::clamp(Camera.pos.z, obj.pos.z - hz, obj.pos.z + hz);

        float dx    = Camera.pos.x - closestX;
        float dz    = Camera.pos.z - closestZ;
        float dist2 = dx*dx + dz*dz;

        if (dist2 >= PLAYER_RADIUS * PLAYER_RADIUS) continue;

        if (dist2 < 0.00001f) {
            // Player centre is fully inside the AABB — push out along the shallowest axis
            float dLeft  = Camera.pos.x - (obj.pos.x - hx);
            float dRight = (obj.pos.x + hx) - Camera.pos.x;
            float dBack  = Camera.pos.z - (obj.pos.z - hz);
            float dFront = (obj.pos.z + hz) - Camera.pos.z;
            float minSep = std::min({dLeft, dRight, dBack, dFront});
            if      (minSep == dLeft)  Camera.pos.x = obj.pos.x - hx - PLAYER_RADIUS;
            else if (minSep == dRight) Camera.pos.x = obj.pos.x + hx + PLAYER_RADIUS;
            else if (minSep == dBack)  Camera.pos.z = obj.pos.z - hz - PLAYER_RADIUS;
            else                       Camera.pos.z = obj.pos.z + hz + PLAYER_RADIUS;
            continue;
        }

        // Normal case — push player out by the penetration depth
        float dist        = glm::sqrt(dist2);
        float penetration = PLAYER_RADIUS - dist;
        Camera.pos.x += (dx / dist) * penetration;
        Camera.pos.z += (dz / dist) * penetration;
    }
}
