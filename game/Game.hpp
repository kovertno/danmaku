#ifndef GAME_HPP
#define GAME_HPP

#include "core/Window.hpp"
#include "characters/Reimu.hpp"
#include "core/InputManager.hpp"
#include <memory>

namespace engine {
	class Renderer;
}

// Coordinates window initialization, input, gameplay updates,
// and rendering without directly depending on GLFW.
class Game {
private:
	// InputManager must outlive Window because GLFW stores its address.
	engine::InputManager m_inputManager;
	engine::Window m_window { 1620, 960 };

	// Delayed construction: Renderer requires an initialized OpenGL context.
	// unique_ptr also ensures automatic ownership and cleanup.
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
