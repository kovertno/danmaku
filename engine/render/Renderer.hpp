#ifndef RENDERER_HPP
#define RENDERER_HPP

#include "Shader.hpp"
#include "QuadRenderer.hpp"
#include <glm/glm.hpp>

namespace engine {

	// coordinates shader usage, transformations, and drawind
	// owns the rendering resources used by the OpenGL pipeline
	class Renderer {
		private:
			Shader shader;
			QuadRenderer quad;

			glm::mat4 projection;

		public:
		Renderer(const char* vertexPath, const char* fragmentPath);
		~Renderer() = default;

		Renderer(const Renderer&) = delete;
		Renderer& operator=(const Renderer&) = delete;

		void SetClearColor(float r, float g, float b, float a);
		void Clear();
		void Draw(const glm::mat4& model) const;
	};


}

#endif