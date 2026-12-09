#ifndef INPUT_MANAGER_HPP
#define INPUT_MANAGER_HPP

#include <queue>
#include "Input.hpp"

namespace engine {
    
    // buffers keyboard events and maintains the current input state
    // converts keyboard state into gameplay commands for each simulation tick
    class InputManager {
        private:
            // fifo queue preserves the order of keyboard events
            std::queue<InputEvent> events;
            // remembers held keys between simulation updates
            InputState state;

        public: 
            bool IsPressed(Key key) const;
            void PushEvent(const InputEvent& event);

            void ProcessEvents(double simulationTime);
            PlayerInput ProcessInput() const;
    };

}

#endif