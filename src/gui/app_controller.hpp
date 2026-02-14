#pragma once

#include <QObject>
#include <QString>
#include <QStringList>

class AppController : public QObject {
  Q_OBJECT
  Q_PROPERTY(QString status READ status NOTIFY statusChanged)
  Q_PROPERTY(QStringList modelNames READ modelNames CONSTANT)
  Q_PROPERTY(bool vulkanAvailable READ vulkanAvailable NOTIFY vulkanAvailabilityChanged)
  Q_PROPERTY(QStringList gpuNames READ gpuNames NOTIFY gpuNamesChanged)

 public:
  explicit AppController(QObject* parent = nullptr);

  QString status() const;
  QStringList modelNames() const;
  bool vulkanAvailable() const;
  QStringList gpuNames() const;

  Q_INVOKABLE void runEnhance(const QString& inputPath,
                              const QString& outputPath,
                              const QString& modelName,
                              bool useVulkan,
                              int gpuIndex,
                              double fidelity);

 signals:
  void statusChanged();
  void vulkanAvailabilityChanged();
  void gpuNamesChanged();
  void finished(bool ok, const QString& message);

 private:
  QString status_;
};
