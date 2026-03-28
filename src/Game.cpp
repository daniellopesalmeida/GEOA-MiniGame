#include <iostream>
#include <algorithm>
#include <SDL.h>
#include <SDL_opengl.h>
#include <SDL_ttf.h>
#include <chrono>
#include "Game.h"
#include "utils.h"
#include "structs.h"
#include "FlyFish.h"

Game::Game(const Window& window)
	: m_Window{ window }
	, m_Viewport{ 0,0,window.width,window.height }
	, m_pWindow{ nullptr }
	, m_pContext{ nullptr }
	, m_Initialized{ false }
	, m_MaxElapsedSeconds{ 0.1f }
{
	InitializeGameEngine();
	
	m_GameState = GameState::Game;

	ThreeBlade MiddleScreenPoint =  ThreeBlade(m_Viewport.width / 2, m_Viewport.height / 2 , 1) ;
	m_Player=std::make_unique<Player>( MiddleScreenPoint, 200 );
	

	m_ScreenBounds = ScreenLimits(e1, e2, OneBlade(m_Viewport.width, -1, 0, 0), OneBlade(m_Viewport.height, 0, -1, 0));
	
	
	m_TargetReflection = m_TargetReflection.LineFromPoints(m_Player->GetPosition()[0]-10, m_Player->GetPosition()[1]-10, m_Player->GetPosition()[2],
		m_MousePos.x, m_MousePos.y, 1.f);

	m_PilarPos = ThreeBlade(200,200,1);

	ThreeBlade bottomLeft = m_PilarPos;
	ThreeBlade topLeft(m_PilarPos[0], m_PilarPos[1] + m_PilarH, 1);
	ThreeBlade bottomRight(m_PilarPos[0] + m_PilarW, m_PilarPos[1], 1);
	ThreeBlade topRight(m_PilarPos[0] + m_PilarW, m_PilarPos[1] + m_PilarH, 1);

	TwoBlade left = (bottomLeft & topLeft);        // Left edge
	TwoBlade up = (topLeft & topRight);            // Top edge
	TwoBlade right = (bottomRight & topRight);     // Right edge
	TwoBlade down = (bottomLeft & bottomRight);    // Bottom edge

	m_BoxBounds = BoxLimits(left, up, right, down);


	ThreeBlade EnemyStartPoint{ 40, 90 , 1 };
	m_Enemy=std::make_unique<Enemy>(EnemyStartPoint,m_Player->GetPosition(), 30, 100);

	//m_BoxBounds = { ConvertToOneBlade(left), ConvertToOneBlade(up), ConvertToOneBlade(right), ConvertToOneBlade(down) };
	
			   
}

Game::~Game()
{
	CleanupGameEngine();
}

void Game::InitializeGameEngine()
{
	// Initialize SDL
	if (SDL_Init(SDL_INIT_VIDEO) < 0)
	{
		std::cerr << "BaseGame::Initialize( ), error when calling SDL_Init: " << SDL_GetError() << std::endl;
		return;
	}

	// Use OpenGL 2.1
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);

	// Create window
	m_pWindow = SDL_CreateWindow(
		m_Window.title.c_str(),
		SDL_WINDOWPOS_CENTERED,
		SDL_WINDOWPOS_CENTERED,
		int(m_Window.width),
		int(m_Window.height),
		SDL_WINDOW_OPENGL);
	if (m_pWindow == nullptr)
	{
		std::cerr << "BaseGame::Initialize( ), error when calling SDL_CreateWindow: " << SDL_GetError() << std::endl;
		return;
	}

	// Create OpenGL context 
	m_pContext = SDL_GL_CreateContext(m_pWindow);
	if (m_pContext == nullptr)
	{
		std::cerr << "BaseGame::Initialize( ), error when calling SDL_GL_CreateContext: " << SDL_GetError() << std::endl;
		return;
	}

	// Set the swap interval for the current OpenGL context,
	// synchronize it with the vertical retrace
	if (m_Window.isVSyncOn)
	{
		if (SDL_GL_SetSwapInterval(1) < 0)
		{
			std::cerr << "BaseGame::Initialize( ), error when calling SDL_GL_SetSwapInterval: " << SDL_GetError() << std::endl;
			return;
		}
	}
	else
	{
		SDL_GL_SetSwapInterval(0);
	}

	// Set the Projection matrix to the identity matrix
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	// Set up a two-dimensional orthographic viewing region.
	glOrtho(0, m_Window.width, 0, m_Window.height, -1, 1); // y from bottom to top

	// Set the viewport to the client window area
	// The viewport is the rectangular region of the window where the image is drawn.
	glViewport(0, 0, int(m_Window.width), int(m_Window.height));

	// Set the Modelview matrix to the identity matrix
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	// Enable color blending and use alpha blending
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	// Initialize SDL_ttf
	if (TTF_Init() == -1)
	{
		std::cerr << "BaseGame::Initialize( ), error when calling TTF_Init: " << TTF_GetError() << std::endl;
		return;
	}

	m_Initialized = true;
}

