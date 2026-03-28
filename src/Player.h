#pragma once
#include "FlyFish.h"
#include "structs.h"
#include "utils.h"


class Player
{

public:
	Player(const ThreeBlade& position, float trans);

	void Draw() const;
	void Update(float elapsedSec);
	void ScreenColision(const ScreenLimits& screen);
	void PilarColision(BoxLimits box);
	

	void SetRotation(float rot);
	void SetPosition(const ThreeBlade& position);
	
	void Accelerate();
	void Decelerate();
	bool GetIsAccelerating() const;
	ThreeBlade GetPosition() const;
	
	

private:
	ThreeBlade m_Position;
	Motor m_Translation;
	Motor m_Rotation;
	TwoBlade m_ReflectionLine;
	TwoBlade m_RotationLine;

	float m_Size = 20;

	float m_RotationMovement;
	float m_TranslationMovement;
	float m_TranslationSpeed;
	
	float m_EnergyDelta;
	Color4f m_Color;
	bool m_IsAccelerating{ false };

	int m_Life;
	int m_FullLife;
};