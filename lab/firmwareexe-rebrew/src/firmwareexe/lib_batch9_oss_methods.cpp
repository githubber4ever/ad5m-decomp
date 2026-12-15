// TU layout: AlibabaCloud::OSS request/value methods, -O0 -fno-exceptions
// (21 of 33 anchored rows are rebrew-functions.toml LIBRARY rows;
// the 12 OssRequest-cluster anchors 0x002dc31c..0x002dcaf0 are
// kindless test verdicts with no kind/file/note -- LIBRARY upstream
// Aliyun OSS, not FUNCTION mis-tags; promoting them needs the
// toml-owning lane's metadata CLI write, not this TU. Dry-run
// match-lib of this TU at stored -O0 -std=gnu++11 -fno-exceptions
// flags (re-verified 2026-12-15): 301 matched (81 EXACT + 220 RELOC,
// 14008B) incl. weak/std instantiations; 5 previously rowless
// symbols are match-lib --apply candidates for the toml lane
// (OssRequestC2 @0x002dc108 RELOC 76B, Parameters @0x002dc25c EXACT
// 34B, payload @0x002dc338 RELOC 60B, OssObjectRequest::specialHeaders
// @0x002dc574 RELOC 148B, specialParameters @0x002dc608 RELOC 132B;
// 1 EXACT + 4 RELOC, 450B). VAs span 0x002dc31c..0x003604a8
// across many small OSS classes; each class's other methods live in the
// other lib_batch9_oss_* TUs by VA cluster - do not merge across -O0/-O2.
// Class bodies here are deliberately partial (one/two methods per
// class): sibling ctors/dtors/accessors stay in oss_sdk.cpp and
// lib_batch7/8/9_oss_{sdk,dtors,ctors_*} with the layouts cited per
// class below. Consolidating a class into one TU needs a rebrew
// rebind reconciling those per-TU layouts, not a plain file move.
// Definitions are VA-ordered and class-owned (each decl sits above
// its bodies); LifeCycleTransition is VA-last (decl before
// LifecycleRule for the vector<LifeCycleTransition> dependency,
// body at tail) so the whole TU is VA-monotonic. The
// 0x002dc31c..0x002dd6fc cluster is the original OssRequest.cc TU
// (per _GLOBAL__sub_I_OssRequest.cc); later VAs are VA-sorted
// buckets, not merged across -O0/-O2 rows.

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

// --- Shared enums (RequestPayer + Inventory/Rule/Storage slots) ---

// lib_batch8_oss_sdk.cpp: enum RequestPayer { RequestPayer_Default = 0 };
// DeleteObjectVersionsRequest::setRequestPayer stores it at +0x4c,
// DeleteObjectsRequest at +0x48 (both byte-matched there).
// Requester=2 per upstream Types.h enum class RequestPayer
// (NotSet=0, BucketOwner=1, Requester=2); OssObjectRequest::
// specialHeaders compares against it (OssRequest.cc).
enum RequestPayer {
    RequestPayer_Default = 0,
    RequestPayer_BucketOwner = 1,
    RequestPayer_Requester = 2
};
// Same TU evidences these *_Default enums for the scoped slots below.
enum InventoryFormat { InventoryFormat_Default = 0 };
enum InventoryFrequency { InventoryFrequency_Daily = 0, InventoryFrequency_Weekly = 1 };
enum InventoryIncludedObjectVersions {
    InventoryIncludedObjectVersions_All = 0,
    InventoryIncludedObjectVersions_Current = 1
};
// ToInventoryOptionalFieldName @0x2fd2a8 / Type @0x2fd2cc evidence
// the six optional-field names/types upstream.
enum InventoryOptionalField {
    InventoryOptionalField_Size,
    InventoryOptionalField_LastModified,
    InventoryOptionalField_ETag,
    InventoryOptionalField_StorageClass,
    InventoryOptionalField_ReplicationStatus,
    InventoryOptionalField_Encryption
};
enum RuleStatus { RuleStatus_Default = 0 };
enum StorageClass { StorageClass_Default = 0 };

// --- OssRequest.cc cluster (0x002dc31c..0x002dd6fc): ServiceRequest / OssRequest / subclasses ---

// lib_batch9_oss_ctors_cm.cpp: _MC<16> f0_ (+0x00), uint32 f1_
// (+0x10) - 20B total; callback/map identity not evidenced here.
class TransferProgress {
public:
    TransferProgress &operator=(const TransferProgress &other);
    // Canonical upstream Types.h spelling (oss_sdk.cpp:49-53
    // TransferProgressHandler Handler + void* UserData;
    // lib_batch9_oss_ctors_cm.cpp Handler/UserData public pair):
    // was private m_handler/m_userData here, same offsets/size.
    // No body in this TU accesses the members, so codegen is
    // unchanged.
    std::function<void(size_t, int64_t, int64_t, void *)> Handler; // +0x00 (16B)
    void *UserData;                                                // +0x10
};

