#ifndef _GLIBCXX_USE_CXX11_ABI
#define _GLIBCXX_USE_CXX11_ABI 0
#endif
#include <stdint.h>
#include <stddef.h>
#include <string>
#include <map>
#include <vector>
#include <list>
#include <functional>

// ============================================================
// Qt 4.8.6 qMetaTypeDeleteHelper / qMetaTypeConstructHelper
// (third_party/qt v4.8.6 src/corelib/kernel/qmetatype.h, global-ns
// templates; explicit instantiations for first-party enum types)
// Moved verbatim from ff_batch8_app_helpers.cpp (byte-pinned bodies).
// rebrew toml still tags these 8 VAs FUNCTION; retag to LIBRARY
// (note "Qt 4.8.6", cf. Ss instantiations 0x0005dc68/0x0005dcb4)
// via `rebrew library adopt`/`match-lib --apply` once firmwareExe
// binary + Linaro 4.9.4 are present (retire/bind-source need binary).
// ============================================================

enum dev_action_t {};
enum Filament_Type {};
enum ExtruderType {};
enum Icon_Type {};

template <typename T>
void qMetaTypeDeleteHelper(T *t)
{
    delete t;
}

template <typename T>
void *qMetaTypeConstructHelper(const T *t)
{
    if (!t)
        return new T();
    return new T(*t);
}

// ADDRESS: FIRMWAREEXE 0x0005dbe8
template void qMetaTypeDeleteHelper<dev_action_t>(dev_action_t *);
// ADDRESS: FIRMWAREEXE 0x0005dbec
template void qMetaTypeDeleteHelper<Filament_Type>(Filament_Type *);
// ADDRESS: FIRMWAREEXE 0x0005dbf0
template void qMetaTypeDeleteHelper<ExtruderType>(ExtruderType *);
// ADDRESS: FIRMWAREEXE 0x0005dbf4
template void qMetaTypeDeleteHelper<Icon_Type>(Icon_Type *);

// ADDRESS: FIRMWAREEXE 0x0005dbf8
template void *qMetaTypeConstructHelper<dev_action_t>(const dev_action_t *);
// ADDRESS: FIRMWAREEXE 0x0005dc14
template void *qMetaTypeConstructHelper<Filament_Type>(const Filament_Type *);
// ADDRESS: FIRMWAREEXE 0x0005dc30
template void *qMetaTypeConstructHelper<ExtruderType>(const ExtruderType *);
// ADDRESS: FIRMWAREEXE 0x0005dc4c
template void *qMetaTypeConstructHelper<Icon_Type>(const Icon_Type *);

