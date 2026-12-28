#include <stdint.h>

#include <QtCore/QTextStream>
#include <QtCore/QTimer>
#include <QtGui/QMainWindow>

static const char *__attribute__((used)) wanBindSourceFunction() { return __func__; }

class QDebug {
    struct Stream {
        explicit Stream(QtMsgType type)
            : ts(&buffer, QIODevice::WriteOnly), ref(1), type(type), space(true), messageOutput(true)
        {}

        QTextStream ts;
        QString buffer;
        int ref;
        QtMsgType type;
        bool space;
        bool messageOutput;
    } *stream;

public:
    explicit QDebug(QtMsgType type) : stream(new Stream(type)) {}
    ~QDebug();

    QDebug &operator<<(const char *text);

    QDebug &operator<<(bool value)
    {
        stream->ts << (value ? "true" : "false");
        return maybeSpace();
    }

    QDebug &operator<<(unsigned long value)
    {
        stream->ts << value;
        return maybeSpace();
    }

    // Ordinary streaming reverses the two line-number spacing blocks.
    QDebug &writeFirstLine(int line)
    {
        stream->ts << line;
        if (stream->space) {
        insert_space: __attribute__((cold));
            stream->ts << ' ';
        }
        return *this;
    }

    QDebug &writeSecondLine(int line)
    {
        stream->ts << line;
        if (__builtin_expect(stream->space, 0))
            stream->ts << ' ';
        return *this;
    }

private:
    QDebug &maybeSpace()
    {
        if (stream->space)
            stream->ts << ' ';
        return *this;
    }
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }

class Config {
public:
    bool getLanModeStatus();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class GlobalDomainManager {
public:
    void requestRefreshNow();
};

class AppClient : public QObject {
public:
    bool m_isCnt;
    uint8_t reserved[0x2fc - 0x09];
    GlobalDomainManager *m_domainManager;
    uint32_t m_tid;
};

class OrcaServer : public QObject {
public:
    void setLanMode(bool lan);
};

class MainWindow : public QMainWindow {
    uint8_t reserved[0x140 - sizeof(QMainWindow)];
    bool m_lanModePending;
    AppClient *m_appClient;
    OrcaServer *m_orcaServer;

public:
    void doNotifyWanBind();
};

// ADDRESS: FIRMWAREEXE 0x0004de84
// SYMBOL: _ZN10MainWindow15doNotifyWanBindEv
void MainWindow::doNotifyWanBind()
{
#line 1740 "../source/mainWindow.cpp"
    (qDebug() << __FUNCTION__).writeFirstLine(__LINE__);
    m_lanModePending = false;
    if (getConfigFile()->configFile()->getLanModeStatus()) {
        return;
    }
    m_lanModePending = true;
    if (m_orcaServer != 0) {
        m_orcaServer->setLanMode(false);
    }
    if (m_appClient != 0 && m_appClient->m_domainManager != 0) {
        m_appClient->m_domainManager->requestRefreshNow();
    }
    const unsigned long tid = m_appClient->m_tid;
    const bool isCnt = m_appClient->m_isCnt;
#line 1755 "../source/mainWindow.cpp"
    (qDebug() << __FUNCTION__).writeSecondLine(__LINE__) << "get tid: " << tid << " isCnt: " << isCnt;
    if (tid == 0 && !isCnt) {
        QTimer::singleShot(2000, this, "1delayNotifyWanBind()");
    }
}
