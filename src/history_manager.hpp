#pragma once

#include <functional>
#include <stack>
#include <string>
#include <vector>

/// @brief 操作単位
struct EditAction {
  std::function<void()> undo;
  std::function<void()> redo;
  std::vector<std::string> path;
  std::string focus_key;
};

/// @brief 履歴管理
class HistoryManager {
 public:
  /// @brief 操作を保存する。
  void Push(const EditAction& action);

  /// @brief Undo可能か。
  bool CanUndo() const;

  /// @brief Redo可能か。
  bool CanRedo() const;
  
  /// @brief Undoを実行する。
  /// @return Undoした操作。
  const EditAction* Undo();

  /// @brief Redoを実行する。
  /// @return Redoした操作。
  const EditAction* Redo();

 private:
  std::stack<EditAction> undo_stack_;
  std::stack<EditAction> redo_stack_;
};
