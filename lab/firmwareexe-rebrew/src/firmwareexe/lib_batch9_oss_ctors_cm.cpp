// Consolidation re-verified 2026-12-14 (rebrew per-file --no-promote =
// pass, 22/22 RELOC): already one cohesive -O0 -std=gnu++11
// -fno-exceptions copy/move-ctor TU, bodies in strict VA order
// (0x002d7df4..0x003711f8, one ctor per class, no VA moved, no
// duplicate VA). Symtab contiguity is per-class (each ctor sits with
// its class's other members in firmwareExe), so no wider merge is
// safe here: -fPIC/-fno-pic siblings stay separate (flag boundary
// below) and class-owned splits would need rebrew rehome per VA.
// TU layout: library (AlibabaCloud OSS) copy/move ctors -O0
// -std=gnu++11 -fno-exceptions (per rebrew-functions.toml verification
// cflags for this TU) -ffunction-sections batch TU; VA-sorted blocks
// by owning class (ObjectMetaData @0x002d7df4, TransferProgress
// @0x002ea358, Credentials @0x002f472c, Url @0x002f8798, CORSRule
// @0x00305ec0, ObjectIdentifier @0x00309b90, OssError @0x00315b50,
// Owner @0x00315e5c, Bucket @0x00317448, Tagging @0x003183d0,
// InventoryFilter @0x00318818, InventorySSEKMS @0x00318838,
// InventoryOSSBucketDestination @0x0031888c, InventoryDestination
// @0x00318900, Error @0x00351084, Tag @0x0035bd40,
// LifeCycleExpiration @0x0035be68, LifeCycleTransition @0x0035be94,
// DeletedObject @0x00365338, MultipartUpload @0x0036b868,
// LiveChannelInfo @0x0036fb4c, LiveRecord @0x003711f8). Siblings with
// different flag sets live in lib_batch9_oss_ctors_cm_pic.cpp and
// lib_batch9_oss_ctors_def.cpp -- do not merge across -fPIC/-fno-pic
// boundaries.
// Library-attribution audit 2026-12-14 (re-verified 2026-12-14):
// all 22 bodies here are LIBRARY (AlibabaCloud OSS,
// aliyun-oss-cpp-sdk (master), all RELOC in
// rebrew-functions.toml, file-bound to this TU); zero are tagged
// FUNCTION and no VA here collides with a first-party TU.
// Dry-run toolchain match-lib (re-verified 2026-12-14, rebrew
// 6.154.0): libstdc++.a (<toolchain>/arm-linux-gnueabi/lib/
// libstdc++.a) 5 matches/170B (0x00033054, 0x00033184,
// 0x00042fec, 0x0005dbd0, 0x001f3370) already recorded as
// LIBRARY; libgcc.a 0; libc_nonshared.a is under
// <toolchain>/arm-linux-gnueabi/libc/usr/lib/libc_nonshared.a
// (not .../lib/) and matches 5 eglibc CRT rows/96B with no
// toml row yet: __libc_csu_init 0x003975d0/64B RELOC,
// __libc_csu_fini 0x00397610/2B EXACT, __stat 0x00397614/10B
// RELOC, __fstat 0x00397620/10B RELOC, stat64 0x0039762c/10B
// RELOC. Those rows are pending toml-owner --apply
// (`rebrew match-lib --archive <toolchain>/arm-linux-gnueabi/
// libc/usr/lib/libc_nonshared.a --note 'eglibc 2.19' --apply`
// from lab/firmwareexe-rebrew/ with
// REBREW_TOOLCHAIN_OVERLAY_DIR=$PWD/toolchains); the toml is
// outside this lane's writable scope, so record, do not
// hand-write rows here. None touches a VA in this TU.
// Source-dir dry-runs add nothing new (zlib 29 matched/0 new
// -O3, libqrencode 32/0 -O2, librtmp 56/0 -O2, paho-mqtt-c
// 156/0 -O3 -fPIC -- every VA already recorded as LIBRARY;
// paho-mqtt-cpp and aliyun source-dir need their C/include
// paths, bare --flag-grid dry-runs match 0 -- do not --apply
// those bare runs).
// Class-owned sectioning (2026-12-14, refreshed 2026-12-15): one
// ctor per OSS class, each decl grouped with its anchored body
// under a == <Class> @<VA> == banner, VA-sorted
// 0x002d7df4..0x003711f8. Upstream OSS TUs interleave these ctors
// with siblings in .symtab (no single original .cpp owns a
// contiguous span), so a class-owned split = one file per ctor
// (22 TUs, net +21, worse). Banner sectioning is the safe
// consolidation here. Flag boundary (verified 2026-12-15,
// rebrew-functions.toml): every VA here records the identical
// -O0 -std=gnu++11 -fno-exceptions set (22/22); the -fPIC
// (lib_batch9_oss_ctors_cm_pic.cpp) and default (-O2) siblings
// must NOT merge across it.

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
// header, whose _VBaseC/_VBaseM polymorphic-base shims are live
// there for Result/Request classes with stock _ZTV* vtables; no
// class in this TU has a stock _ZTV* -- all are non-polymorphic
// value types -- so no _VBase* shim is spelled here).
// Member names below are those in the pinned upstream headers
// (third_party/aliyun-oss-cpp-sdk/sdk/include/alibabacloud/oss/...):
// ObjectMetaData (model/ObjectMetaData.h: userMetaData_/metaData_,
// both MetaData=map 24B), TransferProgress (Types.h:202 Handler
// std::function 16B, UserData void*), Credentials (auth/
// Credentials.h), Url (http/Url.h: scheme_/userName_/password_/
// host_/path_/port_/query_/fragment_, port_ at +0x14), CORSRule
// (model/CORSRule.h: allowedOrigins_/Methods_/Headers_/
// exposeHeaders_ std::list 8B, maxAgeSeconds_ int), OssError
// (OssError.h: code_/message_/requestId_/host_), Owner
// (model/Owner.h: id_/displayName_), Bucket (model/Bucket.h:
// location_/name_/creationDate_/intranetEndpoint_/
// extranetEndpoint_/storageClass_/owner_), Tag/Tagging
// (model/Tagging.h: key_/value_/tagSet_);
// InventoryConfiguration.h (InventoryFilter prefix_, InventorySSEKMS
// keyId_, InventoryOSSBucketDestination format_/accountId_/roleArn_/
// bucket_/prefix_/encryption_, InventoryDestination
// InventoryOSSBucketDestination_), LifecycleRule.h
// (LifeCycleExpiration days_/createdBeforeDate_, LifeCycleTransition
// expiration_/storageClass_), DeleteObjectVersionsResult.h
// (DeletedObject key_/versionId_/deleteMarkerVersionId_/deleteMarker_),
// ListMultipartUploadsResult.h (MultipartUpload public Key/UploadId/
// Initiated), ListLiveChannelResult.h (LiveChannelInfo public
// name/description/status/lastModified/publishUrl/playUrl),
// GetLiveChannelHistoryResult.h (LiveRecord public
// startTime/endTime/remoteAddr);
// DeleteObjectVersionsRequest.h (ObjectIdentifier key_/versionId_);
// DeleteObjectVersionsResult.h (DeletedObject bool deleteMarker_
// +0x0c, ldrb/strb @0x365372/@0x365376; ctor siblings
// lib_batch9_oss_ctors_def.cpp/lib_batch9_oss_dtors.cpp spell bool);
// client/Error.h (Error status_/code_/message_/headers_). Classes with no header in this SDK
// snapshot keep offset-indexed names; never guess.
// Renames are name-only (same _MC/_MM sizes/types), so codegen is
// unchanged; verify with rebrew test after any edit.
// Size corrections (2026-12-14, stock disasm vs pinned headers):
// trailing/sole stub members below now carry upstream sizes --
// MetaData=map 24B (ObjectMetaData copy @0x2d7df4 second call +24),
// vector 12B (Tagging move @0x3183d0 -> vector<Tag> move ctor),
// LifeCycleExpiration 8B (uint32+string; Transition copy @0x35be94
// reads storageClass at +8), InventoryEncryption 12B
// (InventoryOSSBucketDestination move @0x31888c +20 call to
// InventoryEncryption move @0x318858: SSEOSS byte@+1, SSEKMS string
// @+4, bool@+8). Resizing a last/sole member shifts no earlier
// offset; ctor codegen (one call per member) is unchanged.
// Upstream enum spellings (pinned SDK Types.h: StorageClass plain
// enum, InventoryFormat enum class; both 4B on ARM32, trivially
// copyable) for the scalar words below. Type-fidelity only: copy
// init-lists still emit the same 4B word copies, verified per-file.
enum StorageClass { Standard, IA, Archive, ColdArchive };
enum class InventoryFormat { NotSet, CSV };
template<size_t N> struct _MC { uint8_t d_[N]; _MC(); _MC(const _MC&); };
template<size_t N> struct _MM { uint8_t d_[N]; _MM(); _MM(const _MM&); _MM(_MM&&); };

