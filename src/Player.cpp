#include "Player.h"

#include <iostream>

Player::Player(const ThreeBlade& position, float trans)
	:m_Position{ position}, m_TranslationMovement{trans}
{
	m_Translation = {};
	m_Rotation = {};
	m_ReflectionLine = { -1, 0, 1, 0, 0, 0 };
	m_RotationLine = { 0, 0, 1, 0, 0, 1 };
	m_Color = Color4f(0, 1, 0, 1);
	m_RotationMovement = 0;
	m_EnergyDelta = 100;
	m_TranslationSpeed=0;
	m_FullLife = 5;
	m_Life = m_Life;
}

void Player::Draw() const
{
	utils::SetColor(m_Color);
	utils::FillEllipse(Point2f(m_Position[0], m_Position[1]), m_Size, m_Size);
}

void Player::Update(float elapsedSec)
{
	m_TranslationSpeed = m_TranslationMovement * elapsedSec;
	float angleSpeed = m_RotationMovement * elapsedSec;

	//m_EnergyDelta *= elapsedSec;

	Motor translationMotor = Motor::Translation(m_TranslationSpeed, m_ReflectionLine);
	MultiVector TRPoint = translationMotor * m_Position * ~translationMotor;
	m_Position = TRPoint.Grade3();

	Motor rotationMotor = Motor::Rotation(angleSpeed, TwoBlade(0, 0, 1, 0, 0, 1));
	m_ReflectionLine = (rotationMotor * m_ReflectionLine * ~rotationMotor).Grade2();

	if (m_Position[2] <= 100 && !m_IsAccelerating)
	{
		m_ReflectionLine[2] = 1;
		
	}
	else if (m_Position[2] > 100)
	{
		m_ReflectionLine[2] = -1;
	}

	if ((m_Position[2] <= 0))
	{
		m_ReflectionLine[2] = 1;
		
	}

	m_Position = TRPoint.Grade3();

	m_Color = Color4f(255 / m_Position[2], 1/(255/m_Position[2]), 0, 1);

	//std::cout << "Position: (" << m_Position[0] << ", " << m_Position[1] << ", " << m_Position[2] << ")\n";
	//std::cout << "Is accelerating?: " << m_IsAccelerating<< std::endl;
}

void Player::ScreenColision(const  ScreenLimits& screen)
{
	if ((m_Position & screen.width) <= 2 + m_Size )
	{
		m_ReflectionLine = (screen.width * m_ReflectionLine * ~screen.width).Grade2();
	}
	if ((m_Position & screen.left) <= 2)
	{
		m_ReflectionLine = (screen.left * m_ReflectionLine * ~screen.left).Grade2();
	}
	if ((m_Position & screen.height) <= 2 + m_Size)
	{
		m_ReflectionLine = (screen.height * m_ReflectionLine * ~screen.height).Grade2();
	}
	if ((m_Position & screen.up) <= 2)
	{
		m_ReflectionLine = (screen.up * m_ReflectionLine * ~screen.up).Grade2();
	}
}

void Player::PilarColision(BoxLimits box)
{
	
	
}


void Player::SetRotation(float rot)
{
	m_RotationMovement = rot;
}

void Player::SetPosition(const ThreeBlade& position)
{
	m_Position = position;
}


void Player::Accelerate()
{
	if(!m_IsAccelerating)
	{
		m_TranslationMovement += m_EnergyDelta;
		m_ReflectionLine[2] = -1;
		m_IsAccelerating = true;
	}
}

void Player::Decelerate()
{
	m_TranslationMovement -= m_EnergyDelta;
	//m_ReflectionLine[2] = 1;
	m_IsAccelerating = false;
}

bool Player::GetIsAccelerating() const
{
	return m_IsAccelerating;
}

ThreeBlade Player::GetPosition() const
{
	return m_Position;
}
