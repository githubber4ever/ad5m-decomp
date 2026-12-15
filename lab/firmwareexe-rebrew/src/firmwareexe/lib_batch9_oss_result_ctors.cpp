#include <stdint.h>
#include <stddef.h>
#include <string>
#include <memory>
#include <iostream>
#include <iterator>

// TU layout: library (AlibabaCloud OSS) Result ctors, -O0
// -std=gnu++11 -fno-exceptions per rebrew-functions.toml (78 file=
// bindings + 2 anchor-only symlink bodies below = 80 anchored
// bodies; no -ffunction-sections, no -fPIC) class-owned TU (consolidated:
// one TU for the whole Result family, not split by overload kind);
// class declarations in first-definition VA order (see below),
// bodies in strict VA order 0x00356828..0x00371704. Declarations
// precede bodies, so declaration order does not affect codegen;
// keeping it VA-ordered makes the file read as one class-owned TU
// instead of alphabetical blocks. Clusters by base (banner below):
// OssResult-derived bucket/object/list results, then
// OssObjectResult-derived object results interleaved in VA order
// (GetObjectAcl/Tagging, CopyObject, CompleteMultipartUpload,
// UploadPartCopy) -- VA order preserved, banners only.
// Every definition below is tagged LIBRARY in rebrew-functions.toml
// (aliyun-oss-cpp-sdk, third_party/aliyun-oss-cpp-sdk) -- none
// are first-party FlashForge FUNCTIONs. Do not merge across
// flag sets with lib_batch9_oss_ctors_cm*.cpp siblings (same -O0
// flags but different overload families: copy ctors there vs
// string/shared_ptr delegating ctors + operator= here) or with
// the -fPIC def_pic/dtors_pic siblings. Default ctors and
// operator=(string) are declared-only here, defined in the
// def_pic/dtors_pic TUs; this TU defines only the string and
// shared_ptr<std::iostream> delegating ctors (78 file= bindings;
// the 2 symlink bodies are anchor-only here, see banner below).
// Consolidation barrier (verified 2026-12-15): 78/78 file= toml
// rows flag-homogeneous -O0 -std=gnu++11 -fno-exceptions LIBRARY
// (test this TU: 80/80 RELOC byte-match; the 2 symlink rows are
// sourceless LIBRARY, no file= -- upstream
// sdk/src/model/{Create,Get}SymlinkResult.cc string ctors match
// these bodies, but upstream TU compile via match-lib needs the
// generated Config.h include path and yields no new VA);
// this file already is the single class-owned Result-family TU
// (decls in VA order, bodies strict VA order, 0 inversions).
// No cross-file merge is safe here: ctors_cm siblings hold
// different overload families (same flags, distinct rows) and
// def_pic/dtors_pic siblings are -fPIC -- absorbing either
// needs rebrew rehome writing rebrew-functions.toml, outside
// this lane's writable scope. Bodies stay put.
namespace AlibabaCloud {
namespace OSS {

// Stock bases per _ZTI* (.rodata sec15, .symtab/.rodata-verified):
// OssResult (8B root _ZTI...9OssResultE @0x3c02ec;
// _ZTV...9OssResultE @0x3c0498 16B = hdr{0,_ZTI@0x3c02ec} + slots
// D1@0x1d0a05/D0@0x1d0d71 thumb-tagged, .symtab VAs even) and
// OssObjectResult : OssResult (_ZTI...15OssObjectResultE @0x3c0314
// 12B, base word2=_ZTI...9OssResultE@0x3c02ec; _ZTV @0x3c04a8 16B =
// hdr{0,_ZTI@0x3c0314} + D1@0x1d0cbd/D0@0x1d0ddd thumb-tagged,
// .rodata-verified words 0x1d0cbd/0x1d0ddd). Every Result below derives
// from one of them (16B _ZTV, 12B _ZTI sec22 for the 40 derived
// classes below / sec15 for the two bases above, _ZTI word2 = base
// _ZTI -- symtab-verified here for all 42 derived Result classes
// (40 delegating-ctor classes + CreateSymlink/GetSymlink) plus
// OssObjectResult itself, ZTI base = _ZTI...9OssResultE);
// declaring them here (default ctor + virtual dtor declared-only,
// defined in def_pic/dtors_pic TUs) keeps delegating-ctor codegen
// (default-ctor call + operator=) identical while matching stock
// vtable/typeinfo slots.
// Canonical OssResult/OssObjectResult member offsets (same in
// oss_sdk.cpp / lib_batch7_oss_sdk.cpp / lib_batch9_oss_ctors_
// def_pic.cpp / lib_batch9_oss_dtors_pic.cpp; offsets verified
// against stock instructions (rebrew disassembly show):
//   OssResult: vptr+0x00, parseDone_ bool+0x04
//     (ParseDone ldrb [r3,#4] @0x315e3a; ctor strb 0,[this,#4]
//      @0x320afa), pad[3]+0x05, requestId_ std::string+0x08
//     (upstream OssResult.h spellings parseDone_/requestId_/
//      versionId_; cf. oss_sdk.cpp/lib_batch8_oss_outcome.cpp)
//     (RequestId adds r3,#8 @0x325416; ctor calls string ctor on
//      this+8 @0x320afe). Real std::string is 4B on ARM32 GCC 4.9.4
//      pre-C++11 ABI (cross-probe verified: sizeof==4, sizeof(A)
//      with vptr+bool+pad[3]+string==0x0c), so OssResult sizeof is
//      0x0c here too, not 0x18 -- matching the _M-stand-in siblings
//      and stock layout directly (no allocation/offset caveat).
//   OssObjectResult: OssResult + versionId_ at stock +0x0c
//     (VersionId adds r3,#0xc @0x32542e; here also +0x0c).
class OssResult {
public:
    OssResult();
    virtual ~OssResult();
    bool ParseDone();
    const std::string &RequestId() const;

private:
    bool parseDone_;          // +0x04 (upstream parseDone_)
    uint8_t pad_0x05[3]; // +0x05..0x07: explicit pad to requestId_ align 4 (sealed: ctor stores only flag+requestId, cf. lib_batch8_oss_outcome.cpp)
    std::string requestId_;   // +0x08 (upstream requestId_)
};
class OssObjectResult : public OssResult {
public:
    OssObjectResult();
    const std::string &VersionId() const;

private:
    std::string versionId_;   // +0x0c (upstream versionId_)
};

class ListBucketsResult : public OssResult {
public:
    ListBucketsResult();
    ListBucketsResult(const std::string &data);
    ListBucketsResult(const std::shared_ptr<std::iostream> &data);
    ListBucketsResult &operator=(const std::string &data);
};

class GetBucketStorageCapacityResult : public OssResult {
public:
    GetBucketStorageCapacityResult();
    GetBucketStorageCapacityResult(const std::string &data);
    GetBucketStorageCapacityResult(const std::shared_ptr<std::iostream> &data);
    GetBucketStorageCapacityResult &operator=(const std::string &data);
};

class GetBucketWormResult : public OssResult {
public:
    GetBucketWormResult();
    GetBucketWormResult(const std::string &data);
    GetBucketWormResult(const std::shared_ptr<std::iostream> &data);
    GetBucketWormResult &operator=(const std::string &data);
};

class GetBucketInventoryConfigurationResult : public OssResult {
public:
    GetBucketInventoryConfigurationResult();
    GetBucketInventoryConfigurationResult(const std::string &data);
    GetBucketInventoryConfigurationResult(const std::shared_ptr<std::iostream> &data);
    GetBucketInventoryConfigurationResult &operator=(const std::string &data);
};

class GetBucketInfoResult : public OssResult {
public:
    GetBucketInfoResult();
    GetBucketInfoResult(const std::string &data);
    GetBucketInfoResult(const std::shared_ptr<std::iostream> &data);
    GetBucketInfoResult &operator=(const std::string &data);
};

class GetBucketAclResult : public OssResult {
public:
    GetBucketAclResult();
    GetBucketAclResult(const std::string &data);
    GetBucketAclResult(const std::shared_ptr<std::iostream> &data);
    GetBucketAclResult &operator=(const std::string &data);
};

class GetBucketEncryptionResult : public OssResult {
public:
    GetBucketEncryptionResult();
    GetBucketEncryptionResult(const std::string &data);
    GetBucketEncryptionResult(const std::shared_ptr<std::iostream> &data);
    GetBucketEncryptionResult &operator=(const std::string &data);
};

class GetBucketRefererResult : public OssResult {
public:
    GetBucketRefererResult();
    GetBucketRefererResult(const std::string &data);
    GetBucketRefererResult(const std::shared_ptr<std::iostream> &data);
    GetBucketRefererResult &operator=(const std::string &data);
};

class GetBucketPaymentResult : public OssResult {
public:
    GetBucketPaymentResult();
    GetBucketPaymentResult(const std::string &data);
    GetBucketPaymentResult(const std::shared_ptr<std::iostream> &data);
    GetBucketPaymentResult &operator=(const std::string &data);
};

class GetBucketLifecycleResult : public OssResult {
public:
    GetBucketLifecycleResult();
    GetBucketLifecycleResult(const std::string &data);
    GetBucketLifecycleResult(const std::shared_ptr<std::iostream> &data);
    GetBucketLifecycleResult &operator=(const std::string &data);
};

class GetBucketStatResult : public OssResult {
public:
    GetBucketStatResult();
    GetBucketStatResult(const std::string &data);
    GetBucketStatResult(const std::shared_ptr<std::iostream> &data);
    GetBucketStatResult &operator=(const std::string &data);
};

class GetBucketCorsResult : public OssResult {
public:
    GetBucketCorsResult();
    GetBucketCorsResult(const std::string &data);
    GetBucketCorsResult(const std::shared_ptr<std::iostream> &data);
    GetBucketCorsResult &operator=(const std::string &data);
};

class GetBucketVersioningResult : public OssResult {
public:
    GetBucketVersioningResult();
    GetBucketVersioningResult(const std::string &data);
    GetBucketVersioningResult(const std::shared_ptr<std::iostream> &data);
    GetBucketVersioningResult &operator=(const std::string &data);
};

class GetBucketLocationResult : public OssResult {
public:
    GetBucketLocationResult();
    GetBucketLocationResult(const std::string &data);
    GetBucketLocationResult(const std::shared_ptr<std::iostream> &data);
    GetBucketLocationResult &operator=(const std::string &data);
};

class GetBucketTaggingResult : public OssResult {
public:
    GetBucketTaggingResult();
    GetBucketTaggingResult(const std::string &data);
    GetBucketTaggingResult(const std::shared_ptr<std::iostream> &data);
    GetBucketTaggingResult &operator=(const std::string &data);
};

class ListBucketInventoryConfigurationsResult : public OssResult {
public:
    ListBucketInventoryConfigurationsResult();
    ListBucketInventoryConfigurationsResult(const std::string &data);
    ListBucketInventoryConfigurationsResult(const std::shared_ptr<std::iostream> &data);
    ListBucketInventoryConfigurationsResult &operator=(const std::string &data);
};

class GetBucketPolicyResult : public OssResult {
public:
    GetBucketPolicyResult();
    GetBucketPolicyResult(const std::string &data);
    GetBucketPolicyResult(const std::shared_ptr<std::iostream> &data);
    GetBucketPolicyResult &operator=(const std::string &data);
};

class GetBucketLoggingResult : public OssResult {
public:
    GetBucketLoggingResult();
    GetBucketLoggingResult(const std::string &data);
    GetBucketLoggingResult(const std::shared_ptr<std::iostream> &data);
    GetBucketLoggingResult &operator=(const std::string &data);
};

class GetBucketWebsiteResult : public OssResult {
public:
    GetBucketWebsiteResult();
    GetBucketWebsiteResult(const std::string &data);
    GetBucketWebsiteResult(const std::shared_ptr<std::iostream> &data);
    GetBucketWebsiteResult &operator=(const std::string &data);
};

class GetBucketQosInfoResult : public OssResult {
public:
    GetBucketQosInfoResult();
    GetBucketQosInfoResult(const std::string &data);
    GetBucketQosInfoResult(const std::shared_ptr<std::iostream> &data);
    GetBucketQosInfoResult &operator=(const std::string &data);
};

class GetUserQosInfoResult : public OssResult {
public:
    GetUserQosInfoResult();
    GetUserQosInfoResult(const std::string &data);
    GetUserQosInfoResult(const std::shared_ptr<std::iostream> &data);
    GetUserQosInfoResult &operator=(const std::string &data);
};

class ListObjectVersionsResult : public OssResult {
public:
    ListObjectVersionsResult();
    ListObjectVersionsResult(const std::string &data);
    ListObjectVersionsResult(const std::shared_ptr<std::iostream> &data);
    ListObjectVersionsResult &operator=(const std::string &data);
};

class GetObjectAclResult : public OssObjectResult {
public:
    GetObjectAclResult();
    GetObjectAclResult(const std::string &data);
    GetObjectAclResult(const std::shared_ptr<std::iostream> &data);
    GetObjectAclResult &operator=(const std::string &data);
};

class GetObjectTaggingResult : public OssObjectResult {
public:
    GetObjectTaggingResult();
    GetObjectTaggingResult(const std::string &data);
    GetObjectTaggingResult(const std::shared_ptr<std::iostream> &data);
    GetObjectTaggingResult &operator=(const std::string &data);
};

class ListObjectsV2Result : public OssResult {
public:
    ListObjectsV2Result();
    ListObjectsV2Result(const std::string &data);
    ListObjectsV2Result(const std::shared_ptr<std::iostream> &data);
    ListObjectsV2Result &operator=(const std::string &data);
};

class DeleteObjectVersionsResult : public OssResult {
public:
    DeleteObjectVersionsResult();
    DeleteObjectVersionsResult(const std::string &data);
    DeleteObjectVersionsResult(const std::shared_ptr<std::iostream> &data);
    DeleteObjectVersionsResult &operator=(const std::string &data);
};

class DeleteObjectsResult : public OssResult {
public:
    DeleteObjectsResult();
    DeleteObjectsResult(const std::string &data);
    DeleteObjectsResult(const std::shared_ptr<std::iostream> &data);
    DeleteObjectsResult &operator=(const std::string &data);
};

class CopyObjectResult : public OssObjectResult {
public:
    CopyObjectResult();
    CopyObjectResult(const std::string &data);
    CopyObjectResult(const std::shared_ptr<std::iostream> &data);
    CopyObjectResult &operator=(const std::string &data);
};

class ListObjectsResult : public OssResult {
public:
    ListObjectsResult();
    ListObjectsResult(const std::string &data);
    ListObjectsResult(const std::shared_ptr<std::iostream> &data);
    ListObjectsResult &operator=(const std::string &data);
};

class ListMultipartUploadsResult : public OssResult {
public:
    ListMultipartUploadsResult();
    ListMultipartUploadsResult(const std::string &data);
    ListMultipartUploadsResult(const std::shared_ptr<std::iostream> &data);
    ListMultipartUploadsResult &operator=(const std::string &data);
};

class CompleteMultipartUploadResult : public OssObjectResult {
public:
    CompleteMultipartUploadResult();
    CompleteMultipartUploadResult(const std::string &data);
    CompleteMultipartUploadResult &operator=(const std::string &data);
};

class InitiateMultipartUploadResult : public OssResult {
public:
    InitiateMultipartUploadResult();
    InitiateMultipartUploadResult(const std::string &data);
    InitiateMultipartUploadResult(const std::shared_ptr<std::iostream> &data);
    InitiateMultipartUploadResult &operator=(const std::string &data);
};

class UploadPartCopyResult : public OssObjectResult {
public:
    UploadPartCopyResult();
    UploadPartCopyResult(const std::string &data);
    UploadPartCopyResult &operator=(const std::string &data);
};

class ListPartsResult : public OssResult {
public:
    ListPartsResult();
    ListPartsResult(const std::string &data);
    ListPartsResult(const std::shared_ptr<std::iostream> &data);
    ListPartsResult &operator=(const std::string &data);
};

class PutLiveChannelResult : public OssResult {
public:
    PutLiveChannelResult();
    PutLiveChannelResult(const std::string &data);
    PutLiveChannelResult(const std::shared_ptr<std::iostream> &data);
    PutLiveChannelResult &operator=(const std::string &data);
};

class ListLiveChannelResult : public OssResult {
public:
    ListLiveChannelResult();
    ListLiveChannelResult(const std::string &data);
    ListLiveChannelResult(const std::shared_ptr<std::iostream> &data);
    ListLiveChannelResult &operator=(const std::string &data);
};

class GetLiveChannelStatResult : public OssResult {
public:
    GetLiveChannelStatResult();
    GetLiveChannelStatResult(const std::string &data);
    GetLiveChannelStatResult(const std::shared_ptr<std::iostream> &data);
    GetLiveChannelStatResult &operator=(const std::string &data);
};

class GetLiveChannelInfoResult : public OssResult {
public:
    GetLiveChannelInfoResult();
    GetLiveChannelInfoResult(const std::string &data);
    GetLiveChannelInfoResult(const std::shared_ptr<std::iostream> &data);
    GetLiveChannelInfoResult &operator=(const std::string &data);
};

class GetLiveChannelHistoryResult : public OssResult {
public:
    GetLiveChannelHistoryResult();
    GetLiveChannelHistoryResult(const std::string &data);
    GetLiveChannelHistoryResult(const std::shared_ptr<std::iostream> &data);
    GetLiveChannelHistoryResult &operator=(const std::string &data);
};

class GetVodPlaylistResult : public OssResult {
public:
    GetVodPlaylistResult();
    GetVodPlaylistResult(const std::string &data);
    GetVodPlaylistResult(const std::shared_ptr<std::iostream> &data);
    GetVodPlaylistResult &operator=(const std::string &data);
};

// Symlink results are the exception to the no-member rule below:
// stock string ctors initialize members directly (etag_ at
// OssObjectResult+0x10: adds r3,#16 @0x369cae; symlink_/etag_ at
// #16/#20 @0x369eb6/0x369ec2), upstream CreateSymlinkResult.cc /
// GetSymlinkResult.cc member-init pattern, -fPIC GOT vptr load.
// Attribution: these two VAs are recorded sourceless LIBRARY
// (-fPIC match, no file= row) while the other 78 in this TU are
// -O0 non-PIC file= rows; bodies here still byte-match (RELOC)
// under this TU's recorded cflags, do not "fix" by splitting
// unless the toml rows are rebound via rebrew match-lib --apply.
std::string TrimQuotes(const char *source);

class CreateSymlinkResult : public OssObjectResult {
public:
    CreateSymlinkResult();
    CreateSymlinkResult(const std::string &etag);

private:
    std::string etag_; // +0x10
};

class GetSymlinkResult : public OssObjectResult {
public:
    GetSymlinkResult();
    GetSymlinkResult(const std::string &symlink, const std::string &etag);

private:
    std::string symlink_; // +0x10
    std::string etag_;    // +0x14
};

// Offset-verified sizeof pins (ARM32): OssResult 0x0c
// (parseDone_+0x04 ldrb @0x315e3a, requestId_+0x08 adds @0x325416);
// OssObjectResult 0x10 (versionId_+0x0c adds @0x32542e).
// Member offsets (+0x04/+0x08/+0x0c) pinned by instructions cited above;
// private-member offsetof is ill-formed here, so sizeof pins only.
// C-array typedef; no code emitted. Derived Result classes add no
// members in this TU (canonical members live in def_pic/dtors_pic
// TUs under -fPIC; do not merge flag sets): every derived sizeof
// equals its base here, pinning that this TU adds no layout drift.
typedef char oss_assert_ossresult_size[(sizeof(OssResult) == 0x0c) ? 1 : -1];
typedef char oss_assert_ossobjectresult_size[(sizeof(OssObjectResult) == 0x10) ? 1 : -1];
typedef char oss_assert_listbuckets_size[(sizeof(ListBucketsResult) == 0x0c) ? 1 : -1];
typedef char oss_assert_getobjectacl_size[(sizeof(GetObjectAclResult) == 0x10) ? 1 : -1];
typedef char oss_assert_copyobject_size[(sizeof(CopyObjectResult) == 0x10) ? 1 : -1];
typedef char oss_assert_completemultipart_size[(sizeof(CompleteMultipartUploadResult) == 0x10) ? 1 : -1];
typedef char oss_assert_uploadpartcopy_size[(sizeof(UploadPartCopyResult) == 0x10) ? 1 : -1];
// Symlink exception above adds members: CreateSymlinkResult
// 0x14 (etag_ @+0x10, adds r3,#16 @0x369cae), GetSymlinkResult
// 0x18 (symlink_ @+0x10, etag_ @+0x14; adds #16/#20 @0x369eb6/
// 0x369ec2). Stock _ZTI word2 = _ZTI...15OssObjectResultE for both.
typedef char oss_assert_createsymlink_size[(sizeof(CreateSymlinkResult) == 0x14) ? 1 : -1];
typedef char oss_assert_getsymlink_size[(sizeof(GetSymlinkResult) == 0x18) ? 1 : -1];

// --- bodies: string + shared_ptr<std::iostream> delegating ctors, VA order ---
// 80 ADDRESS anchors = 42 derived classes with bodies here
// (38 x string+shared_ptr pairs = 76, plus string-only
// CompleteMultipartUploadResult and UploadPartCopyResult = 2,
// plus symlink singletons CreateSymlinkResult/GetSymlinkResult
// = 2; OssResult/OssObjectResult bases have no bodies in this TU).
// Of the 80 anchors, 78 carry file= rows bound to this TU in
// rebrew-functions.toml; the 2 symlink anchors are sourceless
// LIBRARY rows (-fPIC, no file=) whose bodies still RELOC-match
// under this TU's -O0 non-PIC flags (see class note above).
// Default ctors + operator=(string) stay declared-only here
// (def_pic / dtors_pic TUs, -fPIC -- do not merge across flag sets).

// --- OssResult-derived (bucket results et al.), VA order ---

// ADDRESS: FIRMWAREEXE 0x00356828
// SYMBOL: _ZN12AlibabaCloud3OSS17ListBucketsResultC1ERKSs
AlibabaCloud::OSS::ListBucketsResult::ListBucketsResult(const std::string &data) : ListBucketsResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035684c
// SYMBOL: _ZN12AlibabaCloud3OSS17ListBucketsResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::ListBucketsResult::ListBucketsResult(const std::shared_ptr<std::iostream> &data) : ListBucketsResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x00357484
// SYMBOL: _ZN12AlibabaCloud3OSS30GetBucketStorageCapacityResultC1ERKSs
AlibabaCloud::OSS::GetBucketStorageCapacityResult::GetBucketStorageCapacityResult(const std::string &data) : GetBucketStorageCapacityResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x003574a8
// SYMBOL: _ZN12AlibabaCloud3OSS30GetBucketStorageCapacityResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetBucketStorageCapacityResult::GetBucketStorageCapacityResult(const std::shared_ptr<std::iostream> &data) : GetBucketStorageCapacityResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x003576f0
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketWormResultC1ERKSs
AlibabaCloud::OSS::GetBucketWormResult::GetBucketWormResult(const std::string &data) : GetBucketWormResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x00357714
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketWormResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetBucketWormResult::GetBucketWormResult(const std::shared_ptr<std::iostream> &data) : GetBucketWormResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x00357a3c
// SYMBOL: _ZN12AlibabaCloud3OSS37GetBucketInventoryConfigurationResultC1ERKSs
AlibabaCloud::OSS::GetBucketInventoryConfigurationResult::GetBucketInventoryConfigurationResult(const std::string &data) : GetBucketInventoryConfigurationResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x00357a60
// SYMBOL: _ZN12AlibabaCloud3OSS37GetBucketInventoryConfigurationResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetBucketInventoryConfigurationResult::GetBucketInventoryConfigurationResult(const std::shared_ptr<std::iostream> &data) : GetBucketInventoryConfigurationResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035955c
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketInfoResultC1ERKSs
AlibabaCloud::OSS::GetBucketInfoResult::GetBucketInfoResult(const std::string &data) : GetBucketInfoResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x00359580
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketInfoResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetBucketInfoResult::GetBucketInfoResult(const std::shared_ptr<std::iostream> &data) : GetBucketInfoResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x00359e90
// SYMBOL: _ZN12AlibabaCloud3OSS18GetBucketAclResultC1ERKSs
AlibabaCloud::OSS::GetBucketAclResult::GetBucketAclResult(const std::string &data) : GetBucketAclResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x00359eb4
// SYMBOL: _ZN12AlibabaCloud3OSS18GetBucketAclResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetBucketAclResult::GetBucketAclResult(const std::shared_ptr<std::iostream> &data) : GetBucketAclResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035a218
// SYMBOL: _ZN12AlibabaCloud3OSS25GetBucketEncryptionResultC1ERKSs
AlibabaCloud::OSS::GetBucketEncryptionResult::GetBucketEncryptionResult(const std::string &data) : GetBucketEncryptionResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035a23c
// SYMBOL: _ZN12AlibabaCloud3OSS25GetBucketEncryptionResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetBucketEncryptionResult::GetBucketEncryptionResult(const std::shared_ptr<std::iostream> &data) : GetBucketEncryptionResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035a4d8
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketRefererResultC1ERKSs
AlibabaCloud::OSS::GetBucketRefererResult::GetBucketRefererResult(const std::string &data) : GetBucketRefererResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035a4fc
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketRefererResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetBucketRefererResult::GetBucketRefererResult(const std::shared_ptr<std::iostream> &data) : GetBucketRefererResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035a7e8
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketPaymentResultC1ERKSs
AlibabaCloud::OSS::GetBucketPaymentResult::GetBucketPaymentResult(const std::string &data) : GetBucketPaymentResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035a80c
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketPaymentResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetBucketPaymentResult::GetBucketPaymentResult(const std::shared_ptr<std::iostream> &data) : GetBucketPaymentResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035aa38
// SYMBOL: _ZN12AlibabaCloud3OSS24GetBucketLifecycleResultC1ERKSs
AlibabaCloud::OSS::GetBucketLifecycleResult::GetBucketLifecycleResult(const std::string &data) : GetBucketLifecycleResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035aa5c
// SYMBOL: _ZN12AlibabaCloud3OSS24GetBucketLifecycleResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetBucketLifecycleResult::GetBucketLifecycleResult(const std::shared_ptr<std::iostream> &data) : GetBucketLifecycleResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035cc24
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketStatResultC1ERKSs
AlibabaCloud::OSS::GetBucketStatResult::GetBucketStatResult(const std::string &data) : GetBucketStatResult() {
    *this = data;
}

// default ctor @0x35cbc8 (92B, -O2/-fPIC shape: GOT vtable
// +8 store after base call, 3x strd zero @+16/+24/+32) is not
// defined here: this TU is -O0 non-PIC (candidate 80B, direct
// vtable word). Belongs with def_pic siblings (out of scope);
// declared-only above matches sibling Result defaults.

// ADDRESS: FIRMWAREEXE 0x0035cc48
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketStatResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetBucketStatResult::GetBucketStatResult(const std::shared_ptr<std::iostream> &data) : GetBucketStatResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035cf20
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketCorsResultC1ERKSs
AlibabaCloud::OSS::GetBucketCorsResult::GetBucketCorsResult(const std::string &data) : GetBucketCorsResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035cf44
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketCorsResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetBucketCorsResult::GetBucketCorsResult(const std::shared_ptr<std::iostream> &data) : GetBucketCorsResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035d4f4
// SYMBOL: _ZN12AlibabaCloud3OSS25GetBucketVersioningResultC1ERKSs
AlibabaCloud::OSS::GetBucketVersioningResult::GetBucketVersioningResult(const std::string &data) : GetBucketVersioningResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035d518
// SYMBOL: _ZN12AlibabaCloud3OSS25GetBucketVersioningResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetBucketVersioningResult::GetBucketVersioningResult(const std::shared_ptr<std::iostream> &data) : GetBucketVersioningResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035d744
// SYMBOL: _ZN12AlibabaCloud3OSS23GetBucketLocationResultC1ERKSs
AlibabaCloud::OSS::GetBucketLocationResult::GetBucketLocationResult(const std::string &data) : GetBucketLocationResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035d768
// SYMBOL: _ZN12AlibabaCloud3OSS23GetBucketLocationResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetBucketLocationResult::GetBucketLocationResult(const std::shared_ptr<std::iostream> &data) : GetBucketLocationResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035d974
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketTaggingResultC1ERKSs
AlibabaCloud::OSS::GetBucketTaggingResult::GetBucketTaggingResult(const std::string &data) : GetBucketTaggingResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035d998
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketTaggingResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetBucketTaggingResult::GetBucketTaggingResult(const std::shared_ptr<std::iostream> &data) : GetBucketTaggingResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035ddcc
// SYMBOL: _ZN12AlibabaCloud3OSS39ListBucketInventoryConfigurationsResultC1ERKSs
AlibabaCloud::OSS::ListBucketInventoryConfigurationsResult::ListBucketInventoryConfigurationsResult(const std::string &data) : ListBucketInventoryConfigurationsResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035ddf0
// SYMBOL: _ZN12AlibabaCloud3OSS39ListBucketInventoryConfigurationsResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::ListBucketInventoryConfigurationsResult::ListBucketInventoryConfigurationsResult(const std::shared_ptr<std::iostream> &data) : ListBucketInventoryConfigurationsResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035efec
// SYMBOL: _ZN12AlibabaCloud3OSS21GetBucketPolicyResultC1ERKSs
AlibabaCloud::OSS::GetBucketPolicyResult::GetBucketPolicyResult(const std::string &data) : GetBucketPolicyResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035f010
// SYMBOL: _ZN12AlibabaCloud3OSS21GetBucketPolicyResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetBucketPolicyResult::GetBucketPolicyResult(const std::shared_ptr<std::iostream> &data) : GetBucketPolicyResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035f1b0
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketLoggingResultC1ERKSs
AlibabaCloud::OSS::GetBucketLoggingResult::GetBucketLoggingResult(const std::string &data) : GetBucketLoggingResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035f1d4
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketLoggingResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetBucketLoggingResult::GetBucketLoggingResult(const std::shared_ptr<std::iostream> &data) : GetBucketLoggingResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035f47c
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketWebsiteResultC1ERKSs
AlibabaCloud::OSS::GetBucketWebsiteResult::GetBucketWebsiteResult(const std::string &data) : GetBucketWebsiteResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035f4a0
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketWebsiteResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetBucketWebsiteResult::GetBucketWebsiteResult(const std::shared_ptr<std::iostream> &data) : GetBucketWebsiteResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035f760
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketQosInfoResultC1ERKSs
AlibabaCloud::OSS::GetBucketQosInfoResult::GetBucketQosInfoResult(const std::string &data) : GetBucketQosInfoResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035f784
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketQosInfoResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetBucketQosInfoResult::GetBucketQosInfoResult(const std::shared_ptr<std::iostream> &data) : GetBucketQosInfoResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035fe6c
// SYMBOL: _ZN12AlibabaCloud3OSS20GetUserQosInfoResultC1ERKSs
AlibabaCloud::OSS::GetUserQosInfoResult::GetUserQosInfoResult(const std::string &data) : GetUserQosInfoResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035fe90
// SYMBOL: _ZN12AlibabaCloud3OSS20GetUserQosInfoResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetUserQosInfoResult::GetUserQosInfoResult(const std::shared_ptr<std::iostream> &data) : GetUserQosInfoResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0036118c
// SYMBOL: _ZN12AlibabaCloud3OSS24ListObjectVersionsResultC1ERKSs
AlibabaCloud::OSS::ListObjectVersionsResult::ListObjectVersionsResult(const std::string &data) : ListObjectVersionsResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x003611b0
// SYMBOL: _ZN12AlibabaCloud3OSS24ListObjectVersionsResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::ListObjectVersionsResult::ListObjectVersionsResult(const std::shared_ptr<std::iostream> &data) : ListObjectVersionsResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// --- OssObjectResult-derived (GetObjectAcl/GetObjectTagging), VA order ---

// ADDRESS: FIRMWAREEXE 0x00363150
// SYMBOL: _ZN12AlibabaCloud3OSS18GetObjectAclResultC1ERKSs
AlibabaCloud::OSS::GetObjectAclResult::GetObjectAclResult(const std::string &data) : GetObjectAclResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x00363174
// SYMBOL: _ZN12AlibabaCloud3OSS18GetObjectAclResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetObjectAclResult::GetObjectAclResult(const std::shared_ptr<std::iostream> &data) : GetObjectAclResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x00363580
// SYMBOL: _ZN12AlibabaCloud3OSS22GetObjectTaggingResultC1ERKSs
AlibabaCloud::OSS::GetObjectTaggingResult::GetObjectTaggingResult(const std::string &data) : GetObjectTaggingResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x003635a4
// SYMBOL: _ZN12AlibabaCloud3OSS22GetObjectTaggingResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetObjectTaggingResult::GetObjectTaggingResult(const std::shared_ptr<std::iostream> &data) : GetObjectTaggingResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// --- OssResult-derived (ListObjectsV2/DeleteObjectVersions/DeleteObjects), VA order ---

// ADDRESS: FIRMWAREEXE 0x00363a14
// SYMBOL: _ZN12AlibabaCloud3OSS19ListObjectsV2ResultC1ERKSs
AlibabaCloud::OSS::ListObjectsV2Result::ListObjectsV2Result(const std::string &data) : ListObjectsV2Result() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x00363a38
// SYMBOL: _ZN12AlibabaCloud3OSS19ListObjectsV2ResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::ListObjectsV2Result::ListObjectsV2Result(const std::shared_ptr<std::iostream> &data) : ListObjectsV2Result() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x00364b64
// SYMBOL: _ZN12AlibabaCloud3OSS26DeleteObjectVersionsResultC1ERKSs
AlibabaCloud::OSS::DeleteObjectVersionsResult::DeleteObjectVersionsResult(const std::string &data) : DeleteObjectVersionsResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x00364b88
// SYMBOL: _ZN12AlibabaCloud3OSS26DeleteObjectVersionsResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::DeleteObjectVersionsResult::DeleteObjectVersionsResult(const std::shared_ptr<std::iostream> &data) : DeleteObjectVersionsResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x00365ca8
// SYMBOL: _ZN12AlibabaCloud3OSS19DeleteObjectsResultC1ERKSs
AlibabaCloud::OSS::DeleteObjectsResult::DeleteObjectsResult(const std::string &data) : DeleteObjectsResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x00365ccc
// SYMBOL: _ZN12AlibabaCloud3OSS19DeleteObjectsResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::DeleteObjectsResult::DeleteObjectsResult(const std::shared_ptr<std::iostream> &data) : DeleteObjectsResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// --- OssObjectResult-derived (CopyObject), VA order ---

// ADDRESS: FIRMWAREEXE 0x003684a8
// SYMBOL: _ZN12AlibabaCloud3OSS16CopyObjectResultC1ERKSs
AlibabaCloud::OSS::CopyObjectResult::CopyObjectResult(const std::string &data) : CopyObjectResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x003684cc
// SYMBOL: _ZN12AlibabaCloud3OSS16CopyObjectResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::CopyObjectResult::CopyObjectResult(const std::shared_ptr<std::iostream> &data) : CopyObjectResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// --- OssResult-derived (ListObjects/ListMultipartUploads), VA order ---

// ADDRESS: FIRMWAREEXE 0x00369158
// SYMBOL: _ZN12AlibabaCloud3OSS17ListObjectsResultC1ERKSs
AlibabaCloud::OSS::ListObjectsResult::ListObjectsResult(const std::string &data) : ListObjectsResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0036917c
// SYMBOL: _ZN12AlibabaCloud3OSS17ListObjectsResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::ListObjectsResult::ListObjectsResult(const std::shared_ptr<std::iostream> &data) : ListObjectsResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// --- OssObjectResult-derived (CreateSymlink/GetSymlink), VA order ---
// Symlink singletons (sourceless -fPIC LIBRARY rows, see class
// note): VA-interleaved between ListObjects and
// ListMultipartUploads, grouped here by base class only.

// ADDRESS: FIRMWAREEXE 0x00369c84
// SYMBOL: _ZN12AlibabaCloud3OSS19CreateSymlinkResultC1ERKSs
AlibabaCloud::OSS::CreateSymlinkResult::CreateSymlinkResult(const std::string &etag) : OssObjectResult(), etag_(TrimQuotes(etag.c_str())) {
}

// ADDRESS: FIRMWAREEXE 0x00369e94
// SYMBOL: _ZN12AlibabaCloud3OSS16GetSymlinkResultC1ERKSsS3_
AlibabaCloud::OSS::GetSymlinkResult::GetSymlinkResult(const std::string &symlink, const std::string &etag) : OssObjectResult(), symlink_(symlink), etag_(etag) {
}

// ADDRESS: FIRMWAREEXE 0x0036ad5c
// SYMBOL: _ZN12AlibabaCloud3OSS26ListMultipartUploadsResultC1ERKSs
AlibabaCloud::OSS::ListMultipartUploadsResult::ListMultipartUploadsResult(const std::string &data) : ListMultipartUploadsResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0036ad80
// SYMBOL: _ZN12AlibabaCloud3OSS26ListMultipartUploadsResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::ListMultipartUploadsResult::ListMultipartUploadsResult(const std::shared_ptr<std::iostream> &data) : ListMultipartUploadsResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// --- OssObjectResult-derived (CompleteMultipartUpload), VA order ---

// ADDRESS: FIRMWAREEXE 0x0036bed8
// SYMBOL: _ZN12AlibabaCloud3OSS29CompleteMultipartUploadResultC1ERKSs
AlibabaCloud::OSS::CompleteMultipartUploadResult::CompleteMultipartUploadResult(const std::string &data) : CompleteMultipartUploadResult() {
    *this = data;
}

// --- OssResult-derived (InitiateMultipartUpload), VA order ---

// ADDRESS: FIRMWAREEXE 0x0036cdb8
// SYMBOL: _ZN12AlibabaCloud3OSS29InitiateMultipartUploadResultC1ERKSs
AlibabaCloud::OSS::InitiateMultipartUploadResult::InitiateMultipartUploadResult(const std::string &data) : InitiateMultipartUploadResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0036cddc
// SYMBOL: _ZN12AlibabaCloud3OSS29InitiateMultipartUploadResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::InitiateMultipartUploadResult::InitiateMultipartUploadResult(const std::shared_ptr<std::iostream> &data) : InitiateMultipartUploadResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// --- OssObjectResult-derived (UploadPartCopy), VA order ---

// ADDRESS: FIRMWAREEXE 0x0036dfb8
// SYMBOL: _ZN12AlibabaCloud3OSS20UploadPartCopyResultC1ERKSs
AlibabaCloud::OSS::UploadPartCopyResult::UploadPartCopyResult(const std::string &data) : UploadPartCopyResult() {
    *this = data;
}

// --- OssResult-derived (ListParts/PutLiveChannel/et al.), VA order ---

// ADDRESS: FIRMWAREEXE 0x0036e404
// SYMBOL: _ZN12AlibabaCloud3OSS15ListPartsResultC1ERKSs
AlibabaCloud::OSS::ListPartsResult::ListPartsResult(const std::string &data) : ListPartsResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0036e428
// SYMBOL: _ZN12AlibabaCloud3OSS15ListPartsResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::ListPartsResult::ListPartsResult(const std::shared_ptr<std::iostream> &data) : ListPartsResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0036efc8
// SYMBOL: _ZN12AlibabaCloud3OSS20PutLiveChannelResultC1ERKSs
AlibabaCloud::OSS::PutLiveChannelResult::PutLiveChannelResult(const std::string &data) : PutLiveChannelResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0036efec
// SYMBOL: _ZN12AlibabaCloud3OSS20PutLiveChannelResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::PutLiveChannelResult::PutLiveChannelResult(const std::shared_ptr<std::iostream> &data) : PutLiveChannelResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0036f2e4
// SYMBOL: _ZN12AlibabaCloud3OSS21ListLiveChannelResultC1ERKSs
AlibabaCloud::OSS::ListLiveChannelResult::ListLiveChannelResult(const std::string &data) : ListLiveChannelResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0036f308
// SYMBOL: _ZN12AlibabaCloud3OSS21ListLiveChannelResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::ListLiveChannelResult::ListLiveChannelResult(const std::shared_ptr<std::iostream> &data) : ListLiveChannelResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x003700fc
// SYMBOL: _ZN12AlibabaCloud3OSS24GetLiveChannelStatResultC1ERKSs
AlibabaCloud::OSS::GetLiveChannelStatResult::GetLiveChannelStatResult(const std::string &data) : GetLiveChannelStatResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x00370120
// SYMBOL: _ZN12AlibabaCloud3OSS24GetLiveChannelStatResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetLiveChannelStatResult::GetLiveChannelStatResult(const std::shared_ptr<std::iostream> &data) : GetLiveChannelStatResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x00370828
// SYMBOL: _ZN12AlibabaCloud3OSS24GetLiveChannelInfoResultC1ERKSs
AlibabaCloud::OSS::GetLiveChannelInfoResult::GetLiveChannelInfoResult(const std::string &data) : GetLiveChannelInfoResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0037084c
// SYMBOL: _ZN12AlibabaCloud3OSS24GetLiveChannelInfoResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetLiveChannelInfoResult::GetLiveChannelInfoResult(const std::shared_ptr<std::iostream> &data) : GetLiveChannelInfoResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x00370cdc
// SYMBOL: _ZN12AlibabaCloud3OSS27GetLiveChannelHistoryResultC1ERKSs
AlibabaCloud::OSS::GetLiveChannelHistoryResult::GetLiveChannelHistoryResult(const std::string &data) : GetLiveChannelHistoryResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x00370d00
// SYMBOL: _ZN12AlibabaCloud3OSS27GetLiveChannelHistoryResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetLiveChannelHistoryResult::GetLiveChannelHistoryResult(const std::shared_ptr<std::iostream> &data) : GetLiveChannelHistoryResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x003716e0
// SYMBOL: _ZN12AlibabaCloud3OSS20GetVodPlaylistResultC1ERKSs
AlibabaCloud::OSS::GetVodPlaylistResult::GetVodPlaylistResult(const std::string &data) : GetVodPlaylistResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x00371704
// SYMBOL: _ZN12AlibabaCloud3OSS20GetVodPlaylistResultC1ERKSt10shared_ptrISdE
AlibabaCloud::OSS::GetVodPlaylistResult::GetVodPlaylistResult(const std::shared_ptr<std::iostream> &data) : GetVodPlaylistResult() {
    std::istreambuf_iterator<char> isb(*data.get());
    std::istreambuf_iterator<char> end;
    std::string str(isb, end);
    *this = str;
}

} // namespace OSS
} // namespace AlibabaCloud