// == ObjectMetaData @0x002d7df4 ==
class ObjectMetaData {
public:
    ObjectMetaData(const ObjectMetaData&);
private:
    _MC<24> userMetaData_; // MetaData (upstream map 24B)
    _MC<24> metaData_;     // upstream metaData_ (MetaData map 24B).
                           // Stock copy @0x2d7df4: 2nd map call at +24
                           // (objdump 0x2d7e0c), so both are 24B.
};
// ADDRESS: FIRMWAREEXE 0x002d7df4
// SYMBOL: _ZN12AlibabaCloud3OSS14ObjectMetaDataC1ERKS1_
AlibabaCloud::OSS::ObjectMetaData::ObjectMetaData(const AlibabaCloud::OSS::ObjectMetaData &other) : userMetaData_(other.userMetaData_), metaData_(other.metaData_) {}

// == TransferProgress @0x002ea358 ==
class TransferProgress {
public:
    TransferProgress(const TransferProgress&);
    _MC<16> Handler;   // upstream Types.h:202 Handler (std::function 16B, public)
    void *UserData; // upstream Types.h UserData (void* 4B, public; was f1_)
};
// ADDRESS: FIRMWAREEXE 0x002ea358
// SYMBOL: _ZN12AlibabaCloud3OSS16TransferProgressC1ERKS1_
AlibabaCloud::OSS::TransferProgress::TransferProgress(const AlibabaCloud::OSS::TransferProgress &other) : Handler(other.Handler), UserData(other.UserData) {}

