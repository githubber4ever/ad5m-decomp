#ifndef _GLIBCXX_USE_CXX11_ABI
#define _GLIBCXX_USE_CXX11_ABI 0
#endif
#include <stdint.h>
#include <stddef.h>
#include <string>
#include <map>
#include <vector>
#include <list>
#include <functional>
#include <ios>

// Consolidated TU: AlibabaCloud::OSS non-virtual destructors (D1) at
// -O0 -std=gnu++11 -fno-exceptions (non-PIC), class-grouped in VA
// order (0x002d7bc4..0x0035f120, 25 bound VAs = 25 ADDRESS anchors);
// each class definition travels with its dtor body so member-dtor
// calls keep stock offsets. Upstream grouping: the 25 D1 bodies
// span 8 upstream TUs (OssClientImpl.cc 13, OssClient.cc 5,
// PutObjectRequest.cc 2, CurlHttpClient.cc/Url.cc/
// ThreadExecutor.cc/SignUtils.cc/Bucket.cc 1 each) sharing
// these -O0 non-PIC flags; grouped here by class, not stock TU.
// (WEAK globals carry no STT_FILE/DWARF CU in firmwareExe, so
// this split is not readelf-verifiable from the binary alone.)
// Flag split stays separate:
// lib_batch9_oss_dtors_pic.cpp holds the -fPIC subset (103 VAs) and
// lib_batch8_oss_dtors.cpp the deleting-destructor (D0) subset
// (116 VAs, no ADDRESS anchors); do not merge across -fPIC or
// D0/D1 splits, and do not merge with -O2 Qt TUs (imcompatible flags).

// Qt 4.8.6 qMetaTypeDeleteHelper / qMetaTypeConstructHelper
// instantiations (0x0005dbe8..0x0005dc4c last start, ends
// 0x0005dc66, stock mainWindow.cpp TU, WEAK) are bound in
// rebrew-functions.toml to ff_batch8_app_helpers.cpp (-O2);
// their byte-identical bodies stay
// only there. This TU is AlibabaCloud::OSS dtors at
// -O0 -fno-exceptions, so duplicating them here would emit the
// same weak symbols from an incompatible-flag TU.
// Attribution: all 25 bound rows are LIBRARY
// aliyun-oss-cpp-sdk (master) in rebrew-functions.toml (RELOC,
// 1346B, third_party/aliyun-oss-cpp-sdk), never first-party
// FUNCTION. The caseInsensitiveLess 0x2d7ab4 (216B RELOC) and
// caseSensitiveLess 0x2db66c (30B RELOC) comparators declared
// below are likewise sourceless LIBRARY (note aliyun-oss-cpp-sdk,
// -O0 -fPIC) — declaration-only here, never define inline.
// Consolidation re-verified 2026-12-15: 25 D1 bodies span 8 upstream
// TUs but share -O0 non-PIC flags and are WEAK (no STT_FILE), so
// splitting by upstream TU is unverifiable from the binary; the
// -fPIC (lib_batch9_oss_dtors_pic.cpp) and D0
// (lib_batch8_oss_dtors.cpp) splits stay separate. No move.
// LIBRARY re-probe 2026-12-15 (rebrew 6.154.0, --dry-run --json):
// aliyun-oss-sdk single-TU probe (model/Bucket.cc -O0 -fPIC
// -fno-exceptions) matched its 2 D1 rows here, already LIBRARY;
// sibling probes tinyxml2.cpp 357/-O0 -fPIC and jsoncpp.cpp
// 1189/-O0 -fPIC likewise all already LIBRARY, 0 new. The 25 rows
// here stay LIBRARY aliyun-oss-cpp-sdk (master), never FUNCTION;
// caseInsensitive/caseSensitiveLess stay declaration-only (above).

