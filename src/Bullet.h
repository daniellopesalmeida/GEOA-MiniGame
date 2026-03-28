#pragma once
#include "FlyFish.h"
#include "structs.h"
#include "utils.h"
#include "Enemy.h"

class Bullet
{
public:
	Bullet(const ThreeBlade& startPos, const Point2f& targetPos,const ScreenLimits& screenBounds);
	

	void Draw() const;
	void Update(float elapsedSec);
	bool EnemyCollision(const ThreeBlade& enemyPos, const float& enemySize);
	

	int m_NrBounces;

private:
	ThreeBlade m_StartPos;
	Point2f m_TargetPos;
	TwoBlade m_ReflectionLine;
	TwoBlade m_RotationLine;
	ScreenLimits m_ScreenBounds;

	float m_MoveTranslation;
	float m_Size;
	Color4f m_Color;
	

};