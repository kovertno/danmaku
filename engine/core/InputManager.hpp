#ifndef INPUT_MANAGER_HPP
#define INPUT_MANAGER_HPP

#include <queue>
#include "Input.hpp"

namespace engine {
    
    class InputManager {
        private:
            std::queue<InputEvent> events;
            InputState state;

        public: 
            void PushEvent(const InputEvent& event);

            void ProcessEvents(double simulationTime);
            PlayerInput ProcessInput() const;
    };

}

#endif