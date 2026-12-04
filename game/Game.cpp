#include "Game.hpp"

#include "core/Input.hpp"
#include "render/Renderer.hpp"

#include <iostream>
#include <exception>
#include <glm/gtc/matrix_transform.hpp>

Game::~Game() = default;

void Game::Update() {
    if (engine::IsKeyPressed(m_window, engine::Key::Escape)) {
        m_window.RequestClose();
    }

    m_renderer->SetClearColor(0.25f, 0.31f, 0.52f, 0.8f);
}

void Game::Render() {
    m_renderer->Clear();

    glm::mat4 model(1.0f);

    model = glm::translate(model, glm::vec3(810.0f, 480.0f, 0.0f));

    model = glm::scale(model, glm::vec3(200.0f, 200.0f, 1.0f));

    m_renderer->Draw(model);
}

bool Game::Init() {
    if (!m_window.InitWindow())
        return false;

    m_renderer = std::make_unique<engine::Renderer>("shaders/QuadShader.vs", "shaders/QuadShader.fs");

    return true;
}

void Game::Run() {
    try {
        if (!Init()) {
            std::cerr << "GAME INIT FAILED!" << std::endl;
            return;
        }

        while (!m_window.ShouldClose()) {
            m_window.PollEvents();

            Update();
            Render();

            m_window.SwapBuffers();
        }
    }
    catch (const std::exception& e) {
        std::cerr << "GAME ERROR: " << e.what() << std::endl;
    }

    m_renderer.reset();
}