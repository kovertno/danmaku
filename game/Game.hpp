#ifndef GAME_HPP
#define GAME_HPP

#include "core/Window.hpp"

class Game {
private:
	engine::Window m_window{ 1620, 960 };

	void Update();
	void Render();

public:
	Game() = default;
	~Game() = default;

	void Run();
};

#endif