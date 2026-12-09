#include "Character.hpp"

Character::Character(const glm::vec2& startPosition, float speed) : position(startPosition), movementSpeed(speed){
    
}

// Normalize nonzero input to prevent faster diagonal movement.
// DeltaTime makes movement proportional to simulated elapsed time.
void Character::Move(const glm::vec2& direction, float deltaTime) {
    if(glm::length(direction) > 0.0f){
        position += glm::normalize(direction) * movementSpeed * deltaTime;
    }
}

const glm::vec2& Character::GetPosition() const {
    return position;
}