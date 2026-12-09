#ifndef INPUT_HPP
#define INPUT_HPP

#include <glm/glm.hpp>
#include <array>
#include <cstddef>

namespace engine {

	// engine-supported key list
	// count is used to determine the size of the InputState array
	enum class Key { Escape, Left, Right, Up, Down, Shift, Z, X, Count };

	// respresents a single key press/release transition
	// timestamp determines which simulation tick processes the event
	struct InputEvent{
		Key key;
		bool pressed;
		double timestamp;
	};

	// persistent keyboard state, updated from queued InputEvents
	// unlike PlayerInput, this state survives between simulation ticks
	struct InputState{
		std::array<bool, static_cast<std::size_t>(Key::Count)> pressed{};

		void Set(Key key, bool value) {
			pressed[static_cast<std::size_t>(key)] = value;
		}

		bool IsPressed(Key key) const {
			return pressed[static_cast<std::size_t>(key)];
		}
	};

	// gameplay commands generated for a simulation update
	struct PlayerInput{
		glm::vec2 movement{0.0f};
		bool shooting{false};
		bool focused{false};
	};
}

#endif