#pragma once

#include <concepts>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include <nlohmann/json.hpp>

class Node {
public:
  std::string name = "Node";
  std::vector<std::unique_ptr<Node>> children;

  Node(std::vector<std::unique_ptr<Node>> children);
  Node(std::string name, std::vector<std::unique_ptr<Node>> children);
  explicit Node(const nlohmann::json& j);
  virtual ~Node() = default;
  Node(Node&&) = default;
  Node& operator=(Node&&) = default;

  void virtual init();
  void virtual ready();
  void virtual process(float deltaTime, bool temporal);

  template<std::derived_from<Node> T, class... Args>
  void addChild(Args&&... args) {
    children.push_back(std::make_unique<T>(std::forward<Args>(args)...));
  }

  void switchParent(Node* parent);

  virtual nlohmann::json serialize() {
    return {
      {"children", this->serializeChildren()},
      {"type", "Node"},
      {"name", this->name},
    };
  }

  nlohmann::json serializeChildren() {
    nlohmann::json children = nlohmann::json::array();
    for (const std::unique_ptr<Node>& child : this->children) {
      children.push_back(child->serialize());
    }
    return children;
  }

protected:
  Node* parent = nullptr;

  void virtual _init(); // Called before children's init
  void virtual _ready(); // Called after children's ready
  void virtual _process(float deltaTime, bool temporal); // Called every frame
};
