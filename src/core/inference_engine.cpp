#include "vkrestor/inference_engine.hpp"

#include <ncnn/gpu.h>
#include <opencv2/imgproc.hpp>

#include <sstream>

namespace vkrestor {

namespace {

std::string ErrorWithCode(const std::string& label, int code) {
  std::ostringstream oss;
  oss << label << " failed with code " << code;
  return oss.str();
}

}  // namespace

InferenceEngine::InferenceEngine(ModelSpec spec) : spec_(std::move(spec)) {}

bool InferenceEngine::VulkanAvailable() {
#if VKRESTOR_ENABLE_VULKAN
  return ncnn::get_gpu_count() > 0;
#else
  return false;
#endif
}

std::vector<std::string> InferenceEngine::EnumerateGpuNames() {
  std::vector<std::string> names;
#if VKRESTOR_ENABLE_VULKAN
  const int gpu_count = ncnn::get_gpu_count();
  for (int i = 0; i < gpu_count; ++i) {
    names.push_back("GPU " + std::to_string(i));
  }
#endif
  return names;
}

bool InferenceEngine::Load(const InferenceOptions& options, std::string* error) {
  options_ = options;

  net_.opt.use_vulkan_compute = options.use_vulkan && VulkanAvailable();
  net_.opt.use_fp16_packed = true;
  net_.opt.use_fp16_storage = true;
  net_.opt.use_fp16_arithmetic = true;
  net_.opt.num_threads = 0;
#if VKRESTOR_ENABLE_VULKAN
  if (net_.opt.use_vulkan_compute && options.gpu_index >= 0 && options.gpu_index < ncnn::get_gpu_count()) {
    net_.set_vulkan_device(options.gpu_index);
  }
#endif

  if (const int rc = net_.load_param(spec_.param_path.c_str()); rc != 0) {
    if (error != nullptr) {
      *error = ErrorWithCode("Loading param " + spec_.param_path, rc);
    }
    return false;
  }
  if (const int rc = net_.load_model(spec_.bin_path.c_str()); rc != 0) {
    if (error != nullptr) {
      *error = ErrorWithCode("Loading model " + spec_.bin_path, rc);
    }
    return false;
  }

  loaded_ = true;
  return true;
}

bool InferenceEngine::Enhance(const cv::Mat& input_bgr, cv::Mat* output_bgr, std::string* error) {
  if (!loaded_) {
    if (error != nullptr) {
      *error = "Model is not loaded.";
    }
    return false;
  }
  if (input_bgr.empty()) {
    if (error != nullptr) {
      *error = "Input image is empty.";
    }
    return false;
  }

  ncnn::Mat in = ncnn::Mat::from_pixels(input_bgr.data, ncnn::Mat::PIXEL_BGR2RGB, input_bgr.cols, input_bgr.rows);
  const float norm_vals[3] = {1.0f / 255.0f, 1.0f / 255.0f, 1.0f / 255.0f};
  in.substract_mean_normalize(nullptr, norm_vals);

  ncnn::Extractor extractor = net_.create_extractor();
  extractor.set_light_mode(true);

  if (const int rc = extractor.input(spec_.input_blob.c_str(), in); rc != 0) {
    if (error != nullptr) {
      *error = ErrorWithCode("Binding input blob '" + spec_.input_blob + "'", rc);
    }
    return false;
  }

  if (spec_.has_fidelity_input) {
    ncnn::Mat fidelity(1);
    fidelity[0] = options_.codeformer_fidelity;
    if (const int rc = extractor.input(spec_.fidelity_blob.c_str(), fidelity); rc != 0) {
      if (error != nullptr) {
        *error = ErrorWithCode("Binding fidelity blob '" + spec_.fidelity_blob + "'", rc);
      }
      return false;
    }
  }

  ncnn::Mat out;
  if (const int rc = extractor.extract(spec_.output_blob.c_str(), out); rc != 0) {
    if (error != nullptr) {
      *error = ErrorWithCode("Extracting output blob '" + spec_.output_blob + "'", rc);
    }
    return false;
  }
  if (out.empty()) {
    if (error != nullptr) {
      *error = "Output tensor is empty.";
    }
    return false;
  }

  cv::Mat output_rgb(out.h, out.w, CV_8UC3);
  out.to_pixels(output_rgb.data, ncnn::Mat::PIXEL_RGB);
  cv::cvtColor(output_rgb, *output_bgr, cv::COLOR_RGB2BGR);
  return true;
}

}  // namespace vkrestor
