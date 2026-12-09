#ifndef WINDOW_HPP
#define WINDOW_HPP

// only a pointer is stored inside a class so the complete glfwwindow definition is not needed at compile time
struct GLFWwindow;

namespace engine {

	// reference to input manager is needed to connect the keyboard callback to input manager
	class InputManager;

	// Manages the GLFW window and OpenGL context.
	// Provides an interface between Game and GLFW.
	class Window {
	private:
		unsigned int width;
		unsigned int height;

		GLFWwindow* m_handle = nullptr;

	public:
		Window(unsigned int width, unsigned int height) {
			this->width = width;
			this->height = height;
		}

		~Window();
	
		Window(const Window&) = delete;
		Window& operator=(const Window&) = delete;

		[[nondiscard]] bool InitWindow();
		void PollEvents();
		void SwapBuffers();
		bool ShouldClose() const;
		void RequestClose();
		double GetTime() const;

		// connects InputManager to GLFW so keybaord events can be forwarded into the queue
		void SetInputManager(InputManager& inputManager);

		GLFWwindow* GetHandle() const;
	};


}


#endif