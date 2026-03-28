#include "Enemy.h"

Enemy::Enemy(const ThreeBlade& position, const ThreeBlade& targetPos,float size, float trans)
	:m_Position{position}, m_TargetPos{ targetPos },m_Size{size},m_TranslationMovement{trans}
{
	m_FullLife = 20;
	m_Life = m_FullLife;

	
	m_Color = Color4f(0, 0, 1, 1);
	m_ReflectionLine = { 1, 0, 0, 0, 0, 0 };
	

	Point2f target{ m_TargetPos[0],m_TargetPos[1] };
	float dx = target.x - m_Position[0];
	float dy = target.y - m_Position[1];
	float angle = atan2(dy, dx) * RAD_TO_DEG;
	Motor rotation = Motor::Rotation(angle, TwoBlade(0, 0, 1, 0, 0, 1));
	m_ReflectionLine = (rotation * m_ReflectionLine * ~rotation).Grade2();
}

void Enemy::Draw() const
{
	utils::SetColor(m_Color);
	utils::FillEllipse(m_Position[0] + m_Size, m_Position[1] + m_Size, m_Size, m_Size);
}

void Enemy::Update(const ThreeBlade& target,  float elapsedSec)
{
	if (m_Life <= 0)
	{
		m_Life = 0;
		m_Color = Color4f(1, 0, 0, 1);
	}
	else
	{
		float lifeRatio = float(m_Life) / m_FullLife;

		float redValue = 1.0f - lifeRatio; 
		float blueValue = lifeRatio;       

		m_Color = Color4f(redValue, 0, blueValue, 1);
	}

	float translationSpeed = m_TranslationMovement * elapsedSec;

	
	Motor translationMotor = Motor::Translation(translationSpeed, m_ReflectionLine);

	MultiVector TRPoint = translationMotor * m_Position * ~translationMotor;
	m_Position = TRPoint.Grade3();

	

}

void Enemy::ScreenColision(const ScreenLimits& screen)
{
	if ((m_Position & screen.width) < 2 + m_Size)
	{
		m_ReflectionLine = (screen.width * m_ReflectionLine * ~screen.width).Grade2();
	}
	if ((m_Position & screen.left) < 2)
	{
		m_ReflectionLine = (screen.left * m_ReflectionLine * ~screen.left).Grade2();
	}
	if ((m_Position & screen.height) < 2 + m_Size)
	{
		m_ReflectionLine = (screen.height * m_ReflectionLine * ~screen.height).Grade2();
	}
	if ((m_Position & screen.up) < 2)
	{
		m_ReflectionLine = (screen.up * m_ReflectionLine * ~screen.up).Grade2();
	}
}

void Enemy::DecreaseLife()
{
	m_Life -= 1;
	m_Size -= 1;
	m_TranslationMovement += 20;
}

ThreeBlade Enemy::GetPosition()
{
	return m_Position;
}

void Enemy::ResetPosition(const ThreeBlade& position)
{
	m_Position = position;
	m_Life = m_FullLife;
	m_Size = 30;
	m_TranslationMovement = 100;
}

float Enemy::GetSize()
{
	return m_Size;
}

bool Enemy::IsDead()
{
	if (m_Life <= 0)
		return true;
	else
		return false;
}
