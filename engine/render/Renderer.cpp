#include "Renderer.hpp"
#include <GLAD/glad.h>

void engine::Renderer::SetClearColor(float r, float g, float b, float a) {
	glClearColor(r, g, b, a);
}

void engine::Renderer::Clear() {
	glClear(GL_COLOR_BUFFER_BIT);
}