void Game::Run()
{
	if (!m_Initialized)
	{
		std::cerr << "BaseGame::Run( ), BaseGame not correctly initialized, unable to run the BaseGame\n";
		std::cin.get();
		return;
	}

	// Main loop flag
	bool quit{ false };

	// Set start time
	std::chrono::steady_clock::time_point t1 = std::chrono::steady_clock::now();

	//The event loop
	SDL_Event e{};
	while (!quit)
	{
		// Poll next event from queue
		while (SDL_PollEvent(&e) != 0)
		{
			// Handle the polled event
			switch (e.type)
			{
			case SDL_QUIT:
				quit = true;
				break;
			case SDL_KEYDOWN:
				this->ProcessKeyDownEvent(e.key);
				break;
			case SDL_KEYUP:
				this->ProcessKeyUpEvent(e.key);
				break;
			case SDL_MOUSEMOTION:
				e.motion.y = int(m_Window.height) - e.motion.y;
				this->ProcessMouseMotionEvent(e.motion);
				break;
			case SDL_MOUSEBUTTONDOWN:
				e.button.y = int(m_Window.height) - e.button.y;
				this->ProcessMouseDownEvent(e.button);
				break;
			case SDL_MOUSEBUTTONUP:
				e.button.y = int(m_Window.height) - e.button.y;
				this->ProcessMouseUpEvent(e.button);
				break;
			}
		}

		if (!quit)
		{
			// Get current time
			std::chrono::steady_clock::time_point t2 = std::chrono::steady_clock::now();

			// Calculate elapsed time
			float elapsedSeconds = std::chrono::duration<float>(t2 - t1).count();

			// Update current time
			t1 = t2;

			// Prevent jumps in time caused by break points
			elapsedSeconds = std::min(elapsedSeconds, m_MaxElapsedSeconds);

			// Call the BaseGame object 's Update function, using time in seconds (!)
			this->Update(elapsedSeconds);

			// Draw in the back buffer
			this->Draw();

			// Update screen: swap back and front buffer
			SDL_GL_SwapWindow(m_pWindow);
		}
	}
}

void Game::CleanupGameEngine()
{
	SDL_GL_DeleteContext(m_pContext);

	SDL_DestroyWindow(m_pWindow);
	m_pWindow = nullptr;

	//Quit SDL subsystems
	TTF_Quit();
	SDL_Quit();

}

void Game::Update(float elapsedSec)
{
	if(m_GameState==GameState::Game)
	{
		m_Player->Update(elapsedSec);
		m_Enemy->Update(m_Player->GetPosition(), elapsedSec);

		//for (auto it = m_Enemies.begin(); it != m_Enemies.end(); )
		//{
		//	(*it)->Update(elapsedSec);
		//
		//}

		//for (auto it = m_Bullets.begin(); it != m_Bullets.end(); )
		//{
		//	(*it)->Update(elapsedSec);
		//
		//	if ((*it)->m_NrBounces<0)
		//	{
		//		it = m_Bullets.erase(it);
		//	}
		//	else
		//	{
		//		++it;
		//	}
		//}

		//std::cout << m_Bullets.size() << std::endl;

		for (auto it = m_Bullets.begin(); it != m_Bullets.end(); )
		{
			(*it)->Update(elapsedSec);

			if ((*it)->EnemyCollision(m_Enemy->GetPosition(), m_Enemy->GetSize()))
			{
				it = m_Bullets.erase(it);
				m_Enemy->DecreaseLife();
				continue;                // Skip incrementing the iterator
			}

			if ((*it)->m_NrBounces < 0)
			{
				it = m_Bullets.erase(it); // Erase bullet if no bounces are left
				continue;                // Skip incrementing the iterator
			}

			++it;

		}

		m_Player->ScreenColision(m_ScreenBounds);
		m_Player->PilarColision(m_BoxBounds);
		m_Enemy->ScreenColision(m_ScreenBounds);

		if (m_Enemy->IsDead())
		{
			m_GameState = GameState::Won;
		}
	}

	
	
}

void Game::Draw() const
{
	glClearColor(0.f, 0.f, 0.f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);

	for (int i = 0; i < m_Bullets.size(); ++i)
	{
		m_Bullets[i]->Draw();
	}

	//for (int i = 0; i < m_Enemies.size(); ++i)
	//{
	//	m_Enemies[i]->Draw();
	//}

	m_Player->Draw();
	m_Enemy->Draw();

	utils::SetColor(Color4f(1, 1, 1,1));
	utils::DrawLine(m_Player->GetPosition()[0], m_Player->GetPosition()[1], m_MousePos.x, m_MousePos.y);
	
	//utils::SetColor(Color4f(0, 0, 1, 1));
	//utils::SetColor(Color4f(1, 0, 0, 1)); // Red for visibility
	//utils::DrawLine(m_PilarPos[0] , m_PilarPos[1] ,
	//	m_PilarPos[0] + m_PilarW , m_PilarPos[1]); // Bottom edge
	//utils::DrawLine(m_PilarPos[0] , m_PilarPos[1] + m_PilarH ,
	//	m_PilarPos[0] + m_PilarW , m_PilarPos[1] + m_PilarH); // Top edge
	//utils::DrawLine(m_PilarPos[0] , m_PilarPos[1] ,
	//	m_PilarPos[0] , m_PilarPos[1] + m_PilarH ); // Left edge
	//utils::DrawLine(m_PilarPos[0] + m_PilarW , m_PilarPos[1] ,
	//	m_PilarPos[0] + m_PilarW , m_PilarPos[1] + m_PilarH ); // Right edge
	
	//utils::DrawEllipse(m_PilarPos[0], m_PilarPos[1], 2,2);

	if (m_GameState == GameState::Lost)
	{
		utils::SetColor(Color4f(1, 0, 0, 0.5f));
		utils::FillRect(m_Viewport);
	}
	else if (m_GameState == GameState::Won)
	{
		utils::SetColor(Color4f(0, 1, 0, 0.5f));
		utils::FillRect(m_Viewport);
	}
		
}
