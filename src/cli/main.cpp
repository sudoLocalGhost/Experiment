#include "vkrestor/inference_engine.hpp"
#include "vkrestor/model_registry.hpp"

#include <opencv2/imgcodecs.hpp>

#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>

namespace {

void PrintUsage() {
  std::cerr << "Usage: vkrestor_cli --model <codeformer|swinir> --input <image> --output <image> "
               "[--cpu] [--gpu <index>] [--fidelity <0..1>] [--list-gpus]\n";
}

}  // namespace

int main(int argc, char** argv) {
  std::string model_id;
  std::string input_path;
  std::string output_path;
  vkrestor::InferenceOptions options;

  for (int i = 1; i < argc; ++i) {
    const std::string arg = argv[i];
    if (arg == "--model" && i + 1 < argc) {
      model_id = argv[++i];
    } else if (arg == "--input" && i + 1 < argc) {
      input_path = argv[++i];
    } else if (arg == "--output" && i + 1 < argc) {
      output_path = argv[++i];
    } else if (arg == "--gpu" && i + 1 < argc) {
      options.gpu_index = std::atoi(argv[++i]);
    } else if (arg == "--fidelity" && i + 1 < argc) {
      options.codeformer_fidelity = std::atof(argv[++i]);
    } else if (arg == "--cpu") {
      options.use_vulkan = false;
    } else if (arg == "--list-gpus") {
      std::cout << "Vulkan available: " << (vkrestor::InferenceEngine::VulkanAvailable() ? "yes" : "no") << '\n';
      const auto names = vkrestor::InferenceEngine::EnumerateGpuNames();
      if (names.empty()) {
        std::cout << "No Vulkan-capable GPUs detected.\n";
      } else {
        for (size_t idx = 0; idx < names.size(); ++idx) {
          std::cout << idx << ": " << names[idx] << '\n';
        }
      }
      return 0;
    } else {
      PrintUsage();
      return 2;
    }
  }

  if (model_id.empty() || input_path.empty() || output_path.empty()) {
    PrintUsage();
    return 2;
  }

  const auto spec = vkrestor::FindModelSpec(model_id);
  if (!spec.has_value()) {
    std::cerr << "Unknown model '" << model_id << "'. Supported:";
    for (const auto& name : vkrestor::ModelNames()) {
      std::cerr << " " << name;
    }
    std::cerr << "\n";
    return 2;
  }

  // Suggest downloader if model files are missing
  if (!std::filesystem::exists(spec->param_path) || !std::filesystem::exists(spec->bin_path)) {
    std::cerr << "Model files not found for '" << model_id << "'.\n";
    std::cerr << "Run: ./tools/download_models.sh --model " << model_id << " --type ncnn --url <param-url> --url2 <bin-url>\n";
    return 2;
  }

  const cv::Mat input = cv::imread(input_path, cv::IMREAD_COLOR);
  if (input.empty()) {
    std::cerr << "Unable to read input image: " << input_path << "\n";
    return 1;
  }

  vkrestor::InferenceEngine engine(*spec);
  std::string error;
  if (!engine.Load(options, &error)) {
    std::cerr << error << "\n";
    return 1;
  }

  cv::Mat output;
  if (!engine.Enhance(input, &output, &error)) {
    std::cerr << error << "\n";
    return 1;
  }

  if (!cv::imwrite(output_path, output)) {
    std::cerr << "Failed writing output image: " << output_path << "\n";
    return 1;
  }

  std::cout << "Done: " << output_path << "\n";
  return 0;
}
