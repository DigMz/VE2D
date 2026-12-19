#include "scene_serializer.hpp"

#include "nodes/node2D.hpp"
#include "nodes/sprite.hpp"

#include <filesystem>
#include <fstream>
#include <functional>
#include <stdexcept>
#include <unordered_map>

using json = nlohmann::json;

namespace {

// The one place in the codebase allowed to know about every concrete Node
// subclass at once, so node.hpp/node2D.hpp/sprite.hpp never have to include
// each other.
const std::unordered_map<std::string, std::function<std::unique_ptr<Node>(const json&)>>& nodeFactories() {
  static const std::unordered_map<std::string, std::function<std::unique_ptr<Node>(const json&)>> factories = {
    {"Node",   [](const json& j) { return std::make_unique<Node>(j); }},
    {"Node2D", [](const json& j) { return std::make_unique<Node2D>(j); }},
    {"Sprite", [](const json& j) { return std::make_unique<Sprite>(j); }},
  };
  return factories;
}


} // namespace

std::unique_ptr<Node> deserialize(const json& j) {
  const std::string type = j.value("type", std::string("Node"));

  const auto& factories = nodeFactories();
  const auto it = factories.find(type);
  if (it == factories.end()) {
    throw std::runtime_error("from_json: unknown node type '" + type + "'");
  }

  std::unique_ptr<Node> node = it->second(j);

  if (j.contains("children")) {
    for (const json& childJson : j.at("children")) {
      node->children.push_back(deserialize(childJson));
    }
  }

  return node;
}

void saveSceneToFile(Node& root, const std::string& path) {
  std::filesystem::path filePath(path);
  if (filePath.has_parent_path()) {
    std::filesystem::create_directories(filePath.parent_path());
  }

  std::ofstream file(filePath);
  if (!file.is_open()) {
    throw std::runtime_error("saveSceneToFile: failed to open '" + path + "' for writing");
  }
  file << root.serialize().dump(2);
}

std::unique_ptr<Node> loadSceneFromFile(const std::string& path) {
  std::ifstream file(path);
  if (!file.is_open()) {
    throw std::runtime_error("loadSceneFromFile: failed to open '" + path + "' for reading");
  }

  json j;
  try {
    file >> j;
  } catch (const json::parse_error& e) {
    throw std::runtime_error("loadSceneFromFile: failed to parse '" + path + "': " + std::string(e.what()));
  }

  return deserialize(j);
}
