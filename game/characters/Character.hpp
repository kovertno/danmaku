#ifndef CHARACTER_HPP
#define CHARACTER_HPP

#include <glm/glm.hpp>

class Character {
    protected:
        glm::vec2 position;
        float movementSpeed;
    
    public:
        Character(const glm::vec2& startPosition, float speed);
        virtual ~Character() = default;

        Character(const Character&) = delete;
        Character& operator=(const Character&) = delete;

        void Move(const glm::vec2& direction, float deltaTime);
        const glm::vec2& GetPosition() const;
};

#endif