#ifndef INPUT_HPP
#define INPUT_HPP

namespace engine {
	class Window;

	enum class Key { Escape, Left, Right, Up, Down, Shift, Z, X };
	bool IsKeyPressed(const Window& window, Key key);
}

#endif