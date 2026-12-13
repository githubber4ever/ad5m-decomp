#include <stdint.h>
#include <stddef.h>
#include <utility>

namespace AlibabaCloud {
namespace OSS {

template<size_t N> struct _MC { uint8_t d_[N]; _MC(); _MC(const _MC&); };
template<size_t N> struct _MM { uint8_t d_[N]; _MM(); _MM(const _MM&); _MM(_MM&&); };
template<size_t N> class _VBaseC { public: _VBaseC(); _VBaseC(const _VBaseC&); virtual ~_VBaseC(); private: uint8_t d_[N]; };
template<size_t N> class _VBaseM { public: _VBaseM(); _VBaseM(const _VBaseM&); _VBaseM(_VBaseM&&); virtual ~_VBaseM(); private: uint8_t d_[N]; };
class _VBaseC0 { public: _VBaseC0(); _VBaseC0(const _VBaseC0&); virtual ~_VBaseC0(); };
class _VBaseM0 { public: _VBaseM0(); _VBaseM0(const _VBaseM0&); _VBaseM0(_VBaseM0&&); virtual ~_VBaseM0(); };

class ObjectMetaData {
public:
    ObjectMetaData(const ObjectMetaData&);
private:
    _MC<24> f0_;
    _MC<4> f1_;
};
// ADDRESS: FIRMWAREEXE 0x002d7df4
// SYMBOL: _ZN12AlibabaCloud3OSS14ObjectMetaDataC1ERKS1_
ObjectMetaData::ObjectMetaData(const ObjectMetaData&) = default;

class TransferProgress {
public:
    TransferProgress(const TransferProgress&);
private:
    _MC<16> f0_;
    uint32_t f1_;
};
// ADDRESS: FIRMWAREEXE 0x002ea358
// SYMBOL: _ZN12AlibabaCloud3OSS16TransferProgressC1ERKS1_
TransferProgress::TransferProgress(const TransferProgress&) = default;

class Credentials {
public:
    Credentials(const Credentials&);
private:
    _MC<4> f0_;
    _MC<4> f1_;
    _MC<4> f2_;
};
// ADDRESS: FIRMWAREEXE 0x002f472c
// SYMBOL: _ZN12AlibabaCloud3OSS11CredentialsC1ERKS1_
Credentials::Credentials(const Credentials&) = default;

class Url {
public:
    Url(const Url&);
private:
    _MC<4> f0_;
    _MC<4> f1_;
    _MC<4> f2_;
    _MC<4> f3_;
    _MC<4> f4_;
    uint32_t f5_;
    _MC<4> f6_;
    _MC<4> f7_;
};
// ADDRESS: FIRMWAREEXE 0x002f8798
// SYMBOL: _ZN12AlibabaCloud3OSS3UrlC1ERKS1_
Url::Url(const Url&) = default;

class CORSRule {
public:
    CORSRule(const CORSRule&);
private:
    _MC<8> f0_;
    _MC<8> f1_;
    _MC<8> f2_;
    _MC<8> f3_;
    uint32_t f4_;
};
// ADDRESS: FIRMWAREEXE 0x00305ec0
// SYMBOL: _ZN12AlibabaCloud3OSS8CORSRuleC1ERKS1_
CORSRule::CORSRule(const CORSRule&) = default;

class ObjectIdentifier {
public:
    ObjectIdentifier(const ObjectIdentifier&);
private:
    _MC<4> f0_;
    _MC<4> f1_;
};
// ADDRESS: FIRMWAREEXE 0x00309b90
// SYMBOL: _ZN12AlibabaCloud3OSS16ObjectIdentifierC1ERKS1_
ObjectIdentifier::ObjectIdentifier(const ObjectIdentifier&) = default;

class OssError {
public:
    OssError(const OssError&);
private:
    _MC<4> f0_;
    _MC<4> f1_;
    _MC<4> f2_;
    _MC<4> f3_;
};
// ADDRESS: FIRMWAREEXE 0x00315b50
// SYMBOL: _ZN12AlibabaCloud3OSS8OssErrorC1ERKS1_
OssError::OssError(const OssError&) = default;

class Owner {
public:
    Owner(const Owner&);
private:
    _MC<4> f0_;
    _MC<4> f1_;
};
// ADDRESS: FIRMWAREEXE 0x00315e5c
// SYMBOL: _ZN12AlibabaCloud3OSS5OwnerC1ERKS1_
Owner::Owner(const Owner&) = default;

class Bucket {
public:
    Bucket(const Bucket&);
private:
    _MC<4> f0_;
    _MC<4> f1_;
    _MC<4> f2_;
    _MC<4> f3_;
    _MC<4> f4_;
    uint32_t f5_;
    _MC<4> f6_;
};
// ADDRESS: FIRMWAREEXE 0x00317448
// SYMBOL: _ZN12AlibabaCloud3OSS6BucketC1ERKS1_
Bucket::Bucket(const Bucket&) = default;

class Tagging {
public:
    Tagging(Tagging&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x003183d0
// SYMBOL: _ZN12AlibabaCloud3OSS7TaggingC1EOS1_
Tagging::Tagging(Tagging&&) = default;

class InventoryFilter {
public:
    InventoryFilter(InventoryFilter&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x00318818
// SYMBOL: _ZN12AlibabaCloud3OSS15InventoryFilterC1EOS1_
InventoryFilter::InventoryFilter(InventoryFilter&&) = default;

class InventorySSEKMS {
public:
    InventorySSEKMS(InventorySSEKMS&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x00318838
// SYMBOL: _ZN12AlibabaCloud3OSS15InventorySSEKMSC1EOS1_
InventorySSEKMS::InventorySSEKMS(InventorySSEKMS&&) = default;

class InventoryOSSBucketDestination {
public:
    InventoryOSSBucketDestination(InventoryOSSBucketDestination&&);
private:
    uint32_t f0_;
    _MM<4> f1_;
    _MM<4> f2_;
    _MM<4> f3_;
    _MM<4> f4_;
    _MM<4> f5_;
};
// ADDRESS: FIRMWAREEXE 0x0031888c
// SYMBOL: _ZN12AlibabaCloud3OSS29InventoryOSSBucketDestinationC1EOS1_
InventoryOSSBucketDestination::InventoryOSSBucketDestination(InventoryOSSBucketDestination&&) = default;

class InventoryDestination {
public:
    InventoryDestination(InventoryDestination&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x00318900
// SYMBOL: _ZN12AlibabaCloud3OSS20InventoryDestinationC1EOS1_
InventoryDestination::InventoryDestination(InventoryDestination&&) = default;

class Error {
public:
    Error(const Error&);
private:
    uint32_t f0_;
    _MC<4> f1_;
    _MC<4> f2_;
    _MC<4> f3_;
};
// ADDRESS: FIRMWAREEXE 0x00351084
// SYMBOL: _ZN12AlibabaCloud3OSS5ErrorC1ERKS1_
Error::Error(const Error&) = default;

class Tag {
public:
    Tag(const Tag&);
private:
    _MC<4> f0_;
    _MC<4> f1_;
};
// ADDRESS: FIRMWAREEXE 0x0035bd40
// SYMBOL: _ZN12AlibabaCloud3OSS3TagC1ERKS1_
Tag::Tag(const Tag&) = default;

class LifeCycleExpiration {
public:
    LifeCycleExpiration(const LifeCycleExpiration&);
private:
    uint32_t f0_;
    _MC<4> f1_;
};
// ADDRESS: FIRMWAREEXE 0x0035be68
// SYMBOL: _ZN12AlibabaCloud3OSS19LifeCycleExpirationC1ERKS1_
LifeCycleExpiration::LifeCycleExpiration(const LifeCycleExpiration&) = default;

class LifeCycleTransition {
public:
    LifeCycleTransition(const LifeCycleTransition&);
private:
    _MC<8> f0_;
    uint32_t f1_;
};
// ADDRESS: FIRMWAREEXE 0x0035be94
// SYMBOL: _ZN12AlibabaCloud3OSS19LifeCycleTransitionC1ERKS1_
LifeCycleTransition::LifeCycleTransition(const LifeCycleTransition&) = default;

class DeletedObject {
public:
    DeletedObject(const DeletedObject&);
private:
    _MC<4> f0_;
    _MC<4> f1_;
    _MC<4> f2_;
    uint8_t f3_;
};
// ADDRESS: FIRMWAREEXE 0x00365338
// SYMBOL: _ZN12AlibabaCloud3OSS13DeletedObjectC1ERKS1_
DeletedObject::DeletedObject(const DeletedObject&) = default;

class MultipartUpload {
public:
    MultipartUpload(const MultipartUpload&);
private:
    _MC<4> f0_;
    _MC<4> f1_;
    _MC<4> f2_;
};
// ADDRESS: FIRMWAREEXE 0x0036b868
// SYMBOL: _ZN12AlibabaCloud3OSS15MultipartUploadC1ERKS1_
MultipartUpload::MultipartUpload(const MultipartUpload&) = default;

class LiveChannelInfo {
public:
    LiveChannelInfo(const LiveChannelInfo&);
private:
    _MC<4> f0_;
    _MC<4> f1_;
    _MC<4> f2_;
    _MC<4> f3_;
    _MC<4> f4_;
    _MC<4> f5_;
};
// ADDRESS: FIRMWAREEXE 0x0036fb4c
// SYMBOL: _ZN12AlibabaCloud3OSS15LiveChannelInfoC1ERKS1_
LiveChannelInfo::LiveChannelInfo(const LiveChannelInfo&) = default;

class LiveRecord {
public:
    LiveRecord(const LiveRecord&);
private:
    _MC<4> f0_;
    _MC<4> f1_;
    _MC<4> f2_;
};
// ADDRESS: FIRMWAREEXE 0x003711f8
// SYMBOL: _ZN12AlibabaCloud3OSS10LiveRecordC1ERKS1_
LiveRecord::LiveRecord(const LiveRecord&) = default;

} // namespace OSS
} // namespace AlibabaCloud
