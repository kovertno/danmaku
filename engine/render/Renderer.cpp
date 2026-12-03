#include "Renderer.hpp"
#include <glad/glad.h>

engine::Renderer::Renderer(const char* vertexPath, const char* fragmentPath) : shader(vertexPath, fragmentPath) {

}

void engine::Renderer::SetClearColor(float r, float g, float b, float a) {
	glClearColor(r, g, b, a);
}

void engine::Renderer::Clear() {
	glClear(GL_COLOR_BUFFER_BIT);
}

void engine::Renderer::Draw() const {
	shader.Use();
	quad.Draw();
}