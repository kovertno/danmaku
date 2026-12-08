#ifndef WINDOW_HPP
#define WINDOW_HPP

struct GLFWwindow;

namespace engine {

	class InputManager;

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

		void SetInputManager(InputManager& inputManager);

		GLFWwindow* GetHandle() const;
	};


}


#endif