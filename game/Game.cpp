#include "Game.hpp"
#include "core/Input.hpp"
#include "render/Renderer.hpp"

void Game::Update() {

	if (engine::IsKeyPressed(m_window, engine::Key::Escape)) {
		m_window.RequestClose();
	}

	engine::SetClearColor(0.25f, 0.31f, 0.52f, 0.8f);

}

void Game::Render() {

	engine::Clear();

}

bool Game::Init() {
	
}

void Game::Run() {

	if(!m_window.InitWindow())
		return;

	while (!m_window.ShouldClose()) {
		m_window.PollEvents();

		Update();
		Render();

		m_window.SwapBuffers();

	}
}

Game::~Game() = default;