namespace AlibabaCloud {
namespace OSS {

// Declaration only: real bodies are sourceless match-lib LIBRARY entries
// (caseInsensitiveLess 0x002d7ab4/216 B, caseSensitiveLess 0x002db66c/30 B).
// An inline `a < b` body here would emit a wrong weak definition for the
// case-insensitive comparator if ever instantiated.
struct caseInsensitiveLess {
    bool operator()(const std::string &a, const std::string &b) const;
};

struct caseSensitiveLess {
    bool operator()(const std::string &a, const std::string &b) const;
};

typedef std::map<std::string, std::string, caseInsensitiveLess> MapCI;
typedef std::map<std::string, std::string, caseSensitiveLess> MapCS;

// Http::Method enumerators (lib_batch9_oss_methods.cpp:614).
namespace Http {
enum Method { HttpMethod_Get, HttpMethod_Head, HttpMethod_Post,
              HttpMethod_Put, HttpMethod_Delete, HttpMethod_Connect,
              HttpMethod_Options, HttpMethod_Patch, HttpMethod_Trace };
}
// RuleStatus (lib_batch9_oss_methods.cpp / lib_batch8_oss_sdk.cpp).
enum RuleStatus { RuleStatus_Enabled = 0, RuleStatus_Disabled = 1 };
// StorageClass (upstream oss/Types.h; batch7 LifeCycleTransition::StorageClass).
enum StorageClass { StorageClass_Standard = 0, StorageClass_IA = 1,
                    StorageClass_Archive = 2, StorageClass_ColdArchive = 3 };

// TransferProgressD1 @0x2d7bc4 bl _ZNSt8functionIFvjxxPvEED1Ev (+0x00)
// (disasm-verified: bl 0x2d7ba8 at 0x2d7bd0; FvjxxPv = function<void
// (size_t,int64_t,int64_t,void*)>, upstream Types.h
// TransferProgressHandler; the former void(ulong,long,long,void*)
// spelling mangles FvmllPv, 0 hits in .symtab vs 32 for FvjxxPv).
// 20B total: std::function(16B) + void* UserData (cf.
// lib_batch9_oss_dtors_pic.cpp / oss_sdk.cpp TransferProgress).
// No _M/_VBase member type: no _ZTV/_ZTI/_ZN..._VBase in .symtab
// (cf. PIC TU note), and _ZN12AlibabaCloud3OSS2_MD1Ev absent from
// .symtab (grep 0); unused here.
class TransferProgress {
public:
    ~TransferProgress();
private:
    std::function<void(size_t, int64_t, int64_t, void *)> m_handler_; // +0x00
    void *m_userData_;                                                 // +0x10
};
// ADDRESS: FIRMWAREEXE 0x002d7bc4
// SYMBOL: _ZN12AlibabaCloud3OSS16TransferProgressD1Ev
AlibabaCloud::OSS::TransferProgress::~TransferProgress() {}

class ObjectMetaData {
public:
    ~ObjectMetaData();
private:
    MapCI m_userMetaData_;  // +0x00 (lib_batch7_oss_sdk.cpp UserMetaData)
    MapCI m_httpMetaData_;  // +0x18 (lib_batch7_oss_sdk.cpp HttpMetaData)
};
// ADDRESS: FIRMWAREEXE 0x002d7dd0
// SYMBOL: _ZN12AlibabaCloud3OSS14ObjectMetaDataD1Ev
AlibabaCloud::OSS::ObjectMetaData::~ObjectMetaData() {}

class GeneratePresignedUrlRequest {
public:
    ~GeneratePresignedUrlRequest();
private:
    std::string m_bucket_;  // +0x00 (lib_batch9_oss_methods.cpp)
    std::string m_key_;     // +0x04
    Http::Method m_method_; // +0x08 (C1 @0x30ac44, methods TU)
    ObjectMetaData meta_;   // +0x0c
    MapCS m_parameters_; // +0x3c (parameters, methods TU)
};
// ADDRESS: FIRMWAREEXE 0x002ea2f8
// SYMBOL: _ZN12AlibabaCloud3OSS27GeneratePresignedUrlRequestD1Ev
AlibabaCloud::OSS::GeneratePresignedUrlRequest::~GeneratePresignedUrlRequest() {}

class Owner {
public:
    ~Owner();
private:
    std::string m_id_;           // +0x00 (oss_sdk ctor_def evidence)
    std::string m_displayName_;  // +0x04
};
// ADDRESS: FIRMWAREEXE 0x002eb338
// SYMBOL: _ZN12AlibabaCloud3OSS5OwnerD1Ev
AlibabaCloud::OSS::Owner::~Owner() {}

class CORSRule {
public:
    ~CORSRule();
private:
    // lib_batch7_oss_sdk.cpp accessors: AllowedOrigins +0x00
    // (0x304ac4), AllowedMethods +0x08 (0x304ad8), AllowedHeaders
    // +0x10 (0x304af0), ExposeHeaders +0x18 (0x304b08);
    // MaxAgeSeconds +0x20 (0x304b20) is int tail, not destroyed here.
    std::list<std::string> m_allowedOrigins_; // +0x00
    std::list<std::string> m_allowedMethods_; // +0x08
    std::list<std::string> m_allowedHeaders_; // +0x10
    std::list<std::string> m_exposeHeaders_;  // +0x18
    int32_t m_maxAgeSeconds_;                 // +0x20 (trivial)
};
// ADDRESS: FIRMWAREEXE 0x002ecfe8
// SYMBOL: _ZN12AlibabaCloud3OSS8CORSRuleD1Ev
AlibabaCloud::OSS::CORSRule::~CORSRule() {}

class Tag {
public:
    ~Tag();
private:
    std::string m_key_;   // +0x00 (lib_batch9_oss_methods.cpp)
    std::string m_value_; // +0x04
};
// ADDRESS: FIRMWAREEXE 0x002ed9ec
// SYMBOL: _ZN12AlibabaCloud3OSS3TagD1Ev
AlibabaCloud::OSS::Tag::~Tag() {}

class ObjectSummary {
public:
    ~ObjectSummary();
private:
    // Upstream model/ListObjectsResult.h (older SDK in stock: no
    // trailing restoreInfo string -- D1 @0x2ee6d0 destroys owner
    // +0x1c first, then +0x18/+0x14/+0x10/+0x04/+0x00, no +0x20).
    std::string m_key_;          // +0x00
    std::string m_eTag_;         // +0x04
    int64_t m_size_;             // +0x08 (trivial, skipped by D1)
    std::string m_lastModified_; // +0x10
    std::string m_storageClass_; // +0x14
    std::string m_type_;         // +0x18
    Owner owner_;                // +0x1c
};
// ADDRESS: FIRMWAREEXE 0x002ee6d0
// SYMBOL: _ZN12AlibabaCloud3OSS13ObjectSummaryD1Ev
AlibabaCloud::OSS::ObjectSummary::~ObjectSummary() {}

class TransferState {
public:
    ~TransferState();
    // Upstream sdk/src/http/CurlHttpClient.cc TransferState (struct in
    // CurlHttpClient): owner/curl/request/response ptrs +0x00..0x0f,
    // transferred/total int64 +0x10/+0x18, firstRecvData bool +0x20,
    // recvBodyPos std::iostream::pos_type +0x28 (16B, align 8 on
    // ARM32/libstdc++; compiler pads +0x21..+0x27), progress handler
    // (Types.h TransferProgressHandler) +0x38. Proven anchor: D1
    // @0x2f67b4 bl _ZNSt8functionIFvjxxPvEED1Ev at +0x38 (16B) --
    // subdivision preserves it (offsetof pins below); tail fields
    // after handler are upstream-only (no binary access in this TU),
    // spelled to pin sizeof 0x68 vs the former opaque 0x38+16B view.
    // Leading ptrs/curl/request/response stay void* (types are
    // CurlHttpClient-internal; naming them would add no evidence).
    void *m_owner_;       // +0x00
    void *m_curl_;        // +0x04
    void *m_request_;     // +0x08
    void *m_response_;    // +0x0c
    int64_t m_transferred_; // +0x10
    int64_t m_total_;       // +0x18
    bool m_firstRecvData_;  // +0x20
    std::ios::pos_type m_recvBodyPos_; // +0x28 (16B)
    // D1 @0x2f67b4 bl _ZNSt8functionIFvjxxPvEED1Ev at +0x38 (16B,
    // disasm adds r3,#0x38 then bl 0x2d7ba8; FvjxxPv =
    // void(size_t,int64_t,int64_t,void*), see TransferProgress note).
    std::function<void(size_t, int64_t, int64_t, void *)> m_handler_; // +0x38
    void *m_userData_;    // +0x48
    bool m_enableCrc64_;  // +0x4c
    uint64_t m_sendCrc64Value_; // +0x50
    uint64_t m_recvCrc64Value_; // +0x58
    int32_t m_sendSpeed_; // +0x60
    int32_t m_recvSpeed_; // +0x64 (sizeof = 0x68)
};
// Offset pins: TransferState subdivision above must keep the D1
// handler slot at +0x38 (only proven anchor, @0x2f67b4).
// ILP32-only: LP64 hosts widen pointers/int64 offsets shift.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char ts_assert_transferred[(offsetof(TransferState, m_transferred_) == 0x10) ? 1 : -1];
typedef char ts_assert_firstRecv[(offsetof(TransferState, m_firstRecvData_) == 0x20) ? 1 : -1];
typedef char ts_assert_recvBodyPos[(offsetof(TransferState, m_recvBodyPos_) == 0x28) ? 1 : -1];
typedef char ts_assert_handler[(offsetof(TransferState, m_handler_) == 0x38) ? 1 : -1];
typedef char ts_assert_size[(sizeof(TransferState) == 0x68) ? 1 : -1];
#endif
// ADDRESS: FIRMWAREEXE 0x002f67b4
// SYMBOL: _ZN12AlibabaCloud3OSS13TransferStateD1Ev
AlibabaCloud::OSS::TransferState::~TransferState() {}

class Url {
public:
    ~Url();
private:
    std::string m_scheme_;   // +0x00 (oss_sdk.cpp)
    std::string m_userName_; // +0x04
    std::string m_password_; // +0x08
    std::string m_host_;     // +0x0c
    std::string m_path_;     // +0x10
    int32_t m_port_;         // +0x14 (oss_sdk.cpp port_ int)
    std::string m_query_;    // +0x18
    std::string m_fragment_; // +0x1c
};
// ADDRESS: FIRMWAREEXE 0x002f8c64
// SYMBOL: _ZN12AlibabaCloud3OSS3UrlD1Ev
AlibabaCloud::OSS::Url::~Url() {}

// Upstream src/resumable/ResumableDownloader.h PartRecord.
// NOTE: ARM32 int64_t/uint64_t align is 8, so the natural spelling
// places m_offset_ at +0x08 and sizeof at 0x20 (probe-verified
// 2026-12-14 with Linaro 4.9.4: size 0x20, off 0x08/0x10/0x18).
// The packed 4B offsets claimed in earlier comments (+0x04/+0x0c/
// +0x14, sizeof 0x1c) never held for this spelling; only
// DownloadRecord offsets are pinned below, and DownloadRecord D1
// destroys m_parts_ as a whole vector, so PartRecord stride emits
// no code in this TU. Do not add offset pins here without an
// align-4 splice (e.g. uint32_t pairs) and a rebrew test rerun.
class PartRecord {
public:
    int32_t m_partNumber_; // +0x00
    int64_t m_offset_;     // +0x08 (natural align-8; was claimed +0x04)
    int64_t m_size_;       // +0x10 (natural; was claimed +0x0c)
    uint64_t m_crc64_;     // +0x18 (natural; sizeof = 0x20, was claimed 0x1c)
};

class DownloadRecord {
public:
    ~DownloadRecord();
private:
    // Upstream ResumableDownloader.h DownloadRecord; D1 @0x3164bc
    // destroys md5Sum +0x34, parts +0x28, then strings at
    // +0x10/+0x0c/+0x08/+0x04/+0x00 (uint64 fields trivial).
    std::string m_opType_;    // +0x00
    std::string m_bucket_;   // +0x04
    std::string m_key_;      // +0x08
    std::string m_filePath_; // +0x0c
    std::string m_mtime_;    // +0x10
    uint8_t pad_sizeAlign_[4]; // +0x14 (explicit align-4 splice: natural int64 align 8 would put m_size_ at +0x18 anyway; kept to pin the slot)
    uint64_t m_size_;        // +0x18
    uint64_t m_partSize_;    // +0x20
    std::vector<PartRecord> m_parts_; // +0x28
    std::string m_md5Sum_;   // +0x34
    int64_t m_rangeStart_;   // +0x38 (trivial tail)
    int64_t m_rangeEnd_;     // +0x40
};
// ADDRESS: FIRMWAREEXE 0x003164bc
// SYMBOL: _ZN12AlibabaCloud3OSS14DownloadRecordD1Ev
AlibabaCloud::OSS::DownloadRecord::~DownloadRecord() {}

class MultiCopyRecord {
public:
    ~MultiCopyRecord();
private:
    // Upstream src/resumable/ResumableCopier.h; D1 @0x31666c
    // destroys md5Sum +0x30, then strings +0x18..+0x00.
    std::string m_opType_;    // +0x00
    std::string m_uploadID_;  // +0x04
    std::string m_srcBucket_; // +0x08
    std::string m_srcKey_;    // +0x0c
    std::string m_bucket_;   // +0x10
    std::string m_key_;      // +0x14
    std::string m_mtime_;    // +0x18
    uint8_t pad_sizeAlign_[4]; // +0x1c (explicit align-4 splice to m_size_ +0x20; see DownloadRecord note)
    uint64_t m_size_;        // +0x20
    uint64_t m_partSize_;    // +0x28
    std::string m_md5Sum_;   // +0x30
};
// ADDRESS: FIRMWAREEXE 0x0031666c
// SYMBOL: _ZN12AlibabaCloud3OSS15MultiCopyRecordD1Ev
AlibabaCloud::OSS::MultiCopyRecord::~MultiCopyRecord() {}

class Error {
public:
    ~Error();
private:
    int32_t m_status_;       // +0x00 (long status_ in oss_sdk.cpp)
    std::string m_code_;     // +0x04 (oss_sdk.cpp Code())
    std::string m_message_;  // +0x08 (oss_sdk.cpp Message())
    MapCI m_headers_;        // +0x0c (oss_sdk.cpp Headers())
};
// ADDRESS: FIRMWAREEXE 0x00316980
// SYMBOL: _ZN12AlibabaCloud3OSS5ErrorD1Ev
AlibabaCloud::OSS::Error::~Error() {}

class UploadRecord {
public:
    ~UploadRecord();
private:
    // Upstream src/resumable/ResumableUploader.h; D1 @0x316d44
    // destroys md5Sum +0x28, then strings +0x14..+0x00.
    std::string m_opType_;    // +0x00
    std::string m_uploadID_;  // +0x04
    std::string m_filePath_;  // +0x08
    std::string m_bucket_;   // +0x0c
    std::string m_key_;      // +0x10
    std::string m_mtime_;    // +0x14
    uint64_t m_size_;        // +0x18 (align 4 here, no pad)
    uint64_t m_partSize_;    // +0x20
    std::string m_md5Sum_;   // +0x28
};
// ADDRESS: FIRMWAREEXE 0x00316d44
// SYMBOL: _ZN12AlibabaCloud3OSS12UploadRecordD1Ev
AlibabaCloud::OSS::UploadRecord::~UploadRecord() {}

class Tagging {
public:
    ~Tagging();
private:
    std::vector<Tag> m_tags_; // +0x00 (methods TU addTag)
};
// ADDRESS: FIRMWAREEXE 0x003183f0
// SYMBOL: _ZN12AlibabaCloud3OSS7TaggingD1Ev
AlibabaCloud::OSS::Tagging::~Tagging() {}

class LifeCycleExpiration {
public:
    ~LifeCycleExpiration();
private:
    uint32_t m_days; // +0x00 (methods-TU m_days)
    std::string m_createdBeforeDate_; // +0x04
};
// ADDRESS: FIRMWAREEXE 0x0031bb2c
// SYMBOL: _ZN12AlibabaCloud3OSS19LifeCycleExpirationD1Ev
AlibabaCloud::OSS::LifeCycleExpiration::~LifeCycleExpiration() {}

class LifeCycleTransition {
public:
    ~LifeCycleTransition();
private:
    LifeCycleExpiration exp_;    // +0x00
    StorageClass m_storageClass_; // +0x08 (upstream model/LifecycleRule.h; sibling batch7 spelling)
};
// ADDRESS: FIRMWAREEXE 0x0031c958
// SYMBOL: _ZN12AlibabaCloud3OSS19LifeCycleTransitionD1Ev
AlibabaCloud::OSS::LifeCycleTransition::~LifeCycleTransition() {}

class LifecycleRule {
public:
    ~LifecycleRule();
private:
    // Dtor 0x31c9f4 + methods 0x35b720/0x35b73c/0x35b78c +
    // batch7 setters (setExpiredObjectDeleteMarker strb
    // [this,#0x34] 0x35b770): id +0x00, prefix +0x04, status pad
    // +0x08, expiration +0x0c, transitions +0x14 (push 0x35b720),
    // abortMultipartUpload expiration +0x20, tags +0x28 (push
    // 0x35b73c), expiredDeleteMarker bool +0x34 pad +0x35..0x37,
    // noncurrentVersionExpiration +0x38, noncurrentTransitions
    // +0x40 (push 0x35b78c).
    std::string m_id_;                        // +0x00
    std::string m_prefix_;                    // +0x04
    RuleStatus m_status_; // +0x08 (RuleStatus)
    LifeCycleExpiration m_expiration_;        // +0x0c
    std::vector<LifeCycleTransition> m_transitions_; // +0x14
    LifeCycleExpiration m_abortMultipartUpload_;     // +0x20
    std::vector<Tag> m_tags_;                 // +0x28
    bool m_expiredObjectDeleteMarker; // +0x34 (strb @0x35b770)
    uint8_t p1_[3];                       // +0x35..+0x37
    LifeCycleExpiration m_noncurrentVersionExpiration_; // +0x38
    std::vector<LifeCycleTransition> m_noncurrentVersionTransitions_; // +0x40
};
// ADDRESS: FIRMWAREEXE 0x0031c9f4
// SYMBOL: _ZN12AlibabaCloud3OSS13LifecycleRuleD1Ev
AlibabaCloud::OSS::LifecycleRule::~LifecycleRule() {}

class ObjectVersionSummary {
public:
    ~ObjectVersionSummary();
private:
    // Upstream model/ListObjectVersionsResult.h; D1 @0x31e3f0
    // destroys owner +0x24, then strings +0x14..+0x00.
    std::string m_key_;          // +0x00
    std::string m_versionId_;    // +0x04
    std::string m_eTag_;         // +0x08
    std::string m_lastModified_; // +0x0c
    std::string m_storageClass_; // +0x10
    std::string m_type_;         // +0x14
    int64_t m_size_;             // +0x18 (trivial)
    bool m_isLatest_;            // +0x20 (trivial)
    uint8_t pad0_[3];            // +0x21..+0x23
    Owner owner_;                // +0x24
};
// ADDRESS: FIRMWAREEXE 0x0031e3f0
// SYMBOL: _ZN12AlibabaCloud3OSS20ObjectVersionSummaryD1Ev
AlibabaCloud::OSS::ObjectVersionSummary::~ObjectVersionSummary() {}

class DeleteMarkerSummary {
public:
    ~DeleteMarkerSummary();
private:
    // Upstream model/ListObjectVersionsResult.h; D1 @0x31e4a0
    // destroys owner +0x10, then strings +0x08/+0x04/+0x00.
    std::string m_key_;          // +0x00
    std::string m_versionId_;    // +0x04
    std::string m_lastModified_; // +0x08
    bool m_isLatest_;            // +0x0c (trivial)
    uint8_t pad0_[3];            // +0x0d..+0x0f
    Owner owner_;                // +0x10
};
// ADDRESS: FIRMWAREEXE 0x0031e4a0
// SYMBOL: _ZN12AlibabaCloud3OSS19DeleteMarkerSummaryD1Ev
AlibabaCloud::OSS::DeleteMarkerSummary::~DeleteMarkerSummary() {}

class DeletedObject {
public:
    ~DeletedObject();
private:
    std::string m_key_;                   // +0x00 (batch7 DeletedObject)
    std::string m_versionId_;             // +0x04
    std::string m_deleteMarkerVersionId_; // +0x08
    // +0x0c bool per batch7 setDeleteMarker @0x1848 / ctor 0x3650ec
    // (strb [r3,#0xc]); trivial tail, emits no dtor code.
    bool m_deleteMarker_;                 // +0x0c
};
// ADDRESS: FIRMWAREEXE 0x0031e530
// SYMBOL: _ZN12AlibabaCloud3OSS13DeletedObjectD1Ev
AlibabaCloud::OSS::DeletedObject::~DeletedObject() {}

class MultipartUpload {
public:
    ~MultipartUpload();
private:
    // Upstream model/ListMultipartUploadsResult.h (public fields);
    // D1 @0x31e5b8 destroys +0x08/+0x04/+0x00.
    std::string m_key_;      // +0x00 (Key)
    std::string m_uploadId_; // +0x04 (UploadId)
    std::string m_initiated_; // +0x08 (Initiated)
};
// ADDRESS: FIRMWAREEXE 0x0031e5b8
// SYMBOL: _ZN12AlibabaCloud3OSS15MultipartUploadD1Ev
AlibabaCloud::OSS::MultipartUpload::~MultipartUpload() {}

class LiveRecord {
public:
    ~LiveRecord();
private:
    // Upstream model/GetLiveChannelHistoryResult.h struct;
    // D1 @0x31e6c0 destroys +0x08/+0x04/+0x00.
    std::string m_startTime_;  // +0x00 (startTime)
    std::string m_endTime_;    // +0x04 (endTime)
    std::string m_remoteAddr_; // +0x08 (remoteAddr)
};
// ADDRESS: FIRMWAREEXE 0x0031e6c0
// SYMBOL: _ZN12AlibabaCloud3OSS10LiveRecordD1Ev
AlibabaCloud::OSS::LiveRecord::~LiveRecord() {}

class Runnable {
public:
    ~Runnable();
private:
    // D1 @0x353df8 bl _ZNSt8functionIFvvEED1Ev at +0x00 (16B).
    std::function<void()> m_task_; // +0x00
};
// ADDRESS: FIRMWAREEXE 0x00353df8
// SYMBOL: _ZN12AlibabaCloud3OSS8RunnableD1Ev
AlibabaCloud::OSS::Runnable::~Runnable() {}

class SignUtils {
public:
    ~SignUtils();
private:
    // Upstream src/utils/SignUtils.h: signVersion_ +0x00,
    // canonicalString_ +0x04; CanonicalString() 0x3556b4 returns
    // +4 (batch7 m_canonicalString); dtor 0x355690 destroys +4
    // then +0.
    std::string m_signVersion_;      // +0x00
    std::string m_canonicalString_;  // +0x04
};
// ADDRESS: FIRMWAREEXE 0x00355690
// SYMBOL: _ZN12AlibabaCloud3OSS9SignUtilsD1Ev
AlibabaCloud::OSS::SignUtils::~SignUtils() {}

class Bucket {
public:
    ~Bucket();
private:
    // Upstream model/Bucket.h; D1 @0x35f120 destroys owner +0x18,
    // then strings +0x10/+0x0c/+0x08/+0x04/+0x00 (storageClass
    // enum at +0x14 trivial).
    std::string m_location_;       // +0x00
    std::string m_name_;           // +0x04
    std::string m_creationDate_;   // +0x08
    std::string m_intranetEndpoint_; // +0x0c
    std::string m_extranetEndpoint_; // +0x10
    StorageClass m_storageClass_;  // +0x14 (trivial)
    Owner owner_;                  // +0x18
};
// ADDRESS: FIRMWAREEXE 0x0035f120
// SYMBOL: _ZN12AlibabaCloud3OSS6BucketD1Ev
AlibabaCloud::OSS::Bucket::~Bucket() {}

} // namespace OSS
} // namespace AlibabaCloud
