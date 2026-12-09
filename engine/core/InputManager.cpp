#include "InputManager.hpp"

bool engine::InputManager::IsPressed(Key key) const {
    return state.IsPressed(key);
}

// called by a GLFW callback to buffer an event
// the event is applied later, during its appropriate simulation tick
void engine::InputManager::PushEvent(const InputEvent& event) {
    events.push(event);
}

void engine::InputManager::ProcessEvents(double simulationTime) {
    // process only events whose timestamps are at or before the current simulation tick
    while(!events.empty() && events.front().timestamp <= simulationTime) {
        state.Set(events.front().key, events.front().pressed);
        events.pop();
    }
}

// Converts held keys into gameplay commands
// opposite directions cancel; diagonal movement is normalized by a Character(all movement calcs are inside character class)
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