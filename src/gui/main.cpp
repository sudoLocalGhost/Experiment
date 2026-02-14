#include "app_controller.hpp"

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>

int main(int argc, char* argv[]) {
  QGuiApplication app(argc, argv);
  QQuickStyle::setStyle("Material");

  AppController controller;
  QQmlApplicationEngine engine;
  engine.rootContext()->setContextProperty("appController", &controller);
  engine.load(QUrl(QStringLiteral("qrc:/src/gui/qml/Main.qml")));
  if (engine.rootObjects().isEmpty()) {
    return 1;
  }

  return QGuiApplication::exec();
}
