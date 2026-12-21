#include "backend.h"
#include <QDir>
#include <QFile>
#include <QProcess>
#include <QRegularExpression>
#include <QSaveFile>
#include <QStandardPaths>
Backend::Backend(QObject *parent) : QObject(parent) { refresh(); }
void Backend::refresh() {
  m_findings.clear();
  for (const QString tool : {"steam", "wine", "lutris", "heroic", "vulkaninfo",
                             "glxinfo", "nvidia-smi"})
    m_findings << (QStandardPaths::findExecutable(tool).isEmpty()
                       ? tr("Missing: %1").arg(tool)
                       : tr("Available: %1").arg(tool));
  const QString home = QDir::homePath();
  for (const QString &path :
       {home + "/.steam/steam/steamapps/compatdata",
        home + "/.local/share/Steam/steamapps/compatdata"})
    if (QDir(path).exists()) {
      m_findings << tr("Steam prefixes: %1")
                        .arg(QDir(path)
                                 .entryList(QDir::Dirs | QDir::NoDotAndDotDot)
                                 .size());
      break;
    }
  const QStringList steamRoots = {home + "/.steam/steam",
                                  home + "/.local/share/Steam"};
  for (const QString &steam : steamRoots) {
    QDir common(steam + "/steamapps/common");
    if (common.exists()) {
      const QStringList proton =
          common.entryList({"Proton*"}, QDir::Dirs | QDir::NoDotAndDotDot);
      if (!proton.isEmpty())
        m_findings << tr("Proton installs: %1").arg(proton.join(", "));
      break;
    }
  }
  QDir ge(home + "/.steam/root/compatibilitytools.d");
  if (ge.exists()) {
    const QStringList versions =
        ge.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
    if (!versions.isEmpty())
      m_findings
          << tr("Custom compatibility tools: %1").arg(versions.join(", "));
  }
  const bool hasVulkan32 =
      QFile::exists("/usr/lib32/libvulkan.so.1") ||
      QFile::exists("/usr/lib/i386-linux-gnu/libvulkan.so.1");
  m_findings << (hasVulkan32
                     ? tr("32-bit Vulkan loader found")
                     : tr("32-bit Vulkan loader not found in common paths"));
  auto *proc = new QProcess(this);
  connect(
      proc, &QProcess::finished, this, [this, proc](int, QProcess::ExitStatus) {
        const QString output = QString::fromUtf8(proc->readAllStandardOutput());
        m_findings << (output.contains("GPU")
                           ? tr("Vulkan GPU detected")
                           : tr("Vulkan summary did not identify a GPU"));
        emit changed();
        proc->deleteLater();
      });
  connect(proc, &QProcess::errorOccurred, this,
          [proc](QProcess::ProcessError error) {
            if (error == QProcess::FailedToStart)
              proc->deleteLater();
          });
  if (!QStandardPaths::findExecutable("vulkaninfo").isEmpty())
    proc->start("vulkaninfo", {"--summary"});
  else
    proc->deleteLater();
  m_status = tr("Read-only scan complete.");
  emit changed();
}
void Backend::inspectLog(const QString &path) {
  QFile file(path);
  if (!file.open(QIODevice::ReadOnly)) {
    m_status = tr("Cannot open log: %1").arg(file.errorString());
    emit changed();
    return;
  }
  const QByteArray raw = file.read(8 * 1024 * 1024);
  const QString log = QString::fromUtf8(raw);
  if (log.contains("VK_ERROR_INCOMPATIBLE_DRIVER", Qt::CaseInsensitive) ||
      log.contains("failed to create Vulkan instance", Qt::CaseInsensitive))
    m_findings << tr("Possible Vulkan driver problem: check the installed "
                     "loader and driver.");
  if (log.contains(QRegularExpression(
          "Library .+ not found", QRegularExpression::CaseInsensitiveOption)))
    m_findings << tr(
        "Possible missing Windows DLL: inspect the game's Proton prefix.");
  if (log.contains("Permission denied", Qt::CaseInsensitive))
    m_findings << tr(
        "Possible file permission problem: check access to the game path.");
  int matches = 0;
  for (const QString &line : log.split('\n'))
    if (QRegularExpression("err:|error:|failed|vulkan|dxvk|VK_ERROR",
                           QRegularExpression::CaseInsensitiveOption)
            .match(line)
            .hasMatch()) {
      m_findings << line.left(250);
      if (++matches >= 100)
        break;
    }
  m_status = tr("Found %1 relevant log lines.").arg(matches);
  emit changed();
}
void Backend::exportReport(const QString &path) {
  QSaveFile file(path);
  if (!file.open(QIODevice::WriteOnly)) {
    m_status = file.errorString();
    emit changed();
    return;
  }
  QString report = m_findings.join('\n');
  report.replace(QDir::homePath(), "~");
  report.replace(QRegularExpression(R"(/home/[^/\s]+)"), "/home/USER");
  const QByteArray bytes = report.toUtf8();
  if (file.write(bytes) != bytes.size() || !file.commit())
    m_status = tr("Could not save report.");
  else
    m_status = tr("Report exported.");
  emit changed();
}