struct caseInsensitiveLess {
    bool operator()(const std::string &lhs, const std::string &rhs) const;
};
struct caseSensitiveLess {
    bool operator()(const std::string &lhs, const std::string &rhs) const;
};
typedef std::map<std::string, std::string, caseInsensitiveLess> HeaderCollection;
typedef std::map<std::string, std::string, caseSensitiveLess> ParameterCollection;
typedef std::function<std::shared_ptr<std::iostream>()> IOStreamFactory;

// lib_batch7_oss_sdk.cpp: pad0_[0x30], string m_bucket (+0x30),
// string m_key (+0x34). The string slots are protected (upstream
// OssRequest.h) so derived validate()/setter bodies below can
// reach key_/bucket_ at their evidenced offsets.
// ServiceRequest C1 @0x2dd5f0: vptr store at +0x00, flags=0 at
// +0x04, path string C1 at +0x08, factory function C1 at +0x0c
// (16B), TransferProgress C1 at +0x1c (20B -> +0x30), tail word
// store at +0x2c inside it. OssRequest C1 @0x2dc0c4 calls
// ServiceRequest C1 at +0x00, bucket string at +0x30, key at +0x34.
class ServiceRequest {
public:
    // Stock _ZTVN12AlibabaCloud3OSS14ServiceRequestE 0x3c0478 (.rodata,
    // WEAK, 28B): offset-to-top, typeinfo, then 5 slots, all
    // __cxa_pure_virtual (D1, D0, Headers, Parameters, Body) - so the
    // class is abstract with a pure dtor, not a concrete dtor-only
    // class (which would emit a 16B vtable). Headers/Parameters/Body
    // return by value (hidden return ptr in r0, this in r1 in the
    // OssRequest overrides @0x2dc155/0x2dc25d/0x2dc281).
    virtual ~ServiceRequest() = 0;
    virtual HeaderCollection Headers() const = 0;
    virtual ParameterCollection Parameters() const = 0;
    virtual std::shared_ptr<std::iostream> Body() const = 0;
    void setTransferProgress(const TransferProgress &v);
protected:
    int m_flags;                                       // +0x04
    std::string m_path;                                // +0x08
    IOStreamFactory m_responseStreamFactory;           // +0x0c (16B)
    TransferProgress m_transferProgress;               // +0x1c (20B)
}; // 0x30 incl. vptr

class OssRequest : public ServiceRequest {
public:
    OssRequest(const std::string &bucket, const std::string &key);
    // Stock _ZTVN12AlibabaCloud3OSS10OssRequestE 0x69c738 (.data.rel.ro,
    // 44B): slots D1(0x2d7c55), D0(0x2d7ca5), Headers(0x2dc155),
    // Parameters(0x2dc25d), Body(0x2dc281), validate(0x2dc309 ->
    // int, r0=this only), payload(0x2dc339 -> std::string by value),
    // specialHeaders(0x2dc375), specialParameters(0x2dc38d). All
    // seven are virtual; validateMessage/bucket/key are not in the
    // vtable and stay non-virtual.
    virtual ~OssRequest();
    virtual HeaderCollection Headers() const;
    virtual ParameterCollection Parameters() const;
    virtual std::shared_ptr<std::iostream> Body() const;
    virtual int validate() const;
    virtual std::string payload() const;
    virtual HeaderCollection specialHeaders() const;
    virtual ParameterCollection specialParameters() const;
    const char *validateMessage(int code) const;
    const std::string &bucket() const;
    const std::string &key() const;
protected:
    std::string m_bucket; // +0x30 (bucket_ in OssRequest.cc)
    std::string m_key;    // +0x34 (key_ in OssRequest.cc)
}; // 0x38

// Utils.h / FileSystemUtils.h (upstream OssRequest.cc calls):
// declared only; validate() bodies below call them, binding
// stays RELOC to their own TUs.
bool IsValidBucketName(const std::string &bucketName);
bool IsValidObjectKey(const std::string &objectKey);
bool IsValidChannelName(const std::string &channelName);
bool IsDirectoryExist(std::string folder);

