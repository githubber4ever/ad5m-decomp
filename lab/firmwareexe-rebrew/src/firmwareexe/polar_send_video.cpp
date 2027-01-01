#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QObject>
#include <QtCore/QString>

class PolarClient : public QObject {
public:
    uint8_t pad_08[0x3c];             // +0x08..+0x43
    pthread_mutex_t m_videoMutex;     // +0x44..+0x5b
    uint8_t pad_5c[0x6c];             // +0x5c..+0xc7
    std::string s_c8;                 // +0xc8 (url)
    std::string s_cc;                 // +0xcc (key)
    std::string s_d0;                 // +0xd0 (acl)
    std::string s_d4;                 // +0xd4 (bucket)
    std::string s_d8;                 // +0xd8 (X-Amz-Algorithm)
    std::string s_dc;                 // +0xdc (X-Amz-Credential)
    std::string s_e0;                 // +0xe0 (X-Amz-Date)
    std::string s_e4;                 // +0xe4 (Policy)
    std::string s_e8;                 // +0xe8 (X-Amz-Signature)
    bool m_sendingVideoFlag;          // +0xec
    uint8_t pad_ed[0x03];             // +0xed..+0xef
    std::string string_0xf0;          // +0xf0 (file)
    bool m_sendingVideo;              // +0xf4
    uint8_t pad_f5[0x03];             // +0xf5..+0xf7

    void setPrintingFlag(bool flag);
    void setPolarPrinterJobId(std::string jobId);
};

// Draft for 0x0016a190 (_Z21thread_polarSendVideoPv)
void *thread_polarSendVideo(void *arg) {
    PolarClient *client = static_cast<PolarClient *>(arg);
    puts("start post video");
    QFile file(QString().fromStdString(client->string_0xf0));
    qDebug() << "Video size :" << QString::number(file.size(), 10);

    QString curlStr = "curl -s -X POST -F 'key=" + QString::fromStdString(client->s_cc)
                    + "' -F 'bucket=" + QString::fromStdString(client->s_d4)
                    + "' -F 'acl=" + QString::fromStdString(client->s_d0)
                    + "' -F 'X-Amz-Algorithm=" + QString::fromStdString(client->s_d8)
                    + "' -F 'X-Amz-Credential=" + QString::fromStdString(client->s_dc)
                    + "' -F 'X-Amz-Date=" + QString::fromStdString(client->s_e0)
                    + "' -F 'Policy=" + QString::fromStdString(client->s_e4)
                    + "' -F 'X-Amz-Signature=" + QString::fromStdString(client->s_e8)
                    + "' -F 'file=@" + QString::fromStdString(client->string_0xf0)
                    + ";type=video/mp4" + "' '"
                    + QString::fromStdString(client->s_c8).replace("https", "http") + "'";
    curlStr = curlStr.trimmed();
    curlStr.replace("\r", "");
    curlStr.replace("\n", "");
    curlStr.replace("\r\n", "");
    qDebug() << "curlStr = " << curlStr;
    printf("post curl: [%s]\n", curlStr.toStdString().c_str());

    int ret = system(curlStr.toStdString().c_str());
    if (ret == -1) {
        qWarning() << "PolarPostVideoThread Curl is error";
        system(curlStr.toStdString().c_str());
        puts("post video error");
    } else {
        qDebug() << "PolarPostVideoThread Curl is success";
        puts("post video success");
    }

    sync();
    sleep(3);
    pthread_mutex_lock(&client->m_videoMutex);
    client->m_sendingVideo = false;
    pthread_mutex_unlock(&client->m_videoMutex);
    client->setPrintingFlag(false);
    client->setPolarPrinterJobId("");
    return NULL;
}

// UNPROMOTED-CTX: steer partial inlining of std::string::_Rep::_M_dispose.part.8
void _polar_dispose_ctx(std::string &a, std::string &b, const char *s) {
    std::string x(s);
    a = x;
    b = x;
}
