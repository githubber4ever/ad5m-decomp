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

// Mirrored from ff_batch8_app_helpers.cpp (canonical owner of these
// VAs in rebrew-functions.toml); plain hex comments here so rebrew
// does not bind duplicate ADDRESS annotations to this TU.

// 0x0005dbe8
template void qMetaTypeDeleteHelper<dev_action_t>(dev_action_t *);
// 0x0005dbec
template void qMetaTypeDeleteHelper<Filament_Type>(Filament_Type *);
// 0x0005dbf0
template void qMetaTypeDeleteHelper<ExtruderType>(ExtruderType *);
// 0x0005dbf4
template void qMetaTypeDeleteHelper<Icon_Type>(Icon_Type *);

// 0x0005dbf8
template void *qMetaTypeConstructHelper<dev_action_t>(const dev_action_t *);
// 0x0005dc14
template void *qMetaTypeConstructHelper<Filament_Type>(const Filament_Type *);
// 0x0005dc30
template void *qMetaTypeConstructHelper<ExtruderType>(const ExtruderType *);
// 0x0005dc4c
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

class TransferProgress {
public:
    ~TransferProgress();
private:
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x002d7bc4
// SYMBOL: _ZN12AlibabaCloud3OSS16TransferProgressD1Ev
AlibabaCloud::OSS::TransferProgress::~TransferProgress() {}

class ObjectMetaData {
public:
    ~ObjectMetaData();
private:
    MapCI m_userMetaData_;  // +0x00 (lib_batch7_oss_sdk.cpp UserMetaData)
    MapCI m_httpMetaData_;  // +0x18 (lib_batch7_oss_sdk.cpp HttpMetaData)
};
// ADDRESS: FIRMWAREEXE 0x002d7dd0
// SYMBOL: _ZN12AlibabaCloud3OSS14ObjectMetaDataD1Ev
AlibabaCloud::OSS::ObjectMetaData::~ObjectMetaData() {}

class GeneratePresignedUrlRequest {
public:
    ~GeneratePresignedUrlRequest();
private:
    std::string m_bucket_;  // +0x00 (lib_batch9_oss_methods.cpp)
    std::string m_key_;     // +0x04
    uint8_t p0_[4];         // +0x08
    ObjectMetaData meta_;   // +0x0c
    MapCS m3_;
};
// ADDRESS: FIRMWAREEXE 0x002ea2f8
// SYMBOL: _ZN12AlibabaCloud3OSS27GeneratePresignedUrlRequestD1Ev
AlibabaCloud::OSS::GeneratePresignedUrlRequest::~GeneratePresignedUrlRequest() {}

class Owner {
public:
    ~Owner();
private:
    std::string m_id_;           // +0x00 (oss_sdk ctor_def evidence)
    std::string m_displayName_;  // +0x04
};
// ADDRESS: FIRMWAREEXE 0x002eb338
// SYMBOL: _ZN12AlibabaCloud3OSS5OwnerD1Ev
AlibabaCloud::OSS::Owner::~Owner() {}

class CORSRule {
public:
    ~CORSRule();
private:
    std::list<std::string> m_allowedOrigins_; // +0x00 (batch7 accessor offsets)
    std::list<std::string> m_allowedMethods_; // +0x08
    std::list<std::string> m_allowedHeaders_; // +0x10
    std::list<std::string> m_exposeHeaders_;  // +0x18
};
// ADDRESS: FIRMWAREEXE 0x002ecfe8
// SYMBOL: _ZN12AlibabaCloud3OSS8CORSRuleD1Ev
AlibabaCloud::OSS::CORSRule::~CORSRule() {}

class Tag {
public:
    ~Tag();
private:
    std::string m_key_;   // +0x00 (lib_batch9_oss_methods.cpp)
    std::string m_value_; // +0x04
};
// ADDRESS: FIRMWAREEXE 0x002ed9ec
// SYMBOL: _ZN12AlibabaCloud3OSS3TagD1Ev
AlibabaCloud::OSS::Tag::~Tag() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS13ObjectSummaryD1Ev
AlibabaCloud::OSS::ObjectSummary::~ObjectSummary() {}

class TransferState {
public:
    ~TransferState();
private:
    uint8_t p0_[56];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x002f67b4
// SYMBOL: _ZN12AlibabaCloud3OSS13TransferStateD1Ev
AlibabaCloud::OSS::TransferState::~TransferState() {}

class Url {
public:
    ~Url();
private:
    std::string m_scheme_;   // +0x00 (oss_sdk.cpp)
    std::string m_userName_; // +0x04
    std::string m_password_; // +0x08
    std::string m_host_;     // +0x0c
    std::string m_path_;     // +0x10
    uint8_t p0_[4];          // +0x14 (port_ int in oss_sdk.cpp)
    std::string m_query_;    // +0x18
    std::string m_fragment_; // +0x1c
};
// ADDRESS: FIRMWAREEXE 0x002f8c64
// SYMBOL: _ZN12AlibabaCloud3OSS3UrlD1Ev
AlibabaCloud::OSS::Url::~Url() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS14DownloadRecordD1Ev
AlibabaCloud::OSS::DownloadRecord::~DownloadRecord() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS15MultiCopyRecordD1Ev
AlibabaCloud::OSS::MultiCopyRecord::~MultiCopyRecord() {}

class Error {
public:
    ~Error();
private:
    uint8_t p0_[4];          // +0x00 (status_ long in oss_sdk.cpp)
    std::string m_code_;     // +0x04 (oss_sdk.cpp Code())
    std::string m_message_;  // +0x08 (oss_sdk.cpp Message())
    MapCI m_headers_;        // +0x0c (oss_sdk.cpp Headers())
};
// ADDRESS: FIRMWAREEXE 0x00316980
// SYMBOL: _ZN12AlibabaCloud3OSS5ErrorD1Ev
AlibabaCloud::OSS::Error::~Error() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS12UploadRecordD1Ev
AlibabaCloud::OSS::UploadRecord::~UploadRecord() {}

class Tagging {
public:
    ~Tagging();
private:
    std::vector<Tag> m_tags_; // +0x00 (methods TU addTag)
};
// ADDRESS: FIRMWAREEXE 0x003183f0
// SYMBOL: _ZN12AlibabaCloud3OSS7TaggingD1Ev
AlibabaCloud::OSS::Tagging::~Tagging() {}

class LifeCycleExpiration {
public:
    ~LifeCycleExpiration();
private:
    uint8_t p0_[4];                 // +0x00 (m_days uint32 in methods TU)
    std::string m_createdBeforeDate_; // +0x04
};
// ADDRESS: FIRMWAREEXE 0x0031bb2c
// SYMBOL: _ZN12AlibabaCloud3OSS19LifeCycleExpirationD1Ev
AlibabaCloud::OSS::LifeCycleExpiration::~LifeCycleExpiration() {}

class LifeCycleTransition {
public:
    ~LifeCycleTransition();
private:
    LifeCycleExpiration exp_;
};
// ADDRESS: FIRMWAREEXE 0x0031c958
// SYMBOL: _ZN12AlibabaCloud3OSS19LifeCycleTransitionD1Ev
AlibabaCloud::OSS::LifeCycleTransition::~LifeCycleTransition() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS13LifecycleRuleD1Ev
AlibabaCloud::OSS::LifecycleRule::~LifecycleRule() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS20ObjectVersionSummaryD1Ev
AlibabaCloud::OSS::ObjectVersionSummary::~ObjectVersionSummary() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS19DeleteMarkerSummaryD1Ev
AlibabaCloud::OSS::DeleteMarkerSummary::~DeleteMarkerSummary() {}

class DeletedObject {
public:
    ~DeletedObject();
private:
    std::string m_key_;                   // +0x00 (batch7 DeletedObject)
    std::string m_versionId_;             // +0x04
    std::string m_deleteMarkerVersionId_; // +0x08
};
// ADDRESS: FIRMWAREEXE 0x0031e530
// SYMBOL: _ZN12AlibabaCloud3OSS13DeletedObjectD1Ev
AlibabaCloud::OSS::DeletedObject::~DeletedObject() {}

class MultipartUpload {
public:
    ~MultipartUpload();
private:
    std::string m0_;
    std::string m1_;
    std::string m2_;
};
// ADDRESS: FIRMWAREEXE 0x0031e5b8
// SYMBOL: _ZN12AlibabaCloud3OSS15MultipartUploadD1Ev
AlibabaCloud::OSS::MultipartUpload::~MultipartUpload() {}

class LiveRecord {
public:
    ~LiveRecord();
private:
    std::string m0_;
    std::string m1_;
    std::string m2_;
};
// ADDRESS: FIRMWAREEXE 0x0031e6c0
// SYMBOL: _ZN12AlibabaCloud3OSS10LiveRecordD1Ev
AlibabaCloud::OSS::LiveRecord::~LiveRecord() {}

class Runnable {
public:
    ~Runnable();
private:
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x00353df8
// SYMBOL: _ZN12AlibabaCloud3OSS8RunnableD1Ev
AlibabaCloud::OSS::Runnable::~Runnable() {}

class SignUtils {
public:
    ~SignUtils();
private:
    std::string m0_;
    std::string m1_;
};
// ADDRESS: FIRMWAREEXE 0x00355690
// SYMBOL: _ZN12AlibabaCloud3OSS9SignUtilsD1Ev
AlibabaCloud::OSS::SignUtils::~SignUtils() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS6BucketD1Ev
AlibabaCloud::OSS::Bucket::~Bucket() {}

} // namespace OSS
} // namespace AlibabaCloud