// == Credentials @0x002f472c ==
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

// == Url @0x002f8798 ==
class Url {
public:
    Url(const Url&);
private:
    _MC<4> scheme_;   // upstream http/Url.h private order
    _MC<4> userName_;
    _MC<4> password_;
    _MC<4> host_;
    _MC<4> path_;
    int port_;        // +0x14 upstream http/Url.h int port_ (was f5_)
    _MC<4> query_;
    _MC<4> fragment_;
};
// ADDRESS: FIRMWAREEXE 0x002f8798
// SYMBOL: _ZN12AlibabaCloud3OSS3UrlC1ERKS1_
AlibabaCloud::OSS::Url::Url(const AlibabaCloud::OSS::Url &other) : scheme_(other.scheme_), userName_(other.userName_), password_(other.password_), host_(other.host_), path_(other.path_), port_(other.port_), query_(other.query_), fragment_(other.fragment_) {}

// == CORSRule @0x00305ec0 ==
class CORSRule {
public:
    CORSRule(const CORSRule&);
private:
    _MC<8> allowedOrigins_; // upstream CORSAllowedList (std::list 8B)
    _MC<8> allowedMethods_;
    _MC<8> allowedHeaders_;
    _MC<8> exposeHeaders_;
    int maxAgeSeconds_; // upstream model/CORSRule.h int (was f4_)
};
// ADDRESS: FIRMWAREEXE 0x00305ec0
// SYMBOL: _ZN12AlibabaCloud3OSS8CORSRuleC1ERKS1_
AlibabaCloud::OSS::CORSRule::CORSRule(const AlibabaCloud::OSS::CORSRule &other) : allowedOrigins_(other.allowedOrigins_), allowedMethods_(other.allowedMethods_), allowedHeaders_(other.allowedHeaders_), exposeHeaders_(other.exposeHeaders_), maxAgeSeconds_(other.maxAgeSeconds_) {}