// ModelError.h: ARG_ERROR_BASE = 100000 + 1000 (client/Error.h).
// Stock globals are namespace-scope const (internal linkage):
// _ZN12AlibabaCloud3OSSL21ARG_ERROR_BUCKET_NAMEE etc. LOCAL
// OBJECT 4B .rodata (e.g. @0x618c7c = 101001), one copy per TU
// that includes ModelError.h. Plain `const int` here matches:
// internal linkage mangles with `L`, no `extern` definition.
const int ARG_ERROR_BUCKET_NAME = 101001;
const int ARG_ERROR_OBJECT_NAME = 101002;
const int ARG_ERROR_CHECK_PART_SIZE_LOWER = 101029;
const int ARG_ERROR_CHECK_THREAD_NUM_LOWER = 101030;
const int ARG_ERROR_CHECK_POINT_DIR_NONEXIST = 101031;
const int ARG_ERROR_PATH_NOT_SUPPORT_WSTRING_TYPE = 101068;
const int ARG_ERROR_LIVECHANNEL_BAD_CHANNELNAME_PARAM = 101047;
const int32_t PartSizeLowerLimit = 100 * 1024; // Const.h
// .symtab: each ARG_ERROR_* / PartSizeLowerLimit is a LOCAL 4B
// OBJECT in .rodata (sec 15, internal-linkage const int above).
typedef char arg_error_size_must_be_4B[
    (sizeof(ARG_ERROR_BUCKET_NAME) == 4 &&
     sizeof(ARG_ERROR_OBJECT_NAME) == 4 &&
     sizeof(ARG_ERROR_CHECK_PART_SIZE_LOWER) == 4 &&
     sizeof(ARG_ERROR_CHECK_THREAD_NUM_LOWER) == 4 &&
     sizeof(ARG_ERROR_CHECK_POINT_DIR_NONEXIST) == 4 &&
     sizeof(ARG_ERROR_PATH_NOT_SUPPORT_WSTRING_TYPE) == 4 &&
     sizeof(ARG_ERROR_LIVECHANNEL_BAD_CHANNELNAME_PARAM) == 4 &&
     sizeof(PartSizeLowerLimit) == 4) ? 1 : -1];

// ModelError.h: GetModelErrorMsg(int) returns a const char*
// (string literal / per-code message); OssRequest.cc
// validateMessage() forwards to it verbatim.
const char *GetModelErrorMsg(int code);

// Upstream HttpType.h/HttpRequest.cc + Utils.h (OssRequest.cc
// Headers()/OssObjectRequest specialHeaders() call these verbatim).
std::string ToLower(const char *source);
const char *ToRequestPayerName(RequestPayer payer);

AlibabaCloud::OSS::OssRequest::OssRequest(const std::string &bucket, const std::string &key)
    : m_bucket(bucket), m_key(key)
{
}

// OssRequest C1 @0x002dc108 (76B), Parameters @0x002dc25c (34B),
// payload @0x002dc338 (60B): bodies decoded from stock -O0 -fPIC
// disassembly (virtual-slot dispatch, payload literal
// "Parse resumable copy record failed."); verified RELOC/EXACT
// via --va tests, unanchored pending toml SIZE rows (attribution
// lane). Headers @0x002dc154 (264B) and Body @0x002dc280 (136B)
// remain SIZE_MISMATCH candidates (144B/106B compiled).

__attribute__((optimize("-fpic"))) ParameterCollection AlibabaCloud::OSS::OssRequest::Parameters() const
{
    return specialParameters();
}


__attribute__((optimize("-fpic"))) std::string AlibabaCloud::OSS::OssRequest::payload() const
{
    return std::string("Parse resumable copy record failed.");
}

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

// OssRequest subclasses with no extra members in any TU
// (lib_batch9_oss_dtors_pic.cpp: empty bodies) - the OssRequest
// base (pad0_[0x30] + bucket/key strings) is their whole layout.
class OssBucketRequest : public OssRequest {
public:
    const std::string &Bucket() const;
    // Stock _ZTV...16OssBucketRequestE 0x69c708 slot +0x1c = this
    // validate @0x2dc3d5 (overrides OssRequest::validate slot).
    virtual int validate() const;
};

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

class OssObjectRequest : public OssRequest {
public:
    const std::string &Bucket() const;
    const std::string &Key() const;
    // Stock _ZTV...16OssObjectRequestE 0x69c6d8 slots +0x1c/+0x24/
    // +0x28 = validate @0x2dc445, specialHeaders @0x2dc575,
    // specialParameters @0x2dc609; slot +0x20 keeps OssRequest::
    // payload @0x2dc339 (all override OssRequest slots).
    virtual HeaderCollection specialHeaders() const;
    virtual ParameterCollection specialParameters() const;
    virtual int validate() const;
    // +0x38 (after bucket/key strings at +0x30/+0x34): upstream
    // OssObjectRequest.h has requestPayer_ (enum, 4B) then
    // versionId_ (string). specialHeaders @0x2dc574 loads +0x38
    // and compares against 2 (Requester); Key() at +0x34 unchanged.
    RequestPayer m_requestPayer; // +0x38 (ldr [this,#0x38] @0x2dc58c)
    std::string m_versionId;     // +0x3c
};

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

