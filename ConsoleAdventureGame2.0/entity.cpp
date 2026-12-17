// Implementations partagees : elles ne dependent pas du type de terrain.
#include "Entity.h"
#include "Map.h"
#include <algorithm>
Entity::Entity(Vector2 position, int vie, char symbole) : position_(position), life_(std::max(0, vie)), symbole_(symbole) {}
char Entity::GetSymbole() const { return symbole_; }
void Entity::Update() {}
void Entity::Move(const Vector2& direction) { position_ += direction; }
bool Entity::attack(Map& map, std::vector<Entity*>& entities) {
    (void)map; // Le terrain ne modifie pas la portée de l'attaque au contact.
    for (Entity* target : entities) {
        if (!target || target == this || !target->IsAlive()) continue;
        const Vector2 targetPosition = target->GetPosition();
        const int distance = (position_.x > targetPosition.x ? position_.x - targetPosition.x : targetPosition.x - position_.x) +
            (position_.y > targetPosition.y ? position_.y - targetPosition.y : targetPosition.y - position_.y);
        if (distance == 1) {
            target->TakeDamage(1);
            return true;
        }
    }
    return false;
}
void Entity::TakeDamage(int degats) { life_ = std::max(0, life_ - std::max(0, degats)); }
bool Entity::IsAlive() const { return life_ > 0; }
Vector2 Entity::GetPosition() const { return position_; }
void Entity::SetPosition(Vector2 position) { position_ = position; }
int Entity::GetLife() const { return life_; }
