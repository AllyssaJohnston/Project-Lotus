#include "physicsConversion.h"
#include <cmath>

b2Vec2 pixelsToMeters(Vect2 pixels)
{
	return { pixels.getX() / kPixelsPerMeter, -pixels.getY() / kPixelsPerMeter };
}

Vect2 metersToPixels(b2Vec2 meters)
{
	const int x = (int)std::lround(meters.x * kPixelsPerMeter);
	const int y = (int)std::lround(-meters.y * kPixelsPerMeter);
	return Vect2(x, y);
}

PhysicsBox hitboxToPhysics(const Hitbox& hitbox)
{
	PhysicsBox box;
	box.mCenterMeters = pixelsToMeters(hitbox.getCenter());
	box.mWidthMeters = hitbox.getWidth() / kPixelsPerMeter;
	box.mHeightMeters = hitbox.getHeight() / kPixelsPerMeter;
	return box;
}

Hitbox physicsToHitbox(const PhysicsBox& box)
{
	const Vect2 center = metersToPixels(box.mCenterMeters);
	const int width = (int)std::lround(box.mWidthMeters * kPixelsPerMeter);
	const int height = (int)std::lround(box.mHeightMeters * kPixelsPerMeter);
	const Vect2 topLeft(center.getX() - width / 2, center.getY() - height / 2);
	return Hitbox(topLeft, width, height);
}

EBoxSide separationSideFromBoxNormal(b2Vec2 normal)
{
	// Flip Y into game space, where down is positive.
	const float gameX = normal.x;
	const float gameY = -normal.y;
	if (std::fabs(gameX) > std::fabs(gameY))
	{
		return gameX > 0.0f ? EBoxSide_RIGHT : EBoxSide_LEFT;
	}
	return gameY > 0.0f ? EBoxSide_BOTTOM : EBoxSide_TOP;
}
