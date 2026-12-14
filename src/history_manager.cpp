#include "history_manager.hpp"

void HistoryManager::Push(const EditAction& action) {
  undo_stack_.push(action);
  while (!redo_stack_.empty()) {
    redo_stack_.pop();
  }
}

bool HistoryManager::CanUndo() const {
  return !undo_stack_.empty();
}

bool HistoryManager::CanRedo() const {
  return !redo_stack_.empty();
}

const EditAction* HistoryManager::Undo() {
  if (!CanUndo()) return nullptr;
  EditAction action = undo_stack_.top();
  undo_stack_.pop();
  action.undo();
  redo_stack_.push(action);
  return &redo_stack_.top();
}

const EditAction* HistoryManager::Redo() {
  if (!CanRedo()) return nullptr;
  EditAction action = redo_stack_.top();
  redo_stack_.pop();
  action.redo();
  undo_stack_.push(action);
  return &undo_stack_.top();
}