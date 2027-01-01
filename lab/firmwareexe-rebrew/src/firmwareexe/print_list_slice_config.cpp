#include <QtCore/QFile>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QXmlStreamReader>

class SliceInfo {
public:
    int f00;
    int f04;
    int f08;
    float f0c;
    QString s10;
    QString s14;
    QString s18;
    ~SliceInfo() {}
};

class PrintList : public QObject {
public:
    SliceInfo read3mfSliceConfigFile(QString filePath);
};

SliceInfo PrintList::read3mfSliceConfigFile(QString filePath)
{
    SliceInfo info;
    info.s14 = "";
    info.s10 = "";
    info.f00 = 0;
    info.f0c = 0;
    info.f04 = 0;

    QFile file(filePath);
    if (file.open(QIODevice::ReadOnly)) {
        QXmlStreamReader xml(&file);
        while (!xml.atEnd() && !xml.hasError()) {
            xml.readNext();
            if (xml.tokenType() == QXmlStreamReader::StartElement && xml.name() == "filament") {
                QXmlStreamAttributes attributes = xml.attributes();
                for (auto &attribute : attributes) {
                    if (attribute.name().toString() == "id") {
                        // ARM uses the low byte of the shift count and returns zero for shifts of 32 or more.
                        const unsigned int bit = static_cast<unsigned char>(
                            static_cast<unsigned int>(attribute.value().toString().toInt()) - 1);
                        const unsigned int mask = bit < 32 ? (1u << bit) : 0;
                        info.f00 |= mask;
                        ++info.f04;
                    }
                    if (attribute.name().toString() == "type")
                        info.s10 += attribute.value().toString() + ";";
                    if (attribute.name().toString() == "color")
                        info.s14 += attribute.value().toString() + ";";
                    if (attribute.name().toString() == "used_g")
                        info.s18 += attribute.value().toString() + ";";
                }
            }
            if (xml.tokenType() == QXmlStreamReader::StartElement && xml.name() == "metadata") {
                QXmlStreamAttributes attributes = xml.attributes();
                bool weight = false;
                bool prediction = false;
                for (auto &attribute : attributes) {
                    if (attribute.value().toString() == "prediction") {
                        prediction = true;
                    } else if (attribute.value().toString() == "weight") {
                        weight = true;
                    } else {
                        if (prediction && attribute.name().toString() == "value")
                            info.f08 = attribute.value().toString().toInt();
                        if (weight && attribute.name().toString() == "value")
                            info.f0c = attribute.value().toString().toFloat();
                    }
                }
            }
        }
    }
    file.close();
    return info;
}
