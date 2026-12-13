// TU layout: AlibabaCloud::OSS request/value methods, -O0 -fno-exceptions
// (rebrew-functions.toml LIBRARY rows). VAs span 0x002dc31c..0x003604a8
// across many small OSS classes; each class's other methods live in the
// other lib_batch9_oss_* TUs by VA cluster - do not merge across -O0/-O2.
// Class bodies here are deliberately partial (one/two methods per
// class): sibling ctors/dtors/accessors stay in oss_sdk.cpp and
// lib_batch7/8/9_oss_{sdk,dtors,ctors_*} with the layouts cited per
// class below. Consolidating a class into one TU needs a rebrew
// rebind reconciling those per-TU layouts, not a plain file move.
// Definitions below are VA-ordered (.symtab contiguity); the
// 0x002dc31c..0x002dd6fc cluster is the original OssRequest.cc TU
// (per _GLOBAL__sub_I_OssRequest.cc) and the later VAs are
// VA-sorted lookup buckets, not merged across -O0/-O2 rows.

#include <cstdint>
#include <string>
#include <vector>
#include <list>
#include <functional>
#include <map>
#include <memory>
#include <iostream>

// arm32 (Linaro 4.9.4, pre-dual-ABI) member sizes used below:
// std::string 4B, std::vector 12B, std::list 8B, std::map 24B
// (8B tree header + 4B-node-count tail, as laid out in
// oss_sdk.cpp HeaderCollection / lib_batch9_oss_dtors.cpp MapCI).
// Offsets are cross-checked against the sibling TUs noted per
// class; pads remain only where no accessor in any TU evidences
// the member (never guess a name/offset without evidence).

