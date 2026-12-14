#include "json_document.hpp"

#include <algorithm>
#include <functional>
#include <utility>

JsonDocument::JsonDocument(ordered_json& root) : root_(root) {}

ordered_json& JsonDocument::GetNode(const JsonPath& path) {
  ordered_json* node = &root_;
  for (const auto& key_or_index : path) {
    try {
      if (node->is_object()) {
        node = &node->at(key_or_index);
      } else if (node->is_array()) {
        size_t index = std::stoul(key_or_index);
        node = &node->at(index);
      } else {
        return root_;
      }
    } catch (...) {
      return root_;
    }
  }
  return *node;
}

const ordered_json& JsonDocument::GetNode(const JsonPath& path) const {
  const ordered_json* node = &root_;
  for (const auto& key_or_index : path) {
    try {
      if (node->is_object()) {
        node = &node->at(key_or_index);
      } else if (node->is_array()) {
        size_t index = std::stoul(key_or_index);
        node = &node->at(index);
      } else {
        return root_;
      }
    } catch (...) {
      return root_;
    }
  }
  return *node;
}

std::string JsonDocument::CleanStringForJson(std::string str) {
  str.erase(std::remove(str.begin(), str.end(), '\n'), str.end());
  str.erase(std::remove(str.begin(), str.end(), '\r'), str.end());
  return str;
}

ordered_json JsonDocument::ParseValue(const std::string& raw_value) {
  std::string cleaned_value = CleanStringForJson(raw_value);
  try {
    return ordered_json::parse(cleaned_value);
  } catch (...) {
    return cleaned_value;
  }
}

void JsonDocument::EditValue(const JsonPath& path, const std::string& key, const ordered_json& value) {
  ordered_json& parent = GetNode(path);
  if (parent.is_array()) {
    try {
      parent.at(std::stoul(key)) = value;
    } catch (...) {}
  } else if (parent.is_object()) {
    parent[key] = value;
  }
}

void JsonDocument::UpdateValueFromString(const JsonPath& path, const std::string& key, const std::string& new_value) {
  EditValue(path, key, ParseValue(new_value));
}

void JsonDocument::AddKey(const JsonPath& path, const std::string& key, const ordered_json& value) {
  GetNode(path)[key] = value;
}

void JsonDocument::RemoveKey(const JsonPath& path, const std::string& key) {
  GetNode(path).erase(key);
}

void JsonDocument::AddArrayElement(const JsonPath& path, const ordered_json& value) {
  GetNode(path).push_back(value);
}

void JsonDocument::RemoveLastArrayElement(const JsonPath& path) {
  ordered_json& arr = GetNode(path);
  if (arr.is_array() && !arr.empty()) {
    arr.erase(arr.size() - 1);
  }
}

void JsonDocument::InsertArrayElement(const JsonPath& path, int index, const ordered_json& value) {
  ordered_json& arr = GetNode(path);
  if (arr.is_array() && index >= 0 && static_cast<size_t>(index) <= arr.size()) {
    arr.insert(arr.begin() + index, value);
  }
}

void JsonDocument::RemoveArrayElement(const JsonPath& path, int index) {
  ordered_json& arr = GetNode(path);
  if (arr.is_array() && index >= 0 && static_cast<size_t>(index) < arr.size()) {
    arr.erase(index);
  }
}

void JsonDocument::RenameKey(const JsonPath& path, const std::string& old_key, const std::string& new_key) {
  if (old_key == new_key) return;
  ordered_json& node = GetNode(path);
  node[new_key] = node[old_key];
  node.erase(old_key);
}

bool JsonDocument::MoveKey(const JsonPath& path, const std::string& key, int direction) {
  ordered_json& parent = GetNode(path);
  if (parent.is_array()) {
    try {
      int index = static_cast<int>(std::stoul(key));
      int new_index = index + direction;
      if (new_index < 0 || static_cast<size_t>(new_index) >= parent.size()) return false;
      std::swap(parent[index], parent[new_index]);
      return true;
    } catch (...) {
      return false;
    }
  } else if (parent.is_object()) {
    std::vector<std::pair<std::string, ordered_json>> items;
    int index = -1;
    int current_idx = 0;
    for (auto& [k, v] : parent.items()) {
      if (k == key) index = current_idx;
      items.push_back({k, v});
      current_idx++;
    }
    if (index == -1) return false;
    int new_index = index + direction;
    if (new_index < 0 || static_cast<size_t>(new_index) >= items.size()) return false;
    std::swap(items[index], items[new_index]);
    parent.clear();
    for (const auto& item : items) {
      parent[item.first] = item.second;
    }
    return true;
  }
  return false;
}

std::vector<SearchResult> JsonDocument::Search(const JsonPath& start_path, const std::string& query) const {
  std::vector<SearchResult> results;
  if (query.empty()) {
    return results;
  }
  auto get_path_string = [](const JsonPath& path) {
    std::string str;
    for (size_t i =  0; i < path.size(); ++i) {
      str += path[i];
      if (i < path.size() - 1) str += " > ";
    }
    return str;
  };

  std::function<void(const ordered_json&, JsonPath)> search_recursive = [&](const ordered_json& node, JsonPath path) {
    if (node.is_object()) {
      for (const auto& [key, val] : node.items()) {
        std::vector<std::string> current_path = path;
        current_path.push_back(key);
        if (key.find(query) != std::string::npos) {
          results.push_back({current_path, "Key: " + key + " (Path: " + get_path_string(current_path) + ")"});
        }
        if (val.is_string() && val.get<std::string>().find(query) != std::string::npos) {
          results.push_back({current_path, "Val: " + val.get<std::string>() + " (Path: " + get_path_string(current_path) + ")"});
        }
        search_recursive(val, current_path);
      }
    } else if (node.is_array()) {
      for (size_t i = 0; i < node.size(); ++i) {
        JsonPath current_path = path;
        current_path.push_back(std::to_string(i));
        if (node[i].is_string() && node[i].get<std::string>().find(query) != std::string::npos) {
          results.push_back({current_path, "Val: " + node[i].get<std::string>() + " (Path: " + get_path_string(current_path) + ")"});
        }
        search_recursive(node[i], current_path);
      }
    }
  };

  search_recursive(GetNode(start_path), start_path);
  return results;
}