// == ObjectIdentifier @0x00309b90 ==
class ObjectIdentifier {
public:
    ObjectIdentifier(const ObjectIdentifier&);
private:
    _MC<4> key_;       // upstream model/DeleteObjectVersionsRequest.h
    _MC<4> versionId_; // upstream
};
// ADDRESS: FIRMWAREEXE 0x00309b90
// SYMBOL: _ZN12AlibabaCloud3OSS16ObjectIdentifierC1ERKS1_
AlibabaCloud::OSS::ObjectIdentifier::ObjectIdentifier(const AlibabaCloud::OSS::ObjectIdentifier &other) : key_(other.key_), versionId_(other.versionId_) {}

// == OssError @0x00315b50 ==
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

// == Owner @0x00315e5c ==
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

// == Bucket @0x00317448 ==
class Bucket {
public:
    Bucket(const Bucket&);
private:
    _MC<4> location_;         // upstream model/Bucket.h private order
    _MC<4> name_;
    _MC<4> creationDate_;
    _MC<4> intranetEndpoint_;
    _MC<4> extranetEndpoint_;
    StorageClass storageClass_; // upstream Types.h StorageClass (+0x14, was f5_)
    // Upstream model/Owner.h: Owner{id_,displayName_} = 2 strings (8B
    // in this TU's 4B-string stub layout; stock copy ctor @0x317448
    // calls Owner C1 @0x315e5c at +0x18, not a 4B map copy).
    Owner owner_;             // upstream Owner (was f6_)
};
// ADDRESS: FIRMWAREEXE 0x00317448
// SYMBOL: _ZN12AlibabaCloud3OSS6BucketC1ERKS1_
AlibabaCloud::OSS::Bucket::Bucket(const AlibabaCloud::OSS::Bucket &other) : location_(other.location_), name_(other.name_), creationDate_(other.creationDate_), intranetEndpoint_(other.intranetEndpoint_), extranetEndpoint_(other.extranetEndpoint_), storageClass_(other.storageClass_), owner_(other.owner_) {}

// == Tagging @0x003183d0 ==
class Tagging {
public:
    Tagging(Tagging&&);
private:
    _MM<12> tagSet_; // upstream model/Tagging.h TagSet=vector<Tag> (12B); sole member, move @0x3183d0 calls vector<Tag> move ctor
};
// ADDRESS: FIRMWAREEXE 0x003183d0
// SYMBOL: _ZN12AlibabaCloud3OSS7TaggingC1EOS1_
AlibabaCloud::OSS::Tagging::Tagging(AlibabaCloud::OSS::Tagging &&other) : tagSet_(static_cast<_MM<12>&&>(other.tagSet_)) {}

// == InventoryFilter @0x00318818 ==
class InventoryFilter {
public:
    InventoryFilter(InventoryFilter&&);
private:
    _MM<4> prefix_; // upstream model/InventoryConfiguration.h
};
// ADDRESS: FIRMWAREEXE 0x00318818
// SYMBOL: _ZN12AlibabaCloud3OSS15InventoryFilterC1EOS1_
AlibabaCloud::OSS::InventoryFilter::InventoryFilter(AlibabaCloud::OSS::InventoryFilter &&other) : prefix_(static_cast<_MM<4>&&>(other.prefix_)) {}

// == InventorySSEKMS @0x00318838 ==
class InventorySSEKMS {
public:
    InventorySSEKMS(InventorySSEKMS&&);
private:
    _MM<4> keyId_; // upstream model/InventoryConfiguration.h
};
// ADDRESS: FIRMWAREEXE 0x00318838
// SYMBOL: _ZN12AlibabaCloud3OSS15InventorySSEKMSC1EOS1_
AlibabaCloud::OSS::InventorySSEKMS::InventorySSEKMS(AlibabaCloud::OSS::InventorySSEKMS &&other) : keyId_(static_cast<_MM<4>&&>(other.keyId_)) {}

