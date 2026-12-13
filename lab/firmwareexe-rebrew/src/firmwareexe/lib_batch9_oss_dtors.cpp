#include <stdint.h>
#include <stddef.h>

namespace AlibabaCloud {
namespace OSS {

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
TransferProgress::~TransferProgress() {}

class ObjectMetaData {
public:
    ~ObjectMetaData();
private:
    _M m0_;
    uint8_t p0_[20];
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x002d7dd0
ObjectMetaData::~ObjectMetaData() {}

class GeneratePresignedUrlRequest {
public:
    ~GeneratePresignedUrlRequest();
private:
    _M m0_;
    _M m1_;
    uint8_t p0_[4];
    _M m2_;
    uint8_t p1_[44];
    _M m3_;
};
// ADDRESS: FIRMWAREEXE 0x002ea2f8
GeneratePresignedUrlRequest::~GeneratePresignedUrlRequest() {}

class Owner {
public:
    ~Owner();
private:
    _M m0_;
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x002eb338
Owner::~Owner() {}

class CORSRule {
public:
    ~CORSRule();
private:
    _M m0_;
    uint8_t p0_[4];
    _M m1_;
    uint8_t p1_[4];
    _M m2_;
    uint8_t p2_[4];
    _M m3_;
};
// ADDRESS: FIRMWAREEXE 0x002ecfe8
CORSRule::~CORSRule() {}

class Tag {
public:
    ~Tag();
private:
    _M m0_;
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x002ed9ec
Tag::~Tag() {}

class ObjectSummary {
public:
    ~ObjectSummary();
private:
    _M m0_;
    _M m1_;
    uint8_t p0_[8];
    _M m2_;
    _M m3_;
    _M m4_;
    _M m5_;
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
    _M m0_;
    _M m1_;
    _M m2_;
    _M m3_;
    _M m4_;
    uint8_t p0_[4];
    _M m5_;
    _M m6_;
};
// ADDRESS: FIRMWAREEXE 0x002f8c64
Url::~Url() {}

class DownloadRecord {
public:
    ~DownloadRecord();
private:
    _M m0_;
    _M m1_;
    _M m2_;
    _M m3_;
    _M m4_;
    uint8_t p0_[20];
    _M m5_;
    uint8_t p1_[8];
    _M m6_;
};
// ADDRESS: FIRMWAREEXE 0x003164bc
DownloadRecord::~DownloadRecord() {}

class MultiCopyRecord {
public:
    ~MultiCopyRecord();
private:
    _M m0_;
    _M m1_;
    _M m2_;
    _M m3_;
    _M m4_;
    _M m5_;
    _M m6_;
    uint8_t p0_[20];
    _M m7_;
};
// ADDRESS: FIRMWAREEXE 0x0031666c
MultiCopyRecord::~MultiCopyRecord() {}

class Error {
public:
    ~Error();
private:
    uint8_t p0_[4];
    _M m0_;
    _M m1_;
    _M m2_;
};
// ADDRESS: FIRMWAREEXE 0x00316980
Error::~Error() {}

class UploadRecord {
public:
    ~UploadRecord();
private:
    _M m0_;
    _M m1_;
    _M m2_;
    _M m3_;
    _M m4_;
    _M m5_;
    uint8_t p0_[16];
    _M m6_;
};
// ADDRESS: FIRMWAREEXE 0x00316d44
UploadRecord::~UploadRecord() {}

class Tagging {
public:
    ~Tagging();
private:
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x003183f0
Tagging::~Tagging() {}

class LifeCycleExpiration {
public:
    ~LifeCycleExpiration();
private:
    uint8_t p0_[4];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0031bb2c
LifeCycleExpiration::~LifeCycleExpiration() {}

class LifeCycleTransition {
public:
    ~LifeCycleTransition();
private:
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0031c958
LifeCycleTransition::~LifeCycleTransition() {}

class LifecycleRule {
public:
    ~LifecycleRule();
private:
    _M m0_;
    _M m1_;
    uint8_t p0_[4];
    _M m2_;
    uint8_t p1_[4];
    _M m3_;
    uint8_t p2_[8];
    _M m4_;
    uint8_t p3_[4];
    _M m5_;
    uint8_t p4_[12];
    _M m6_;
    uint8_t p5_[4];
    _M m7_;
};
// ADDRESS: FIRMWAREEXE 0x0031c9f4
LifecycleRule::~LifecycleRule() {}

class ObjectVersionSummary {
public:
    ~ObjectVersionSummary();
private:
    _M m0_;
    _M m1_;
    _M m2_;
    _M m3_;
    _M m4_;
    _M m5_;
    uint8_t p0_[12];
    _M m6_;
};
// ADDRESS: FIRMWAREEXE 0x0031e3f0
ObjectVersionSummary::~ObjectVersionSummary() {}

class DeleteMarkerSummary {
public:
    ~DeleteMarkerSummary();
private:
    _M m0_;
    _M m1_;
    _M m2_;
    uint8_t p0_[4];
    _M m3_;
};
// ADDRESS: FIRMWAREEXE 0x0031e4a0
DeleteMarkerSummary::~DeleteMarkerSummary() {}

class DeletedObject {
public:
    ~DeletedObject();
private:
    _M m0_;
    _M m1_;
    _M m2_;
};
// ADDRESS: FIRMWAREEXE 0x0031e530
DeletedObject::~DeletedObject() {}

class MultipartUpload {
public:
    ~MultipartUpload();
private:
    _M m0_;
    _M m1_;
    _M m2_;
};
// ADDRESS: FIRMWAREEXE 0x0031e5b8
MultipartUpload::~MultipartUpload() {}

class LiveRecord {
public:
    ~LiveRecord();
private:
    _M m0_;
    _M m1_;
    _M m2_;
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
    _M m0_;
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x00355690
SignUtils::~SignUtils() {}

class Bucket {
public:
    ~Bucket();
private:
    _M m0_;
    _M m1_;
    _M m2_;
    _M m3_;
    _M m4_;
    uint8_t p0_[4];
    _M m5_;
};
// ADDRESS: FIRMWAREEXE 0x0035f120
Bucket::~Bucket() {}

} // namespace OSS
} // namespace AlibabaCloud
