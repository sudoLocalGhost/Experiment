#pragma once

#include <optional>
#include <string>
#include <vector>

namespace vkrestor {

enum class ModelType {
  CodeFormer,
  SwinIR
};

struct ModelSpec {
  std::string id;
  ModelType type;
  std::string param_path;
  std::string bin_path;
  std::string input_blob;
  std::string output_blob;
  std::string fidelity_blob;
  bool has_fidelity_input{false};
  int output_scale{1};
};

const std::vector<ModelSpec>& DefaultModelSpecs();
std::optional<ModelSpec> FindModelSpec(const std::string& id);
std::vector<std::string> ModelNames();

}  // namespace vkrestor
