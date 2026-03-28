#include <iostream>
#include "Bullet.h"


Bullet::Bullet(const ThreeBlade& startPos, const Point2f& targetPos, const ScreenLimits& screenBounds)
	:m_StartPos{startPos},m_TargetPos{targetPos},m_ScreenBounds{screenBounds}
{
	m_MoveTranslation = 500.f;
	m_Size = 3.f;
	m_NrBounces = 2;
	m_Color = Color4f(0, 1, 0, 1);
	//m_RotationLine = { 0, 0, 1, 0, 0, 1 };
	m_ReflectionLine= {1, 0, 0, 0,0, 0};

	float dx = m_TargetPos.x - m_StartPos[0];
	float dy = m_TargetPos.y - m_StartPos[1];
	float angle= atan2(dy, dx) * RAD_TO_DEG;
	Motor rotation= Motor::Rotation( angle, TwoBlade(0, 0, 1, 0, 0, 1));
	m_ReflectionLine = (rotation * m_ReflectionLine * ~rotation).Grade2();

	//std::cout << "Angle: " << angle << std::endl;
	
	//std::cout << "Reflection Line: (" << m_ReflectionLine[0] << ", " << m_ReflectionLine[1] << ", " << m_ReflectionLine[2] << ", " 
	//								  << m_ReflectionLine[3] << ", " << m_ReflectionLine[4] << ", " << m_ReflectionLine[5]<< ")\n";
	
}

void Bullet::Draw() const
{
	utils::SetColor(m_Color);
	utils::FillEllipse(m_StartPos[0]+m_Size, m_StartPos[1]+m_Size, m_Size, m_Size);
}

void Bullet::Update(float elapsedSec)
{
	float m_TranslationSpeed = m_MoveTranslation * elapsedSec;
	float colorRatio = m_NrBounces / 3.f;
	m_Color = Color4f(1.f - colorRatio, 1.f * colorRatio + 0.5f, 1.f - colorRatio, 1.f);

	Motor translationMotor = Motor::Translation(m_TranslationSpeed, m_ReflectionLine);

	//TwoBlade rotatorLine = !m_ReflectionLine;
	//std::cout << "rotator Line: (" << rotatorLine[0] << ", " << rotatorLine[1] << ", " << rotatorLine[2] << ", "
	//	<< rotatorLine[3] << ", " << rotatorLine[4] << ", " << rotatorLine[5] << ")\n";
	//
	//Motor rotationMotor = Motor::Rotation(50*elapsedSec, rotatorLine);
	//
	//MultiVector TRPoint = translationMotor * rotationMotor* m_StartPos* ~rotationMotor * ~translationMotor;

	MultiVector TRPoint = translationMotor * m_StartPos * ~translationMotor;
	m_StartPos = TRPoint.Grade3();

	

	if ((m_StartPos ^ m_ScreenBounds.width) < 2 + m_Size)
	{
		m_ReflectionLine = (m_ScreenBounds.width * m_ReflectionLine * ~m_ScreenBounds.width).Grade2();
		m_NrBounces -= 1;
		//std::cout << "bounces left: " << m_NrBounces << std::endl;
	}
	if ((m_StartPos ^ m_ScreenBounds.left) < 2)
	{
		m_ReflectionLine = (m_ScreenBounds.left * m_ReflectionLine * ~m_ScreenBounds.left).Grade2();
		m_NrBounces -= 1;
		//std::cout << "bounces left: " << m_NrBounces << std::endl;
	}
	if ((m_StartPos ^ m_ScreenBounds.height) < 2 + m_Size)
	{
		m_ReflectionLine = (m_ScreenBounds.height * m_ReflectionLine * ~m_ScreenBounds.height).Grade2();
		m_NrBounces -= 1;
		//std::cout << "bounces left: " << m_NrBounces << std::endl;
	}
	if ((m_StartPos ^ m_ScreenBounds.up) < 2)
	{
		m_ReflectionLine = (m_ScreenBounds.up * m_ReflectionLine * ~m_ScreenBounds.up).Grade2();
		m_NrBounces -= 1;
		//std::cout << "bounces left: " << m_NrBounces << std::endl;
	}

	//std::cout << "Bullet Position: (" << m_StartPos[0] << ", " << m_StartPos[1] << ", " << m_StartPos[2] << ")\n";

}

bool Bullet::EnemyCollision(const ThreeBlade& enemyPos, const float& enemySize)
{
	ThreeBlade pos{ m_StartPos[0],m_StartPos[1],m_StartPos[2],1 };
	ThreeBlade targetPos{ enemyPos[0],enemyPos[1],m_StartPos[2],1 };

	float centerDistance = (targetPos & pos).Norm();
	float minDistance = m_Size + enemySize;

	//std::cout << "distance " << centerDistance << std::endl;
	//std::cout << "minDistance " << minDistance << std::endl;

	if (centerDistance <= minDistance)
	{
		return true;
	}
	else 
	{
		return false;
	}
}
