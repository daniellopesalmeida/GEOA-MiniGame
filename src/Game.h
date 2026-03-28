#pragma once
#include "structs.h"
#include "SDL.h"
#include "SDL_opengl.h"
#include "FlyFish.h"
#include "iostream"
#include "Player.h"
#include "Bullet.h"
#include "Enemy.h"



class Game
{
public:
	explicit Game( const Window& window );
	Game( const Game& other ) = delete;
	Game& operator=( const Game& other ) = delete;
	Game(Game&& other) = delete;
	Game& operator=(Game&& other) = delete;

	~Game();

	void Run( );

	void Update(float elapsedSec);

	void Draw() const;

	// Event handling
	void ProcessKeyDownEvent(const SDL_KeyboardEvent& e)
	{
		if (e.keysym.sym == SDLK_RIGHT || e.keysym.sym == SDLK_d)
		{
			m_Player->SetRotation(-100);
			
		}
		if (e.keysym.sym == SDLK_LEFT || e.keysym.sym == SDLK_a)
		{
			m_Player->SetRotation(100);
		}
		
		if (e.keysym.sym == SDLK_SPACE)
		{
			if(m_Player->GetPosition()[2]>1)
			{
				if (!m_Player->GetIsAccelerating())
				{
					m_Player->Accelerate();
				}
			}
		}
		
		
	}
	void ProcessKeyUpEvent(const SDL_KeyboardEvent& e)
	{
		if (e.keysym.sym == SDLK_RIGHT || e.keysym.sym == SDLK_d)
		{
			m_Player->SetRotation(0);
			//std::cout << "up" << std::endl;
		}
		if (e.keysym.sym == SDLK_LEFT || e.keysym.sym == SDLK_a)
		{
			m_Player->SetRotation(0);
		}
		if (e.keysym.sym == SDLK_SPACE)
		{
			m_Player->Decelerate();
		}

		if (m_GameState == GameState::Won || m_GameState == GameState::Lost)
		{
			if (e.keysym.sym == SDLK_RETURN)
			{
				m_Enemy->ResetPosition(ThreeBlade(40, 90, 1));
				m_Player->SetPosition(ThreeBlade(m_Viewport.width / 2, m_Viewport.height / 2, 1));
				m_Bullets.clear();
				m_GameState = GameState::Game;
			}
		}

		
	}
	void ProcessMouseMotionEvent(const SDL_MouseMotionEvent& e)
	{
		m_MousePos.x = static_cast<float>(e.x);
		m_MousePos.y = static_cast<float>(e.y);
	}
	void ProcessMouseDownEvent(const SDL_MouseButtonEvent& e)
	{
		
	}
	void ProcessMouseUpEvent(const SDL_MouseButtonEvent& e)
	{
		if (e.button == SDL_BUTTON_LEFT)
		{
			//m_Bullets.push_back(new Bullet(m_Player->GetPosition(),m_MousePos,m_ScreenBounds));
			m_Bullets.push_back(std::make_unique<Bullet>(m_Player->GetPosition(), m_MousePos, m_ScreenBounds));
			
		}
	}

	const Rectf& GetViewPort() const
	{
		return m_Viewport;
	}

private:
	// DATA MEMBERS
	// The window properties
	const Window m_Window;
	const Rectf m_Viewport;
	// The window we render to
	SDL_Window* m_pWindow;
	// OpenGL context
	SDL_GLContext m_pContext;
	// Init info
	bool m_Initialized;
	// Prevent timing jumps when debugging
	const float m_MaxElapsedSeconds;
	
	// FUNCTIONS
	void InitializeGameEngine( );
	void CleanupGameEngine( );

	//data members
	
	OneBlade e1{0, 1, 0, 0};
	OneBlade e2{0, 0, 1, 0};
	OneBlade e3{0, 0, 0, 1};

	GameState m_GameState;

	ScreenLimits m_ScreenBounds;
	BoxLimits m_BoxBounds;

	TwoBlade m_left;
	TwoBlade m_up;
	TwoBlade m_right;
	TwoBlade m_down;

	std::unique_ptr<Player> m_Player;

	Point2f m_MousePos;

	TwoBlade m_TargetReflection;

	std::vector<std::unique_ptr<Bullet>> m_Bullets;

	//std::vector<std::unique_ptr<Enemy>> m_Enemies;
	std::unique_ptr<Enemy> m_Enemy;

	ThreeBlade m_PilarPos;
	float m_PilarW{20};
	float m_PilarH { 100 };

	OneBlade ConvertToOneBlade(const TwoBlade& line) {
		
		float e01 = line[0];  // e01 component
		float e02 = line[1];  // e02 component
		float e12 = line[5];  // e12 component
		float e3 = 0.0f;

		// Map to OneBlade
		return OneBlade(e01, e02, e12, e3);
	}
};