namespace AlibabaCloud {
namespace OSS {

// Declaration only: real bodies are sourceless match-lib LIBRARY entries
// (caseInsensitiveLess 0x002d7ab4/216 B, caseSensitiveLess 0x002db66c/30 B).
// An inline `a < b` body here would emit a wrong weak definition for the
// case-insensitive comparator if ever instantiated.
struct caseInsensitiveLess {
    bool operator()(const std::string &a, const std::string &b) const;
};

struct caseSensitiveLess {
    bool operator()(const std::string &a, const std::string &b) const;
};

typedef std::map<std::string, std::string, caseInsensitiveLess> MapCI;
typedef std::map<std::string, std::string, caseSensitiveLess> MapCS;

struct _M {
    uint32_t d_;
    ~_M();
};

class _VBase {
public:
    virtual ~_VBase();
};

// ADDRESS: FIRMWAREEXE 0x002d7bc4
class TransferProgress {
public:
    ~TransferProgress();
private:
    _M m0_;
};
TransferProgress::~TransferProgress() {}

class ObjectMetaData {
public:
    ~ObjectMetaData();
private:
    MapCI m0_;
    MapCI m1_;
};
// ADDRESS: FIRMWAREEXE 0x002d7dd0
ObjectMetaData::~ObjectMetaData() {}

class GeneratePresignedUrlRequest {
public:
    ~GeneratePresignedUrlRequest();
private:
    std::string m0_;
    std::string m1_;
    uint8_t p0_[4];
    ObjectMetaData meta_;
    MapCS m3_;
};
// ADDRESS: FIRMWAREEXE 0x002ea2f8
GeneratePresignedUrlRequest::~GeneratePresignedUrlRequest() {}

class Owner {
public:
    ~Owner();
private:
    std::string m0_;
    std::string m1_;
};
// ADDRESS: FIRMWAREEXE 0x002eb338
Owner::~Owner() {}

class CORSRule {
public:
    ~CORSRule();
private:
    std::list<std::string> m0_;
    std::list<std::string> m1_;
    std::list<std::string> m2_;
    std::list<std::string> m3_;
};
// ADDRESS: FIRMWAREEXE 0x002ecfe8
CORSRule::~CORSRule() {}

class Tag {
public:
    ~Tag();
private:
    std::string m0_;
    std::string m1_;
};
// ADDRESS: FIRMWAREEXE 0x002ed9ec
Tag::~Tag() {}

class ObjectSummary {
public:
    ~ObjectSummary();
private:
    std::string m0_;
    std::string m1_;
    uint8_t p0_[8];
    std::string m2_;
    std::string m3_;
    std::string m4_;
    Owner owner_;
};
// ADDRESS: FIRMWAREEXE 0x002ee6d0
ObjectSummary::~ObjectSummary() {}

class TransferState {
public:
    ~TransferState();
private:
    uint8_t p0_[56];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x002f67b4
TransferState::~TransferState() {}

class Url {
public:
    ~Url();
private:
    std::string m0_;
    std::string m1_;
    std::string m2_;
    std::string m3_;
    std::string m4_;
    uint8_t p0_[4];
    std::string m5_;
    std::string m6_;
};
// ADDRESS: FIRMWAREEXE 0x002f8c64
Url::~Url() {}

class PartRecord {
public:
    ~PartRecord();
};

class DownloadRecord {
public:
    ~DownloadRecord();
private:
    std::string m0_;
    std::string m1_;
    std::string m2_;
    std::string m3_;
    std::string m4_;
    uint8_t p0_[20];
    std::vector<PartRecord> parts_;
    std::string m5_;
};
// ADDRESS: FIRMWAREEXE 0x003164bc
DownloadRecord::~DownloadRecord() {}

class MultiCopyRecord {
public:
    ~MultiCopyRecord();
private:
    std::string m0_;
    std::string m1_;
    std::string m2_;
    std::string m3_;
    std::string m4_;
    std::string m5_;
    std::string m6_;
    uint8_t p0_[20];
    std::string m7_;
};
// ADDRESS: FIRMWAREEXE 0x0031666c
MultiCopyRecord::~MultiCopyRecord() {}

class Error {
public:
    ~Error();
private:
    uint8_t p0_[4];
    std::string m0_;
    std::string m1_;
    MapCI m2_;
};
// ADDRESS: FIRMWAREEXE 0x00316980
Error::~Error() {}

class UploadRecord {
public:
    ~UploadRecord();
private:
    std::string m0_;
    std::string m1_;
    std::string m2_;
    std::string m3_;
    std::string m4_;
    std::string m5_;
    uint8_t p0_[16];
    std::string m6_;
};
// ADDRESS: FIRMWAREEXE 0x00316d44
UploadRecord::~UploadRecord() {}

class Tagging {
public:
    ~Tagging();
private:
    std::vector<Tag> tags_;
};
// ADDRESS: FIRMWAREEXE 0x003183f0
Tagging::~Tagging() {}

class LifeCycleExpiration {
public:
    ~LifeCycleExpiration();
private:
    uint8_t p0_[4];
    std::string m0_;
};
// ADDRESS: FIRMWAREEXE 0x0031bb2c
LifeCycleExpiration::~LifeCycleExpiration() {}

class LifeCycleTransition {
public:
    ~LifeCycleTransition();
private:
    LifeCycleExpiration exp_;
};
// ADDRESS: FIRMWAREEXE 0x0031c958
LifeCycleTransition::~LifeCycleTransition() {}

class LifecycleRule {
public:
    ~LifecycleRule();
private:
    std::string m0_;
    std::string m1_;
    uint8_t p0_[4];
    LifeCycleExpiration e0_;
    std::vector<LifeCycleTransition> v0_;
    LifeCycleExpiration e1_;
    std::vector<Tag> v1_;
    uint8_t p1_[4];
    LifeCycleExpiration e2_;
    std::vector<LifeCycleTransition> v2_;
};
// ADDRESS: FIRMWAREEXE 0x0031c9f4
LifecycleRule::~LifecycleRule() {}

class ObjectVersionSummary {
public:
    ~ObjectVersionSummary();
private:
    std::string m0_;
    std::string m1_;
    std::string m2_;
    std::string m3_;
    std::string m4_;
    std::string m5_;
    uint8_t p0_[12];
    Owner owner_;
};
// ADDRESS: FIRMWAREEXE 0x0031e3f0
ObjectVersionSummary::~ObjectVersionSummary() {}

class DeleteMarkerSummary {
public:
    ~DeleteMarkerSummary();
private:
    std::string m0_;
    std::string m1_;
    std::string m2_;
    uint8_t p0_[4];
    Owner owner_;
};
// ADDRESS: FIRMWAREEXE 0x0031e4a0
DeleteMarkerSummary::~DeleteMarkerSummary() {}

class DeletedObject {
public:
    ~DeletedObject();
private:
    std::string m0_;
    std::string m1_;
    std::string m2_;
};
// ADDRESS: FIRMWAREEXE 0x0031e530
DeletedObject::~DeletedObject() {}

class MultipartUpload {
public:
    ~MultipartUpload();
private:
    std::string m0_;
    std::string m1_;
    std::string m2_;
};
// ADDRESS: FIRMWAREEXE 0x0031e5b8
MultipartUpload::~MultipartUpload() {}

class LiveRecord {
public:
    ~LiveRecord();
private:
    std::string m0_;
    std::string m1_;
    std::string m2_;
};
// ADDRESS: FIRMWAREEXE 0x0031e6c0
LiveRecord::~LiveRecord() {}

class Runnable {
public:
    ~Runnable();
private:
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x00353df8
Runnable::~Runnable() {}

class SignUtils {
public:
    ~SignUtils();
private:
    std::string m0_;
    std::string m1_;
};
// ADDRESS: FIRMWAREEXE 0x00355690
SignUtils::~SignUtils() {}

class Bucket {
public:
    ~Bucket();
private:
    std::string m0_;
    std::string m1_;
    std::string m2_;
    std::string m3_;
    std::string m4_;
    uint8_t p0_[4];
    Owner owner_;
};
// ADDRESS: FIRMWAREEXE 0x0035f120
Bucket::~Bucket() {}

} // namespace OSS
} // namespace AlibabaCloud
