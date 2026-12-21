#include "backend.h"
#include "theme.h"
#include "translator.h"
#include <QFile>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QTemporaryDir>
#include <QtTest>
class LinuxGamingDiagnosticsTests : public QObject {
  Q_OBJECT
private slots:
  void initTestCase() { QQuickStyle::setStyle("Material"); }
  void themeFallsBack() {
    QTemporaryDir dir;
    Theme theme(dir.path());
    QCOMPARE(theme.accent(), QColor("#FFD60A"));
  }
  void readsAndRedactsReport() {
    QTemporaryDir dir;
    Backend backend;
    const QString log = dir.path() + "/proton.log";
    QFile input(log);
    QVERIFY(input.open(QIODevice::WriteOnly));
    input.write(
        "err: failed /home/secret/game\nVK_ERROR_INCOMPATIBLE_DRIVER\n");
    input.close();
    backend.inspectLog(log);
    QVERIFY(backend.status().contains("2 relevant"));
    QVERIFY(backend.findings().join(" ").contains(
        "Possible Vulkan driver problem"));
    const QString report = dir.path() + "/report.txt";
    backend.exportReport(report);
    QFile output(report);
    QVERIFY(output.open(QIODevice::ReadOnly));
    const QByteArray data = output.readAll();
    QVERIFY(data.contains("err: failed"));
    QVERIFY(!data.contains("/home/secret"));
  }
  void windowLoads() {
    QTemporaryDir dir;
    Theme theme(dir.path());
    Translator translator(dir.path() + "/language");
    Backend backend;
    QQmlApplicationEngine engine;
    QStringList warnings;
    connect(&engine, &QQmlEngine::warnings, this,
            [&](const QList<QQmlError> &errors) {
              for (const auto &e : errors)
                warnings << e.toString();
            });
    engine.rootContext()->setContextProperty("theme", &theme);
    engine.rootContext()->setContextProperty("translator", &translator);
    engine.rootContext()->setContextProperty("backend", &backend);
    engine.load(QUrl("qrc:/Main.qml"));
    QVERIFY2(!engine.rootObjects().isEmpty(), qPrintable(warnings.join('\n')));
    QVERIFY(qobject_cast<QQuickWindow *>(engine.rootObjects().first()));
    QVERIFY2(warnings.isEmpty(), qPrintable(warnings.join('\n')));
  }
};
QTEST_MAIN(LinuxGamingDiagnosticsTests)
#include "linux-gaming-diagnostics_tests.moc"
