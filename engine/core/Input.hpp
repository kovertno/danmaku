#ifndef INPUT_HPP
#define INPUT_HPP

#include <glm/glm.hpp>
#include <array>
#include <cstddef>

namespace engine {
	class Window;

	enum class Key { Escape, Left, Right, Up, Down, Shift, Z, X, Count };

	// respresents keyboard event
	struct InputEvent{
		Key key;
		bool pressed;
		double timestamp;
	};

	// represents current input state
	struct InputState{
		std::array<bool, static_cast<std::size_t>(Key::Count)> pressed{};

		void Set(Key key, bool value) {
			pressed[static_cast<std::size_t>(key)] = value;
		}

		bool IsPressed(Key key) const {
			return pressed[static_cast<std::size_t>(key)];
		}
	};

	// represents current character event
	struct PlayerInput{
		glm::vec2 movement{0.0f};
		bool shooting{false};
		bool focused{false};
	};
}

#endif