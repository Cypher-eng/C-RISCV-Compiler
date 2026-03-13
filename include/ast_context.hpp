#pragma once

#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace ast {

class Context {
 public:
  int label_count = 0;

  int next_local_offset = -8; // avoid occupy ra and s0
  int current_frame_size = 0;
  int max_frame_size = 0;

  bool collect_only = false;
  std::string current_function_name;
  std::vector<std::string> current_parameters;

  std::unordered_map<std::string, int> globals;

  void ResetFunction() {
    next_local_offset = -8;
    current_frame_size = 0;
    max_frame_size = 0;
    collect_only = false;
    current_function_name.clear();
    current_parameters.clear();
    scopes.clear();
    scope_stack_size.clear();
    loop_break_labels.clear();
    loop_continue_labels.clear();
  }

  void EnterScope() {
    scopes.emplace_back();
    scope_stack_size.push_back(0);
  }

  void ExitScope() {
    if (scopes.empty()) {
      throw std::runtime_error("ExitScope on empty scope stack");
    }

    int bytes = scope_stack_size.back();
    scope_stack_size.pop_back();
    scopes.pop_back();

    next_local_offset += bytes;
    current_frame_size -= bytes;
  }

  int DeclareLocal(const std::string& name, int bytes = 4) {
    if (scopes.empty()) {
      EnterScope();
    }

    if (scopes.back().find(name) != scopes.back().end()) {
      throw std::runtime_error("redeclaration of local: " + name);
    }

    next_local_offset -= bytes;
    current_frame_size += bytes;

    if (current_frame_size > max_frame_size) {
      max_frame_size = current_frame_size;
    }

    scopes.back()[name] = next_local_offset;
    scope_stack_size.back() += bytes;
    return next_local_offset;
  }

  int LookupLocal(const std::string& name) const {
    for (int i = static_cast<int>(scopes.size()) - 1; i >= 0; --i) {
      auto it = scopes[i].find(name);
      if (it != scopes[i].end()) {
        return it->second;
      }
    }
    throw std::runtime_error("unknown local identifier: " + name);
  }

  void DeclareGlobal(const std::string& name, int init_value = 0, bool has_initializer = false) {
    (void)init_value;
    (void)has_initializer;

    if (globals.find(name) != globals.end()) {
      throw std::runtime_error("redeclaration of global: " + name);
    }
    globals[name] = 1;
  }

  bool IsGlobal(const std::string& name) const {
    return globals.find(name) != globals.end();
  }

  int GetAlignedStackSize() const {
    if (max_frame_size == 0) {
      return 0;
    }
    int remainder = max_frame_size % 16;
    return (remainder == 0) ? max_frame_size : max_frame_size + (16 - remainder);
  }

  std::string NewLabel() {
    return ".L" + std::to_string(label_count++);
  }

  void EnterLoop(const std::string& break_label,
                 const std::string& continue_label) {
    loop_break_labels.push_back(break_label);
    loop_continue_labels.push_back(continue_label);
  }

  void ExitLoop() {
    if (loop_break_labels.empty() || loop_continue_labels.empty()) {
      throw std::runtime_error("ExitLoop on empty loop stack");
    }
    loop_break_labels.pop_back();
    loop_continue_labels.pop_back();
  }

  std::string CurrentBreakLabel() const {
    if (loop_break_labels.empty()) {
      throw std::runtime_error("break used outside loop");
    }
    return loop_break_labels.back();
  }

  std::string CurrentContinueLabel() const {
    if (loop_continue_labels.empty()) {
      throw std::runtime_error("continue used outside loop");
    }
    return loop_continue_labels.back();
  }

 private:
  std::vector<std::unordered_map<std::string, int>> scopes;
  std::vector<int> scope_stack_size;

  std::vector<std::string> loop_break_labels;
  std::vector<std::string> loop_continue_labels;
};

}  // namespace ast
