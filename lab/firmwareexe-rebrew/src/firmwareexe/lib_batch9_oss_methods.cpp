#include <stdint.h>
#include <stddef.h>
#include <string>
#include <vector>
#include <list>
#include <memory>
#include <iostream>

namespace AlibabaCloud {
namespace OSS {

class CORSRule;
class InventoryDestination;
class InventoryEncryption;
class InventoryFilter;
class InventorySSEKMS;
class LifeCycleExpiration;
class ObjectIdentifier;
class Tag;
class TransferProgress;

struct _Helper {
    void op0();
    void op0() const;
    uint32_t ret0();
    uint32_t ret0() const;
    template<typename T> void op1(const T&);
    template<typename T> void op1(const T&) const;
    template<typename T> uint32_t ret1(const T&);
    template<typename T> uint32_t ret1(const T&) const;
};

class DeleteObjectVersionsRequest {
public:
    void addObject(ObjectIdentifier const& v);
    void clearObjects();
private:
    uint8_t buf_[80];
};

class DeleteObjectsRequest {
public:
    void clearKeyList();
private:
    uint8_t buf_[80];
};

class GeneratePresignedUrlRequest {
public:
    uint32_t UserMetaData();
private:
    uint8_t buf_[28];
};

class HttpRequest {
public:
    void setTransferProgress(TransferProgress const& v);
private:
    uint8_t buf_[104];
};

class InventoryConfiguration {
public:
    void setFilter(InventoryFilter const& v);
    void setDestination(InventoryDestination const& v);
private:
    uint8_t buf_[28];
};

class InventoryOSSBucketDestination {
public:
    void setEncryption(InventoryEncryption const& v);
private:
    uint8_t buf_[36];
};

class LifeCycleTransition {
public:
    void setExpiration(LifeCycleExpiration const& v);
private:
    uint8_t buf_[16];
};

class LifecycleRule {
public:
    void addTransition(LifeCycleTransition const& v);
    void addTag(Tag const& v);
    void addNoncurrentVersionTransition(LifeCycleTransition const& v);
private:
    uint8_t buf_[80];
};

class OssBucketRequest {
public:
    uint32_t Bucket() const;
private:
    uint8_t buf_[16];
};

class OssObjectRequest {
public:
    uint32_t Bucket() const;
    uint32_t Key() const;
private:
    uint8_t buf_[16];
};

class OssResumableBaseRequest {
public:
    uint32_t Bucket() const;
    uint32_t Key() const;
private:
    uint8_t buf_[16];
};

class Runnable {
public:
    void run() const;
private:
    uint8_t buf_[16];
};

class ServiceRequest {
public:
    void setTransferProgress(TransferProgress const& v);
private:
    uint8_t buf_[44];
};

class SetBucketCorsRequest {
public:
    void addCORSRule(CORSRule const& v);
private:
    uint8_t buf_[72];
};

class Tagging {
public:
    void addTag(Tag const& v);
private:
    uint8_t buf_[16];
};

// ADDRESS: FIRMWAREEXE 0x00308fc0
void DeleteObjectVersionsRequest::addObject(ObjectIdentifier const& v) {
    reinterpret_cast<_Helper*>(buf_ + 64)->op1(v);
}

// ADDRESS: FIRMWAREEXE 0x00309010
void DeleteObjectVersionsRequest::clearObjects() {
    reinterpret_cast<_Helper*>(buf_ + 64)->op0();
}

// ADDRESS: FIRMWAREEXE 0x00307520
void DeleteObjectsRequest::clearKeyList() {
    reinterpret_cast<_Helper*>(buf_ + 64)->op0();
}

// ADDRESS: FIRMWAREEXE 0x0030b07c
uint32_t GeneratePresignedUrlRequest::UserMetaData() {
    return reinterpret_cast<_Helper*>(buf_ + 12)->ret0();
}

// ADDRESS: FIRMWAREEXE 0x00315aa0
void HttpRequest::setTransferProgress(TransferProgress const& v) {
    reinterpret_cast<_Helper*>(buf_ + 88)->op1(v);
}

// ADDRESS: FIRMWAREEXE 0x00358694
void InventoryConfiguration::setFilter(InventoryFilter const& v) {
    reinterpret_cast<_Helper*>(buf_ + 8)->op1(v);
}

// ADDRESS: FIRMWAREEXE 0x003586d0
void InventoryConfiguration::setDestination(InventoryDestination const& v) {
    reinterpret_cast<_Helper*>(buf_ + 12)->op1(v);
}

// ADDRESS: FIRMWAREEXE 0x003584c4
void InventoryOSSBucketDestination::setEncryption(InventoryEncryption const& v) {
    reinterpret_cast<_Helper*>(buf_ + 20)->op1(v);
}

// ADDRESS: FIRMWAREEXE 0x003604a8
void LifeCycleTransition::setExpiration(LifeCycleExpiration const& v) {
    reinterpret_cast<_Helper*>(buf_ + 0)->op1(v);
}

// ADDRESS: FIRMWAREEXE 0x0035b720
void LifecycleRule::addTransition(LifeCycleTransition const& v) {
    reinterpret_cast<_Helper*>(buf_ + 20)->op1(v);
}

// ADDRESS: FIRMWAREEXE 0x0035b73c
void LifecycleRule::addTag(Tag const& v) {
    reinterpret_cast<_Helper*>(buf_ + 40)->op1(v);
}

// ADDRESS: FIRMWAREEXE 0x0035b78c
void LifecycleRule::addNoncurrentVersionTransition(LifeCycleTransition const& v) {
    reinterpret_cast<_Helper*>(buf_ + 64)->op1(v);
}

// ADDRESS: FIRMWAREEXE 0x002dc428
uint32_t OssBucketRequest::Bucket() const {
    return reinterpret_cast<const _Helper*>(buf_ + 0)->ret0();
}

// ADDRESS: FIRMWAREEXE 0x002dc4bc
uint32_t OssObjectRequest::Bucket() const {
    return reinterpret_cast<const _Helper*>(buf_ + 0)->ret0();
}

// ADDRESS: FIRMWAREEXE 0x002dc4f4
uint32_t OssObjectRequest::Key() const {
    return reinterpret_cast<const _Helper*>(buf_ + 0)->ret0();
}

// ADDRESS: FIRMWAREEXE 0x002dc7e8
uint32_t OssResumableBaseRequest::Bucket() const {
    return reinterpret_cast<const _Helper*>(buf_ + 0)->ret0();
}

// ADDRESS: FIRMWAREEXE 0x002dc820
uint32_t OssResumableBaseRequest::Key() const {
    return reinterpret_cast<const _Helper*>(buf_ + 0)->ret0();
}

// ADDRESS: FIRMWAREEXE 0x00301b60
void Runnable::run() const {
    reinterpret_cast<const _Helper*>(buf_ + 0)->op0();
}

// ADDRESS: FIRMWAREEXE 0x002dd6fc
void ServiceRequest::setTransferProgress(TransferProgress const& v) {
    reinterpret_cast<_Helper*>(buf_ + 28)->op1(v);
}

// ADDRESS: FIRMWAREEXE 0x003040e0
void SetBucketCorsRequest::addCORSRule(CORSRule const& v) {
    reinterpret_cast<_Helper*>(buf_ + 56)->op1(v);
}

// ADDRESS: FIRMWAREEXE 0x0035dcdc
void Tagging::addTag(Tag const& v) {
    reinterpret_cast<_Helper*>(buf_ + 0)->op1(v);
}

} // namespace OSS
} // namespace AlibabaCloud
