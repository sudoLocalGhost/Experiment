#include "app_controller.hpp"

#include "vkrestor/inference_engine.hpp"
#include "vkrestor/model_registry.hpp"

#include <opencv2/imgcodecs.hpp>
#include <filesystem>

AppController::AppController(QObject* parent) : QObject(parent) {
  // notify initial runtime info to QML
  emit vulkanAvailabilityChanged();
  emit gpuNamesChanged();
}

QString AppController::status() const {
  return status_;
}

QStringList AppController::modelNames() const {
  QStringList list;
  for (const auto& name : vkrestor::ModelNames()) {
    list << QString::fromStdString(name);
  }
  return list;
}

bool AppController::vulkanAvailable() const {
  return vkrestor::InferenceEngine::VulkanAvailable();
}

QStringList AppController::gpuNames() const {
  QStringList list;
  const auto names = vkrestor::InferenceEngine::EnumerateGpuNames();
  for (const auto& n : names) list << QString::fromStdString(n);
  return list;
}

void AppController::runEnhance(const QString& inputPath,
                               const QString& outputPath,
                               const QString& modelName,
                               bool useVulkan,
                               int gpuIndex,
                               double fidelity) {
  status_ = "Running...";
  emit statusChanged();

  const auto spec = vkrestor::FindModelSpec(modelName.toStdString());
  if (!spec.has_value()) {
    status_ = "Unknown model.";
    emit statusChanged();
    emit finished(false, status_);
    return;
  }

  const cv::Mat input = cv::imread(inputPath.toStdString(), cv::IMREAD_COLOR);
  if (input.empty()) {
    status_ = "Unable to read input image.";
    emit statusChanged();
    emit finished(false, status_);
    return;
  }

  vkrestor::InferenceOptions options;
  options.use_vulkan = useVulkan;
  options.gpu_index = gpuIndex;
  options.codeformer_fidelity = static_cast<float>(fidelity);

  // Check model files exist and give a helpful message if not
  if (!std::filesystem::exists(spec->param_path) || !std::filesystem::exists(spec->bin_path)) {
    status_ = "Model files missing. Run tools/download_models.sh to fetch models.";
    emit statusChanged();
    emit finished(false, status_);
    return;
  }

  vkrestor::InferenceEngine engine(*spec);
  std::string error;
  if (!engine.Load(options, &error)) {
    status_ = QString::fromStdString(error);
    emit statusChanged();
    emit finished(false, status_);
    return;
  }

  cv::Mat output;
  if (!engine.Enhance(input, &output, &error)) {
    status_ = QString::fromStdString(error);
    emit statusChanged();
    emit finished(false, status_);
    return;
  }

  if (!cv::imwrite(outputPath.toStdString(), output)) {
    status_ = "Failed writing output image.";
    emit statusChanged();
    emit finished(false, status_);
    return;
  }

  status_ = "Done.";
  emit statusChanged();
  emit finished(true, status_);
}
