// TU layout: AlibabaCloud::OSS request/value methods, -O0 -fno-exceptions
// (rebrew-functions.toml LIBRARY rows). VAs span 0x002dc428..0x003604a8
// across many small OSS classes; each class's other methods live in the
// other lib_batch9_oss_* TUs by VA cluster - do not merge across -O0/-O2.

#include <cstdint>
#include <string>
#include <vector>
#include <list>
#include <functional>

namespace AlibabaCloud {
namespace OSS {

class ObjectIdentifier {
public:
    ObjectIdentifier &operator=(const ObjectIdentifier &other);
};

class CORSRule {
public:
    CORSRule &operator=(const CORSRule &other);
};

class InventoryFilter {
public:
    InventoryFilter &operator=(const InventoryFilter &other);
};

class InventoryDestination {
public:
    InventoryDestination &operator=(const InventoryDestination &other);
};

class InventoryEncryption {
public:
    InventoryEncryption &operator=(const InventoryEncryption &other);
};

class LifeCycleExpiration {
public:
    LifeCycleExpiration &operator=(const LifeCycleExpiration &other);
};

class Tag {
public:
    Tag &operator=(const Tag &other);
};

class TransferProgress {
public:
    TransferProgress &operator=(const TransferProgress &other);
};

class ObjectMetaData {
public:
    uint32_t UserMetaData();
};

class OssRequest {
public:
    const std::string &bucket() const;
    const std::string &key() const;
};

class LifeCycleTransition {
public:
    uint8_t buf_[4];
    void setExpiration(const LifeCycleExpiration &v);
};

class DeleteObjectVersionsRequest {
public:
    uint8_t buf_[64 + 12];
    void addObject(const ObjectIdentifier &v);
    void clearObjects();
};

class DeleteObjectsRequest {
public:
    uint8_t buf_[64 + 4];
    void clearKeyList();
};

class GeneratePresignedUrlRequest {
public:
    uint8_t buf_[12 + 1];
    uint32_t UserMetaData();
};

class HttpRequest {
public:
    uint8_t buf_[88 + 1];
    void setTransferProgress(const TransferProgress &v);
};

class InventoryConfiguration {
public:
    uint8_t buf_[12 + 1];
    void setFilter(const InventoryFilter &v);
    void setDestination(const InventoryDestination &v);
};

class InventoryOSSBucketDestination {
public:
    uint8_t buf_[20 + 1];
    void setEncryption(const InventoryEncryption &v);
};

class LifecycleRule {
public:
    uint8_t buf_[64 + 12];
    void addTransition(const LifeCycleTransition &v);
    void addTag(const Tag &v);
    void addNoncurrentVersionTransition(const LifeCycleTransition &v);
};

class SetBucketCorsRequest {
public:
    uint8_t buf_[56 + 4];
    void addCORSRule(const CORSRule &v);
};

class Tagging {
public:
    uint8_t buf_[12];
    void addTag(const Tag &v);
};

class OssBucketRequest {
public:
    uint8_t buf_[1];
    const std::string &Bucket() const;
};

class OssObjectRequest {
public:
    uint8_t buf_[1];
    const std::string &Bucket() const;
    const std::string &Key() const;
};

class OssResumableBaseRequest {
public:
    uint8_t buf_[1];
    const std::string &Bucket() const;
    const std::string &Key() const;
};

class Runnable {
public:
    std::function<void()> m_func;
    void run() const;
};

class ServiceRequest {
public:
    uint8_t buf_[28 + 1];
    void setTransferProgress(const TransferProgress &v);
};

// ADDRESS: FIRMWAREEXE 0x00308fc0
// SYMBOL: _ZN12AlibabaCloud3OSS27DeleteObjectVersionsRequest9addObjectERKNS0_16ObjectIdentifierE
void DeleteObjectVersionsRequest::addObject(const ObjectIdentifier &v)
{
    reinterpret_cast<std::vector<ObjectIdentifier> *>(buf_ + 64)->push_back(v);
}

// ADDRESS: FIRMWAREEXE 0x00309010
// SYMBOL: _ZN12AlibabaCloud3OSS27DeleteObjectVersionsRequest12clearObjectsEv
void DeleteObjectVersionsRequest::clearObjects()
{
    reinterpret_cast<std::vector<ObjectIdentifier> *>(buf_ + 64)->clear();
}

// ADDRESS: FIRMWAREEXE 0x00307520
// SYMBOL: _ZN12AlibabaCloud3OSS20DeleteObjectsRequest12clearKeyListEv
void DeleteObjectsRequest::clearKeyList()
{
    reinterpret_cast<std::list<std::string> *>(buf_ + 64)->clear();
}

// ADDRESS: FIRMWAREEXE 0x0030b07c
// SYMBOL: _ZN12AlibabaCloud3OSS27GeneratePresignedUrlRequest12UserMetaDataEv
uint32_t GeneratePresignedUrlRequest::UserMetaData()
{
    return reinterpret_cast<ObjectMetaData *>(buf_ + 12)->UserMetaData();
}

// ADDRESS: FIRMWAREEXE 0x00315aa0
// SYMBOL: _ZN12AlibabaCloud3OSS11HttpRequest19setTransferProgressERKNS0_16TransferProgressE
void HttpRequest::setTransferProgress(const TransferProgress &v)
{
    *reinterpret_cast<TransferProgress *>(buf_ + 88) = v;
}

// ADDRESS: FIRMWAREEXE 0x00358694
// SYMBOL: _ZN12AlibabaCloud3OSS22InventoryConfiguration9setFilterERKNS0_15InventoryFilterE
void InventoryConfiguration::setFilter(const InventoryFilter &v)
{
    *reinterpret_cast<InventoryFilter *>(buf_ + 8) = v;
}

// ADDRESS: FIRMWAREEXE 0x003586d0
// SYMBOL: _ZN12AlibabaCloud3OSS22InventoryConfiguration14setDestinationERKNS0_20InventoryDestinationE
void InventoryConfiguration::setDestination(const InventoryDestination &v)
{
    *reinterpret_cast<InventoryDestination *>(buf_ + 12) = v;
}

// ADDRESS: FIRMWAREEXE 0x003584c4
// SYMBOL: _ZN12AlibabaCloud3OSS29InventoryOSSBucketDestination13setEncryptionERKNS0_19InventoryEncryptionE
void InventoryOSSBucketDestination::setEncryption(const InventoryEncryption &v)
{
    *reinterpret_cast<InventoryEncryption *>(buf_ + 20) = v;
}

// ADDRESS: FIRMWAREEXE 0x003604a8
// SYMBOL: _ZN12AlibabaCloud3OSS19LifeCycleTransition13setExpirationERKNS0_19LifeCycleExpirationE
void LifeCycleTransition::setExpiration(const LifeCycleExpiration &v)
{
    *reinterpret_cast<LifeCycleExpiration *>(buf_ + 0) = v;
}

// ADDRESS: FIRMWAREEXE 0x0035b720
// SYMBOL: _ZN12AlibabaCloud3OSS13LifecycleRule13addTransitionERKNS0_19LifeCycleTransitionE
void LifecycleRule::addTransition(const LifeCycleTransition &v)
{
    reinterpret_cast<std::vector<LifeCycleTransition> *>(buf_ + 20)->push_back(v);
}

// ADDRESS: FIRMWAREEXE 0x0035b73c
// SYMBOL: _ZN12AlibabaCloud3OSS13LifecycleRule6addTagERKNS0_3TagE
void LifecycleRule::addTag(const Tag &v)
{
    reinterpret_cast<std::vector<Tag> *>(buf_ + 40)->push_back(v);
}

// ADDRESS: FIRMWAREEXE 0x0035b78c
// SYMBOL: _ZN12AlibabaCloud3OSS13LifecycleRule30addNoncurrentVersionTransitionERKNS0_19LifeCycleTransitionE
void LifecycleRule::addNoncurrentVersionTransition(const LifeCycleTransition &v)
{
    reinterpret_cast<std::vector<LifeCycleTransition> *>(buf_ + 64)->push_back(v);
}

// ADDRESS: FIRMWAREEXE 0x002dc428
// SYMBOL: _ZNK12AlibabaCloud3OSS16OssBucketRequest6BucketEv
const std::string &OssBucketRequest::Bucket() const
{
    return reinterpret_cast<const OssRequest *>(buf_)->bucket();
}

// ADDRESS: FIRMWAREEXE 0x002dc4bc
// SYMBOL: _ZNK12AlibabaCloud3OSS16OssObjectRequest6BucketEv
const std::string &OssObjectRequest::Bucket() const
{
    return reinterpret_cast<const OssRequest *>(buf_)->bucket();
}

// ADDRESS: FIRMWAREEXE 0x002dc4f4
// SYMBOL: _ZNK12AlibabaCloud3OSS16OssObjectRequest3KeyEv
const std::string &OssObjectRequest::Key() const
{
    return reinterpret_cast<const OssRequest *>(buf_)->key();
}

// ADDRESS: FIRMWAREEXE 0x002dc7e8
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest6BucketEv
const std::string &OssResumableBaseRequest::Bucket() const
{
    return reinterpret_cast<const OssRequest *>(buf_)->bucket();
}

// ADDRESS: FIRMWAREEXE 0x002dc820
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest3KeyEv
const std::string &OssResumableBaseRequest::Key() const
{
    return reinterpret_cast<const OssRequest *>(buf_)->key();
}

// ADDRESS: FIRMWAREEXE 0x00301b60
// SYMBOL: _ZNK12AlibabaCloud3OSS8Runnable3runEv
void Runnable::run() const
{
    m_func();
}

// ADDRESS: FIRMWAREEXE 0x002dd6fc
// SYMBOL: _ZN12AlibabaCloud3OSS14ServiceRequest19setTransferProgressERKNS0_16TransferProgressE
void ServiceRequest::setTransferProgress(const TransferProgress &v)
{
    *reinterpret_cast<TransferProgress *>(buf_ + 28) = v;
}

// ADDRESS: FIRMWAREEXE 0x003040e0
// SYMBOL: _ZN12AlibabaCloud3OSS20SetBucketCorsRequest11addCORSRuleERKNS0_8CORSRuleE
void SetBucketCorsRequest::addCORSRule(const CORSRule &v)
{
    reinterpret_cast<std::list<CORSRule> *>(buf_ + 56)->push_back(v);
}

// ADDRESS: FIRMWAREEXE 0x0035dcdc
// SYMBOL: _ZN12AlibabaCloud3OSS7Tagging6addTagERKNS0_3TagE
void Tagging::addTag(const Tag &v)
{
    reinterpret_cast<std::vector<Tag> *>(buf_ + 0)->push_back(v);
}

} // namespace OSS
} // namespace AlibabaCloud