// OssObjectRequest::specialHeaders @0x002dc574 (148B): body below
// compiles RELOC at TU flags (-O0 -std=gnu++11 -fno-exceptions,
// per-function optimize("-fpic")).
// Stock TU is -fPIC (ldr/add-pc materialisation of the
// "x-oss-request-payer" literal, cf. jsoncpp_extra.cpp
// throw*Error); TU default is non-PIC, hence per-function
// optimize("-fpic") like those helpers.
__attribute__((optimize("-fpic"))) HeaderCollection AlibabaCloud::OSS::OssObjectRequest::specialHeaders() const
{
    auto headers = OssRequest::specialHeaders();
    if (m_requestPayer == RequestPayer_Requester) {
        headers["x-oss-request-payer"] = ToLower(ToRequestPayerName(RequestPayer_Requester));
    }
    return headers;
}

// OssObjectRequest::specialParameters @0x002dc608 (132B), same flags as specialHeaders.
__attribute__((optimize("-fpic"))) ParameterCollection AlibabaCloud::OSS::OssObjectRequest::specialParameters() const
{
    auto parameters = OssRequest::specialParameters();
    if (!m_versionId.empty()) {
        parameters["versionId"] = m_versionId;
    }
    return parameters;
}

class OssResumableBaseRequest : public OssRequest {
public:
    const char *validateMessage(int code) const;
    const std::string &Bucket() const;
    const std::string &Key() const;
    // Stock _ZTV...23OssResumableBaseRequestE 0x69c6a8 slot +0x1c
    // = this validate @0x2dc68d.
    virtual int validate() const;
    void setCheckpointDir(const std::string &checkpointDir);
    void setCheckpointDir(const std::wstring &checkpointDir);
    bool hasCheckpointDir() const;
private:
    // OssRequest.h: partSize_, objectSize_, threadNum_,
    // checkpointDir_/checkpointDirW_, mtime_, requestPayer_,
    // trafficLimit_, versionId_. Offsets follow the OssRequest
    // base (bucket/key at +0x30/+0x34); lib_batch7_oss_sdk.cpp's
    // standalone model documents the same tail field order.
    unsigned long long m_partSize;     // +0x38 (strd @0x2dc83c, batch7 setPartSize)
    unsigned long long m_objectSize;   // +0x40 (strd @0x2dc878, batch7 setObjectSize)
    uint32_t m_threadNum;              // +0x48 (str @0x2dc8b4; validate ldr @0x2dc702)
    std::string m_checkpointDir;       // +0x4c (adds @0x2dc742 in validate)
    std::wstring m_checkpointDirW;     // +0x50 (adds @0x2dc714 in validate)
    std::string m_objectMtime;         // +0x54 (adds @0x2dc970, batch7 setObjectMtime)
    RequestPayer m_requestPayer;       // +0x58 (batch7 RequestPayer() ldr @0x2dc9ba)
    uint8_t m_reserved5c[0x4];         // +0x5c alignment to ull @+0x60
    unsigned long long m_trafficLimit; // +0x60
    std::string m_versionId;           // +0x68
};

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

// OssRequest.h: LiveChannelRequest channelName_ string follows
// the OssRequest base; upstream setChannelName() also assigns
// key_ = channelName (base +0x34).
class LiveChannelRequest : public OssRequest {
public:
    void setChannelName(const std::string &channelName);
    // Stock _ZTV...18LiveChannelRequestE 0x69c678 slot +0x1c = this
    // validate @0x2dcaf1.
    virtual int validate() const;
    const std::string &Bucket() const;
private:
    std::string m_channelName;
};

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

// LiveChannelRequest::Bucket @0x002dca98 lives in
// lib_batch7_oss_sdk.cpp (its canonical TU); this TU's duplicate
// definition is removed so the OssRequest cluster defines each
// symbol once (VAs between hasCheckpointDir 0x002dca38 and
// validate 0x002dcaf0 belong to that TU's cluster).

// lib_batch7_oss_sdk.cpp: pad0_[4], int m_flags (+0x04),
// string m_path (+0x08), string m_responseStreamFactory
// (+0x0c), pad1_[0xc] (+0x10..+0x1b), string m_transferProgress
// (+0x1c == 28). setTransferProgress() assigns at +28.

// ADDRESS: FIRMWAREEXE 0x002dd6fc
// SYMBOL: _ZN12AlibabaCloud3OSS14ServiceRequest19setTransferProgressERKNS0_16TransferProgressE
void AlibabaCloud::OSS::ServiceRequest::setTransferProgress(const TransferProgress &v)
{
    m_transferProgress = v;
}

// --- Later VA buckets (VA-sorted; each class grouped with its support types) ---

class Runnable {
public:
    std::function<void()> m_func;
    void run() const;
};

// ADDRESS: FIRMWAREEXE 0x00301b60
// SYMBOL: _ZNK12AlibabaCloud3OSS8Runnable3runEv
void AlibabaCloud::OSS::Runnable::run() const
{
    m_func();
}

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

