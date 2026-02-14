#include "vkrestor/model_registry.hpp"

namespace vkrestor {

const std::vector<ModelSpec>& DefaultModelSpecs() {
  static const std::vector<ModelSpec> specs = {
      {
          .id = "codeformer",
          .type = ModelType::CodeFormer,
          .param_path = "models/codeformer/codeformer.param",
          .bin_path = "models/codeformer/codeformer.bin",
          .input_blob = "input",
          .output_blob = "output",
          .fidelity_blob = "w",
          .has_fidelity_input = true,
          .output_scale = 1,
      },
      {
          .id = "swinir",
          .type = ModelType::SwinIR,
          .param_path = "models/swinir/swinir_x4.param",
          .bin_path = "models/swinir/swinir_x4.bin",
          .input_blob = "in0",
          .output_blob = "out0",
          .fidelity_blob = "",
          .has_fidelity_input = false,
          .output_scale = 4,
      },
  };
  return specs;
}

std::optional<ModelSpec> FindModelSpec(const std::string& id) {
  for (const auto& spec : DefaultModelSpecs()) {
    if (spec.id == id) {
      return spec;
    }
  }
  return std::nullopt;
}

std::vector<std::string> ModelNames() {
  std::vector<std::string> names;
  names.reserve(DefaultModelSpecs().size());
  for (const auto& spec : DefaultModelSpecs()) {
    names.push_back(spec.id);
  }
  return names;
}

}  // namespace vkrestor
