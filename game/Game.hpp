#ifndef GAME_HPP
#define GAME_HPP

#include "core/Window.hpp"

#include <memory>

namespace engine {
    class Renderer;
}

class Game {
private:
    engine::Window m_window{1620, 960};

    std::unique_ptr<engine::Renderer> m_renderer;

    void Update();
    void Render();

public:
    Game() = default;
    ~Game();

    bool Init();
    void Run();
};

#endif