// SetBucketCorsRequest C1 @0x3040a0 calls OssBucketRequest C1 at
// +0x00 (OssRequest 0x38 incl. vptr), then list C1 at +0x38 (56).
class SetBucketCorsRequest : public OssBucketRequest {
public:
    // Stock _ZTVN12AlibabaCloud3OSS20SetBucketCorsRequestE
    // 0x69d118 (.data.rel.ro, 44B) slots +0x1c/+0x20/+0x28 =
    // validate @0x3048ad, payload @0x304119,
    // specialParameters @0x304569 (override OssRequest slots;
    // bodies live in their own TUs, declarations only here).
    virtual int validate() const;
    virtual std::string payload() const;
    virtual ParameterCollection specialParameters() const;
    void addCORSRule(const CORSRule &v);
private:
    std::list<CORSRule> m_corsRules; // +0x38 (56)
};

// ADDRESS: FIRMWAREEXE 0x003040e0
// SYMBOL: _ZN12AlibabaCloud3OSS20SetBucketCorsRequest11addCORSRuleERKNS0_8CORSRuleE
void AlibabaCloud::OSS::SetBucketCorsRequest::addCORSRule(const CORSRule &v)
{
    m_corsRules.push_back(v);
}

// lib_batch7_oss_sdk.cpp: pad0_[0x38], bool m_quiet (+0x38),
// pad1_[3] (+0x39), string m_encodingType (+0x3c),
// string m_keyList (+0x40). clearKeyList() clears the list at
// +0x40 (0x40 == 64).
class DeleteObjectsRequest : public OssBucketRequest {
public:
    // Stock _ZTIN12AlibabaCloud3OSS20DeleteObjectsRequestE
    // 0x69d434 base word = _ZTIN12AlibabaCloud3OSS16OssBucketRequestE
    // (not OssRequest); _ZTV...20DeleteObjectsRequestE 0x69d408
    // slots +0x20/+0x24/+0x28 = payload @0x307551,
    // specialHeaders @0x307841, specialParameters @0x307771.
    // validate slot +0x1c is inherited OssBucketRequest::validate
    // (0x2dc3d5, no own override in stock vtable).
    virtual std::string payload() const;
    virtual HeaderCollection specialHeaders() const;
    virtual ParameterCollection specialParameters() const;
    void clearKeyList();
private:
    bool m_quiet;                 // +0x38
    uint8_t m_reserved39[0x3];    // +0x39..+0x3b alignment to string @+0x3c
    std::string m_encodingType;   // +0x3c
    std::list<std::string> m_keyList; // +0x40 (8B)
    RequestPayer m_requestPayer; // +0x48 (lib_batch8_oss_sdk.cpp setRequestPayer)
};

// ADDRESS: FIRMWAREEXE 0x00307520
// SYMBOL: _ZN12AlibabaCloud3OSS20DeleteObjectsRequest12clearKeyListEv
void AlibabaCloud::OSS::DeleteObjectsRequest::clearKeyList()
{
    m_keyList.clear();
}

// Canonical per lib_batch7_oss_sdk.cpp:174 (Key @0x3094d0 returns
// this+0x00, VersionId @0x3094e4 adds #4 -> this+0x04; verified via
// `rebrew binary asm show`). Was empty here, understating
// sizeof(ObjectIdentifier) (empty=1 vs 8B); decl-only (no body in
// this TU accesses the strings), so vector<ObjectIdentifier>
// addObject/clearObjects codegen is unchanged.
class ObjectIdentifier {
public:
    ObjectIdentifier &operator=(const ObjectIdentifier &other);
    const std::string &Key() const;
    const std::string &VersionId() const;
private:
    std::string m_key;       // +0x00
    std::string m_versionId; // +0x04
};

// lib_batch7_oss_sdk.cpp: pad0_[0x38], bool m_quiet (+0x38),
// pad1_[3] (+0x39), string m_encodingType (+0x3c),
// string m_objects (+0x40). addObject() pushes onto m_objects'
// backing vector at +0x40 (0x40 == 64).
// lib_batch8_oss_sdk.cpp: RequestPayer m_requestPayer at +0x4c,
// after the vector (12B: +0x40..+0x4b).
class DeleteObjectVersionsRequest : public OssBucketRequest {
public:
    // Stock _ZTIN12AlibabaCloud3OSS27DeleteObjectVersionsRequestE
    // 0x69d564 base word = _ZTIN12AlibabaCloud3OSS16OssBucketRequestE
    // (not OssRequest); _ZTV...27DeleteObjectVersionsRequestE
    // 0x69d538 slots +0x20/+0x24/+0x28 = payload @0x309079,
    // specialHeaders @0x3093d9, specialParameters @0x309309.
    // validate slot +0x1c is inherited OssBucketRequest::validate
    // (0x2dc3d5, no own override in stock vtable).
    virtual std::string payload() const;
    virtual HeaderCollection specialHeaders() const;
    virtual ParameterCollection specialParameters() const;
    void addObject(const ObjectIdentifier &v);
    void clearObjects();
private:
    bool m_quiet;                 // +0x38
    uint8_t m_reserved39[0x3];    // +0x39..+0x3b alignment to string @+0x3c
    std::string m_encodingType;   // +0x3c
    std::vector<ObjectIdentifier> m_objects; // +0x40 (12B)
    RequestPayer m_requestPayer; // +0x4c (lib_batch8_oss_sdk.cpp setRequestPayer)
};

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

