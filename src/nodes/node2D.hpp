#pragma once

#include "node.hpp"
#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/fwd.hpp>
#include <memory>
#include <vector>

class Node2D : public Node {
public:
  Node2D ();

  Node2D (
    std::vector<std::unique_ptr<Node>> children,
    glm::vec3 position,
    glm::vec2 scale,
    glm::vec1 rotation,
    std::string name = "Node2D"
  );

  explicit Node2D(const nlohmann::json& j);

  void virtual updateTransform();

  glm::vec3 position;
  glm::vec2 scale;
  glm::vec1 rotation;

  bool transformDirty = false;

  glm::vec3 get_global_position();
  glm::vec2 get_global_scale();
  glm::vec1 get_global_rotation();


  nlohmann::json serialize() override {
    nlohmann::json base_json = Node::serialize();
    base_json["type"] = "Node2D";
    base_json["position"] = {this->position.x, this->position.y, this->position.z};
    base_json["scale"] = {this->scale.x, this->scale.y};
    base_json["rotation"] = this->rotation.x;
    return base_json;
  }

protected:
  glm::vec3 global_position;
  glm::vec2 global_scale;
  glm::vec1 global_rotation;

  glm::vec3 lastPosition;
  glm::vec2 lastScale;
  glm::vec1 lastRotation;
};

// Walks the subtree rooted at `node`, updating every Node2D found (skipping
// through non-Node2D nodes to keep reaching further Node2D descendants).
void updateNode2DTransforms(Node& node);
