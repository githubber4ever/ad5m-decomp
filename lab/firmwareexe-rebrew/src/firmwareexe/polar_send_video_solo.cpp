// Draft for 0x0016a190 (_Z21thread_polarSendVideoPv)
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QObject>
#include <QtCore/QString>

static const char *__attribute__((used)) s_rodata_anchor_psv() { return __func__; }

class PolarClient : public QObject {
public:
    uint8_t pad08[0x24];
    QString m_videoPath;     // +0x2c (placeholder)
    QString m_key;           // +0x30
    QString m_bucket;        // +0x34
    QString m_acl;           // +0x38
    QString m_algorithm;     // +0x3c
    QString m_credential;    // +0x40
    QString m_date;          // +0x44
    QString m_policy;        // +0x48
    QString m_signature;     // +0x4c
    QString m_url;           // +0x50
    std::string m_jobId;     // +0x54

    void setPrintingFlag(bool flag);
    void setPolarPrinterJobId(std::string jobId);
};

void *thread_polarSendVideo(void *arg)
{
    PolarClient *client = (PolarClient *)arg;
    qDebug() << "start post video";
    QFile file(client->m_videoPath);
    qDebug() << "Video size :" << QString::number(file.size());

    QString url = client->m_url;
    url.replace("https", "http");
    url.replace("'", "");
    url.replace("\r", "");
    url.replace("\n", "");

    QString curlStr = "curl -s -X POST -F 'key=" + client->m_key
        + "' -F 'bucket=" + client->m_bucket
        + "' -F 'acl=" + client->m_acl
        + "' -F 'X-Amz-Algorithm=" + client->m_algorithm
        + "' -F 'X-Amz-Credential=" + client->m_credential
        + "' -F 'X-Amz-Date=" + client->m_date
        + "' -F 'Policy=" + client->m_policy
        + "' -F 'X-Amz-Signature=" + client->m_signature
        + "' -F 'file=@" + client->m_videoPath + ";type=video/mp4"
        + "' '" + url + "'";
    qDebug() << "curlStr = " << curlStr;

    FILE *fp = popen(curlStr.toStdString().c_str(), "r");
    char buf[512] = {0};
    if (fp) {
        fread(buf, 1, sizeof(buf) - 1, fp);
        pclose(fp);
    }
    qDebug("post curl: [%s]\n", buf);
    if (strlen(buf) == 0) {
        qDebug() << "PolarPostVideoThread Curl is success";
        qDebug() << "post video success";
    } else {
        qDebug() << "PolarPostVideoThread Curl is error";
        qDebug() << "post video error";
    }
    client->setPrintingFlag(false);
    client->setPolarPrinterJobId(client->m_jobId);
    return NULL;
}
