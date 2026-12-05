#pragma once
#include "hitbox.h"
#include <box2d/box2d.h>

// Game space is integer pixels, Y down. Box2D is meters, Y up.
// 32 pixels is one meter, inside the size range Box2D simulates stably.

const float kPixelsPerMeter = 32.0f;

b2Vec2 pixelsToMeters(Vect2 pixels);

Vect2 metersToPixels(b2Vec2 meters);

struct PhysicsBox
{
	b2Vec2 mCenterMeters{ 0.0f, 0.0f };
	float mWidthMeters{ 0.0f };
	float mHeightMeters{ 0.0f };
};

PhysicsBox hitboxToPhysics(const Hitbox& hitbox);

Hitbox physicsToHitbox(const PhysicsBox& box);

// Box2D normal points in the direction this body was pushed, Y up.
// The side matches Hitbox::separate: TOP means this body is above the other.
EBoxSide separationSideFromBoxNormal(b2Vec2 normal);
