#pragma once

#include "vkrestor/model_registry.hpp"

#include <ncnn/net.h>
#include <opencv2/core.hpp>

#include <string>
#include <vector>

namespace vkrestor {

struct InferenceOptions {
  bool use_vulkan{true};
  int gpu_index{0};
  float codeformer_fidelity{0.5f};
};

class InferenceEngine {
 public:
  explicit InferenceEngine(ModelSpec spec);

  bool Load(const InferenceOptions& options, std::string* error);
  bool Enhance(const cv::Mat& input_bgr, cv::Mat* output_bgr, std::string* error);

  static bool VulkanAvailable();
  static std::vector<std::string> EnumerateGpuNames();

 private:
  ModelSpec spec_;
  InferenceOptions options_;
  ncnn::Net net_;
  bool loaded_{false};
};

}  // namespace vkrestor