// == InventoryOSSBucketDestination @0x0031888c ==
class InventoryOSSBucketDestination {
public:
    InventoryOSSBucketDestination(InventoryOSSBucketDestination&&);
private:
    InventoryFormat format_; // upstream Types.h enum class InventoryFormat (+0x00)
    _MM<4> accountId_;       // upstream
    _MM<4> roleArn_;         // upstream
    _MM<4> bucket_;          // upstream
    _MM<4> prefix_;          // upstream
    _MM<12> encryption_;     // upstream InventoryEncryption 12B (SSEOSS+bool, SSEKMS string, bool; move @0x318858); last member
};
// ADDRESS: FIRMWAREEXE 0x0031888c
// SYMBOL: _ZN12AlibabaCloud3OSS29InventoryOSSBucketDestinationC1EOS1_
AlibabaCloud::OSS::InventoryOSSBucketDestination::InventoryOSSBucketDestination(AlibabaCloud::OSS::InventoryOSSBucketDestination &&other) : format_(other.format_), accountId_(static_cast<_MM<4>&&>(other.accountId_)), roleArn_(static_cast<_MM<4>&&>(other.roleArn_)), bucket_(static_cast<_MM<4>&&>(other.bucket_)), prefix_(static_cast<_MM<4>&&>(other.prefix_)), encryption_(static_cast<_MM<12>&&>(other.encryption_)) {}

// == InventoryDestination @0x00318900 ==
class InventoryDestination {
public:
    InventoryDestination(InventoryDestination&&);
private:
    _MM<32> InventoryOSSBucketDestination_; // upstream InventoryOSSBucketDestination = format(4)+4*string(16)+encryption(12)=32B, sole member; move @0x318900 calls its move ctor at +0
};
// ADDRESS: FIRMWAREEXE 0x00318900
// SYMBOL: _ZN12AlibabaCloud3OSS20InventoryDestinationC1EOS1_
AlibabaCloud::OSS::InventoryDestination::InventoryDestination(AlibabaCloud::OSS::InventoryDestination &&other) : InventoryOSSBucketDestination_(static_cast<_MM<32>&&>(other.InventoryOSSBucketDestination_)) {}

// == Error @0x00351084 ==
class Error {
public:
    Error(const Error&);
private:
    long status_;     // upstream client/Error.h long status_ (4B LP32)
    _MC<4> code_;     // upstream
    _MC<4> message_;  // upstream
    _MC<24> headers_; // upstream HeaderCollection=map 24B (Error copy @0x351084 calls map ctor at +12); last member
};
// ADDRESS: FIRMWAREEXE 0x00351084
// SYMBOL: _ZN12AlibabaCloud3OSS5ErrorC1ERKS1_
AlibabaCloud::OSS::Error::Error(const AlibabaCloud::OSS::Error &other) : status_(other.status_), code_(other.code_), message_(other.message_), headers_(other.headers_) {}

// == Tag @0x0035bd40 ==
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

// == LifeCycleExpiration @0x0035be68 ==
class LifeCycleExpiration {
public:
    LifeCycleExpiration(const LifeCycleExpiration&);
private:
    uint32_t days_;              // upstream model/LifecycleRule.h
    _MC<4> createdBeforeDate_;   // upstream
};
// ADDRESS: FIRMWAREEXE 0x0035be68
// SYMBOL: _ZN12AlibabaCloud3OSS19LifeCycleExpirationC1ERKS1_
AlibabaCloud::OSS::LifeCycleExpiration::LifeCycleExpiration(const AlibabaCloud::OSS::LifeCycleExpiration &other) : days_(other.days_), createdBeforeDate_(other.createdBeforeDate_) {}

