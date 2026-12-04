#include "Renderer.hpp"

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>

engine::Renderer::Renderer(const char* vertexPath, const char* fragmentPath)
    : shader(vertexPath, fragmentPath),
      projection(glm::ortho(0.0f, 1620.0f, 0.0f, 960.0f, -1.0f, 1.0f)) {
		
}

void engine::Renderer::SetClearColor(float r, float g, float b, float a) {
    glClearColor(r, g, b, a);
}

void engine::Renderer::Clear() {
    glClear(GL_COLOR_BUFFER_BIT);
}

void engine::Renderer::Draw(const glm::mat4& model) const {
    shader.Use();

    shader.SetMat4("projection", projection);
    shader.SetMat4("model", model);

    quad.Draw();
}