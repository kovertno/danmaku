#ifndef GAME_HPP
#define GAME_HPP

#include "core/Window.hpp"
#include "characters/Reimu.hpp"
#include <memory>

namespace engine {
	class Renderer;
}

class Game {
private:
	engine::Window m_window { 1620, 960 };
	std::unique_ptr<engine::Renderer> m_renderer;
	Reimu m_reimu { glm::vec2(810.0f, 480.0f) };

	void Update(float deltaTime);
	void Render();

public:
	Game() = default;
	~Game();

	bool Init();
	void Run();
};

#endif