namespace Http {
enum Method { HttpMethod_Get, HttpMethod_Head, HttpMethod_Post,
              HttpMethod_Put, HttpMethod_Delete, HttpMethod_Connect,
              HttpMethod_Options, HttpMethod_Patch, HttpMethod_Trace };
}

// ObjectMetaData C1 @0x2d7dac: caseInsensitive map C1 at +0x00
// and at +0x18 (24B each, 48B total); D1 @0x2d7dd0 destroys both.
// UserMetaData() @0x2da738 returns the +0x00 map, HttpMetaData()
// @0x2da654 the +0x18 map (lib_batch7_oss_sdk.cpp accessors).
class ObjectMetaData {
public:
    // Stock @0x2da738 (20B) returns this+0x00; @0x2da654 returns
    // this+0x18: both are HeaderCollection& (conflicting uint32_t
    // in lib_batch7_oss_sdk.cpp is a 4B string stub there, but the
    // +0x00/+0x18 24B maps here are evidenced by C1/D1 above).
    HeaderCollection &UserMetaData();
    HeaderCollection &HttpMetaData();
    HeaderCollection &UserMetaDataMap();
private:
    HeaderCollection m_userMetaData; // +0x00 (24B)
    HeaderCollection m_httpMetaData; // +0x18 (24B)
}; // 48B

// lib_batch7_oss_sdk.cpp: string m_bucket (+0x00), m_key (+0x04).
// lib_batch9_oss_dtors.cpp: pad0_[4] (+0x08), ObjectMetaData
// meta_ (+0x0c). UserMetaData() delegates to meta_ at +0x0c (12).
// C1 @0x30ac44: bucket string at +0x00, key string at +0x04,
// Http::Method at +0x08, ObjectMetaData C1 at +0x0c (48B ->
// +0x3c), caseSensitive map C1 at +0x3c (parameters, 24B ->
// +0x54). D1 @0x2ea2f8 destroys map at +0x3c then meta at +0x0c.
// setProcess/setVersionId/setTrafficLimit/setRequestPayer/
// addResponseHeaders all index the +0x3c map. No named member
// beyond +0x54 is evidenced in any TU, so tail stays opaque.
class GeneratePresignedUrlRequest {
public:
    // Stock @0x30b07c (28B): adds +0x0c, calls
    // ObjectMetaData::UserMetaData @0x2da738, returns its result
    // verbatim (pointer identity) -> HeaderCollection&, not uint32_t.
    HeaderCollection &UserMetaData();
private:
    std::string m_bucket;   // +0x00
    std::string m_key;      // +0x04
    Http::Method m_method;  // +0x08 (C1 arg, str at +8)
    ObjectMetaData m_metaData; // +0x0c (48B)
    ParameterCollection m_parameters; // +0x3c (24B)
}; // +0x54

// ADDRESS: FIRMWAREEXE 0x0030b07c
// SYMBOL: _ZN12AlibabaCloud3OSS27GeneratePresignedUrlRequest12UserMetaDataEv
HeaderCollection &AlibabaCloud::OSS::GeneratePresignedUrlRequest::UserMetaData()
{
    return m_metaData.UserMetaData();
}

// oss_sdk.cpp: HttpMessage (vptr +0x00, HeaderCollection
// headers_ +0x04, shared_ptr body_ +0x1c) then Http::Method
// method_ (+0x24), Url url_ (+0x28..+0x47), pad (+0x48..0x6b),
// hasCheckCrc64_ (+0x6c), crc64Result_ (+0x70),
// transferedBytes_ (+0x78). lib_batch7_oss_sdk.cpp additionally
// places string m_responseStreamFactory at +0x48 and string
// m_transferProgress at +0x58 (0x48+12+... = 88 == 0x58):
// setTransferProgress() assigns the object at +88.
class HttpMessage {
public:
    virtual ~HttpMessage();
protected:
    HeaderCollection headers_;                  // +0x04 (24B)
    std::shared_ptr<std::iostream> body_;       // +0x1c (8B)
}; // 0x24 incl. vptr

class Url {
private:
    std::string scheme_;   // +0x00
    std::string userName_; // +0x04
    std::string password_; // +0x08
    std::string host_;     // +0x0c
    std::string path_;     // +0x10
    int port_;             // +0x14
    std::string query_;    // +0x18
    std::string fragment_; // +0x1c
}; // 0x20 (oss_sdk.cpp Url)

