#ifndef INPUT_HPP
#define INPUT_HPP

#include <glm/glm.hpp>

namespace engine {
	class Window;

	struct PlayerInput{
		glm::vec2 movement{0.0f};
		bool shooting{false};
		bool focused{false};
	};

	enum class Key { Escape, Left, Right, Up, Down, Shift, Z, X };
	bool IsKeyPressed(const Window& window, Key key);

	PlayerInput ProcessInput(const Window& window);
}

#endif