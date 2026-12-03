#ifndef RENDERER_HPP
#define RENDERER_HPP

#include "Shader.hpp"
#include "QuadRenderer.hpp"

namespace engine {

	class Renderer {
		private:
			Shader shader;
			QuadRenderer quad;
		public:

		Renderer(const char* vertexPath, const char* fragmentPath);
		~Renderer() = default;

		Renderer(const Renderer&) = delete;
		Renderer& operator=(const Renderer&) = delete;

		void SetClearColor(float r, float g, float b, float a);
		void Clear();
		void Draw() const;
	};


}

#endif