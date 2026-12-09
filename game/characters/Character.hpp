#ifndef CHARACTER_HPP
#define CHARACTER_HPP

#include <glm/glm.hpp>


// base class for playable characters
// stores shared movement properties and behavior
class Character {
    protected:
        glm::vec2 position;
        float movementSpeed;
    
    public:
        Character(const glm::vec2& startPosition, float speed);

        // Allows derived characters to be destroyed safely through a Character pointer.
        virtual ~Character() = default;

        // Prevent accidental copying and object slicing.
        Character(const Character&) = delete;
        Character& operator=(const Character&) = delete;

        void Move(const glm::vec2& direction, float deltaTime);
        const glm::vec2& GetPosition() const;
};

#endif