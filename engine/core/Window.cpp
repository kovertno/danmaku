#include "Window.hpp"
#include "InputManager.hpp"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <optional>

// GLFW-specific helpers used only inside this file
namespace {
	// converts GLFW key codes into engine keys
	// unsupported keys return nullopt
	std::optional<engine::Key> FromGlfwKey(int key) {
		switch(key) {
			case GLFW_KEY_ESCAPE:
				return engine::Key::Escape;
			
			case GLFW_KEY_LEFT:
				return engine::Key::Left;

			case GLFW_KEY_RIGHT:
				return engine::Key::Right;

			case GLFW_KEY_UP:
				return engine::Key::Up;

			case GLFW_KEY_DOWN:
				return engine::Key::Down;

			case GLFW_KEY_LEFT_SHIFT:
				return engine::Key::Shift;

			case GLFW_KEY_Z:
				return engine::Key::Z;

			case GLFW_KEY_X:
				return engine::Key::X;

			default:
				return std::nullopt;
		}
	}

	// called by GLFW when keyboard events are processed
	// records supported press/release events without modifying gameplay state
	void KeyCallback(GLFWwindow* window, int key, int, int action, int) {
		if(action != GLFW_PRESS && action != GLFW_RELEASE) {
			return;
		}

		auto convertedKey = FromGlfwKey(key);

		if(!convertedKey) {
			return;
		}

		engine::InputEvent event{
			*convertedKey, // Safe to dereference because we already checked for an empty optional.
			action == GLFW_PRESS,
			glfwGetTime()
		};

		// GLFW stores our InputManager address as a generic void*
		// Convert it back to InputManager* to access its methods
		auto* manager = static_cast<engine::InputManager*>(glfwGetWindowUserPointer(window));

		if(!manager) {
			return;
		}

		manager->PushEvent(event);
	}
}

engine::Window::~Window() {
	if (m_handle)
		glfwDestroyWindow(m_handle);
	glfwTerminate();
}

bool engine::Window::InitWindow() {

	glfwSetErrorCallback([](int error, const char* desc) {
		std::cout << "GLFW error " << error << ": " << desc << std::endl;
		});

	if(!glfwInit()) {
		std::cerr << "Failed to initialize GLFW.\n";
		return false;
	}
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	// window creation
	m_handle = glfwCreateWindow(width, height, "danmaku", nullptr, nullptr);
	if (m_handle == NULL) {
		std::cout << "Failed to create GLFW window." << std::endl;
		glfwTerminate();
		return false;
	}

	glfwMakeContextCurrent(m_handle);
	// enable v-sync (0off, 1on), to make the buffer swaps match the refresh rate of the monitor
	glfwSwapInterval(1);

	// ask the driver (through GLFW) where each OpenGL function is → store the addresses in GLAD's table → if that fails, report an error and stop
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cout << "Failed to initialize GLAD." << std::endl;
		return false;
	}

	return true;
}

void engine::Window::PollEvents() {
	glfwPollEvents();
}

void engine::Window::SwapBuffers() {
	glfwSwapBuffers(m_handle);
}

bool engine::Window::ShouldClose() const {
	return glfwWindowShouldClose(m_handle);
}

void engine::Window::RequestClose() {
	glfwSetWindowShouldClose(m_handle, true);
}

double engine::Window::GetTime() const {
	return glfwGetTime();
}

void engine::Window::SetInputManager(InputManager& inputManager) {
	// store the managers address in GLFW
	glfwSetWindowUserPointer(m_handle, &inputManager);
	// register the callback GLFW invokes when processing keyboard events
	glfwSetKeyCallback(m_handle, KeyCallback);
}

GLFWwindow* engine::Window::GetHandle() const{
	return m_handle;
}