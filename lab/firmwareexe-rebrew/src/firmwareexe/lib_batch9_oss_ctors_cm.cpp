// TU layout: library (AlibabaCloud OSS) copy/move ctors -O0
// -std=gnu++11 -fno-exceptions (per rebrew-functions.toml verification
// cflags for this TU) -ffunction-sections batch TU; VA-sorted blocks
// by owning class (ObjectMetaData @0x002d7df4 .. LiveRecord
// @0x003711f8). Siblings with
// different flag sets live in lib_batch9_oss_ctors_cm_pic.cpp and
// lib_batch9_oss_ctors_def.cpp -- do not merge across -fPIC/-fno-pic
// boundaries.

#include <stdint.h>
#include <stddef.h>
#include <utility>

namespace AlibabaCloud {
namespace OSS {

// _MC<N>/_MM<N> are N-byte copy-/move-only member stubs (declared
// ctors, never defined): member copy/move calls stay RELOC
// placeholders for the real std::string/std::map/vector ctors, as in
// lib_batch9_oss_ctors_def.cpp _S/_M. Field splits are sized so each
// ctor emits the stock memcpy/move sequence; do not merge fields
// without re-verifying every ctor in this TU (cf. the _pic sibling
// header). _VBaseC/_VBaseM are polymorphic bases whose payload
// follows the vptr; _VBaseC0/_VBaseM0 are vptr-only.
// Member names below are those in the pinned upstream headers
// (third_party/aliyun-oss-cpp-sdk/sdk/include/alibabacloud/oss/...):
// ObjectMetaData (model/ObjectMetaData.h: userMetaData_/metaData_,
// both MetaData=map 24B), TransferProgress (Types.h:200 Handler
// std::function 16B, UserData void*), Credentials (auth/
// Credentials.h), Url (http/Url.h: scheme_/userName_/password_/
// host_/path_/port_/query_/fragment_, port_ at +0x14), CORSRule
// (model/CORSRule.h: allowedOrigins_/Methods_/Headers_/
// exposeHeaders_ std::list 8B, maxAgeSeconds_ int), OssError
// (OssError.h: code_/message_/requestId_/host_), Owner
// (model/Owner.h: id_/displayName_), Bucket (model/Bucket.h:
// location_/name_/creationDate_/intranetEndpoint_/
// extranetEndpoint_/storageClass_/owner_), Tag/Tagging
// (model/Tagging.h: key_/value_/tagSet_). Classes with no header
// in this SDK snapshot keep offset-indexed names; never guess.
// Renames are name-only (same _MC/_MM sizes/types), so codegen is
// unchanged; verify with rebrew test after any edit.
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
    _MC<24> userMetaData_; // MetaData (upstream map 24B)
    _MC<4> f1_;            // second half: upstream says metaData_ MetaData 24B, but stock copy ctor is 50B (2 relocs) = one 24B + one 4B member; keep sized stub, do not resize without binary evidence
};
// ADDRESS: FIRMWAREEXE 0x002d7df4
// SYMBOL: _ZN12AlibabaCloud3OSS14ObjectMetaDataC1ERKS1_
AlibabaCloud::OSS::ObjectMetaData::ObjectMetaData(const AlibabaCloud::OSS::ObjectMetaData &other) : userMetaData_(other.userMetaData_), f1_(other.f1_) {}

class TransferProgress {
public:
    TransferProgress(const TransferProgress&);
private:
    _MC<16> handler_;   // upstream Types.h Handler (std::function 16B)
    uint32_t userData_; // upstream UserData (void* 4B; was f1_)
};
// ADDRESS: FIRMWAREEXE 0x002ea358
// SYMBOL: _ZN12AlibabaCloud3OSS16TransferProgressC1ERKS1_
AlibabaCloud::OSS::TransferProgress::TransferProgress(const AlibabaCloud::OSS::TransferProgress &other) : handler_(other.handler_), userData_(other.userData_) {}

class Credentials {
public:
    Credentials(const Credentials&);
private:
    _MC<4> accessKeyId_;     // upstream auth/Credentials.h
    _MC<4> accessKeySecret_; // upstream
    _MC<4> sessionToken_;    // upstream
};
// ADDRESS: FIRMWAREEXE 0x002f472c
// SYMBOL: _ZN12AlibabaCloud3OSS11CredentialsC1ERKS1_
AlibabaCloud::OSS::Credentials::Credentials(const AlibabaCloud::OSS::Credentials &other) : accessKeyId_(other.accessKeyId_), accessKeySecret_(other.accessKeySecret_), sessionToken_(other.sessionToken_) {}

class Url {
public:
    Url(const Url&);
private:
    _MC<4> scheme_;   // upstream http/Url.h private order
    _MC<4> userName_;
    _MC<4> password_;
    _MC<4> host_;
    _MC<4> path_;
    uint32_t port_;   // +0x14 (was f5_)
    _MC<4> query_;
    _MC<4> fragment_;
};
// ADDRESS: FIRMWAREEXE 0x002f8798
// SYMBOL: _ZN12AlibabaCloud3OSS3UrlC1ERKS1_
AlibabaCloud::OSS::Url::Url(const AlibabaCloud::OSS::Url &other) : scheme_(other.scheme_), userName_(other.userName_), password_(other.password_), host_(other.host_), path_(other.path_), port_(other.port_), query_(other.query_), fragment_(other.fragment_) {}

class CORSRule {
public:
    CORSRule(const CORSRule&);
private:
    _MC<8> allowedOrigins_; // upstream CORSAllowedList (std::list 8B)
    _MC<8> allowedMethods_;
    _MC<8> allowedHeaders_;
    _MC<8> exposeHeaders_;
    uint32_t maxAgeSeconds_; // upstream int (was f4_)
};
// ADDRESS: FIRMWAREEXE 0x00305ec0
// SYMBOL: _ZN12AlibabaCloud3OSS8CORSRuleC1ERKS1_
AlibabaCloud::OSS::CORSRule::CORSRule(const AlibabaCloud::OSS::CORSRule &other) : allowedOrigins_(other.allowedOrigins_), allowedMethods_(other.allowedMethods_), allowedHeaders_(other.allowedHeaders_), exposeHeaders_(other.exposeHeaders_), maxAgeSeconds_(other.maxAgeSeconds_) {}

class ObjectIdentifier {
public:
    ObjectIdentifier(const ObjectIdentifier&);
private:
    _MC<4> f0_;
    _MC<4> f1_;
};
// ADDRESS: FIRMWAREEXE 0x00309b90
// SYMBOL: _ZN12AlibabaCloud3OSS16ObjectIdentifierC1ERKS1_
AlibabaCloud::OSS::ObjectIdentifier::ObjectIdentifier(const AlibabaCloud::OSS::ObjectIdentifier &other) : f0_(other.f0_), f1_(other.f1_) {}

class OssError {
public:
    OssError(const OssError&);
private:
    _MC<4> code_;      // upstream OssError.h private order
    _MC<4> message_;
    _MC<4> requestId_;
    _MC<4> host_;
};
// ADDRESS: FIRMWAREEXE 0x00315b50
// SYMBOL: _ZN12AlibabaCloud3OSS8OssErrorC1ERKS1_
AlibabaCloud::OSS::OssError::OssError(const AlibabaCloud::OSS::OssError &other) : code_(other.code_), message_(other.message_), requestId_(other.requestId_), host_(other.host_) {}

class Owner {
public:
    Owner(const Owner&);
private:
    _MC<4> id_;          // upstream model/Owner.h
    _MC<4> displayName_; // upstream
};
// ADDRESS: FIRMWAREEXE 0x00315e5c
// SYMBOL: _ZN12AlibabaCloud3OSS5OwnerC1ERKS1_
AlibabaCloud::OSS::Owner::Owner(const AlibabaCloud::OSS::Owner &other) : id_(other.id_), displayName_(other.displayName_) {}

class Bucket {
public:
    Bucket(const Bucket&);
private:
    _MC<4> location_;         // upstream model/Bucket.h private order
    _MC<4> name_;
    _MC<4> creationDate_;
    _MC<4> intranetEndpoint_;
    _MC<4> extranetEndpoint_;
    uint32_t storageClass_;   // upstream enum StorageClass (was f5_, +0x14)
    _MC<4> owner_;            // upstream Owner (was f6_)
};
// ADDRESS: FIRMWAREEXE 0x00317448
// SYMBOL: _ZN12AlibabaCloud3OSS6BucketC1ERKS1_
AlibabaCloud::OSS::Bucket::Bucket(const AlibabaCloud::OSS::Bucket &other) : location_(other.location_), name_(other.name_), creationDate_(other.creationDate_), intranetEndpoint_(other.intranetEndpoint_), extranetEndpoint_(other.extranetEndpoint_), storageClass_(other.storageClass_), owner_(other.owner_) {}

class Tagging {
public:
    Tagging(Tagging&&);
private:
    _MM<4> tagSet_; // upstream model/Tagging.h (vector)
};
// ADDRESS: FIRMWAREEXE 0x003183d0
// SYMBOL: _ZN12AlibabaCloud3OSS7TaggingC1EOS1_
AlibabaCloud::OSS::Tagging::Tagging(AlibabaCloud::OSS::Tagging &&other) : tagSet_(static_cast<_MM<4>&&>(other.tagSet_)) {}

class InventoryFilter {
public:
    InventoryFilter(InventoryFilter&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x00318818
// SYMBOL: _ZN12AlibabaCloud3OSS15InventoryFilterC1EOS1_
AlibabaCloud::OSS::InventoryFilter::InventoryFilter(AlibabaCloud::OSS::InventoryFilter &&other) : f0_(static_cast<_MM<4>&&>(other.f0_)) {}

class InventorySSEKMS {
public:
    InventorySSEKMS(InventorySSEKMS&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x00318838
// SYMBOL: _ZN12AlibabaCloud3OSS15InventorySSEKMSC1EOS1_
AlibabaCloud::OSS::InventorySSEKMS::InventorySSEKMS(AlibabaCloud::OSS::InventorySSEKMS &&other) : f0_(static_cast<_MM<4>&&>(other.f0_)) {}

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
AlibabaCloud::OSS::InventoryOSSBucketDestination::InventoryOSSBucketDestination(AlibabaCloud::OSS::InventoryOSSBucketDestination &&other) : f0_(other.f0_), f1_(static_cast<_MM<4>&&>(other.f1_)), f2_(static_cast<_MM<4>&&>(other.f2_)), f3_(static_cast<_MM<4>&&>(other.f3_)), f4_(static_cast<_MM<4>&&>(other.f4_)), f5_(static_cast<_MM<4>&&>(other.f5_)) {}

class InventoryDestination {
public:
    InventoryDestination(InventoryDestination&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x00318900
// SYMBOL: _ZN12AlibabaCloud3OSS20InventoryDestinationC1EOS1_
AlibabaCloud::OSS::InventoryDestination::InventoryDestination(AlibabaCloud::OSS::InventoryDestination &&other) : f0_(static_cast<_MM<4>&&>(other.f0_)) {}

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
AlibabaCloud::OSS::Error::Error(const AlibabaCloud::OSS::Error &other) : f0_(other.f0_), f1_(other.f1_), f2_(other.f2_), f3_(other.f3_) {}

class Tag {
public:
    Tag(const Tag&);
private:
    _MC<4> key_;   // upstream model/Tagging.h
    _MC<4> value_; // upstream
};
// ADDRESS: FIRMWAREEXE 0x0035bd40
// SYMBOL: _ZN12AlibabaCloud3OSS3TagC1ERKS1_
AlibabaCloud::OSS::Tag::Tag(const AlibabaCloud::OSS::Tag &other) : key_(other.key_), value_(other.value_) {}

class LifeCycleExpiration {
public:
    LifeCycleExpiration(const LifeCycleExpiration&);
private:
    uint32_t f0_;
    _MC<4> f1_;
};
// ADDRESS: FIRMWAREEXE 0x0035be68
// SYMBOL: _ZN12AlibabaCloud3OSS19LifeCycleExpirationC1ERKS1_
AlibabaCloud::OSS::LifeCycleExpiration::LifeCycleExpiration(const AlibabaCloud::OSS::LifeCycleExpiration &other) : f0_(other.f0_), f1_(other.f1_) {}

class LifeCycleTransition {
public:
    LifeCycleTransition(const LifeCycleTransition&);
private:
    _MC<8> f0_;
    uint32_t f1_;
};
// ADDRESS: FIRMWAREEXE 0x0035be94
// SYMBOL: _ZN12AlibabaCloud3OSS19LifeCycleTransitionC1ERKS1_
AlibabaCloud::OSS::LifeCycleTransition::LifeCycleTransition(const AlibabaCloud::OSS::LifeCycleTransition &other) : f0_(other.f0_), f1_(other.f1_) {}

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
AlibabaCloud::OSS::DeletedObject::DeletedObject(const AlibabaCloud::OSS::DeletedObject &other) : f0_(other.f0_), f1_(other.f1_), f2_(other.f2_), f3_(other.f3_) {}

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
AlibabaCloud::OSS::MultipartUpload::MultipartUpload(const AlibabaCloud::OSS::MultipartUpload &other) : f0_(other.f0_), f1_(other.f1_), f2_(other.f2_) {}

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
AlibabaCloud::OSS::LiveChannelInfo::LiveChannelInfo(const AlibabaCloud::OSS::LiveChannelInfo &other) : f0_(other.f0_), f1_(other.f1_), f2_(other.f2_), f3_(other.f3_), f4_(other.f4_), f5_(other.f5_) {}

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
AlibabaCloud::OSS::LiveRecord::LiveRecord(const AlibabaCloud::OSS::LiveRecord &other) : f0_(other.f0_), f1_(other.f1_), f2_(other.f2_) {}

} // namespace OSS
} // namespace AlibabaCloud
