#include "Renderer.hpp"
#include <GLAD/glad.h>

void engine::SetClearColor(float r, float g, float b, float a) {
	glClearColor(r, g, b, a);
}

void engine::Clear() {
	glClear(GL_COLOR_BUFFER_BIT);
}