#pragma once

#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

#include "ast_type_specifier.hpp"

namespace ast {

enum class LocalKind { Scalar, Pointer, Array };

struct LocalInfo {
  int offset = 0;
  int bytes = 4;
  LocalKind kind = LocalKind::Scalar;
  int array_size = 0;
  bool is_float = false;
  bool is_double = false;
};

enum class GlobalKind { Scalar, Array };

struct GlobalInfo {
  GlobalKind kind = GlobalKind::Scalar;
  int array_size = 0;
  int bytes = 4;
  TypeSpecifier type = TypeSpecifier::INT;
};

class Context {
 public:
  int label_count = 0;

  int next_local_offset = -8;
  int current_frame_size = 0;
  int max_frame_size = 0;
  bool is_float_expr = false;
  bool is_double_expr = false;

  bool collect_only = false;
  std::string current_function_name;

  struct ParamData {
    TypeSpecifier type;
    std::string name;
    bool is_pointer = false;
  };

  std::vector<ParamData> current_parameters;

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
    switch_break_labels.clear();
  }

  void EnterScope() {
    scopes.emplace_back();
    scope_stack_size.push_back(0);
  }

  void ExitScope() {
    if (scopes.empty()) {
      throw std::runtime_error("ExitScope error");
    }

    int bytes = scope_stack_size.back();
    scope_stack_size.pop_back();
    scopes.pop_back();

    next_local_offset += bytes;
    current_frame_size -= bytes;
  }

  int DeclareLocal(const std::string& name, int bytes = 4,
                   bool is_float = false, bool is_double = false) {
    return DeclareLocalWithKind(name, bytes, LocalKind::Scalar, 0, is_float,
                                is_double);
  }

  int DeclarePointer(const std::string& name) {
    return DeclareLocalWithKind(name, 4, LocalKind::Pointer, 0);
  }

  int DeclareArray(const std::string& name, int size) {
    if (size <= 0) {
      throw std::runtime_error("array size error");
    }
    return DeclareLocalWithKind(name, size * 4, LocalKind::Array, size);
  }

  int LookupLocal(const std::string& name) const {
    return LookupLocalInfo(name).offset;
  }

  const LocalInfo& LookupLocalInfo(const std::string& name) const {
    for (int i = static_cast<int>(scopes.size()) - 1; i >= 0; --i) {
      auto it = scopes[i].find(name);
      if (it != scopes[i].end()) {
        return it->second;
      }
    }
    throw std::runtime_error("unknown local identifier");
  }

  bool IsLocalArray(const std::string& name) const {
    return LookupLocalInfo(name).kind == LocalKind::Array;
  }

  bool IsLocalPointer(const std::string& name) const {
    return LookupLocalInfo(name).kind == LocalKind::Pointer;
  }

  bool IsLocalScalar(const std::string& name) const {
    return LookupLocalInfo(name).kind == LocalKind::Scalar;
  }

  void DeclareGlobal(const std::string& name, int init_value = 0,
                     bool has_initializer = false) {
    (void)init_value;
    (void)has_initializer;
    DeclareGlobalScalar(name);
  }

  void DeclareGlobalScalar(const std::string& name, int bytes = 4,
                           TypeSpecifier type = TypeSpecifier::INT) {
    if (globals.find(name) != globals.end()) {
      throw std::runtime_error("redeclaration");
    }
    GlobalInfo info;
    info.kind = GlobalKind::Scalar;
    info.array_size = 0;
    info.bytes = bytes;
    info.type = type;
    globals[name] = info;
  }

  void DeclareGlobalArray(const std::string& name, int size, int elem_bytes = 4,
                          TypeSpecifier type = TypeSpecifier::INT) {
    if (globals.find(name) != globals.end()) {
      throw std::runtime_error("redeclaration");
    }
    GlobalInfo info;
    info.kind = GlobalKind::Array;
    info.array_size = size;
    info.bytes = elem_bytes * size;
    info.type = type;
    globals[name] = info;
  }

  const GlobalInfo& LookupGlobalInfo(const std::string& name) const {
    auto it = globals.find(name);
    if (it == globals.end()) {
      throw std::runtime_error("unknown global identifier");
    }
    return it->second;
  }

  bool IsGlobal(const std::string& name) const {
    return globals.find(name) != globals.end();
  }

  bool IsGlobalArray(const std::string& name) const {
    auto it = globals.find(name);
    if (it == globals.end()) {
      return false;
    }
    return it->second.kind == GlobalKind::Array;
  }

  bool IsGlobalScalar(const std::string& name) const {
    auto it = globals.find(name);
    if (it == globals.end()) {
      return false;
    }
    return it->second.kind == GlobalKind::Scalar;
  }

  int GetAlignedStackSize() const {
    if (max_frame_size == 0) {
      return 0;
    }
    int remainder = max_frame_size % 16;
    return (remainder == 0) ? max_frame_size
                            : max_frame_size + (16 - remainder);
  }

  std::string NewLabel() { return ".L" + std::to_string(label_count++); }

  void EnterLoop(const std::string& break_label,
                 const std::string& continue_label) {
    loop_break_labels.push_back(break_label);
    loop_continue_labels.push_back(continue_label);
  }

  void ExitLoop() {
    if (loop_break_labels.empty() || loop_continue_labels.empty()) {
      throw std::runtime_error("ExitLoop error");
    }
    loop_break_labels.pop_back();
    loop_continue_labels.pop_back();
  }

  bool HasLoop() const { return !loop_break_labels.empty(); }

  std::string CurrentBreakLabel() const {
    if (loop_break_labels.empty()) {
      throw std::runtime_error("break error");
    }
    return loop_break_labels.back();
  }

  bool IsFloatVar(const std::string& name) const {
    return LookupLocalInfo(name).is_float;
  }

  std::string CurrentContinueLabel() const {
    if (loop_continue_labels.empty()) {
      throw std::runtime_error("continue error");
    }
    return loop_continue_labels.back();
  }

  void EnterSwitch(const std::string& break_label) {
    switch_break_labels.push_back(break_label);
  }

  void ExitSwitch() {
    if (switch_break_labels.empty()) {
      throw std::runtime_error("ExitSwitch error");
    }
    switch_break_labels.pop_back();
  }

  bool HasSwitch() const { return !switch_break_labels.empty(); }

  std::string CurrentSwitchBreakLabel() const {
    if (switch_break_labels.empty()) {
      throw std::runtime_error("switch break error");
    }
    return switch_break_labels.back();
  }

 private:
  int DeclareLocalWithKind(const std::string& name, int bytes, LocalKind kind,
                           int array_size, bool is_float = false,
                           bool is_double = false) {
    if (scopes.empty()) {
      EnterScope();
    }
    if (scopes.back().find(name) != scopes.back().end()) {
      throw std::runtime_error("redeclaration");
    }

    next_local_offset -= bytes;
    current_frame_size += bytes;

    if (current_frame_size > max_frame_size) {
      max_frame_size = current_frame_size;
    }

    LocalInfo info;
    info.offset = next_local_offset;
    info.bytes = bytes;
    info.kind = kind;
    info.array_size = array_size;
    info.is_float = is_float;
    info.is_double = is_double;

    scopes.back()[name] = info;
    scope_stack_size.back() += bytes;
    return next_local_offset;
  }

  std::vector<std::unordered_map<std::string, LocalInfo>> scopes;
  std::vector<int> scope_stack_size;
  std::unordered_map<std::string, GlobalInfo> globals;
  std::vector<std::string> loop_break_labels;
  std::vector<std::string> loop_continue_labels;
  std::vector<std::string> switch_break_labels;
};

}  // namespace ast