// == LifeCycleTransition @0x0035be94 ==
class LifeCycleTransition {
public:
    LifeCycleTransition(const LifeCycleTransition&);
private:
    _MC<8> expiration_;     // upstream LifeCycleExpiration = uint32 days_ + string createdBeforeDate_ (8B); copy @0x35be94 calls its copy ctor, storageClass at +8
    StorageClass storageClass_; // upstream Types.h StorageClass (+0x08)
};
// ADDRESS: FIRMWAREEXE 0x0035be94
// SYMBOL: _ZN12AlibabaCloud3OSS19LifeCycleTransitionC1ERKS1_
AlibabaCloud::OSS::LifeCycleTransition::LifeCycleTransition(const AlibabaCloud::OSS::LifeCycleTransition &other) : expiration_(other.expiration_), storageClass_(other.storageClass_) {}

// == DeletedObject @0x00365338 ==
class DeletedObject {
public:
    DeletedObject(const DeletedObject&);
private:
    _MC<4> key_;                    // upstream model/DeleteObjectVersionsResult.h
    _MC<4> versionId_;              // upstream
    _MC<4> deleteMarkerVersionId_;  // upstream
    bool deleteMarker_;             // upstream bool +0x0c (copy @0x365338 ldrb/strb [r3,#0xc] @0x365372/@0x365376; ctors_def/dtors siblings spell bool)
};
// ADDRESS: FIRMWAREEXE 0x00365338
// SYMBOL: _ZN12AlibabaCloud3OSS13DeletedObjectC1ERKS1_
AlibabaCloud::OSS::DeletedObject::DeletedObject(const AlibabaCloud::OSS::DeletedObject &other) : key_(other.key_), versionId_(other.versionId_), deleteMarkerVersionId_(other.deleteMarkerVersionId_), deleteMarker_(other.deleteMarker_) {}

// == MultipartUpload @0x0036b868 ==
class MultipartUpload {
public:
    MultipartUpload(const MultipartUpload&);
    _MC<4> Key;       // upstream model/ListMultipartUploadsResult.h (public)
    _MC<4> UploadId;  // upstream
    _MC<4> Initiated; // upstream
};
// ADDRESS: FIRMWAREEXE 0x0036b868
// SYMBOL: _ZN12AlibabaCloud3OSS15MultipartUploadC1ERKS1_
AlibabaCloud::OSS::MultipartUpload::MultipartUpload(const AlibabaCloud::OSS::MultipartUpload &other) : Key(other.Key), UploadId(other.UploadId), Initiated(other.Initiated) {}

// == LiveChannelInfo @0x0036fb4c ==
class LiveChannelInfo {
public:
    LiveChannelInfo(const LiveChannelInfo&);
    _MC<4> name;        // upstream model/ListLiveChannelResult.h (public)
    _MC<4> description; // upstream
    _MC<4> status;      // upstream
    _MC<4> lastModified; // upstream
    _MC<4> publishUrl;  // upstream
    _MC<4> playUrl;     // upstream
};
// ADDRESS: FIRMWAREEXE 0x0036fb4c
// SYMBOL: _ZN12AlibabaCloud3OSS15LiveChannelInfoC1ERKS1_
AlibabaCloud::OSS::LiveChannelInfo::LiveChannelInfo(const AlibabaCloud::OSS::LiveChannelInfo &other) : name(other.name), description(other.description), status(other.status), lastModified(other.lastModified), publishUrl(other.publishUrl), playUrl(other.playUrl) {}

// == LiveRecord @0x003711f8 ==
class LiveRecord {
public:
    LiveRecord(const LiveRecord&);
    _MC<4> startTime;  // upstream model/GetLiveChannelHistoryResult.h (public)
    _MC<4> endTime;    // upstream
    _MC<4> remoteAddr; // upstream
};
// ADDRESS: FIRMWAREEXE 0x003711f8
// SYMBOL: _ZN12AlibabaCloud3OSS10LiveRecordC1ERKS1_
AlibabaCloud::OSS::LiveRecord::LiveRecord(const AlibabaCloud::OSS::LiveRecord &other) : startTime(other.startTime), endTime(other.endTime), remoteAddr(other.remoteAddr) {}

} // namespace OSS
} // namespace AlibabaCloud
