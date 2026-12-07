#include "Input.hpp"
#include "Window.hpp"
#include <GLFW/glfw3.h>

namespace {
	int ToGlfwKey(engine::Key key) {

		switch (key) {

			case engine::Key::Escape:
				return GLFW_KEY_ESCAPE;
			case engine::Key::Left:
				return GLFW_KEY_LEFT;
			case engine::Key::Right:
				return GLFW_KEY_RIGHT;
			case engine::Key::Up:
				return GLFW_KEY_UP;
			case engine::Key::Down:
				return GLFW_KEY_DOWN;
			case engine::Key::Shift:
				return GLFW_KEY_LEFT_SHIFT;
			case engine::Key::Z:
				return GLFW_KEY_Z;
			case engine::Key::X:
				return GLFW_KEY_X;

		}

		return GLFW_KEY_UNKNOWN;
	}
}

bool engine::IsKeyPressed(const Window& window, Key key) {
	return glfwGetKey(window.GetHandle(), ToGlfwKey(key)) == GLFW_PRESS;
}

engine::PlayerInput engine::ProcessInput(const Window& window) {
	PlayerInput input;

	if(IsKeyPressed(window, engine::Key::Up)){
		input.movement.y += 1.0f;
	}
	if(IsKeyPressed(window, engine::Key::Down)){
		input.movement.y -= 1.0f;
	}
	if(IsKeyPressed(window, engine::Key::Left)){
		input.movement.x -= 1.0f;
	}
	if(IsKeyPressed(window, engine::Key::Right)){
		input.movement.x += 1.0f;
	}

	return input;
}