class HttpRequest : public HttpMessage {
public:
    void setTransferProgress(const TransferProgress &v);
private:
    Http::Method m_method; // +0x24 (setMethod @0x2f8648 str at +36)
    Url m_url;             // +0x28 (setUrl @0x2f8660, 32B -> +0x48)
    IOStreamFactory m_responseStreamFactory; // +0x48 (16B -> +0x58, oss_sdk.cpp)
    TransferProgress m_transferProgress;     // +0x58 (88)
};

// ADDRESS: FIRMWAREEXE 0x00315aa0
// SYMBOL: _ZN12AlibabaCloud3OSS11HttpRequest19setTransferProgressERKNS0_16TransferProgressE
void AlibabaCloud::OSS::HttpRequest::setTransferProgress(const TransferProgress &v)
{
    m_transferProgress = v;
}

// lib_batch7_oss_sdk.cpp: std::string m_prefix at +0x00.
class InventoryFilter {
public:
    InventoryFilter &operator=(const InventoryFilter &other);
private:
    std::string m_prefix;
};

class InventorySSEOSS {
public:
    InventorySSEOSS &operator=(const InventorySSEOSS &other);
    // InventorySSEOSS C1 @0x360ee4 is empty (no members init'd);
    // assign body @0x3583ac (setSSEOSS) evidences no uint32 store,
    // so the subobject is empty. The 1B residence in
    // InventoryEncryption below is that class's explicit pad
    // before m_hasSSEOSS (+0x01), not a member here (empty class
    // is 1B by the Itanium empty-base/rule, same residence).
};

// InventorySSEKMS (lib_batch7_oss_sdk.cpp setKeyId): one string.
class InventorySSEKMS {
public:
    InventorySSEKMS &operator=(const InventorySSEKMS &other);
private:
    std::string m_keyId; // +0x00 (C1 @0x360ef8 calls string C1 at +0)
};

// InventoryEncryption C1 @0x360f34: InventorySSEOSS at +0x00,
// hasSSEOSS bool at +0x01, InventorySSEKMS at +0x04, hasSSEKMS bool
// at +0x08; C1(InventorySSEKMS&) @0x360f90 sets +0x01=0/+0x08=1,
// C1(InventorySSEOSS&) @0x360f64 sets +0x01=1/+0x08=0, copy C1
// @0x358500 copies +0x01, +0x04 subobject, +0x08. Total 12B with
// tail pad (+0x09..+0x0b) from the +0x14 encryption slot in
// InventoryOSSBucketDestination (see below).
class InventoryEncryption {
public:
    InventoryEncryption &operator=(const InventoryEncryption &other);
private:
    InventorySSEOSS m_sseOSS;      // +0x00 (empty subobject, 1B residence per C1 @0x360f34)
    bool m_hasSSEOSS;              // +0x01 (strb @0x360f48)
    uint8_t m_reserved02[2];       // +0x02..+0x03 alignment to string @+0x04
    InventorySSEKMS m_sseKMS;      // +0x04 (4B string)
    bool m_hasSSEKMS;              // +0x08 (strb @0x360f58)
    uint8_t m_reserved09[3];       // +0x09..+0x0b tail pad (12B total)
};

// InventoryOSSBucketDestination C1 @0x360fc4: format uint32 at
// +0x00, string ctors at +0x04/+0x08/+0x0c/+0x10, InventoryEncryption
// ctor at +0x14 (20). InventoryDestination C1 @0x3610c4 forwards to
// it at +0x00, so InventoryDestination is exactly that 32B object
// (format + 4 strings + 12B encryption = 0x20).
class InventoryOSSBucketDestination {
public:
    InventoryOSSBucketDestination &operator=(const InventoryOSSBucketDestination &other);
    void setEncryption(const InventoryEncryption &v);
private:
    InventoryFormat m_format;       // +0x00 (setFormat stores 4B enum)
    std::string m_accountId;        // +0x04
    std::string m_roleArn;          // +0x08
    std::string m_bucket;           // +0x0c
    std::string m_prefix;           // +0x10
    InventoryEncryption m_encryption; // +0x14 (12B -> +0x20)
}; // 0x20

class InventoryDestination {
public:
    InventoryDestination &operator=(const InventoryDestination &other);
private:
    InventoryOSSBucketDestination m_destination; // +0x00 (0x20)
};

// ADDRESS: FIRMWAREEXE 0x003584c4
// SYMBOL: _ZN12AlibabaCloud3OSS29InventoryOSSBucketDestination13setEncryptionERKNS0_19InventoryEncryptionE
void AlibabaCloud::OSS::InventoryOSSBucketDestination::setEncryption(const InventoryEncryption &v)
{
    m_encryption = v;
}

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
    uint8_t m_reserved05[0x3]; // +0x05..+0x07 alignment to filter @+0x08
    InventoryFilter m_filter;             // +0x08 (4B)
    InventoryDestination m_destination;   // +0x0c (0x20 -> +0x2c)
    InventoryFrequency m_schedule; // +0x2c (lib_batch8_oss_sdk.cpp setSchedule)
    InventoryIncludedObjectVersions m_includedObjectVersions; // +0x30
    std::vector<InventoryOptionalField> m_optionalFields; // +0x34 (12B)
}; // 0x40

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

