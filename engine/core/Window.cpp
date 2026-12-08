#include "Window.hpp"
#include "InputManager.hpp"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

namespace {
	void KeyCallback(GLFWwindow* window, int key, int, int action, int) {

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
	glfwSetWindowUserPointer(m_handle, &inputManager);
	glfwSetKeyCallback(m_handle, KeyCallback);
}

GLFWwindow* engine::Window::GetHandle() const{
	return m_handle;
}