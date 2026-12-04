#include "Renderer.hpp"
<<<<<<< HEAD
#include <GLAD/glad.h>
#include <glm/glc/matrix_transform.hpp>
=======
#include <glad/glad.h>
>>>>>>> 5e72847b744be814940736d0997438f7b9b3c341

<<<<<<< HEAD
engine::Renderer::Renderer(const char* vertexPath, const char* fragmentPath)
 : quad(vertexPath, fragmentPath), projection(glm::ortho(0.0f, 1620.0f, 0.0f, 960.0f, -1.0f, 1.0f)) {

}

=======
engine::Renderer::Renderer(const char* vertexPath, const char* fragmentPath) : shader(vertexPath, fragmentPath) {

}

>>>>>>> 5e72847b744be814940736d0997438f7b9b3c341
void engine::Renderer::SetClearColor(float r, float g, float b, float a) {
	glClearColor(r, g, b, a);
}

void engine::Renderer::Clear() {
	glClear(GL_COLOR_BUFFER_BIT);
}
<<<<<<< HEAD

void engine::Renderer::Draw(const glm::mat4& model) const {
	shader.Use();

	shader.SetMat4("projection", projection);
	shader.SetMat4("model", model);

	quad.Draw();
}
=======

void engine::Renderer::Draw() const {
	shader.Use();
	quad.Draw();
}
>>>>>>> 5e72847b744be814940736d0997438f7b9b3c341