#pragma once

#include "json_types.hpp"

#include <string>
#include <vector>

using JsonPath = std::vector<std::string>;

/// @brief 検索結果
struct SearchResult {
  JsonPath path;
  std::string label;
};

/// @brief JSONデータを操作・検査するクラス。
class JsonDocument {
 public:
  /// @brief 編集対象のJSONデータ参照を受け取って構築する。
  explicit JsonDocument(ordered_json& root);

  /// @brief ルートからのパスに基づいてJSONノードを得る。
  ordered_json& GetNode(const JsonPath& path);
  const ordered_json& GetNode(const JsonPath& path) const;

  /// @brief 文字列から改行文字を削除する。
  static std::string CleanStringForJson(std::string str);

  /// @brief 入力文字列をJSON値としてパースする。
  static ordered_json ParseValue(const std::string& raw_string);

  /// @brief 値を編集する。
  void EditValue(const JsonPath& path, const std::string& key, const ordered_json& value);

  /// @brief 文字列入力をパースして値を更新する。
  void UpdateValueFromString(const JsonPath& path, const std::string& key, const std::string& new_value);

  /// @brief キーと値のペアを追加する。
  void AddKey(const JsonPath& path, const std::string& key, const ordered_json& value);

  /// @brief キーを削除する。
  void RemoveKey(const JsonPath& path, const std::string& key);

  /// @brief 配列末尾に要素を追加する。
  void AddArrayElement(const JsonPath& path, const ordered_json& value);

  /// @brief 配列の最後の要素を削除する。
  void RemoveLastArrayElement(const JsonPath& path);

  /// @brief 配列の指定位置に要素を挿入する。
  void InsertArrayElement(const JsonPath& path, int index, const ordered_json& value);

  /// @brief 配列の指定位置の要素を削除する。
  void RemoveArrayElement(const JsonPath& path, int index);

  /// @brief キー名を変更する。
  void RenameKey(const JsonPath& path, const std::string& old_key, const std::string& new_key);

  /// @brief 要素の順序を移動する。
  /// @return 移動した場合はtrue、移動できなければfalse。
  bool MoveKey(const JsonPath& path, const std::string& key, int direction);

  /// @brief 指定パス配下を再帰的に検索する。
  std::vector<SearchResult> Search(const JsonPath& start_path, const std::string& query) const;

 private:
  ordered_json& root_;
};

