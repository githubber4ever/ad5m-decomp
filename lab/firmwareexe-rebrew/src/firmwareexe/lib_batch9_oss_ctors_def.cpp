#include <stdint.h>
#include <stddef.h>

namespace AlibabaCloud {
namespace OSS {

struct _M { uint32_t d_; _M(); };
class _VBase { public: _VBase(); virtual ~_VBase(); };

class ObjectMetaData {
public:
    ObjectMetaData();
private:
    _M f0_;
    uint8_t p0_[20];
    _M f1_;
};
// ADDRESS: FIRMWAREEXE 0x002d7dac
ObjectMetaData::ObjectMetaData() {}

class TransferProgress {
public:
    TransferProgress();
private:
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x002dd9fc
TransferProgress::TransferProgress() {}

class Tag {
public:
    Tag();
private:
    _M f0_;
    _M f1_;
};
// ADDRESS: FIRMWAREEXE 0x0030338c
Tag::Tag() {}

class DownloadRecord {
public:
    DownloadRecord();
private:
    _M f0_;
    _M f1_;
    _M f2_;
    _M f3_;
    _M f4_;
    uint8_t p0_[20];
    _M f5_;
    uint8_t p1_[8];
    _M f6_;
};
// ADDRESS: FIRMWAREEXE 0x00316464
DownloadRecord::DownloadRecord() {}

class MultiCopyRecord {
public:
    MultiCopyRecord();
private:
    _M f0_;
    _M f1_;
    _M f2_;
    _M f3_;
    _M f4_;
    _M f5_;
    _M f6_;
    uint8_t p0_[20];
    _M f7_;
};
// ADDRESS: FIRMWAREEXE 0x0031660c
MultiCopyRecord::MultiCopyRecord() {}

class OssError {
public:
    OssError();
private:
    _M f0_;
    _M f1_;
    _M f2_;
    _M f3_;
};
// ADDRESS: FIRMWAREEXE 0x003168b8
OssError::OssError() {}

class Owner {
public:
    Owner();
private:
    _M f0_;
    _M f1_;
};
// ADDRESS: FIRMWAREEXE 0x00316a24
Owner::Owner() {}

class Bucket {
public:
    Bucket();
private:
    _M f0_;
    _M f1_;
    _M f2_;
    _M f3_;
    _M f4_;
    uint8_t p0_[4];
    _M f5_;
};
// ADDRESS: FIRMWAREEXE 0x00316a48
Bucket::Bucket() {}

class UploadRecord {
public:
    UploadRecord();
private:
    _M f0_;
    _M f1_;
    _M f2_;
    _M f3_;
    _M f4_;
    _M f5_;
    uint8_t p0_[16];
    _M f6_;
};
// ADDRESS: FIRMWAREEXE 0x0032557c
UploadRecord::UploadRecord() {}

class Error {
public:
    Error();
private:
    uint8_t p0_[4];
    _M f0_;
    _M f1_;
    _M f2_;
};
// ADDRESS: FIRMWAREEXE 0x00351054
Error::Error() {}

class LifeCycleTransition {
public:
    LifeCycleTransition();
private:
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035b7a8
LifeCycleTransition::LifeCycleTransition() {}

class Tagging {
public:
    Tagging();
private:
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035dcc0
Tagging::Tagging() {}

class LifecycleRule {
public:
    LifecycleRule();
private:
    _M f0_;
    _M f1_;
    uint32_t f2_;
    _M f3_;
    uint8_t p0_[4];
    _M f4_;
    uint8_t p1_[8];
    _M f5_;
    uint8_t p2_[4];
    _M f6_;
    uint8_t p3_[8];
    uint8_t f7_;
    uint8_t p4_[3];
    _M f8_;
    uint8_t p5_[4];
    _M f9_;
};
// ADDRESS: FIRMWAREEXE 0x003604dc
LifecycleRule::LifecycleRule() : f2_(0), f7_(0) {}

class InventoryFilter {
public:
    InventoryFilter();
private:
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00360ea8
InventoryFilter::InventoryFilter() {}

class InventorySSEKMS {
public:
    InventorySSEKMS();
private:
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00360ef8
InventorySSEKMS::InventorySSEKMS() {}

class InventoryOSSBucketDestination {
public:
    InventoryOSSBucketDestination();
private:
    uint32_t f0_;
    _M f1_;
    _M f2_;
    _M f3_;
    _M f4_;
    _M f5_;
};
// ADDRESS: FIRMWAREEXE 0x00360fc4
InventoryOSSBucketDestination::InventoryOSSBucketDestination() : f0_(0) {}

class InventoryConfiguration {
public:
    InventoryConfiguration();
private:
    _M f0_;
    uint8_t f1_;
    uint8_t p0_[3];
    _M f2_;
    _M f3_;
    uint8_t p1_[28];
    uint32_t f4_;
    uint32_t f5_;
    _M f6_;
};
// ADDRESS: FIRMWAREEXE 0x00361010
InventoryConfiguration::InventoryConfiguration() : f1_(0), f4_(0), f5_(0) {}

class InventoryDestination {
public:
    InventoryDestination();
private:
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x003610c4
InventoryDestination::InventoryDestination() {}

class ObjectVersionSummary {
public:
    ObjectVersionSummary();
private:
    _M f0_;
    _M f1_;
    _M f2_;
    _M f3_;
    _M f4_;
    _M f5_;
    uint8_t p0_[12];
    _M f6_;
};
// ADDRESS: FIRMWAREEXE 0x0036215c
ObjectVersionSummary::ObjectVersionSummary() {}

class DeleteMarkerSummary {
public:
    DeleteMarkerSummary();
private:
    _M f0_;
    _M f1_;
    _M f2_;
    uint8_t p0_[4];
    _M f3_;
};
// ADDRESS: FIRMWAREEXE 0x003621b4
DeleteMarkerSummary::DeleteMarkerSummary() {}

class ObjectSummary {
public:
    ObjectSummary();
private:
    _M f0_;
    _M f1_;
    uint8_t p0_[8];
    _M f2_;
    _M f3_;
    _M f4_;
    _M f5_;
};
// ADDRESS: FIRMWAREEXE 0x00364574
ObjectSummary::ObjectSummary() {}

class DeletedObject {
public:
    DeletedObject();
private:
    _M f0_;
    _M f1_;
    _M f2_;
    uint8_t f3_;
};
// ADDRESS: FIRMWAREEXE 0x003650ec
DeletedObject::DeletedObject() : f3_(0) {}

class MultipartUpload {
public:
    MultipartUpload();
private:
    _M f0_;
    _M f1_;
    _M f2_;
};
// ADDRESS: FIRMWAREEXE 0x0036b67c
MultipartUpload::MultipartUpload() {}

class LiveChannelInfo {
public:
    LiveChannelInfo();
private:
    _M f0_;
    _M f1_;
    _M f2_;
    _M f3_;
    _M f4_;
    _M f5_;
};
// ADDRESS: FIRMWAREEXE 0x0036f944
LiveChannelInfo::LiveChannelInfo() {}

class LiveRecord {
public:
    LiveRecord();
private:
    _M f0_;
    _M f1_;
    _M f2_;
};
// ADDRESS: FIRMWAREEXE 0x0037100c
LiveRecord::LiveRecord() {}

} // namespace OSS
} // namespace AlibabaCloud
