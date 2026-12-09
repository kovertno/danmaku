#include "Game.hpp"

#include "render/Renderer.hpp"
#include <iostream>
#include <exception>
#include <glm/gtc/matrix_transform.hpp>

Game::~Game() = default;

void Game::Update(float deltaTime) {
    if (m_inputManager.IsPressed(engine::Key::Escape)) {
        m_window.RequestClose();
    }

	engine::PlayerInput input = m_inputManager.ProcessInput();
    m_reimu.Move(input.movement, deltaTime);
}

void Game::Render() {
    m_renderer->Clear();

    glm::mat4 model(1.0f);

    model = glm::translate(model, glm::vec3(m_reimu.GetPosition().x, m_reimu.GetPosition().y, 0.0f));

    model = glm::scale(model, glm::vec3(200.0f, 200.0f, 1.0f));

    m_renderer->Draw(model);
}

bool Game::Init() {
    if (!m_window.InitWindow())
        return false;

    // Register keyboard callbacks after the GLFW window exists.
    m_window.SetInputManager(m_inputManager);

    m_renderer = std::make_unique<engine::Renderer>("shaders/QuadShader.vs", "shaders/QuadShader.fs");
	m_renderer->SetClearColor(0.25f, 0.31f, 0.52f, 0.8f);

    return true;
}

void Game::Run() {
    try {
        if (!Init()) {
            std::cerr << "GAME INIT FAILED!" << std::endl;
            return;
        }

        constexpr double FIXED_DT = 1.0/60.0;

        // Real-time tracking and fixed-step simulation bookkeeping
        double previousTime = m_window.GetTime();
        double accumulator = 0.0;

        // Uses the same clock as GLFW event timestamps.
        double simulationTime = previousTime;

        while (!m_window.ShouldClose()) {
            m_window.PollEvents();

            double currentTime = m_window.GetTime();
            double frameTime = currentTime - previousTime;
            
            previousTime = currentTime;

            accumulator += frameTime;

            // Accumulate real elapsed time, then simulate in fixed 60 Hz steps.
            // Multiple updates may run before a single rendered frame if fps is lower than intended.
            while(accumulator >= FIXED_DT) {
                // Advance the simulation clock and apply input events
                // belonging to this tick before updating gameplay.
                simulationTime += FIXED_DT;
                m_inputManager.ProcessEvents(simulationTime);

                Update(static_cast<float>(FIXED_DT));
                accumulator -= FIXED_DT;
            }
            
            Render();

            m_window.SwapBuffers();
        }
    }
    catch (const std::exception& e) {
        std::cerr << "GAME ERROR: " << e.what() << std::endl;
    }

    // destroy render object and set uniqueptr to empty
    m_renderer.reset();
}