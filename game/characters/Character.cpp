#include "Character.hpp"

Character::Character(const glm::vec2& startPosition, float speed) : position(startPosition), movementSpeed(speed){
    
}

void Character::Move(const glm::vec2& direction, float deltaTime) {
    if(glm::length(direction) > 0.0f){
        position += glm::normalize(direction) * movementSpeed * deltaTime;
    }
}

const glm::vec2& Character::GetPosition() const {
    return position;
}