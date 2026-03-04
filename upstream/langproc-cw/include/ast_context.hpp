#pragma once
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

class AstContext {
 public:
  int label_count = 0;

  int frame_size = 0;
  int next_local_offset = 0;

  void EnterScope() {
    scopes.emplace_back();
    scope_stack_size.push_back(0);
  }

  void ExitScope() {
    if (scopes.empty())
      throw std::runtime_error("ExitScope on empty scope stack");
    int bytes = scope_stack_size.back();
    scope_stack_size.pop_back();
    scopes.pop_back();
    next_local_offset += bytes;
    frame_size -= bytes;
  }

  int DeclareLocal(const std::string& name, int bytes = 4) {
    if (scopes.empty()) EnterScope();
    if (scopes.back().find(name) != scopes.back().end())
      throw std::runtime_error("redeclaration of local: " + name);

    next_local_offset -= bytes;
    frame_size += bytes;

    scopes.back()[name] = next_local_offset;
    scope_stack_size.back() += bytes;
    return next_local_offset;
  }

  int LookupLocal(const std::string& name) const {
    for (int i = (int)scopes.size() - 1; i >= 0; --i) {
      auto it = scopes[i].find(name);
      if (it != scopes[i].end()) return it->second;
    }
    throw std::runtime_error("unknown identifier: " + name);
  }

  std::string NewLabel() { return ".L" + std::to_string(label_count++); }

  void EnterLoop(const std::string& break_label,
                 const std::string& continue_label) {
    loop_break_labels.push_back(break_label);
    loop_continue_labels.push_back(continue_label);
  }

  void ExitLoop() {
    if (loop_break_labels.empty() || loop_continue_labels.empty())
      throw std::runtime_error("ExitLoop on empty loop stack");
    loop_break_labels.pop_back();
    loop_continue_labels.pop_back();
  }

  std::string CurrentBreakLabel() const {
    if (loop_break_labels.empty())
      throw std::runtime_error("break used outside loop");
    return loop_break_labels.back();
  }

  std::string CurrentContinueLabel() const {
    if (loop_continue_labels.empty())
      throw std::runtime_error("continue used outside loop");
    return loop_continue_labels.back();
  }

 private:
  std::vector<std::unordered_map<std::string, int>> scopes;
  std::vector<int> scope_stack_size;

  std::vector<std::string> loop_break_labels;
  std::vector<std::string> loop_continue_labels;
};
