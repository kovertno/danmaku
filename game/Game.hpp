#ifndef GAME_HPP
#define GAME_HPP

#include "core/Window.hpp"
#include <memory>

<<<<<<< HEAD
engine class {
	class Renderer;
}

=======
namespace engine {
	class Renderer;
}

>>>>>>> 5e72847b744be814940736d0997438f7b9b3c341
class Game {
private:
	engine::Window m_window{ 1620, 960 };
	std::unique_ptr<engine::Renderer> m_renderer;

	void Update();
	void Render();

public:
	Game() = default;
	~Game();

	bool Init();
	void Run();
};

#endif