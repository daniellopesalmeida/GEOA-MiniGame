#pragma once
#include "FlyFish.h"
#include "structs.h"
#include "utils.h"

class Enemy
{
public:
	Enemy(const ThreeBlade& position, const ThreeBlade& targetPos,float size, float trans);

	void Draw() const;
	void Update(const ThreeBlade& target,float elapsedSec);
	void ScreenColision(const ScreenLimits& screen);

	void DecreaseLife();
	ThreeBlade GetPosition();
	void ResetPosition(const ThreeBlade& position);
	float GetSize();
	bool IsDead();

private:
	ThreeBlade m_Position;
	ThreeBlade m_TargetPos;

	float m_TranslationMovement;
	
	TwoBlade m_ReflectionLine;
	TwoBlade m_RotationLine;
	
	int m_FullLife;
	int m_Life;
	float m_Size;
	Color4f m_Color;
};