// lib_batch7_oss_sdk.cpp: std::string m_expiration (+0x00),
// pad0_[4] (+0x04), uint32 m_storageClass (+0x08); batch8
// setStorageClass confirms +0x08, and ctors_cm _MC<8>+uint32
// gives 12B total. Expiration() returns std::string& in batch7,
// so the member is the string itself, NOT a nested
// LifeCycleExpiration (8B would push storageClass to +12).
// Declared here (before LifecycleRule, which embeds
// vector<LifeCycleTransition>); setExpiration body is VA-last
// below. setExpiration(const LifeCycleExpiration&) assigns the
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
    LifeCycleExpiration m_abortMultipartUpload; // +0x20 (8B, C1 @0x3604dc)
    std::vector<Tag> m_tags; // +0x28 (40)
    // +0x34 bool (was m_hasNoncurrentVersionExpiration here):
    // setExpiredObjectDeleteMarker @0x35b770 strb.w [this,#52]
    // stores its arg verbatim, hasExpiration @0x36054c ldrb.w
    // [this,#52] as third condition, C1 @0x3604dc strb 0 at +52.
    // Canonical name per lib_batch9_oss_dtors.cpp LifecycleRule
    // m_expiredObjectDeleteMarker (same setter evidence).
    bool m_expiredObjectDeleteMarker; // +0x34 (strb @0x35b770)
    uint8_t m_reserved35[3]; // +0x35..+0x37 alignment to expiration @+0x38
    LifeCycleExpiration m_noncurrentVersionExpiration; // +0x38 (8B, C1 at +56)
    std::vector<LifeCycleTransition> m_noncurrentVersionTransitions; // +0x40 (64)
};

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

// lib_batch9_oss_dtors_pic.cpp: _VBase (vptr) + p0_[52] + _M m0_,
// i.e. list at +0x38 (56) in stock layout. addCORSRule() below
// pushes at +56, confirming the list offset; bytes +0x04..+0x37
// stay opaque pad (no accessor in any TU evidences a named slot
// there), and the 4B word at +0x34 is not claimed as RequestPayer
// without a setRequestPayer body for this class in any TU.
// lib_batch9_oss_dtors.cpp: std::vector<Tag> tags_ at +0x00.
class Tagging {
public:
    void addTag(const Tag &v);
private:
    // Canonical name per lib_batch9_oss_dtors.cpp (m_tags_ +0x00).
    std::vector<Tag> m_tags_;
};

// ADDRESS: FIRMWAREEXE 0x0035dcdc
// SYMBOL: _ZN12AlibabaCloud3OSS7Tagging6addTagERKNS0_3TagE
void AlibabaCloud::OSS::Tagging::addTag(const Tag &v)
{
    m_tags_.push_back(v);
}

// LifeCycleTransition::setExpiration @0x003604a8 class-owned body
// (consolidated, VA-last): class declared before LifecycleRule
// above (dependency), sole body here at TU tail after
// LifecycleRule/Tagging, restoring VA monotonicity
// (35b720 < 35dcdc < 3604a8). Same TU/cflags (-O0).

// ADDRESS: FIRMWAREEXE 0x003604a8
// SYMBOL: _ZN12AlibabaCloud3OSS19LifeCycleTransition13setExpirationERKNS0_19LifeCycleExpirationE
void AlibabaCloud::OSS::LifeCycleTransition::setExpiration(const LifeCycleExpiration &v)
{
    m_expirationSlot = v;
}

// Size pins only: protected/private members cannot be
// offsetof'd outside their class in C++11; their offsets are
// already pinned by the RELOC bodies above (e.g. ServiceRequest
// setTransferProgress @0x2dd6fc stores at +0x1c, OssRequest
// bucket/key via Bucket()/Key() @0x2dc428/0x2dc4f4). Typedef-char
// form (TU lacks -std=gnu++11 static_assert per-row).
typedef char ServiceRequest_size_must_be_0x30[sizeof(ServiceRequest) == 0x30 ? 1 : -1];
typedef char OssRequest_size_must_be_0x38[sizeof(OssRequest) == 0x38 ? 1 : -1];
typedef char OssObjectRequest_size_must_be_0x40[sizeof(OssObjectRequest) == 0x40 ? 1 : -1];
typedef char TransferProgress_size_must_be_0x14[sizeof(TransferProgress) == 0x14 ? 1 : -1];

} // namespace OSS
} // namespace AlibabaCloud