namespace AlibabaCloud {
namespace OSS {

// lib_batch8_oss_sdk.cpp: enum RequestPayer { RequestPayer_Default = 0 };
// DeleteObjectVersionsRequest::setRequestPayer stores it at +0x4c,
// DeleteObjectsRequest at +0x48 (both byte-matched there).
// Requester=2 per upstream Types.h enum class RequestPayer
// (NotSet=0, BucketOwner=1, Requester=2); OssObjectRequest::
// specialHeaders compares against it (OssRequest.cc).
enum RequestPayer { RequestPayer_Default = 0, RequestPayer_Requester = 2 };
// Same TU evidences these *_Default enums for the scoped slots below.
enum InventoryFormat { InventoryFormat_Default = 0 };
enum InventoryFrequency { InventoryFrequency_Default = 0 };
enum InventoryIncludedObjectVersions { InventoryIncludedObjectVersions_Default = 0 };
enum RuleStatus { RuleStatus_Default = 0 };
enum StorageClass { StorageClass_Default = 0 };

class ObjectIdentifier {
public:
    ObjectIdentifier &operator=(const ObjectIdentifier &other);
};

// lib_batch9_oss_dtors.cpp: four std::list<std::string> members;
// lib_batch9_oss_ctors_cm.cpp adds uint32 f4_ (36B-tail):
// m_maxAgeSeconds (lib_batch7_oss_sdk.cpp setMaxAgeSeconds).
class CORSRule {
public:
    CORSRule &operator=(const CORSRule &other);
private:
    std::list<std::string> m_allowedHeaders;
    std::list<std::string> m_allowedMethods;
    std::list<std::string> m_allowedOrigins;
    std::list<std::string> m_exposeHeaders;
    uint32_t m_maxAgeSeconds;
};

// lib_batch7_oss_sdk.cpp: std::string m_prefix at +0x00.
class InventoryFilter {
public:
    InventoryFilter &operator=(const InventoryFilter &other);
private:
    std::string m_prefix;
};

// lib_batch9_oss_ctors_cm.cpp/def.cpp: single 4B member (f0_,
// _MM<4>) - one string-sized slot, no map evidence in any TU.
class InventoryDestination {
public:
    InventoryDestination &operator=(const InventoryDestination &other);
private:
    uint8_t m_destination[4];
};

// lib_batch7_oss_sdk.cpp InventorySSEKMS: std::string m_keyId at
// +0x00; InventoryEncryption wraps it (no accessor in any TU
// evidences further members, so the wrapper stays opaque).
class InventoryEncryption {
public:
    InventoryEncryption &operator=(const InventoryEncryption &other);
private:
    std::string m_keyId;
};

// lib_batch9_oss_dtors.cpp: uint32 days (+0x00), string (+0x04).
class LifeCycleExpiration {
public:
    LifeCycleExpiration &operator=(const LifeCycleExpiration &other);
private:
    uint32_t m_days;
    std::string m_createdBeforeDate;
};

// lib_batch7_oss_sdk.cpp: std::string m_key (+0x00), m_value (+0x04).
class Tag {
public:
    Tag &operator=(const Tag &other);
private:
    std::string m_key;
    std::string m_value;
};

// lib_batch9_oss_ctors_cm.cpp: _MC<16> f0_ (+0x00), uint32 f1_
// (+0x10) - 20B total; callback/map identity not evidenced here.
class TransferProgress {
public:
    TransferProgress &operator=(const TransferProgress &other);
private:
    // oss_sdk.cpp / lib_batch9_oss_dtors_pic.cpp: 20B pair - handler
    // std::function (16B ARM32) + void* UserData; ctor TU's _MC<16> +
    // uint32 is the same pair, so offsets/sizes are unchanged.
    std::function<void(size_t, int64_t, int64_t, void *)> m_handler; // +0x00 (16B)
    void *m_userData;                                                // +0x10
};

// lib_batch9_oss_ctors_cm.cpp: _MC<24> f0_ + _MC<4> f1_ = 28B.
// (dtors.cpp models this as two MapCI maps; the ctor TU's 24+4
// sizing is the byte-exact evidence, so storage stays opaque
// 28B here - only the +0 guest offset matters to this TU.)
// UserMetaData() body lives in another lib_batch9_oss TU; this TU
// only calls it on GeneratePresignedUrlRequest's metaData member.
class ObjectMetaData {
public:
    uint32_t UserMetaData();
private:
    uint8_t m_storage[28];
};

// Types.h (oss_sdk.cpp HeaderCollection): caseLess comparators
// modelled as empty structs (operator() defined in oss_sdk.cpp);
// only the map instantiations' mangling matters here.
struct caseInsensitiveLess {
    bool operator()(const std::string &lhs, const std::string &rhs) const;
};
struct caseSensitiveLess {
    bool operator()(const std::string &lhs, const std::string &rhs) const;
};
typedef std::map<std::string, std::string, caseInsensitiveLess> HeaderCollection;
typedef std::map<std::string, std::string, caseSensitiveLess> ParameterCollection;
// oss_sdk.cpp / lib_batch9_oss_dtors_pic.cpp: the HttpRequest +0x48
// and ServiceRequest +0x0c factory slots are this 16B std::function,
// not a std::string; typing it preserves every evidenced offset.
typedef std::function<std::shared_ptr<std::iostream>()> IOStreamFactory;

// lib_batch7_oss_sdk.cpp: pad0_[0x30], string m_bucket (+0x30),
// string m_key (+0x34). The string slots are protected (upstream
// OssRequest.h) so derived validate()/setter bodies below can
// reach key_/bucket_ at their evidenced offsets.
class ServiceRequest {
public:
    void setTransferProgress(const TransferProgress &v);
private:
    uint8_t pad0_[4];
    int m_flags;
    std::string m_path;
    IOStreamFactory m_responseStreamFactory; // +0x0c (16B -> +0x1c, dtors_pic.cpp)
    TransferProgress m_transferProgress;     // +0x1c (28)
};

class OssRequest {
public:
    const char *validateMessage(int code) const;
    HeaderCollection specialHeaders() const;
    ParameterCollection specialParameters() const;
    const std::string &bucket() const;
    const std::string &key() const;
protected:
    uint8_t pad0_[0x30];
    std::string m_bucket; // bucket_ in OssRequest.cc
    std::string m_key;    // key_ in OssRequest.cc; +0x34 evidences
                          // the 4-byte string slot (libstdc++ COW).
};

// Utils.h / FileSystemUtils.h (upstream OssRequest.cc calls):
// declared only; validate() bodies below call them, binding
// stays RELOC to their own TUs.
bool IsValidBucketName(const std::string &bucketName);
bool IsValidObjectKey(const std::string &objectKey);
bool IsValidChannelName(const std::string &channelName);
bool IsDirectoryExist(std::string folder);

// ModelError.h: ARG_ERROR_BASE = 100000 + 1000 (client/Error.h).
const int ARG_ERROR_BUCKET_NAME = 101001;
const int ARG_ERROR_OBJECT_NAME = 101002;
const int ARG_ERROR_CHECK_PART_SIZE_LOWER = 101029;
const int ARG_ERROR_CHECK_THREAD_NUM_LOWER = 101030;
const int ARG_ERROR_CHECK_POINT_DIR_NONEXIST = 101031;
const int ARG_ERROR_PATH_NOT_SUPPORT_WSTRING_TYPE = 101068;
const int ARG_ERROR_LIVECHANNEL_BAD_CHANNELNAME_PARAM = 101047;
const int32_t PartSizeLowerLimit = 100 * 1024; // Const.h

// ModelError.h: GetModelErrorMsg(int) returns a const char*
// (string literal / per-code message); OssRequest.cc
// validateMessage() forwards to it verbatim.
const char *GetModelErrorMsg(int code);

// lib_batch7_oss_sdk.cpp: std::string m_expiration (+0x00),
// pad0_[4] (+0x04), uint32 m_storageClass (+0x08); batch8
// setStorageClass confirms +0x08, and ctors_cm _MC<8>+uint32
// gives 12B total. Expiration() returns std::string& in batch7,
// so the member is the string itself, NOT a nested
// LifeCycleExpiration (8B would push storageClass to +12).
// setExpiration(const LifeCycleExpiration&) below assigns the
// whole 8B slot at +0x00 (stock body: *(this+0) = v), i.e. it
// overwrites m_expiration plus its pad - kept as the stock
// offset write below via the 8B overlay member.
class LifeCycleTransition {
public:
    void setExpiration(const LifeCycleExpiration &v);
private:
    LifeCycleExpiration m_expirationSlot; // +0x00 (8B, stock write target)
    StorageClass m_storageClass;          // +0x08 (lib_batch8_oss_sdk.cpp setStorageClass)
};

// lib_batch7_oss_sdk.cpp: pad0_[0x38], bool m_quiet (+0x38),
// pad1_[3] (+0x39), string m_encodingType (+0x3c),
// string m_objects (+0x40). addObject() pushes onto m_objects'
// backing vector at +0x40 (0x40 == 64).
// lib_batch8_oss_sdk.cpp: RequestPayer m_requestPayer at +0x4c,
// after the vector (12B: +0x40..+0x4b).
class DeleteObjectVersionsRequest {
public:
    void addObject(const ObjectIdentifier &v);
    void clearObjects();
private:
    uint8_t pad0_[0x38];
    bool m_quiet;
    uint8_t pad1_[0x3];
    std::string m_encodingType;
    std::vector<ObjectIdentifier> m_objects;
    RequestPayer m_requestPayer; // +0x4c (lib_batch8_oss_sdk.cpp setRequestPayer)
};

// lib_batch7_oss_sdk.cpp: pad0_[0x38], bool m_quiet (+0x38),
// pad1_[3] (+0x39), string m_encodingType (+0x3c),
// string m_keyList (+0x40). clearKeyList() clears the list at
// +0x40 (0x40 == 64).
class DeleteObjectsRequest {
public:
    void clearKeyList();
private:
    uint8_t pad0_[0x38];
    bool m_quiet;
    uint8_t pad1_[0x3];
    std::string m_encodingType;
    std::list<std::string> m_keyList;
    RequestPayer m_requestPayer; // +0x48 (lib_batch8_oss_sdk.cpp setRequestPayer)
};

// lib_batch7_oss_sdk.cpp: string m_bucket (+0x00), m_key (+0x04).
// lib_batch9_oss_dtors.cpp: pad0_[4] (+0x08), ObjectMetaData
// meta_ (+0x0c). UserMetaData() delegates to meta_ at +0x0c (12).
class GeneratePresignedUrlRequest {
public:
    uint32_t UserMetaData();
private:
    std::string m_bucket;
    std::string m_key;
    uint8_t pad0_[4];
    ObjectMetaData m_metaData;
};

// oss_sdk.cpp: HttpMessage (vptr +0x00, HeaderCollection
// headers_ +0x04, shared_ptr body_ +0x1c) then Http::Method
// method_ (+0x24), Url url_ (+0x28..+0x47), pad (+0x48..0x6b),
// hasCheckCrc64_ (+0x6c), crc64Result_ (+0x70),
// transferedBytes_ (+0x78). lib_batch7_oss_sdk.cpp additionally
// places string m_responseStreamFactory at +0x48 and string
// m_transferProgress at +0x58 (0x48+12+... = 88 == 0x58):
// setTransferProgress() assigns the object at +88.
class HttpRequest {
public:
    void setTransferProgress(const TransferProgress &v);
private:
    uint8_t pad0_[0x48];
    IOStreamFactory m_responseStreamFactory; // +0x48 (16B -> +0x58, oss_sdk.cpp)
    TransferProgress m_transferProgress;     // +0x58 (88)
};

// lib_batch7_oss_sdk.cpp: string m_id (+0x00), bool m_isEnabled
// (+0x04). lib_batch8_oss_sdk.cpp: pad0_[0x2c], enum m_schedule
// (+0x2c), enum m_includedObjectVersions (+0x30); its
// setIncludedObjectVersions takes the enum by const-ref
// (ERKNS0_31InventoryIncludedObjectVersionsE), so both slots are
// 4B enums. lib_batch9_oss_ctors_def.cpp places _M maps at
// +0x08/+0x20 in its 4B-stub form; the stock setFilter/
// setDestination bodies below assign the 4B InventoryFilter /
// InventoryDestination slots at +8/+12 (overlapping that map
// stub's head - the aliyun member is the filter/destination
// object there). Sequential members follow the +0x2c evidence;
// the bytes between +0x0c and +0x2c stay pad.
class InventoryConfiguration {
public:
    void setFilter(const InventoryFilter &v);
    void setDestination(const InventoryDestination &v);
private:
    std::string m_id;        // +0x00
    bool m_isEnabled;        // +0x04
    uint8_t pad0_[0x3];      // +0x05..+0x07
    InventoryFilter m_filter;             // +0x08
    InventoryDestination m_destination;   // +0x0c
    uint8_t pad1_[0x1c];     // +0x10..+0x2b
    InventoryFrequency m_schedule; // +0x2c (lib_batch8_oss_sdk.cpp setSchedule)
    InventoryIncludedObjectVersions m_includedObjectVersions; // +0x30
};

// oss_sdk.cpp InventoryOSSBucketDestination: enum m_format
// (+0x00), then lib_batch7_oss_sdk.cpp: pad0_[4] (+0x04),
// strings m_accountId/m_roleArn/m_bucket/m_prefix (+0x08..).
// lib_batch9_oss_ctors_def.cpp: string f1_..f4_ (+0x04..+0x13),
// map f5_ (+0x14). setEncryption() assigns at +20 (0x14).
class InventoryOSSBucketDestination {
public:
    void setEncryption(const InventoryEncryption &v);
private:
    InventoryFormat m_format; // +0x00 (oss_sdk.cpp / lib_batch8_oss_sdk.cpp setFormat)
    std::string m_accountId; // +0x04 (lib_batch7_oss_sdk.cpp)
    std::string m_roleArn;   // +0x08
    std::string m_bucket;    // +0x0c
    std::string m_prefix;    // +0x10
    InventoryEncryption m_encryption; // +0x14 (20)
};

// lib_batch9_oss_dtors.cpp: string m0_ (+0x00), m1_ (+0x04),
// pad0_[4] (+0x08), LifeCycleExpiration e0_ (+0x0c),
// vector<LifeCycleTransition> v0_ (+0x14 == 20),
// LifeCycleExpiration e1_ (+0x1c), vector<Tag> v1_ (+0x24...).
// Methods below push at +20/+40/+64; the dtor TU's e1_/v1_
// placement (e1_ 8B at +0x1c..+0x23, v1_ at +0x24) does not reach
// +40, so the pads between e0_/v0_ and v1_ absorb the gap that
// lib_batch7_oss_sdk.cpp's LifecycleRule (m_expiration + pad16,
// m_abortMultipartUpload + pad16) evidences. Sequential layout
// used here follows the methods' own offsets (+20/+40/+64) and
// lib_batch8_oss_sdk.cpp m_status at +0x08.
class LifecycleRule {
public:
    void addTransition(const LifeCycleTransition &v);
    void addTag(const Tag &v);
    void addNoncurrentVersionTransition(const LifeCycleTransition &v);
private:
    std::string m_id;        // +0x00
    std::string m_prefix;    // +0x04
    RuleStatus m_status;     // +0x08 (lib_batch8_oss_sdk.cpp setStatus)
    LifeCycleExpiration m_expiration; // +0x0c (8B)
    std::vector<LifeCycleTransition> m_transitions; // +0x14 (20)
    uint8_t pad0_[0x8];      // +0x20..+0x27 (abortMultipartUpload gap)
    std::vector<Tag> m_tags; // +0x28 (40)
    uint8_t pad1_[0xc];      // +0x34..+0x3f
    std::vector<LifeCycleTransition> m_noncurrentVersionTransitions; // +0x40 (64)
};

// lib_batch9_oss_dtors_pic.cpp: _VBase (vptr) + p0_[52] + _M m0_,
// i.e. list at +0x38 (56) in stock layout. addCORSRule() below
// pushes at +56, confirming the list offset; bytes +0x04..+0x37
// stay opaque pad (no accessor in any TU evidences a named slot
// there), and the 4B word at +0x34 is not claimed as RequestPayer
// without a setRequestPayer body for this class in any TU.
class SetBucketCorsRequest {
public:
    void addCORSRule(const CORSRule &v);
private:
    uint8_t pad0_[56];
    std::list<CORSRule> m_corsRules; // +56
};

// lib_batch9_oss_dtors.cpp: std::vector<Tag> tags_ at +0x00.
class Tagging {
public:
    void addTag(const Tag &v);
private:
    std::vector<Tag> m_tags;
};

// OssRequest subclasses with no extra members in any TU
// (lib_batch9_oss_dtors_pic.cpp: empty bodies) - the OssRequest
// base (pad0_[0x30] + bucket/key strings) is their whole layout.
class OssBucketRequest : public OssRequest {
public:
    const std::string &Bucket() const;
    int validate() const;
};

class OssObjectRequest : public OssRequest {
public:
    const std::string &Bucket() const;
    const std::string &Key() const;
    HeaderCollection specialHeaders() const;
    ParameterCollection specialParameters() const;
    int validate() const;
    // +0x38 (after bucket/key strings at +0x30/+0x34): upstream
    // OssObjectRequest.h has requestPayer_ (enum, 4B) then
    // versionId_ (string). Modelled explicitly so validate()
    // encodes no invented offsets; Key() at +0x34 is unchanged.
    uint32_t m_requestPayer; // +0x38
    std::string m_versionId; // +0x3c
};

class OssResumableBaseRequest : public OssRequest {
public:
    const char *validateMessage(int code) const;
    const std::string &Bucket() const;
    const std::string &Key() const;
    int validate() const;
    void setCheckpointDir(const std::string &checkpointDir);
    void setCheckpointDir(const std::wstring &checkpointDir);
    bool hasCheckpointDir() const;
private:
    // OssRequest.h: partSize_, objectSize_, threadNum_,
    // checkpointDir_/checkpointDirW_, mtime_, requestPayer_,
    // trafficLimit_, versionId_. Offsets follow the OssRequest
    // base (bucket/key at +0x30/+0x34); lib_batch7_oss_sdk.cpp's
    // standalone model documents the same tail field order.
    unsigned long long m_partSize;     // +0x38
    unsigned long long m_objectSize;   // +0x40
    uint32_t m_threadNum;              // +0x48
    std::string m_checkpointDir;       // +0x4c
    std::wstring m_checkpointDirW;     // +0x50
    std::string m_objectMtime;         // +0x54
    uint32_t m_requestPayer;           // +0x58
    uint8_t pad1_[0x4];                // +0x5c
    unsigned long long m_trafficLimit; // +0x60
    std::string m_versionId;           // +0x68
};

// OssRequest.h: LiveChannelRequest channelName_ string follows
// the OssRequest base; upstream setChannelName() also assigns
// key_ = channelName (base +0x34).
class LiveChannelRequest : public OssRequest {
public:
    void setChannelName(const std::string &channelName);
    int validate() const;
    const std::string &Bucket() const;
private:
    std::string m_channelName;
};

class Runnable {
public:
    std::function<void()> m_func;
    void run() const;
};

// lib_batch7_oss_sdk.cpp: pad0_[4], int m_flags (+0x04),
// string m_path (+0x08), string m_responseStreamFactory
// (+0x0c), pad1_[0xc] (+0x10..+0x1b), string m_transferProgress
// (+0x1c == 28). setTransferProgress() assigns at +28.

// Upstream HttpType.h/HttpRequest.cc + Utils.h (OssRequest.cc
// Headers()/OssObjectRequest specialHeaders() call these verbatim).
std::string ToLower(const char *source);
const char *ToRequestPayerName(RequestPayer payer);

// ADDRESS: FIRMWAREEXE 0x002dc31c
// SYMBOL: _ZNK12AlibabaCloud3OSS10OssRequest15validateMessageEi
const char *AlibabaCloud::OSS::OssRequest::validateMessage(int code) const
{
    return GetModelErrorMsg(code);
}

// ADDRESS: FIRMWAREEXE 0x002dc374
// SYMBOL: _ZNK12AlibabaCloud3OSS10OssRequest14specialHeadersEv
HeaderCollection AlibabaCloud::OSS::OssRequest::specialHeaders() const
{
    return HeaderCollection();
}

// ADDRESS: FIRMWAREEXE 0x002dc38c
// SYMBOL: _ZNK12AlibabaCloud3OSS10OssRequest17specialParametersEv
ParameterCollection AlibabaCloud::OSS::OssRequest::specialParameters() const
{
    return ParameterCollection();
}

// ADDRESS: FIRMWAREEXE 0x002dc3d4
// SYMBOL: _ZNK12AlibabaCloud3OSS16OssBucketRequest8validateEv
int AlibabaCloud::OSS::OssBucketRequest::validate() const
{
    if (!IsValidBucketName(Bucket())) {
        return ARG_ERROR_BUCKET_NAME;
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002dc428
// SYMBOL: _ZNK12AlibabaCloud3OSS16OssBucketRequest6BucketEv
const std::string &AlibabaCloud::OSS::OssBucketRequest::Bucket() const
{
    return bucket();
}

// ADDRESS: FIRMWAREEXE 0x002dc444
// SYMBOL: _ZNK12AlibabaCloud3OSS16OssObjectRequest8validateEv
int AlibabaCloud::OSS::OssObjectRequest::validate() const
{
    if (!IsValidBucketName(Bucket())) {
        return ARG_ERROR_BUCKET_NAME;
    }
    if (!IsValidObjectKey(Key())) {
        return ARG_ERROR_OBJECT_NAME;
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002dc4bc
// SYMBOL: _ZNK12AlibabaCloud3OSS16OssObjectRequest6BucketEv
const std::string &AlibabaCloud::OSS::OssObjectRequest::Bucket() const
{
    return bucket();
}

// ADDRESS: FIRMWAREEXE 0x002dc4f4
// SYMBOL: _ZNK12AlibabaCloud3OSS16OssObjectRequest3KeyEv
const std::string &AlibabaCloud::OSS::OssObjectRequest::Key() const
{
    return key();
}

// ADDRESS: FIRMWAREEXE 0x002dc574
// SYMBOL: _ZNK12AlibabaCloud3OSS16OssObjectRequest14specialHeadersEv
HeaderCollection AlibabaCloud::OSS::OssObjectRequest::specialHeaders() const
{
    auto headers = OssRequest::specialHeaders();
    if (m_requestPayer == RequestPayer_Requester) {
        headers["x-oss-request-payer"] = ToLower(ToRequestPayerName(RequestPayer_Requester));
    }
    return headers;
}

// ADDRESS: FIRMWAREEXE 0x002dc608
// SYMBOL: _ZNK12AlibabaCloud3OSS16OssObjectRequest17specialParametersEv
ParameterCollection AlibabaCloud::OSS::OssObjectRequest::specialParameters() const
{
    auto parameters = OssRequest::specialParameters();
    if (!m_versionId.empty()) {
        parameters["versionId"] = m_versionId;
    }
    return parameters;
}

// ADDRESS: FIRMWAREEXE 0x002dc68c
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest8validateEv
int AlibabaCloud::OSS::OssResumableBaseRequest::validate() const
{
    if (!IsValidBucketName(Bucket())) {
        return ARG_ERROR_BUCKET_NAME;
    }
    if (!IsValidObjectKey(Key())) {
        return ARG_ERROR_OBJECT_NAME;
    }
    if (m_partSize < PartSizeLowerLimit) {
        return ARG_ERROR_CHECK_PART_SIZE_LOWER;
    }
    if (m_threadNum <= 0) {
        return ARG_ERROR_CHECK_THREAD_NUM_LOWER;
    }
    if (!m_checkpointDirW.empty()) {
        return ARG_ERROR_PATH_NOT_SUPPORT_WSTRING_TYPE;
    }
    if (hasCheckpointDir()) {
        if (!m_checkpointDir.empty() && !IsDirectoryExist(m_checkpointDir)) {
            return ARG_ERROR_CHECK_POINT_DIR_NONEXIST;
        }
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002dc7b0
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest15validateMessageEi
const char *AlibabaCloud::OSS::OssResumableBaseRequest::validateMessage(int code) const
{
    return GetModelErrorMsg(code);
}

// ADDRESS: FIRMWAREEXE 0x002dc7e8
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest6BucketEv
const std::string &AlibabaCloud::OSS::OssResumableBaseRequest::Bucket() const
{
    return bucket();
}

// ADDRESS: FIRMWAREEXE 0x002dc820
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest3KeyEv
const std::string &AlibabaCloud::OSS::OssResumableBaseRequest::Key() const
{
    return key();
}

// ADDRESS: FIRMWAREEXE 0x002dc8e4
// SYMBOL: _ZN12AlibabaCloud3OSS23OssResumableBaseRequest16setCheckpointDirERKSs
void AlibabaCloud::OSS::OssResumableBaseRequest::setCheckpointDir(const std::string &checkpointDir)
{
    m_checkpointDir = checkpointDir;
    m_checkpointDirW.clear();
}

// ADDRESS: FIRMWAREEXE 0x002dc924
// SYMBOL: _ZN12AlibabaCloud3OSS23OssResumableBaseRequest16setCheckpointDirERKSbIwSt11char_traitsIwESaIwEE
void AlibabaCloud::OSS::OssResumableBaseRequest::setCheckpointDir(const std::wstring &checkpointDir)
{
    m_checkpointDirW = checkpointDir;
    m_checkpointDir.clear();
}

// ADDRESS: FIRMWAREEXE 0x002dca38
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest16hasCheckpointDirEv
bool AlibabaCloud::OSS::OssResumableBaseRequest::hasCheckpointDir() const
{
    return (!m_checkpointDir.empty() || !m_checkpointDirW.empty());
}

// ADDRESS: FIRMWAREEXE 0x002dcab0
// SYMBOL: _ZN12AlibabaCloud3OSS18LiveChannelRequest14setChannelNameERKSs
void AlibabaCloud::OSS::LiveChannelRequest::setChannelName(const std::string &channelName)
{
    m_channelName = channelName;
    m_key = channelName;
}

// ADDRESS: FIRMWAREEXE 0x002dcaf0
// SYMBOL: _ZNK12AlibabaCloud3OSS18LiveChannelRequest8validateEv
int AlibabaCloud::OSS::LiveChannelRequest::validate() const
{
    if (!IsValidBucketName(Bucket())) {
        return ARG_ERROR_BUCKET_NAME;
    }
    if (!IsValidChannelName(m_channelName)) {
        return ARG_ERROR_LIVECHANNEL_BAD_CHANNELNAME_PARAM;
    }
    return 0;
}

const std::string &AlibabaCloud::OSS::LiveChannelRequest::Bucket() const
{
    return m_bucket;
}

// ADDRESS: FIRMWAREEXE 0x002dd6fc
// SYMBOL: _ZN12AlibabaCloud3OSS14ServiceRequest19setTransferProgressERKNS0_16TransferProgressE
void AlibabaCloud::OSS::ServiceRequest::setTransferProgress(const TransferProgress &v)
{
    m_transferProgress = v;
}

// ADDRESS: FIRMWAREEXE 0x00301b60
// SYMBOL: _ZNK12AlibabaCloud3OSS8Runnable3runEv
void AlibabaCloud::OSS::Runnable::run() const
{
    m_func();
}

// ADDRESS: FIRMWAREEXE 0x003040e0
// SYMBOL: _ZN12AlibabaCloud3OSS20SetBucketCorsRequest11addCORSRuleERKNS0_8CORSRuleE
void AlibabaCloud::OSS::SetBucketCorsRequest::addCORSRule(const CORSRule &v)
{
    m_corsRules.push_back(v);
}

// ADDRESS: FIRMWAREEXE 0x00307520
// SYMBOL: _ZN12AlibabaCloud3OSS20DeleteObjectsRequest12clearKeyListEv
void AlibabaCloud::OSS::DeleteObjectsRequest::clearKeyList()
{
    m_keyList.clear();
}

// ADDRESS: FIRMWAREEXE 0x00308fc0
// SYMBOL: _ZN12AlibabaCloud3OSS27DeleteObjectVersionsRequest9addObjectERKNS0_16ObjectIdentifierE
void AlibabaCloud::OSS::DeleteObjectVersionsRequest::addObject(const ObjectIdentifier &v)
{
    m_objects.push_back(v);
}

// ADDRESS: FIRMWAREEXE 0x00309010
// SYMBOL: _ZN12AlibabaCloud3OSS27DeleteObjectVersionsRequest12clearObjectsEv
void AlibabaCloud::OSS::DeleteObjectVersionsRequest::clearObjects()
{
    m_objects.clear();
}

// ADDRESS: FIRMWAREEXE 0x0030b07c
// SYMBOL: _ZN12AlibabaCloud3OSS27GeneratePresignedUrlRequest12UserMetaDataEv
uint32_t AlibabaCloud::OSS::GeneratePresignedUrlRequest::UserMetaData()
{
    return m_metaData.UserMetaData();
}

// ADDRESS: FIRMWAREEXE 0x00315aa0
// SYMBOL: _ZN12AlibabaCloud3OSS11HttpRequest19setTransferProgressERKNS0_16TransferProgressE
void AlibabaCloud::OSS::HttpRequest::setTransferProgress(const TransferProgress &v)
{
    m_transferProgress = v;
}

// ADDRESS: FIRMWAREEXE 0x003584c4
// SYMBOL: _ZN12AlibabaCloud3OSS29InventoryOSSBucketDestination13setEncryptionERKNS0_19InventoryEncryptionE
void AlibabaCloud::OSS::InventoryOSSBucketDestination::setEncryption(const InventoryEncryption &v)
{
    m_encryption = v;
}

// ADDRESS: FIRMWAREEXE 0x00358694
// SYMBOL: _ZN12AlibabaCloud3OSS22InventoryConfiguration9setFilterERKNS0_15InventoryFilterE
void AlibabaCloud::OSS::InventoryConfiguration::setFilter(const InventoryFilter &v)
{
    m_filter = v;
}

// ADDRESS: FIRMWAREEXE 0x003586d0
// SYMBOL: _ZN12AlibabaCloud3OSS22InventoryConfiguration14setDestinationERKNS0_20InventoryDestinationE
void AlibabaCloud::OSS::InventoryConfiguration::setDestination(const InventoryDestination &v)
{
    m_destination = v;
}

// ADDRESS: FIRMWAREEXE 0x0035b720
// SYMBOL: _ZN12AlibabaCloud3OSS13LifecycleRule13addTransitionERKNS0_19LifeCycleTransitionE
void AlibabaCloud::OSS::LifecycleRule::addTransition(const LifeCycleTransition &v)
{
    m_transitions.push_back(v);
}

// ADDRESS: FIRMWAREEXE 0x0035b73c
// SYMBOL: _ZN12AlibabaCloud3OSS13LifecycleRule6addTagERKNS0_3TagE
void AlibabaCloud::OSS::LifecycleRule::addTag(const Tag &v)
{
    m_tags.push_back(v);
}

// ADDRESS: FIRMWAREEXE 0x0035b78c
// SYMBOL: _ZN12AlibabaCloud3OSS13LifecycleRule30addNoncurrentVersionTransitionERKNS0_19LifeCycleTransitionE
void AlibabaCloud::OSS::LifecycleRule::addNoncurrentVersionTransition(const LifeCycleTransition &v)
{
    m_noncurrentVersionTransitions.push_back(v);
}

// ADDRESS: FIRMWAREEXE 0x0035dcdc
// SYMBOL: _ZN12AlibabaCloud3OSS7Tagging6addTagERKNS0_3TagE
void AlibabaCloud::OSS::Tagging::addTag(const Tag &v)
{
    m_tags.push_back(v);
}

// ADDRESS: FIRMWAREEXE 0x003604a8
// SYMBOL: _ZN12AlibabaCloud3OSS19LifeCycleTransition13setExpirationERKNS0_19LifeCycleExpirationE
void AlibabaCloud::OSS::LifeCycleTransition::setExpiration(const LifeCycleExpiration &v)
{
    m_expirationSlot = v;
}

} // namespace OSS
} // namespace AlibabaCloud
