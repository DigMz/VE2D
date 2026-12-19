#include "sprite.hpp"
#include <numbers>

Sprite::Sprite (
  std::vector<std::unique_ptr<Node>> children,
  glm::vec3 position,
  glm::vec2 scale,
  glm::vec1 rotation,
  std::string name
) :
  Node2D(
    std::move(children),
    position,
    scale,
    rotation,
    name
  )
{ }

Sprite::Sprite (
  std::vector<std::unique_ptr<Node>> children,
  glm::vec3 position,
  glm::vec2 scale,
  glm::vec1 rotation,
  std::string texturePath,
  std::string name
) :
  Node2D(
    std::move(children),
    position,
    scale,
    rotation,
    name
  ),
  texturePath(texturePath),
  lastTexturePath(texturePath)
{ }

Sprite::Sprite(const nlohmann::json& j) : Sprite(
  {},
  j.contains("position")
    ? glm::vec3{j.at("position")[0].get<float>(), j.at("position")[1].get<float>(), j.at("position")[2].get<float>()}
    : glm::vec3(0.0f),
  j.contains("scale")
    ? glm::vec2{j.at("scale")[0].get<float>(), j.at("scale")[1].get<float>()}
    : glm::vec2(1.0f),
  j.contains("rotation")
    ? glm::vec1{j.at("rotation").get<float>()}
    : glm::vec1(0.0f),
  j.value("texturePath", std::string(DEFAULT_TEXTURE_PATH)),
  j.value("name", std::string("Sprite"))
) {}

void Sprite::_init() {
  std::cout << "Init CanvasItem: " << texturePath << std::endl;
}

void Sprite::_ready() {
  std::cout << "Ready CanvasItem: " << texturePath << std::endl;
}

void Sprite::_process(float deltaTime, bool temporal) {
  if (temporal) rotation += 3.14159 * deltaTime;

  if (lastTexturePath != texturePath) { dirty = true; }
  lastTexturePath = texturePath;
}

void Sprite::updateTransform() {
  Node2D::updateTransform();
  if (transformDirty) dirty = true;
}

