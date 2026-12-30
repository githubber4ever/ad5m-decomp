#include <QtCore/QDir>
#include <QtCore/QStringList>

class MainWindow {
public:
    QString getLatestVersionNumber(QString &dirPath);
};

// ADDRESS: FIRMWAREEXE 0x00048ba4
// SYMBOL: _ZN10MainWindow22getLatestVersionNumberER7QString
QString MainWindow::getLatestVersionNumber(QString &dirPath)
{
    QString latest("1.0.0");
    QDir dir(dirPath);
    if (dir.exists()) {
        dir.setFilter(QDir::Dirs | QDir::NoDotAndDotDot);
        const QStringList entries = dir.entryList();
        const int count = entries.size();
        for (int i = 0; i < count; ++i) {
            const QString name = entries.at(i);
            if (name.count(".") != 2)
                continue;
            const int current = latest.section(".", 0, 0).toInt() * 100
                + latest.section(".", 1, 1).toInt() * 10
                + latest.section(".", 2, 2).toInt();
            const int candidate = name.section(".", 0, 0).toInt() * 100
                + name.section(".", 1, 1).toInt() * 10
                + name.section(".", 2, 2).toInt();
            if (current < candidate)
                latest = name;
        }
    }
    return latest;
}
