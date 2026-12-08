#include "InputManager.hpp"

void engine::InputManager::PushEvent(const InputEvent& event) {
    events.push(event);
}

void engine::InputManager::ProcessEvents(double simulationTime) {
    while(!events.empty() && events.front().timestamp <= simulationTime) {
        state.Set(events.front().key, events.front().pressed);
        events.pop();
    }
}

engine::PlayerInput engine::InputManager::ProcessInput() const {
    PlayerInput input;

    if(state.IsPressed(Key::Up)) {
        input.movement.y += 1.0f;
    }

    if(state.IsPressed(Key::Down)) {
        input.movement.y -= 1.0f;
    }

    if(state.IsPressed(Key::Right)) {
        input.movement.x += 1.0f;
    }

    if(state.IsPressed(Key::Left)) {
        input.movement.x -= 1.0f;
    }

    input.shooting = state.IsPressed(Key::Z);

    input.focused = state.IsPressed(Key::Shift);

    return input;
}