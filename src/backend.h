#pragma once
#include <QObject>
#include <QStringList>
class Backend : public QObject {
  Q_OBJECT
  Q_PROPERTY(QStringList findings READ findings NOTIFY changed)
  Q_PROPERTY(QString status READ status NOTIFY changed)
public:
  explicit Backend(QObject *parent = nullptr);
  QStringList findings() const { return m_findings; }
  QString status() const { return m_status; }
  Q_INVOKABLE void refresh();
  Q_INVOKABLE void inspectLog(const QString &path);
  Q_INVOKABLE void exportReport(const QString &path);
signals:
  void changed();

private:
  QStringList m_findings;
  QString m_status;
};
