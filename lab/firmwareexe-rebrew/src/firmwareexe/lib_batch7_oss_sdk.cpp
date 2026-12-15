#include <stdint.h>
#include <stddef.h>
#include <string>
#include <list>
#include <vector>
#include <map>
#include <functional>
#include <memory>
#include <iostream>

// Third-party aliyun-oss-cpp-sdk (master, AlibabaCloud::OSS): rows
// bound to this file are third-party rows in rebrew-functions.toml
// (note "aliyun-oss-cpp-sdk (master)"), pinned in
// third_party/aliyun-oss-cpp-sdk/sdk/include/alibabacloud/oss.
// TU ownership: AlibabaCloud::OSS model TU (-O0, -fno-exceptions per
// rebrew-functions.toml; 212 registered VAs, e.g. 0x002d7810 first /
// 0x00371938 last in file order). Third-party code: keep
// separate from first-party -O2 Qt TUs and from sibling lib_batch*
// OSS TUs (ctors/dtors/methods) unless bindings are moved with rebrew
// tooling. Declared-only stub classes above the first ADDRESS block.
// Consolidation re-verified 2026-12-14 (rebrew 6.154.0): all 212
// ADDRESS anchors are VA-ascending (0x002d7810..0x00371938) with no
// duplicates and no VA collision with any sibling TU, and all 212
// rows bound here share the single -O0 -fno-exceptions cflags
// above, so no internal reorder/merge is needed; moving ctors/dtors
// to/from sibling lib_batch* OSS TUs would need rehome/rebind.
// Short-name rehome form dry-runs for C++ methods in this TU family
// (see main_window.cpp same-file no-op probe), but a real rehome
// writes rebrew-functions.toml -- outside this lane's writable
// scope -- and rebind refuses .cpp targets ("replacement is
// outside the target/shared source discovery roots"), so the split
// is retained. Do not merge with the -O2 Qt first-party TUs.
// Bodies below stay in strict VA order (0x002d7810..0x00371938);
// owners repeat across the range (e.g. Tag, CORSRule, OssResult,
// DownloadObjectRequest recur -- see run structure in the
// consolidation audit), so no per-class section banner is added:
// grouping by class would break VA order. Original upstream TUs
// are per-type .cc files under
// third_party/aliyun-oss-cpp-sdk/sdk/src/model/ (one class per
// file); this TU is their -O0 -fno-exceptions consolidation, and
// the declaration clusters above are alphabetical by class.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): all
// 212 rows bound here are LIBRARY (164 EXACT + 48 RELOC, note
// 'aliyun-oss-cpp-sdk (master)'), zero FUNCTION -- correct;
// whole-file test passes --no-promote. Fresh upstream probe:
// sdk/src/model/Bucket.cc at -O0 -fno-exceptions -std=gnu++11
// matching Owner/Bucket dtors (0x2eb338/0x35f120) already LIBRARY
// in lib_batch9_oss_dtors.cpp, none of this TU's VAs; toolchain-
// archive probes (libstdc++.a 5/170B already LIBRARY,
// libc_nonshared.a 5/96B untomled, libgcc.a 0; upstream dry-runs
// zlib 29/-O3, librtmp 56/-O2, paho-mqtt-c 156/-O3 -fPIC,
// libqrencode 79/-O2 with version defines -- all already LIBRARY)
// touch none of this TU's bound VAs. Do not hand-edit toml.
// Never re-tag as first-party FUNCTION.
// (Note: pinned submodule third_party/aliyun-oss-cpp-sdk was
// uninitialized when the incoming audit ran, so no fresh
// match-lib --source-dir probe was run then; existing bindings
// are the verified consolidation at -O0 -fno-exceptions.)
// Lane-15 consolidation planner (tools/cpp_elf_import.py
// consolidate, this run): only 21 of this TU's 212 VAs belong to
// OssClientImpl.cc (movable=356 across 14 sibling OSS TUs, all
// -O0, 4 cflags variants incl. -fPIC/-std=c++11 spellings --
// flag note, pick one set before any merge); the rest are
// per-type model .cc TUs (DeleteObjectVersionsRequest.cc etc.,
// matched 106/106) with no single class target. OssClient.cc
// plan (matched=1986) lists zero VAs from this TU. Splitting
// per-type or folding into ossclientimpl.cc both need
// rehome writes outside this lane's scope; VA order kept.
// Whole-file test passes 212/212 --no-promote this run.

namespace AlibabaCloud {
namespace OSS {

// Declaration clusters below (alphabetical by class, definitions
// interleaved in VA order after this section): model types
// (CORSRule..GetVodPlaylistResult), HTTP types (HttpMessage/
// HttpRequest), inventory/lifecycle (Inventory*..LifecycleRule),
// live-channel/list types (Part/LiveChannelInfo/List*), object/
// OSS base types (ObjectIdentifier..OssResumableBaseRequest),
// output formats (OutputFormat), results/requests (Put*..Tag),
// upload types (Upload*). All share this TU's single -O0
// -fno-exceptions cflags; no cross-TU move is possible without
// rehome/rebind (see header), so clustering is by banner only.

// Upstream type (third_party/aliyun-oss-cpp-sdk
// sdk/include/alibabacloud/oss/model/CORSRule.h, as in
// lib_batch9_oss_methods.cpp): CORSAllowedList = std::list<std::string>
// (8B on arm32: _M_impl head ptrs), so the four lists sit at
// +0x00/+0x08/+0x10/+0x18 and m_maxAgeSeconds at +0x20 (stock
// setMaxAgeSeconds @0x35d4a4 str [r3,#0x20]; AllowedMethods
// @0x304ad8 adds #8). Prior std::string(4B)+pad[0x4] spelling kept
// the same offsets/size but mistyped the members.
class CORSRule {
public:
    void setMaxAgeSeconds(int v);
    int MaxAgeSeconds() const;
    const std::list<std::string> &AllowedOrigins() const;
    const std::list<std::string> &AllowedMethods() const;
    const std::list<std::string> &AllowedHeaders() const;
    const std::list<std::string> &ExposeHeaders() const;
private:
    std::list<std::string> m_allowedOrigins; // +0x00
    std::list<std::string> m_allowedMethods; // +0x08
    std::list<std::string> m_allowedHeaders; // +0x10
    std::list<std::string> m_exposeHeaders;  // +0x18
    int m_maxAgeSeconds;                     // +0x20
};

// CSVOutputFormat forward: rebased onto OutputFormat below
// (see OutputFormat cluster). Member offsets +0x08/+0x0c unchanged.
class CSVOutputFormat;
class JSONOutputFormat;

// configuration() @0x350448 returns this+0x14 (20). Sibling
// lib_batch8_oss_sdk.cpp Client: pad0_[0x8], uint64_t
// m_requestDateOffset @+0x08, std::string m_serviceName @+0x10.
class Client {
public:
    const std::string &configuration() const;
private:
    uint8_t pad0_[0x8];
    uint64_t m_requestDateOffset; // +0x08 (lib_batch8_oss_sdk.cpp)
    std::string m_serviceName;     // +0x10 (lib_batch8_oss_sdk.cpp)
    std::string m_configuration;   // +0x14
};

class Part;
class CompleteMultipartUploadRequest {
public:
    void setUploadId(const std::string &v);
    std::string &MetaData();
private:
    // Head per canonical OssObjectRequest base (lib_batch9 dtors:
    // ServiceRequest 0x30 + bucket_/key_ @+0x30/+0x34 +
    // requestPayer_ @+0x38 + versionId_ @+0x3c = 0x40) then own
    // Typed per stock setters above (offsets unchanged): partList
    // vector @+0x40, uploadId @+0x4c, encodingType @+0x50 + flag
    // @+0x54, metaData @+0x58 (lib_batch9_oss_dtors_pic m0_/m1_/m2_/m3_).
    uint8_t pad0_[0x40];
    std::vector<Part> m_partList; // +0x40 (setPartList @0x36d318: this+64, vector assign; 12B -> +0x4c)
    std::string m_uploadId;       // +0x4c (setUploadId @0x36d358: this+76)
    std::string m_encodingType;   // +0x50 (setEncodingType @0x36d334: this+80)
    bool m_hasEncodingType;       // +0x54 (setEncodingType @0x36d34e strb #1)
    uint8_t pad2_[0x3];           // +0x55..+0x58
    std::string m_metaData;       // +0x58 (MetaData @0x36d558: this+88)
};

// CompleteMultipartUploadResult defined below with OssResult
// cluster (: OssObjectResult, _ZTV 16B WEAK @0x69d750).

// OssResult/OssObjectResult bases moved here (were below at
// OssResult cluster): CopyObjectResult et al. below derive from
// them, so complete bases must precede first derived use.
// Stock _ZTV OssResult 16B @0x3c0498 (.rodata): [0,_ZTI@0x3c02ec
// (8B __class_type_info),D1@0x1d0a04,D0@0x1d0d70]; OssObjectResult
// _ZTV 16B @0x3c04a8, _ZTI 12B base OssResult _ZTI@0x3c02ec.
class OssResult {
public:
    virtual ~OssResult();
    bool ParseDone();
    const std::string &RequestId() const;
protected:
    bool m_parseDone; // +0x04 (upstream parseDone_ protected)
    uint8_t pad1_[0x3];
    std::string m_requestId; // +0x08 (sizeof 0x0c)
};

class OssObjectResult : public OssResult {
public:
    virtual ~OssObjectResult();
    const std::string &VersionId() const;
protected:
    std::string m_versionId; // +0x0c (sizeof 0x10)
};

// Stock _ZTV CopyObjectResult 16B @0x69d7f0 (.data.rel.ro, WEAK):
// [0,_ZTI@0x69dadc,D1@0x31f7d0,D0@0x31f82c]; _ZTI 12B base
// OssObjectResult _ZTI@0x3c0314. Setter adds: setRequestId
// @0x333324 #8, setVersionId @0x333308 #12, setEtag @0x3332d0 #16,
// setLastModified @0x3332ec #20 -- all base members (m_requestId/
// m_versionId inherited). Own strings @+0x10/+0x14 plus upstream
// sourceVersionId_ @+0x18 (ctor @0x368458 constructs +0x10/+0x14/
// +0x18). Rebase replaces pad0_[0x8] head; offsets unchanged.
class CopyObjectResult : public OssObjectResult {
public:
    virtual ~CopyObjectResult();
    void setEtag(const std::string &v);
    void setLastModified(const std::string &v);
    void setVersionId(const std::string &v);
    void setRequestId(const std::string &v);
private:
    std::string m_ETag;          // +0x10 (setEtag @0x3332d0: adds #16)
    std::string m_lastModified;  // +0x14 (setLastModified @0x3332ec: adds #20)
    std::string m_sourceVersionId; // +0x18 (upstream sourceVersionId_)
};

// Stock _ZTV DeleteObjectResult 16B @0x69d840 (.data.rel.ro,
// WEAK): [0,_ZTI@0x69db18,D1@0x1d0c08,D0@0x1d0e94]; _ZTI 12B base
// OssObjectResult _ZTI@0x3c0314. DeleteMarker @0x362d8c ldrb #16.
class DeleteObjectResult : public OssObjectResult {
public:
    virtual ~DeleteObjectResult();
    bool DeleteMarker() const;
private:
    bool m_deleteMarker; // +0x10 (DeleteMarker @0x362d8c: ldrb #16)
};

// Stock layout: Key @0x3094d0 returns this+0, VersionId
// @0x3094e4 returns this+4 (adds #4); 8B total (two 4B strings).
class ObjectIdentifier {
public:
    const std::string &Key() const;
    const std::string &VersionId() const;
private:
    std::string m_key;       // +0x00 (Key @0x3094d0: returns this)
    std::string m_versionId; // +0x04 (VersionId @0x3094e4: adds #4)
};

class DeleteObjectVersionsRequest {
public:
    void setQuiet(bool v);
    void setEncodingType(const std::string &v);
    bool Quiet() const;
    const std::string &EncodingType() const;
    const std::vector<ObjectIdentifier> &Objects() const;
private:
    uint8_t pad0_[0x38];
    bool m_quiet;                    // +0x38
    uint8_t pad1_[0x3];              // +0x39..+0x3b
    std::string m_encodingType;      // +0x3c
    // Canonical lib_batch9_oss_methods.cpp
    // DeleteObjectVersionsRequest: objects_ is
    // std::vector<ObjectIdentifier> (12B on arm32; addObject
    // @0x308fc0/clearObjects @0x309010), requestPayer_ @+0x4c
    // (lib_batch8_oss_sdk.cpp setRequestPayer). Accessor return
    // offset (+0x40) unchanged; type was 4B std::string.
    std::vector<ObjectIdentifier> m_objects; // +0x40 (12B -> +0x4c)
    uint32_t m_requestPayer;         // +0x4c (RequestPayer enum)
};

// Upstream (model/DeleteObjectVersionsResult.h): DeletedObjectList
// = std::vector<DeletedObject> (12B on arm32). Accessor @0x36506c
// adds #16 (m_quiet @+0x0c, m_deletedObjects @+0x10); prior
// std::string spelling kept the offset but mistyped the member.
// DeletedObject is defined below; forward-declared for the vector.
class DeletedObject;
// Stock _ZTV DeleteObjectVersionsResult 16B @0x69d820, _ZTI 12B
// @0x69db00 base OssResult _ZTI@0x3c02ec; virtual ~dtor only.
class DeleteObjectVersionsResult : public OssResult {
public:
    virtual ~DeleteObjectVersionsResult();
    bool Quiet() const;
    const std::vector<DeletedObject> &DeletedObjects() const;
private:
    bool m_quiet; // +0x0c
    uint8_t pad1_[0x3];
    std::vector<DeletedObject> m_deletedObjects; // +0x10
};

class DeleteObjectsRequest {
public:
    void setQuiet(bool v);
    void setEncodingType(const std::string &v);
    bool Quiet() const;
    const std::string &EncodingType() const;
    const std::list<std::string> &KeyList() const;
private:
    uint8_t pad0_[0x38];
    bool m_quiet;                    // +0x38
    uint8_t pad1_[0x3];              // +0x39..+0x3b
    std::string m_encodingType;      // +0x3c
    // Canonical lib_batch9_oss_methods.cpp DeleteObjectsRequest:
    // keyList_ is std::list<std::string> (8B on arm32; clearKeyList
    // @0x307520 clears +0x40), requestPayer_ @+0x48
    // (lib_batch8_oss_sdk.cpp setRequestPayer). Accessor/KeyList
    // return offset (+0x40) unchanged; type was 4B std::string.
    std::list<std::string> m_keyList; // +0x40 (8B -> +0x48)
    uint32_t m_requestPayer;         // +0x48 (RequestPayer enum)
};

// Upstream (model/DeleteObjectsResult.h): keyList_ is
// std::list<std::string> (8B on arm32). Accessor @0x366024 adds
// #16 (m_quiet @+0x0c, m_keyList @+0x10); prior std::string
// spelling kept the offset but mistyped the member.
// Stock _ZTV DeleteObjectsResult 16B @0x69d830, _ZTI 12B
// @0x69db0c base OssResult _ZTI@0x3c02ec; virtual ~dtor only.
class DeleteObjectsResult : public OssResult {
public:
    virtual ~DeleteObjectsResult();
    bool Quiet() const;
    const std::list<std::string> &keyList() const;
private:
    bool m_quiet; // +0x0c
    uint8_t pad1_[0x3];
    std::list<std::string> m_keyList; // +0x10
};

class DeletedObject {
public:
    void setDeleteMarker(bool v);
    void setKey(const std::string &v);
    void setVersionId(const std::string &v);
    void setDeleteMarkerVersionId(const std::string &v);
private:
    std::string m_key;
    std::string m_versionId;
    std::string m_deleteMarkerVersionId;
    bool m_deleteMarker;
};

// Stock layout (accessor adds in firmwareExe): strings at
// +0x80/+0x84 (Modified/Unmodified @0x3161c4/@0x3161dc), vectors
// at +0x88/@0x3161f4 and +0x94/@0x31620c, filePath @+0xa0
// (@0x31612c), tempFilePath @+0xa4, responseHeaderParameters
// @+0xb0 (@0x316224), filePathW @+0xc8, tempFilePathW @+0xcc.
// Matching/Nonmatching are vector<string> (12B) @+0x88/+0x94;
// the +0x80..+0x87 strings are 4B each (not 12B vectors).
class DownloadObjectRequest {
public:
    void setModifiedSinceConstraint(const std::string &v);
    void setUnmodifiedSinceConstraint(const std::string &v);
    bool RangeIsSet() const;
    const std::string &FilePath() const;
    const std::string &TempFilePath() const;
    const std::wstring &FilePathW() const;
    const std::string &ModifiedSinceConstraint() const;
    const std::string &UnmodifiedSinceConstraint() const;
    const std::vector<std::string> &MatchingETagsConstraint() const;
    const std::vector<std::string> &NonmatchingETagsConstraint() const;
    const std::string &ResponseHeaderParameters() const;
    const std::wstring &TempFilePathW() const;
private:
    uint8_t pad0_[0x6c];
    bool m_rangeIsSet;
    uint8_t pad1_[0x13];
    std::string m_modifiedSinceConstraint; // +0x80
    std::string m_unmodifiedSinceConstraint; // +0x84
    std::vector<std::string> m_matchingETagsConstraint; // +0x88 (12B)
    std::vector<std::string> m_nonmatchingETagsConstraint; // +0x94 (12B)
    std::string m_filePath; // +0xa0
    std::string m_tempFilePath;
    uint8_t pad4_[0x8];
    std::string m_responseHeaderParameters;
    uint8_t pad5_[0x14];
    std::wstring m_filePathW;      // +0xc8 (upstream wstring)
    std::wstring m_tempFilePathW; // +0xcc
};

class GeneratePresignedUrlRequest {
public:
    void setBucket(const std::string &v);
    void setKey(const std::string &v);
private:
    std::string m_bucket;
    std::string m_key;
};

class GenerateRTMPSignedUrlRequest {
public:
    void setExpires(unsigned long long v);
    void setPlayList(const std::string &v);
    const std::string &PlayList() const;
private:
    uint8_t pad0_[0x3c];
    std::string m_playList;
    unsigned long long m_expires;
};

struct LiveRecord;
// Stock _ZTV GetLiveChannelHistoryResult 16B @0x69d6e0, _ZTI 12B
// @0x69da10 base OssResult _ZTI@0x3c02ec. LiveRecordList
// @0x370f8c adds #12; member is vector<LiveRecord> (12B, lib8).
// Return spelling adjusted below to match stock mangling.
class GetLiveChannelHistoryResult : public OssResult {
public:
    virtual ~GetLiveChannelHistoryResult();
    const std::vector<LiveRecord> &LiveRecordList() const;
private:
    std::vector<LiveRecord> m_liveRecordList; // +0x0c (12B)
};

// Upstream LiveChannelStatus (Types.h; plain enum, 4B): stock
// GetLiveChannel{Info,Stat}Result::Status() return it (return type
// is not mangled, so spelling it here is symbol-neutral).
enum LiveChannelStatus {
    EnabledStatus = 0,
    DisabledStatus = 1,
    IdleStatus = 2,
    LiveStatus = 3,
    UnknownStatus = 99
};

// Stock _ZTV GetLiveChannelInfoResult 16B @0x69d6f0, _ZTI 12B
// @0x69da1c base OssResult _ZTI@0x3c02ec; virtual ~dtor only.
class GetLiveChannelInfoResult : public OssResult {
public:
    virtual ~GetLiveChannelInfoResult();
    LiveChannelStatus Status() const;
    const std::string &Description() const;
    const std::string &Type() const;
    const std::string &PlaylistName() const;
private:
    std::string m_type;
    LiveChannelStatus m_status;
    std::string m_description;
    std::string m_playlistName;
    uint8_t pad1_[0x4];
    uint64_t m_fragDuration; // +0x20 (upstream tail; unaccessed here)
    uint64_t m_fragCount;    // +0x28
};

// Stock _ZTV GetLiveChannelStatResult 16B @0x69d700, _ZTI 12B
// @0x69da28 base OssResult _ZTI@0x3c02ec; virtual ~dtor only.
class GetLiveChannelStatResult : public OssResult {
public:
    virtual ~GetLiveChannelStatResult();
    LiveChannelStatus Status() const;
    uint32_t Width() const;
    uint32_t Height() const;
    const std::string &ConnectedTime() const;
    const std::string &RemoteAddr() const;
    const std::string &VideoCodec() const;
    const std::string &AudioCodec() const;
private:
    std::string m_connectedTime;
    LiveChannelStatus m_status;
    std::string m_remoteAddr;
    uint32_t m_width;
    uint32_t m_height;
    uint64_t m_frameRate;      // +0x20 (8-aligned; was pad1_[0x10])
    uint64_t m_videoBandWidth; // +0x28
    std::string m_videoCodec;  // +0x30
    uint8_t pad2_[0x4];
    uint64_t m_sampleRate;     // +0x38 (was pad2_[0x14])
    uint64_t m_audioBandWidth; // +0x40
    std::string m_audioCodec;  // +0x48
};

class GetObjectRequest {
public:
    void setTrafficLimit(unsigned long long v);
    void setModifiedSinceConstraint(const std::string &v);
    void setUnmodifiedSinceConstraint(const std::string &v);
    void setProcess(const std::string &v);
    void setUserAgent(const std::string &v);
private:
    uint8_t pad0_[0x54];
    std::string m_modifiedSinceConstraint;
    std::string m_unmodifiedSinceConstraint;
    uint8_t pad1_[0x18];
    std::string m_process;
    uint8_t pad2_[0x18];
    unsigned long long m_trafficLimit;
    uint8_t pad3_[0x4];
    std::string m_userAgent;
};

// ObjectMetaData defined here (was below) so GetObjectResult can
// hold it by value (48B). Two 24B HeaderCollection maps @+0x00/
// +0x18 (C1 @0x2d7dac/D1 @0x2d7dd0; sibling lib_batch9).
struct caseInsensitiveLessMeta {
    bool operator()(const std::string &lhs, const std::string &rhs) const;
};
typedef std::map<std::string, std::string, caseInsensitiveLessMeta> HeaderCollectionMeta;
class ObjectMetaData {
public:
    HeaderCollectionMeta &HttpMetaData();
    const HeaderCollectionMeta &HttpMetaData() const;
    HeaderCollectionMeta &UserMetaData();
    const HeaderCollectionMeta &UserMetaData() const;
private:
    HeaderCollectionMeta m_userMetaData; // +0x00 (24B)
    HeaderCollectionMeta m_httpMetaData; // +0x18 (24B)
};

// Stock _ZTV GetObjectResult 16B @0x69cbd0 (.data.rel.ro, WEAK),
// _ZTI 12B @0x69cd18 base OssObjectResult _ZTI@0x3c0314. Metadata
// @0x32da4c adds #24. Upstream GetObjectResult.h: bucket_/key_
// @+0x10/+0x14, metadata_ ObjectMetaData (48B) @+0x18, content_
// shared_ptr @+0x48 (lib8 outcome; only metadata_ accessed here).
class GetObjectResult : public OssObjectResult {
public:
    virtual ~GetObjectResult();
    const ObjectMetaData &Metadata() const;
private:
    std::string m_bucket; // +0x10
    std::string m_key;    // +0x14
    ObjectMetaData m_metadata; // +0x18 (48B)
};

// Stock _ZTV GetVodPlaylistResult 16B @0x69d710, _ZTI 12B
// @0x69da34 base OssResult _ZTI@0x3c02ec; virtual ~dtor only.
class GetVodPlaylistResult : public OssResult {
public:
    virtual ~GetVodPlaylistResult();
    const std::string &PlaylistContent() const;
private:
    std::string m_playlistContent; // +0x0c
};

// HttpMessage Body() @0x2f63c8 returns this+0x1c (28). Sibling
// lib_batch9_oss_methods.cpp: vptr +0x00, HeaderCollection
// headers_ +0x04 (24B), shared_ptr body_ +0x1c (8B, -> +0x24).
struct caseInsensitiveLessMsg {
    bool operator()(const std::string &lhs, const std::string &rhs) const;
};
typedef std::map<std::string, std::string, caseInsensitiveLessMsg> HeaderCollectionMsg;
class HttpMessage {
public:
    // Stock _ZTV HttpMessage 16B @0x69e220 (.data.rel.ro):
    // [0, _ZTI@0x69e230, D1@0x352aa4, D0@0x352aec] = concrete
    // virtual ~dtor only; _ZTI 8B. Pad below was vptr word only.
    virtual ~HttpMessage();
    std::shared_ptr<std::iostream> &Body();
private:
    HeaderCollectionMsg m_headers; // +0x04 (24B -> +0x1c)
    std::shared_ptr<std::iostream> m_body; // +0x1c
};

// Canonical callback types (lib_batch9_oss_methods.cpp TransferProgress /
// IOStreamFactory; oss_sdk.cpp HttpRequest): IOStreamFactory is
// std::function<shared_ptr<iostream>()> (16B ARM32); TransferProgress is
// 20B {handler std::function (16B), void* userData}. Prior HttpRequest
// spelling returned only the 16B handler head as TransferProgress
// (missing userData word); ServiceRequest below had same members as 4B
// std::string stubs. Offsets +0x48/+0x58 (@0x2f63e0/@0x2f63f8) unchanged.
typedef std::function<std::shared_ptr<std::iostream>()> IOStreamFactorySR;
struct TransferProgressSR {
    std::function<void(size_t, int64_t, int64_t, void *)> m_handler; // +0x00 (16B)
    void *m_userData;                                                // +0x10
};
class HttpRequest : public HttpMessage {
public:
    // Stock _ZTV HttpRequest 16B @0x69ce08 (.data.rel.ro):
    // [0, _ZTI@0x69ce18, D1@0x2f85b4, D0@0x2f8610] = concrete
    // virtual ~dtor only; _ZTI 12B base HttpMessage _ZTI
    // @0x69e230. Former pad0_[0x48] had no vptr/dtor/HttpMessage
    // head (HttpMessage is 0x24B: vptr+headers24+body8), so
    // m_responseStreamFactory was @+0x48 by pad, now by base
    // (0x24) + pad to +0x48 -- offsets/tests unchanged.
    virtual ~HttpRequest();
    const IOStreamFactorySR &ResponseStreamFactory() const;
    const TransferProgressSR &TransferProgress() const;
private:
    uint8_t pad0_[0x24]; // HttpMessage tail +0x24..+0x48
    IOStreamFactorySR m_responseStreamFactory; // +0x48 (16B)
    TransferProgressSR m_transferProgress;     // +0x58 (20B -> +0x6c)
};

class InitiateMultipartUploadRequest {
public:
    void setSequential(bool v);
    std::string &MetaData();
private:
    uint8_t pad0_[0x40];
    std::string m_metaData;
    uint8_t pad1_[0x31];
    bool m_sequential;
};

// Stock _ZTV InitiateMultipartUploadResult 16B @0x69d760, _ZTI
// 12B @0x69da70 base OssResult _ZTI@0x3c02ec. UploadId
// @0x32543c adds #20 (+0x14).
class InitiateMultipartUploadResult : public OssResult {
public:
    virtual ~InitiateMultipartUploadResult();
    const std::string &UploadId() const;
private:
    uint8_t pad0_[0x8]; // +0x0c..+0x13 own head gap
    std::string m_uploadId; // +0x14
};

// Upstream InventoryFormat (Types.h, enum class, 4B) is the first
// member of InventoryOSSBucketDestination (model/InventoryConfiguration.h).
enum class InventoryFormat { NotSet = 0, CSV = 1 };

class InventoryConfiguration {
public:
    void setIsEnabled(bool v);
    void setId(const std::string &v);
private:
    std::string m_id;
    bool m_isEnabled;
};

class InventoryFilter {
public:
    void setPrefix(const std::string &v);
private:
    std::string m_prefix;
};

class InventoryOSSBucketDestination {
public:
    void setAccountId(const std::string &v);
    void setRoleArn(const std::string &v);
    void setBucket(const std::string &v);
    void setPrefix(const std::string &v);
private:
    InventoryFormat m_format; // +0x00 (was pad0_[0x4])
    std::string m_accountId;
    std::string m_roleArn;
    std::string m_bucket;
    std::string m_prefix;
};

class InventorySSEKMS {
public:
    void setKeyId(const std::string &v);
private:
    std::string m_keyId;
};

// JSONOutputFormat defined with OutputFormat cluster below.

// Days() +0x00, CreatedBeforeDate() +0x04 (string): matches
// lib_batch9_oss_methods.cpp LifeCycleExpiration (uint32 +
// string, 8B). lib_batch8_oss_sdk.cpp spells +0x00 as flags
// cleared by setCreatedBeforeDate -- same slot, kept m_days.
class LifeCycleExpiration {
public:
    uint32_t Days() const;
    const std::string &CreatedBeforeDate() const;
private:
    uint32_t m_days;                 // +0x00
    std::string m_createdBeforeDate; // +0x04
};

// Expiration() returns the LifeCycleExpiration slot at +0x00
// (8B: Days word + CreatedBeforeDate string, sibling
// lib_batch9_oss_methods.cpp); StorageClass() loads +0x08.
// Prior std::string+pad spelling kept both offsets but mistyped
// the slot; return-by-ref is pointer-sized at -O0 either way.
class LifeCycleTransition {
public:
    uint32_t StorageClass() const;
    LifeCycleExpiration &Expiration();
    const LifeCycleExpiration &Expiration() const;
private:
    LifeCycleExpiration m_expiration; // +0x00 (8B)
    uint32_t m_storageClass;          // +0x08
};

// Canonical layout (sibling lib_batch9_oss_methods.cpp /
// stock C1 @0x3604dc: structs at +0x0c/+0x20/+0x38, vectors at
// +0x14/+0x28/+0x40, byte zeroed at +0x34): status @+0x08,
// LifeCycleExpiration slots (8B) at +0x0c/+0x20/+0x38 with
// vector<LifeCycleTransition> (12B) @+0x14 and vector<Tag>
// (12B) @+0x28 between them, has-expiration byte @+0x34.
class Tag;
// Prior 4B-string+pad16 spelling kept accessor offsets
// (+0x0c/+0x20/+0x38) but hid the vectors and mistyped the
// +0x34 byte as the expired-object-delete-marker setter
// target (stock strb @0x35b780 is +52 = +0x34, same slot).
class LifecycleRule {
public:
    void setExpiredObjectDeleteMarker(bool v);
    void setID(const std::string &v);
    void setPrefix(const std::string &v);
    LifeCycleExpiration &Expiration();
    LifeCycleExpiration &AbortMultipartUpload();
    LifeCycleExpiration &NoncurrentVersionExpiration();
private:
    std::string m_id;          // +0x00
    std::string m_prefix;      // +0x04
    uint32_t m_status;         // +0x08 (RuleStatus, lib_batch9)
    LifeCycleExpiration m_expiration; // +0x0c (8B)
    std::vector<LifeCycleTransition> m_transitions; // +0x14 (12B)
    LifeCycleExpiration m_abortMultipartUpload; // +0x20 (8B)
    std::vector<Tag> m_tags; // +0x28 (12B)
    bool m_hasExpiration;    // +0x34 (setExpiredObjectDeleteMarker target)
    uint8_t pad3_[0x3];
    LifeCycleExpiration m_noncurrentVersionExpiration; // +0x38 (8B)
    std::vector<LifeCycleTransition> m_noncurrentVersionTransitions; // +0x40
};

// Upstream Part (model/Part.h) and LiveChannelInfo
// (model/ListLiveChannelResult.h): element types of the
// PartList/LiveChannelList vectors below. Only completeness matters
// here (vector is 12B on arm32; no element is accessed in this TU).
class Part {
public:
    int32_t partNumber_;
    int64_t size_;
    uint64_t cRC64_;
    std::string lastModified_;
    std::string eTag_;
};

struct LiveChannelInfo {
    std::string name;
    std::string description;
    std::string status;
    std::string lastModified;
    std::string publishUrl;
    std::string playUrl;
};

// Stock _ZTV ListLiveChannelResult 16B @0x69d6d0, _ZTI 12B
// @0x69da04 base OssResult _ZTI@0x3c02ec; virtual ~dtor only.
class ListLiveChannelResult : public OssResult {
public:
    virtual ~ListLiveChannelResult();
    uint32_t MaxKeys() const;
    bool IsTruncated() const;
    const std::string &Marker() const;
    const std::string &Prefix() const;
    const std::string &NextMarker() const;
    const std::vector<LiveChannelInfo> &LiveChannelList() const;
private:
    std::string m_prefix;
    std::string m_marker;
    std::string m_nextMarker;
    std::vector<LiveChannelInfo> m_liveChannelList; // +0x18 (12B; was string+pad)
    uint32_t m_maxKeys;
    bool m_isTruncated;
};

class ListPartsRequest {
public:
    void setUploadId(const std::string &v);
private:
    uint8_t pad0_[0x40];
    std::string m_uploadId;
};

// Stock _ZTV ListPartsResult 16B @0x69d730, _ZTI 12B @0x69da4c
// base OssResult _ZTI@0x3c02ec; virtual ~dtor only.
class ListPartsResult : public OssResult {
public:
    virtual ~ListPartsResult();
    uint32_t MaxParts() const;
    uint32_t PartNumberMarker() const;
    uint32_t NextPartNumberMarker() const;
    bool IsTruncated() const;
    const std::string &UploadId() const;
    const std::string &Key() const;
    const std::string &Bucket() const;
    const std::string &EncodingType() const;
    const std::vector<Part> &PartList() const;
private:
    std::string m_uploadId;
    uint32_t m_maxParts;
    uint32_t m_partNumberMarker;
    uint32_t m_nextPartNumberMarker;
    std::string m_encodingType;
    std::string m_key;
    std::string m_bucket;
    bool m_isTruncated;
    uint8_t pad1_[0x3];
    std::vector<Part> m_partList; // PartList = std::vector<Part> (model/Part.h)
};

class LiveChannelRequest {
public:
    void setBucket(const std::string &v);
    const std::string &Bucket() const;
    const std::string &ChannelName() const;
private:
    uint8_t pad0_[0x30];
    std::string m_bucket;
    uint8_t pad1_[0x4];
    std::string m_channelName;
};

// ObjectMetaData defined above (before GetObjectResult, which
// holds it by value).

// Upstream (model/MultiCopyObjectRequest.h): srcBucket_
// @+0x6c, srcKey_ @+0x70, encodingType_ @+0x74, metaData_
// ObjectMetaData (48B) @+0x78 (MetaData @0x316114 adds #120).
// Prior std::string metaData spelling kept the offset but
// mistyped the member.
class MultiCopyObjectRequest {
public:
    const std::string &SrcBucket() const;
    const std::string &SrcKey() const;
    const ObjectMetaData &MetaData() const;
    const std::string &EncodingType() const;
private:
    uint8_t pad0_[0x6c];
    std::string m_srcBucket;
    std::string m_srcKey;
    std::string m_encodingType;
    ObjectMetaData m_metaData; // +0x78 (48B)
};

// Object/OSS base cluster: ObjectMetaData..OssResumableBaseRequest.
// OssBucket/Object/Resumable requests rebased onto OssRequest
// (defined with ServiceRequest below, _ZTV 44B @0x69c738 slots
// D1,D0,Headers,Parameters,Body,validate,payload,specialHeaders,
// specialParameters; its _ZTI 12B has base ServiceRequest _ZTI
// 8B @0x3c02bc).
// Derived _ZTVs 44B: OssBucketRequest @0x69c708, OssObjectRequest
// @0x69c6d8, OssResumableBaseRequest @0x69c6a8, all _ZTI base
// OssRequest @0x69c794. Canonical per lib_batch9_oss_methods.cpp.
// ServiceRequest head is 0x30, so bucket/key stay @+0x30/+0x34.
class OssBucketRequest;
class OssObjectRequest;
class OssResumableBaseRequest;

// OssResult/OssObjectResult defined above (before CopyObjectResult);
// see that cluster for _ZTV/_ZTI evidence.

// : OssObjectResult (16B head). _ZTV 16B WEAK @0x69d750, _ZTI 12B
// @0x69da64 base OssObjectResult _ZTI @0x3c0314; virtual ~dtor only.
// Rebase replaces former manual m_vptr/parseDone words; member
// offsets identical (Location +0x10, Key +0x18, CRC64 ldrd [#40],
// Content +0x30), so accessor bodies unchanged.
class CompleteMultipartUploadResult : public OssObjectResult {
public:
    virtual ~CompleteMultipartUploadResult();
    const std::string &Location() const;
    const std::string &Key() const;
    const std::string &Bucket() const;
    const std::string &ETag() const;
    const std::string &EncodingType() const;
    const std::string &Content() const;
private:
    std::string m_location;     // +0x10
    std::string m_bucket;       // +0x14
    std::string m_key;          // +0x18
    std::string m_ETag;         // +0x1c
    std::string m_encodingType; // +0x20
    uint8_t pad1_[0x4];         // +0x24..+0x27 alignment
    uint64_t m_crc64;           // +0x28
    std::string m_content;      // +0x30
};

// OssRequest/OssResumableBaseRequest defined with ServiceRequest
// cluster below (OssRequest : ServiceRequest, 44B _ZTV).

class OutputFormat {
public:
    // Stock _ZTVN12AlibabaCloud3OSS12OutputFormatE 28B @0x69e490
    // (.data.rel.ro): [0, _ZTI@0x69e4c4, 0, 0, validate@0x36a238,
    // pure, pure] = pure ~dtor + validate() const (returns int 0,
    // by-value, _ZNK...8validateEv @0x36a238) + pure toXML()/Type()
    // (return-by-value string, sret in r0 / this in r1 in CSV
    // overrides @0x36a3c8/@0x36a38c; canonical
    // lib_batch9_oss_dtors_pic.cpp spells return-by-ref _M& —
    // same 8B slot size, mangling differs, no call here).
    // Accessors below are non-virtual in stock (_ZNK... symbols).
    virtual ~OutputFormat() = 0;
    virtual int validate() const;
    virtual std::string toXML() const = 0;
    virtual std::string Type() const = 0;
    void setEnablePayloadCrc(bool v);
    void setKeepAllColumns(bool v);
    void setOutputHeader(bool v);
    void setOutputRawData(bool v);
    bool OutputRawData() const;
    bool KeepAllColumns() const;
    bool EnablePayloadCrc() const;
    bool OutputHeader() const;
private:
    bool m_keepAllColumns; // +0x04
    bool m_outputRawData;
    bool m_enablePayloadCrc;
    bool m_outputHeader;
};

// Derived OutputFormats rebased here (OutputFormat now defined
// above, no TU move needed): _ZTVN12AlibabaCloud3OSS15CSVOutputFormatE
// 28B @0x69e470 / _ZTVN12AlibabaCloud3OSS16JSONOutputFormatE 28B
// @0x69e450 (.data.rel.ro, GLOBAL), _ZTI 12B base _ZTI OutputFormat
// @0x69e4c4. Slots D1,D0,validate,toXML,Type match OutputFormat
// virtual order; toXML/Type declared (bodies in dtors TU, defined
// in their own TUs in stock) so slots stay concrete. Derived
// layout: base 8B (vptr+4 bools+pad) then strings @+0x08/+0x0c,
// identical to former pad stubs, so accessor bodies unchanged.
class CSVOutputFormat : public OutputFormat {
public:
    virtual ~CSVOutputFormat();
    virtual std::string toXML() const;
    virtual std::string Type() const;
    void setRecordDelimiter(const std::string &v);
    void setFieldDelimiter(const std::string &v);
    const std::string &FieldDelimiter() const;
    const std::string &RecordDelimiter() const;
private:
    std::string m_recordDelimiter; // +0x08
    std::string m_fieldDelimiter;  // +0x0c
};

class JSONOutputFormat : public OutputFormat {
public:
    virtual ~JSONOutputFormat();
    virtual std::string toXML() const;
    virtual std::string Type() const;
    void setRecordDelimiter(const std::string &v);
    const std::string &RecordDelimiter() const;
private:
    std::string m_recordDelimiter; // +0x08
};

// Stock _ZTV PutLiveChannelResult 16B @0x69d720, _ZTI 12B
// @0x69da40 base OssResult _ZTI@0x3c02ec; virtual ~dtor only.
class PutLiveChannelResult : public OssResult {
public:
    virtual ~PutLiveChannelResult();
    const std::string &PublishUrl() const;
    const std::string &PlayUrl() const;
private:
    std::string m_publishUrl; // +0x0c
    std::string m_playUrl;    // +0x10
};

// Upstream (model/PutObjectRequest.h): content_ shared_ptr
// @+0x40, metaData_ ObjectMetaData @+0x48 (MetaData @0x2d7810
// adds #72). Prior std::string metaData spelling kept the
// offset but mistyped the member.
class PutObjectRequest {
public:
    ObjectMetaData &MetaData();
private:
    uint8_t pad0_[0x40];
    std::shared_ptr<std::iostream> m_content; // +0x40 (8B)
    ObjectMetaData m_metaData; // +0x48 (48B)
};

// Upstream (model/PutObjectResult.h, OssObjectResult base):
// ETag string @+0x10 (ETag @0x3665fc adds #16), crc64_ u64 @+0x18
// (sibling lib_batch8_oss_outcome.cpp: CRC64 @0x366615 ldrd
// [this,#24]; ABI pads +0x14..+0x17), content_ shared_ptr @+0x20
// (Content @0x366630 adds #32). Prior pad[0xc]+string kept the
// offset but mistyped content_; pad0_[0x10]+u64@+0x14 understated
// crc64 alignment. Stock _ZTV PutObjectResult 16B @0x3c04c8
// (.rodata, WEAK): [0, _ZTI@0x3c037c, D1@0x1d0f4c, D0@0x1d10cc];
// _ZTI 12B base OssObjectResult _ZTI @0x3c0314 (canonical per
// lib_batch8_oss_outcome.cpp PutObjectResult : OssObjectResult).
class PutObjectResult : public OssObjectResult {
public:
    virtual ~PutObjectResult();
    const std::string &ETag() const;
    const std::shared_ptr<std::iostream> &Content() const;
private:
    std::string m_ETag; // +0x10 (OssObjectResult is 16B)
    uint64_t m_crc64; // +0x18
    std::shared_ptr<std::iostream> m_content; // +0x20 (8B)
};

class QosConfiguration {
public:
    void setTotalUploadBandwidth(long long v);
    void setIntranetUploadBandwidth(long long v);
    void setExtranetUploadBandwidth(long long v);
    void setTotalDownloadBandwidth(long long v);
    void setIntranetDownloadBandwidth(long long v);
    void setExtranetDownloadBandwidth(long long v);
    void setTotalQps(long long v);
    void setIntranetQps(long long v);
    void setExtranetQps(long long v);
private:
    long long m_totalUploadBandwidth;
    long long m_intranetUploadBandwidth;
    long long m_extranetUploadBandwidth;
    long long m_totalDownloadBandwidth;
    long long m_intranetDownloadBandwidth;
    long long m_extranetDownloadBandwidth;
    long long m_totalQps;
    long long m_intranetQps;
    long long m_extranetQps;
};

class RestoreObjectRequest {
public:
    void setDays(unsigned int v);
private:
    uint8_t pad0_[0x40];
    uint32_t m_days;
};

// Canonical layout (lib_batch9_oss_methods.cpp ServiceRequest,
// _ZTVN12AlibabaCloud3OSS14ServiceRequestE 28B @0x3c0478): vptr
// +0x00, m_flags +0x04, m_path +0x08, IOStreamFactory (std::function,
// 16B) +0x0c, TransferProgress (16B handler + void* userData, 20B)
// +0x1c -> +0x30. Prior std::string(4B) stubs at +0x0c/+0x1c kept
// accessor offsets but mistyped size/type (return-by-ref of a
// 16B/20B object as string); matching HttpRequest fix above
// (IOStreamFactorySR/TransferProgressSR defined there).
class ServiceRequest {
public:
    // Stock _ZTV 28B @0x3c0478 (.rodata, WEAK): [0, _ZTI@0x3c02bc,
    // pure,pure,pure,pure,pure] = pure ~dtor + pure
    // Headers/Parameters/Body (canonical lib_batch9_oss_methods.cpp:
    // return-by-value, hidden sret in r0 / this in r1; _ZTI 8B
    // @0x3c02bc -> _ZTVSt13... _class_type_info). Declaring them
    // (abstract) emits the 28B vtable shape instead of a pad-emulated
    // vptr; accessors below are non-virtual in stock (separate
    // _ZNK... symbols), so offsets unchanged.
    virtual ~ServiceRequest() = 0;
    virtual HeaderCollectionMeta Headers() const = 0;
    virtual HeaderCollectionMeta Parameters() const = 0;
    virtual std::shared_ptr<std::iostream> Body() const = 0;
    void setFlags(int v);
    void setPath(const std::string &v);
    int Flags() const;
    const IOStreamFactorySR &ResponseStreamFactory() const;
    const TransferProgressSR &TransferProgress() const;
private:
    int m_flags;                    // +0x04
    std::string m_path;             // +0x08
    IOStreamFactorySR m_responseStreamFactory; // +0x0c (16B -> +0x1c)
    TransferProgressSR m_transferProgress;     // +0x1c (20B -> +0x30)
};

// Real OssRequest : ServiceRequest (replaces former pad stub +
// OssRequestDerived workaround). _ZTV 44B @0x69c738 slots
// D1,D0,Headers,Parameters,Body,validate,payload,specialHeaders,
// specialParameters; its _ZTI 12B has base ServiceRequest _ZTI
// 8B @0x3c02bc.
// bucket()/key() non-virtual, @+0x30/+0x34 (ServiceRequest 0x30).
class OssRequest : public ServiceRequest {
public:
    virtual ~OssRequest();
    virtual HeaderCollectionMeta Headers() const;
    virtual HeaderCollectionMeta Parameters() const;
    virtual std::shared_ptr<std::iostream> Body() const;
    virtual int validate() const;
    virtual std::string payload() const;
    virtual HeaderCollectionMeta specialHeaders() const;
    virtual HeaderCollectionMeta specialParameters() const;
    const std::string &bucket() const;
    const std::string &key() const;
protected:
    std::string m_bucket; // +0x30
    std::string m_key;    // +0x34
};

class OssBucketRequest : public OssRequest {
public:
    virtual ~OssBucketRequest();
    virtual int validate() const;
    void setBucket(const std::string &v);
};

class OssObjectRequest : public OssRequest {
public:
    virtual ~OssObjectRequest();
    virtual int validate() const;
    virtual HeaderCollectionMeta specialHeaders() const;
    virtual HeaderCollectionMeta specialParameters() const;
    void setBucket(const std::string &v);
    void setKey(const std::string &v);
    void setVersionId(const std::string &v);
    uint32_t RequestPayer() const;
    const std::string &VersionId() const;
private:
    uint32_t m_requestPayer; // +0x38
    std::string m_versionId; // +0x3c
};

class OssResumableBaseRequest : public OssRequest {
public:
    virtual ~OssResumableBaseRequest();
    virtual int validate() const;
    void setPartSize(unsigned long long v);
    void setObjectSize(unsigned long long v);
    void setThreadNum(unsigned int v);
    void setTrafficLimit(unsigned long long v);
    void setBucket(const std::string &v);
    void setKey(const std::string &v);
    void setObjectMtime(const std::string &v);
    void setVersionId(const std::string &v);
    uint32_t ThreadNum() const;
    uint32_t RequestPayer() const;
    const std::string &CheckpointDir() const;
    const std::wstring &CheckpointDirW() const;
    const std::string &ObjectMtime() const;
    const std::string &VersionId() const;
private:
    unsigned long long m_partSize;     // +0x38
    unsigned long long m_objectSize;   // +0x40
    uint32_t m_threadNum;              // +0x48
    std::string m_checkpointDir;       // +0x4c
    std::wstring m_checkpointDirW;     // +0x50
    std::string m_objectMtime;         // +0x54
    uint32_t m_requestPayer;           // +0x58
    uint8_t pad1_[0x4];
    unsigned long long m_trafficLimit; // +0x60
    std::string m_versionId;           // +0x68
};

// Upstream (ServiceResult.h): vptr +0x00, requestId_ string +0x04
// (RequestId @0x315d7c adds #4), payload_ shared_ptr +0x08 (payload
// @0x315d94 adds #8), headerCollection_ HeaderCollection map
// (24B) +0x10 (headerCollection @0x315dac adds #16), responseCode_
// int @+0x28. Prior string stubs at +0x08/+0x10 kept offsets but
// mistyped both members.
class ServiceResult {
public:
    // Stock _ZTVN12AlibabaCloud3OSS13ServiceResultE 16B @0x69d9d0
    // (.data.rel.ro, WEAK): [0, _ZTI@0x69dc44, D1@0x315d08,
    // D0@0x315d5c] = concrete virtual ~dtor only (canonical
    // lib_batch9_oss_dtors_pic.cpp); accessors non-virtual here.
    virtual ~ServiceResult();
    void setResponseCode(int v);
    void setRequestId(const std::string &v);
    const std::string &RequestId() const;
    const std::shared_ptr<std::iostream> &payload() const;
    const HeaderCollectionMeta &headerCollection() const;
private:
    std::string m_requestId; // +0x04
    std::shared_ptr<std::iostream> m_payload; // +0x08 (8B)
    HeaderCollectionMeta m_headerCollection; // +0x10 (24B -> +0x28)
    int m_responseCode; // +0x28
};

class SignUtils {
public:
    const std::string &CanonicalString() const;
private:
    uint8_t pad0_[0x4];
    std::string m_canonicalString;
};

// type() @0x3501ac loads the word at +0x04; version() @0x3501c4
// returns this+0x0c (lib_batch8_oss_sdk.cpp Signer strings at
// +0x08/+0x0c). Stock _ZTVN12AlibabaCloud3OSS6SignerE 20B
// @0x69e188 (.data.rel.ro): [0, _ZTI@0x69e19c, 0, 0, pure] =
// pure ~dtor + pure generate(const string&,const string&) const
// (canonical lib_batch9_oss_dtors_pic.cpp); _ZTI 8B @0x69e19c
// -> _ZTS @0x624ce0. vptr +0x00, type word +0x04, name/version
// strings +0x08/+0x0c; declaring the pure slots emits the stock
// vtable shape instead of a pad-emulated vptr.
class Signer {
public:
    virtual ~Signer() = 0;
    virtual void generate(const std::string &, const std::string &) const = 0;
    uint32_t type() const;
private:
    uint32_t m_type;    // +0x04
    std::string m_name;    // +0x08 (lib_batch8_oss_sdk.cpp)
    std::string m_version; // +0x0c (lib_batch8_oss_sdk.cpp)
};

class Tag {
public:
    void setKey(const std::string &v);
    void setValue(const std::string &v);
    const std::string &Key() const;
    const std::string &Value() const;
private:
    std::string m_key;
    std::string m_value;
};

// Upstream (model/UploadObjectRequest.h): filePath_ @+0x6c
// (FilePath @0x31609c adds #108), content_ shared_ptr @+0x70,
// metaData_ ObjectMetaData @+0x78 (MetaData @0x3160b4 adds
// #120), encodingType_ @+0xa8 (EncodingType @0x325308 adds
// #168), filePathW_ @+0xac. Prior string+pad spellings kept
// every offset but mistyped content_/metaData_.
class UploadObjectRequest {
public:
    const std::string &FilePath() const;
    const ObjectMetaData &MetaData() const;
    const std::wstring &FilePathW() const;
    const std::string &EncodingType() const;
private:
    uint8_t pad0_[0x6c];
    std::string m_filePath; // +0x6c
    std::shared_ptr<std::iostream> m_content; // +0x70 (8B)
    ObjectMetaData m_metaData; // +0x78 (48B -> +0xa8)
    std::string m_encodingType; // +0xa8
    std::wstring m_filePathW; // +0xac (FilePathW @0x3160cc adds #172)
};

class UploadPartCopyRequest {
public:
    void setPartNumber(unsigned int v);
    void setTrafficLimit(unsigned long long v);
    void setUploadId(const std::string &v);
private:
    uint8_t pad0_[0x40];
    std::string m_uploadId;
    uint8_t pad1_[0x8];
    uint32_t m_partNumber;
    uint8_t pad2_[0x38];
    unsigned long long m_trafficLimit;
};

// Stock _ZTV UploadPartCopyResult 16B @0x69cb90, _ZTI 12B
// @0x69cd00 base OssObjectResult _ZTI@0x3c0314; virtual ~dtor
// only. Own lastModified_/eTag_ @+0x10/+0x14 (+ sourceVersionId_
// @+0x18 upstream, lib8 outcome).
class UploadPartCopyResult : public OssObjectResult {
public:
    virtual ~UploadPartCopyResult();
    const std::string &LastModified() const;
    const std::string &ETag() const;
private:
    std::string m_lastModified; // +0x10
    std::string m_ETag;         // +0x14
    std::string m_sourceVersionId; // +0x18
};

class UploadPartRequest {
public:
    void setPartNumber(int v);
    void setTrafficLimit(unsigned long long v);
    void setUploadId(const std::string &v);
    void setUserAgent(const std::string &v);
    int PartNumber() const;
private:
    uint8_t pad0_[0x40];
    int m_partNumber;
    std::string m_uploadId;
    uint8_t pad1_[0x18];
    unsigned long long m_trafficLimit;
    std::string m_userAgent;
};

// ADDRESS: FIRMWAREEXE 0x002d7810
// SYMBOL: _ZN12AlibabaCloud3OSS16PutObjectRequest8MetaDataEv
ObjectMetaData &AlibabaCloud::OSS::PutObjectRequest::MetaData()
{
    return m_metaData;
}

// ADDRESS: FIRMWAREEXE 0x002da654
// SYMBOL: _ZN12AlibabaCloud3OSS14ObjectMetaData12HttpMetaDataEv
HeaderCollectionMeta &AlibabaCloud::OSS::ObjectMetaData::HttpMetaData()
{
    return m_httpMetaData;
}

// ADDRESS: FIRMWAREEXE 0x002da66c
// SYMBOL: _ZNK12AlibabaCloud3OSS14ObjectMetaData12HttpMetaDataEv
const HeaderCollectionMeta &AlibabaCloud::OSS::ObjectMetaData::HttpMetaData() const
{
    return m_httpMetaData;
}

// ADDRESS: FIRMWAREEXE 0x002da738
// SYMBOL: _ZN12AlibabaCloud3OSS14ObjectMetaData12UserMetaDataEv
HeaderCollectionMeta &AlibabaCloud::OSS::ObjectMetaData::UserMetaData()
{
    return m_userMetaData;
}

// ADDRESS: FIRMWAREEXE 0x002da74c
// SYMBOL: _ZNK12AlibabaCloud3OSS14ObjectMetaData12UserMetaDataEv
const HeaderCollectionMeta &AlibabaCloud::OSS::ObjectMetaData::UserMetaData() const
{
    return m_userMetaData;
}

// ADDRESS: FIRMWAREEXE 0x002dc3a4
// SYMBOL: _ZNK12AlibabaCloud3OSS10OssRequest6bucketEv
const std::string &AlibabaCloud::OSS::OssRequest::bucket() const
{
    return m_bucket;
}

// ADDRESS: FIRMWAREEXE 0x002dc3bc
// SYMBOL: _ZNK12AlibabaCloud3OSS10OssRequest3keyEv
const std::string &AlibabaCloud::OSS::OssRequest::key() const
{
    return m_key;
}

// ADDRESS: FIRMWAREEXE 0x002dc40c
// SYMBOL: _ZN12AlibabaCloud3OSS16OssBucketRequest9setBucketERKSs
void AlibabaCloud::OSS::OssBucketRequest::setBucket(const std::string &v)
{
    m_bucket = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc4a0
// SYMBOL: _ZN12AlibabaCloud3OSS16OssObjectRequest9setBucketERKSs
void AlibabaCloud::OSS::OssObjectRequest::setBucket(const std::string &v)
{
    m_bucket = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc4d8
// SYMBOL: _ZN12AlibabaCloud3OSS16OssObjectRequest6setKeyERKSs
void AlibabaCloud::OSS::OssObjectRequest::setKey(const std::string &v)
{
    m_key = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc528
// SYMBOL: _ZNK12AlibabaCloud3OSS16OssObjectRequest12RequestPayerEv
uint32_t AlibabaCloud::OSS::OssObjectRequest::RequestPayer() const
{
    return m_requestPayer;
}

// ADDRESS: FIRMWAREEXE 0x002dc540
// SYMBOL: _ZN12AlibabaCloud3OSS16OssObjectRequest12setVersionIdERKSs
void AlibabaCloud::OSS::OssObjectRequest::setVersionId(const std::string &v)
{
    m_versionId = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc55c
// SYMBOL: _ZNK12AlibabaCloud3OSS16OssObjectRequest9VersionIdEv
const std::string &AlibabaCloud::OSS::OssObjectRequest::VersionId() const
{
    return m_versionId;
}

// ADDRESS: FIRMWAREEXE 0x002dc7cc
// SYMBOL: _ZN12AlibabaCloud3OSS23OssResumableBaseRequest9setBucketERKSs
void AlibabaCloud::OSS::OssResumableBaseRequest::setBucket(const std::string &v)
{
    m_bucket = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc804
// SYMBOL: _ZN12AlibabaCloud3OSS23OssResumableBaseRequest6setKeyERKSs
void AlibabaCloud::OSS::OssResumableBaseRequest::setKey(const std::string &v)
{
    m_key = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc83c
// SYMBOL: _ZN12AlibabaCloud3OSS23OssResumableBaseRequest11setPartSizeEy
void AlibabaCloud::OSS::OssResumableBaseRequest::setPartSize(unsigned long long v)
{
    m_partSize = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc878
// SYMBOL: _ZN12AlibabaCloud3OSS23OssResumableBaseRequest13setObjectSizeEy
void AlibabaCloud::OSS::OssResumableBaseRequest::setObjectSize(unsigned long long v)
{
    m_objectSize = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc8b4
// SYMBOL: _ZN12AlibabaCloud3OSS23OssResumableBaseRequest12setThreadNumEj
void AlibabaCloud::OSS::OssResumableBaseRequest::setThreadNum(unsigned int v)
{
    m_threadNum = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc8cc
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest9ThreadNumEv
uint32_t AlibabaCloud::OSS::OssResumableBaseRequest::ThreadNum() const
{
    return m_threadNum;
}

// ADDRESS: FIRMWAREEXE 0x002dc90c
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest13CheckpointDirEv
const std::string &AlibabaCloud::OSS::OssResumableBaseRequest::CheckpointDir() const
{
    return m_checkpointDir;
}

// ADDRESS: FIRMWAREEXE 0x002dc94c
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest14CheckpointDirWEv
const std::wstring &AlibabaCloud::OSS::OssResumableBaseRequest::CheckpointDirW() const
{
    return m_checkpointDirW;
}

// ADDRESS: FIRMWAREEXE 0x002dc964
// SYMBOL: _ZN12AlibabaCloud3OSS23OssResumableBaseRequest14setObjectMtimeERKSs
void AlibabaCloud::OSS::OssResumableBaseRequest::setObjectMtime(const std::string &v)
{
    m_objectMtime = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc980
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest11ObjectMtimeEv
const std::string &AlibabaCloud::OSS::OssResumableBaseRequest::ObjectMtime() const
{
    return m_objectMtime;
}

// ADDRESS: FIRMWAREEXE 0x002dc9b0
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest12RequestPayerEv
uint32_t AlibabaCloud::OSS::OssResumableBaseRequest::RequestPayer() const
{
    return m_requestPayer;
}

// ADDRESS: FIRMWAREEXE 0x002dc9c8
// SYMBOL: _ZN12AlibabaCloud3OSS23OssResumableBaseRequest15setTrafficLimitEy
void AlibabaCloud::OSS::OssResumableBaseRequest::setTrafficLimit(unsigned long long v)
{
    m_trafficLimit = v;
}

// ADDRESS: FIRMWAREEXE 0x002dca04
// SYMBOL: _ZN12AlibabaCloud3OSS23OssResumableBaseRequest12setVersionIdERKSs
void AlibabaCloud::OSS::OssResumableBaseRequest::setVersionId(const std::string &v)
{
    m_versionId = v;
}

// ADDRESS: FIRMWAREEXE 0x002dca20
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest9VersionIdEv
const std::string &AlibabaCloud::OSS::OssResumableBaseRequest::VersionId() const
{
    return m_versionId;
}

// ADDRESS: FIRMWAREEXE 0x002dca7c
// SYMBOL: _ZN12AlibabaCloud3OSS18LiveChannelRequest9setBucketERKSs
void AlibabaCloud::OSS::LiveChannelRequest::setBucket(const std::string &v)
{
    m_bucket = v;
}

// ADDRESS: FIRMWAREEXE 0x002dca98
// SYMBOL: _ZNK12AlibabaCloud3OSS18LiveChannelRequest6BucketEv
const std::string &AlibabaCloud::OSS::LiveChannelRequest::Bucket() const
{
    return m_bucket;
}

// ADDRESS: FIRMWAREEXE 0x002dcad8
// SYMBOL: _ZNK12AlibabaCloud3OSS18LiveChannelRequest11ChannelNameEv
const std::string &AlibabaCloud::OSS::LiveChannelRequest::ChannelName() const
{
    return m_channelName;
}

// ADDRESS: FIRMWAREEXE 0x002dd698
// SYMBOL: _ZNK12AlibabaCloud3OSS14ServiceRequest5FlagsEv
int AlibabaCloud::OSS::ServiceRequest::Flags() const
{
    return m_flags;
}

// ADDRESS: FIRMWAREEXE 0x002dd6b0
// SYMBOL: _ZNK12AlibabaCloud3OSS14ServiceRequest21ResponseStreamFactoryEv
const IOStreamFactorySR &AlibabaCloud::OSS::ServiceRequest::ResponseStreamFactory() const
{
    return m_responseStreamFactory;
}

// ADDRESS: FIRMWAREEXE 0x002dd6e4
// SYMBOL: _ZNK12AlibabaCloud3OSS14ServiceRequest16TransferProgressEv
const TransferProgressSR &AlibabaCloud::OSS::ServiceRequest::TransferProgress() const
{
    return m_transferProgress;
}

// ADDRESS: FIRMWAREEXE 0x002dd718
// SYMBOL: _ZN12AlibabaCloud3OSS14ServiceRequest7setPathERKSs
void AlibabaCloud::OSS::ServiceRequest::setPath(const std::string &v)
{
    m_path = v;
}

// ADDRESS: FIRMWAREEXE 0x002dd734
// SYMBOL: _ZN12AlibabaCloud3OSS14ServiceRequest8setFlagsEi
void AlibabaCloud::OSS::ServiceRequest::setFlags(int v)
{
    m_flags = v;
}

// ADDRESS: FIRMWAREEXE 0x002f63c8
// SYMBOL: _ZN12AlibabaCloud3OSS11HttpMessage4BodyEv
std::shared_ptr<std::iostream> &AlibabaCloud::OSS::HttpMessage::Body()
{
    return m_body;
}

// ADDRESS: FIRMWAREEXE 0x002f63e0
// SYMBOL: _ZNK12AlibabaCloud3OSS11HttpRequest21ResponseStreamFactoryEv
const IOStreamFactorySR &AlibabaCloud::OSS::HttpRequest::ResponseStreamFactory() const
{
    return m_responseStreamFactory;
}

// ADDRESS: FIRMWAREEXE 0x002f63f8
// SYMBOL: _ZNK12AlibabaCloud3OSS11HttpRequest16TransferProgressEv
const TransferProgressSR &AlibabaCloud::OSS::HttpRequest::TransferProgress() const
{
    return m_transferProgress;
}

// ADDRESS: FIRMWAREEXE 0x003033b0
// SYMBOL: _ZNK12AlibabaCloud3OSS3Tag3KeyEv
const std::string &AlibabaCloud::OSS::Tag::Key() const
{
    return m_key;
}

// ADDRESS: FIRMWAREEXE 0x003033c4
// SYMBOL: _ZNK12AlibabaCloud3OSS3Tag5ValueEv
const std::string &AlibabaCloud::OSS::Tag::Value() const
{
    return m_value;
}

// ADDRESS: FIRMWAREEXE 0x00304ac4
// SYMBOL: _ZNK12AlibabaCloud3OSS8CORSRule14AllowedOriginsEv
const std::list<std::string> &AlibabaCloud::OSS::CORSRule::AllowedOrigins() const
{
    return m_allowedOrigins;
}

// ADDRESS: FIRMWAREEXE 0x00304ad8
// SYMBOL: _ZNK12AlibabaCloud3OSS8CORSRule14AllowedMethodsEv
const std::list<std::string> &AlibabaCloud::OSS::CORSRule::AllowedMethods() const
{
    return m_allowedMethods;
}

// ADDRESS: FIRMWAREEXE 0x00304af0
// SYMBOL: _ZNK12AlibabaCloud3OSS8CORSRule14AllowedHeadersEv
const std::list<std::string> &AlibabaCloud::OSS::CORSRule::AllowedHeaders() const
{
    return m_allowedHeaders;
}

// ADDRESS: FIRMWAREEXE 0x00304b08
// SYMBOL: _ZNK12AlibabaCloud3OSS8CORSRule13ExposeHeadersEv
const std::list<std::string> &AlibabaCloud::OSS::CORSRule::ExposeHeaders() const
{
    return m_exposeHeaders;
}

// ADDRESS: FIRMWAREEXE 0x00304b20
// SYMBOL: _ZNK12AlibabaCloud3OSS8CORSRule13MaxAgeSecondsEv
int AlibabaCloud::OSS::CORSRule::MaxAgeSeconds() const
{
    return m_maxAgeSeconds;
}

// ADDRESS: FIRMWAREEXE 0x00307468
// SYMBOL: _ZNK12AlibabaCloud3OSS20DeleteObjectsRequest5QuietEv
bool AlibabaCloud::OSS::DeleteObjectsRequest::Quiet() const
{
    return m_quiet;
}

// ADDRESS: FIRMWAREEXE 0x00307480
// SYMBOL: _ZNK12AlibabaCloud3OSS20DeleteObjectsRequest12EncodingTypeEv
const std::string &AlibabaCloud::OSS::DeleteObjectsRequest::EncodingType() const
{
    return m_encodingType;
}

// ADDRESS: FIRMWAREEXE 0x00307498
// SYMBOL: _ZNK12AlibabaCloud3OSS20DeleteObjectsRequest7KeyListEv
const std::list<std::string> &AlibabaCloud::OSS::DeleteObjectsRequest::KeyList() const
{
    return m_keyList;
}

// ADDRESS: FIRMWAREEXE 0x003074b0
// SYMBOL: _ZN12AlibabaCloud3OSS20DeleteObjectsRequest8setQuietEb
void AlibabaCloud::OSS::DeleteObjectsRequest::setQuiet(bool v)
{
    m_quiet = v;
}

// ADDRESS: FIRMWAREEXE 0x003074cc
// SYMBOL: _ZN12AlibabaCloud3OSS20DeleteObjectsRequest15setEncodingTypeERKSs
void AlibabaCloud::OSS::DeleteObjectsRequest::setEncodingType(const std::string &v)
{
    m_encodingType = v;
}

// ADDRESS: FIRMWAREEXE 0x00307fe8
// SYMBOL: _ZN12AlibabaCloud3OSS16GetObjectRequest26setModifiedSinceConstraintERKSs
void AlibabaCloud::OSS::GetObjectRequest::setModifiedSinceConstraint(const std::string &v)
{
    m_modifiedSinceConstraint = v;
}

// ADDRESS: FIRMWAREEXE 0x00308004
// SYMBOL: _ZN12AlibabaCloud3OSS16GetObjectRequest28setUnmodifiedSinceConstraintERKSs
void AlibabaCloud::OSS::GetObjectRequest::setUnmodifiedSinceConstraint(const std::string &v)
{
    m_unmodifiedSinceConstraint = v;
}

// ADDRESS: FIRMWAREEXE 0x00308090
// SYMBOL: _ZN12AlibabaCloud3OSS16GetObjectRequest10setProcessERKSs
void AlibabaCloud::OSS::GetObjectRequest::setProcess(const std::string &v)
{
    m_process = v;
}

// ADDRESS: FIRMWAREEXE 0x00308118
// SYMBOL: _ZN12AlibabaCloud3OSS16GetObjectRequest15setTrafficLimitEy
void AlibabaCloud::OSS::GetObjectRequest::setTrafficLimit(unsigned long long v)
{
    m_trafficLimit = v;
}

// ADDRESS: FIRMWAREEXE 0x00308138
// SYMBOL: _ZN12AlibabaCloud3OSS16GetObjectRequest12setUserAgentERKSs
void AlibabaCloud::OSS::GetObjectRequest::setUserAgent(const std::string &v)
{
    m_userAgent = v;
}

// ADDRESS: FIRMWAREEXE 0x00308c68
// SYMBOL: _ZN12AlibabaCloud3OSS20RestoreObjectRequest7setDaysEj
void AlibabaCloud::OSS::RestoreObjectRequest::setDays(unsigned int v)
{
    m_days = v;
}

// ADDRESS: FIRMWAREEXE 0x00308f90
// SYMBOL: _ZNK12AlibabaCloud3OSS27DeleteObjectVersionsRequest5QuietEv
bool AlibabaCloud::OSS::DeleteObjectVersionsRequest::Quiet() const
{
    return m_quiet;
}

// ADDRESS: FIRMWAREEXE 0x00308fa8
// SYMBOL: _ZNK12AlibabaCloud3OSS27DeleteObjectVersionsRequest12EncodingTypeEv
const std::string &AlibabaCloud::OSS::DeleteObjectVersionsRequest::EncodingType() const
{
    return m_encodingType;
}

// ADDRESS: FIRMWAREEXE 0x00308ff8
// SYMBOL: _ZNK12AlibabaCloud3OSS27DeleteObjectVersionsRequest7ObjectsEv
const std::vector<ObjectIdentifier> &AlibabaCloud::OSS::DeleteObjectVersionsRequest::Objects() const
{
    return m_objects;
}

// ADDRESS: FIRMWAREEXE 0x00309028
// SYMBOL: _ZN12AlibabaCloud3OSS27DeleteObjectVersionsRequest8setQuietEb
void AlibabaCloud::OSS::DeleteObjectVersionsRequest::setQuiet(bool v)
{
    m_quiet = v;
}

// ADDRESS: FIRMWAREEXE 0x00309044
// SYMBOL: _ZN12AlibabaCloud3OSS27DeleteObjectVersionsRequest15setEncodingTypeERKSs
void AlibabaCloud::OSS::DeleteObjectVersionsRequest::setEncodingType(const std::string &v)
{
    m_encodingType = v;
}

// ADDRESS: FIRMWAREEXE 0x003094d0
// SYMBOL: _ZNK12AlibabaCloud3OSS16ObjectIdentifier3KeyEv
const std::string &AlibabaCloud::OSS::ObjectIdentifier::Key() const
{
    return m_key;
}

// ADDRESS: FIRMWAREEXE 0x003094e4
// SYMBOL: _ZNK12AlibabaCloud3OSS16ObjectIdentifier9VersionIdEv
const std::string &AlibabaCloud::OSS::ObjectIdentifier::VersionId() const
{
    return m_versionId;
}

// ADDRESS: FIRMWAREEXE 0x0030acc4
// SYMBOL: _ZN12AlibabaCloud3OSS27GeneratePresignedUrlRequest9setBucketERKSs
void AlibabaCloud::OSS::GeneratePresignedUrlRequest::setBucket(const std::string &v)
{
    m_bucket = v;
}

// ADDRESS: FIRMWAREEXE 0x0030ace0
// SYMBOL: _ZN12AlibabaCloud3OSS27GeneratePresignedUrlRequest6setKeyERKSs
void AlibabaCloud::OSS::GeneratePresignedUrlRequest::setKey(const std::string &v)
{
    m_key = v;
}

// ADDRESS: FIRMWAREEXE 0x0030b388
// SYMBOL: _ZN12AlibabaCloud3OSS17UploadPartRequest13setPartNumberEi
void AlibabaCloud::OSS::UploadPartRequest::setPartNumber(int v)
{
    m_partNumber = v;
}

// ADDRESS: FIRMWAREEXE 0x0030b3a0
// SYMBOL: _ZN12AlibabaCloud3OSS17UploadPartRequest11setUploadIdERKSs
void AlibabaCloud::OSS::UploadPartRequest::setUploadId(const std::string &v)
{
    m_uploadId = v;
}

// ADDRESS: FIRMWAREEXE 0x0030b41c
// SYMBOL: _ZN12AlibabaCloud3OSS17UploadPartRequest15setTrafficLimitEy
void AlibabaCloud::OSS::UploadPartRequest::setTrafficLimit(unsigned long long v)
{
    m_trafficLimit = v;
}

// ADDRESS: FIRMWAREEXE 0x0030b43c
// SYMBOL: _ZN12AlibabaCloud3OSS17UploadPartRequest12setUserAgentERKSs
void AlibabaCloud::OSS::UploadPartRequest::setUserAgent(const std::string &v)
{
    m_userAgent = v;
}

// ADDRESS: FIRMWAREEXE 0x0030b47c
// SYMBOL: _ZNK12AlibabaCloud3OSS17UploadPartRequest10PartNumberEv
int AlibabaCloud::OSS::UploadPartRequest::PartNumber() const
{
    return m_partNumber;
}

// ADDRESS: FIRMWAREEXE 0x0030bc10
// SYMBOL: _ZN12AlibabaCloud3OSS21UploadPartCopyRequest13setPartNumberEj
void AlibabaCloud::OSS::UploadPartCopyRequest::setPartNumber(unsigned int v)
{
    m_partNumber = v;
}

// ADDRESS: FIRMWAREEXE 0x0030bc28
// SYMBOL: _ZN12AlibabaCloud3OSS21UploadPartCopyRequest11setUploadIdERKSs
void AlibabaCloud::OSS::UploadPartCopyRequest::setUploadId(const std::string &v)
{
    m_uploadId = v;
}

// ADDRESS: FIRMWAREEXE 0x0030bd30
// SYMBOL: _ZN12AlibabaCloud3OSS21UploadPartCopyRequest15setTrafficLimitEy
void AlibabaCloud::OSS::UploadPartCopyRequest::setTrafficLimit(unsigned long long v)
{
    m_trafficLimit = v;
}

// ADDRESS: FIRMWAREEXE 0x00315d7c
// SYMBOL: _ZNK12AlibabaCloud3OSS13ServiceResult9RequestIdEv
const std::string &AlibabaCloud::OSS::ServiceResult::RequestId() const
{
    return m_requestId;
}

// ADDRESS: FIRMWAREEXE 0x00315d94
// SYMBOL: _ZNK12AlibabaCloud3OSS13ServiceResult7payloadEv
const std::shared_ptr<std::iostream> &AlibabaCloud::OSS::ServiceResult::payload() const
{
    return m_payload;
}

// ADDRESS: FIRMWAREEXE 0x00315dac
// SYMBOL: _ZNK12AlibabaCloud3OSS13ServiceResult16headerCollectionEv
const HeaderCollectionMeta &AlibabaCloud::OSS::ServiceResult::headerCollection() const
{
    return m_headerCollection;
}

// ADDRESS: FIRMWAREEXE 0x00315dc4
// SYMBOL: _ZN12AlibabaCloud3OSS13ServiceResult12setRequestIdERKSs
void AlibabaCloud::OSS::ServiceResult::setRequestId(const std::string &v)
{
    m_requestId = v;
}

// ADDRESS: FIRMWAREEXE 0x00315e18
// SYMBOL: _ZN12AlibabaCloud3OSS13ServiceResult15setResponseCodeEi
void AlibabaCloud::OSS::ServiceResult::setResponseCode(int v)
{
    m_responseCode = v;
}

// ADDRESS: FIRMWAREEXE 0x00315e30
// SYMBOL: _ZN12AlibabaCloud3OSS9OssResult9ParseDoneEv
bool AlibabaCloud::OSS::OssResult::ParseDone()
{
    return m_parseDone;
}

// ADDRESS: FIRMWAREEXE 0x0031609c
// SYMBOL: _ZNK12AlibabaCloud3OSS19UploadObjectRequest8FilePathEv
const std::string &AlibabaCloud::OSS::UploadObjectRequest::FilePath() const
{
    return m_filePath;
}

// ADDRESS: FIRMWAREEXE 0x003160b4
// SYMBOL: _ZNK12AlibabaCloud3OSS19UploadObjectRequest8MetaDataEv
const ObjectMetaData &AlibabaCloud::OSS::UploadObjectRequest::MetaData() const
{
    return m_metaData;
}

// ADDRESS: FIRMWAREEXE 0x003160cc
// SYMBOL: _ZNK12AlibabaCloud3OSS19UploadObjectRequest9FilePathWEv
const std::wstring &AlibabaCloud::OSS::UploadObjectRequest::FilePathW() const
{
    return m_filePathW;
}

// ADDRESS: FIRMWAREEXE 0x003160e4
// SYMBOL: _ZNK12AlibabaCloud3OSS22MultiCopyObjectRequest9SrcBucketEv
const std::string &AlibabaCloud::OSS::MultiCopyObjectRequest::SrcBucket() const
{
    return m_srcBucket;
}

// ADDRESS: FIRMWAREEXE 0x003160fc
// SYMBOL: _ZNK12AlibabaCloud3OSS22MultiCopyObjectRequest6SrcKeyEv
const std::string &AlibabaCloud::OSS::MultiCopyObjectRequest::SrcKey() const
{
    return m_srcKey;
}

// ADDRESS: FIRMWAREEXE 0x00316114
// SYMBOL: _ZNK12AlibabaCloud3OSS22MultiCopyObjectRequest8MetaDataEv
const ObjectMetaData &AlibabaCloud::OSS::MultiCopyObjectRequest::MetaData() const
{
    return m_metaData;
}

// ADDRESS: FIRMWAREEXE 0x0031612c
// SYMBOL: _ZNK12AlibabaCloud3OSS21DownloadObjectRequest8FilePathEv
const std::string &AlibabaCloud::OSS::DownloadObjectRequest::FilePath() const
{
    return m_filePath;
}

// ADDRESS: FIRMWAREEXE 0x00316144
// SYMBOL: _ZNK12AlibabaCloud3OSS21DownloadObjectRequest12TempFilePathEv
const std::string &AlibabaCloud::OSS::DownloadObjectRequest::TempFilePath() const
{
    return m_tempFilePath;
}

// ADDRESS: FIRMWAREEXE 0x0031615c
// SYMBOL: _ZNK12AlibabaCloud3OSS21DownloadObjectRequest9FilePathWEv
const std::wstring &AlibabaCloud::OSS::DownloadObjectRequest::FilePathW() const
{
    return m_filePathW;
}

// ADDRESS: FIRMWAREEXE 0x00316174
// SYMBOL: _ZNK12AlibabaCloud3OSS21DownloadObjectRequest10RangeIsSetEv
bool AlibabaCloud::OSS::DownloadObjectRequest::RangeIsSet() const
{
    return m_rangeIsSet;
}

// ADDRESS: FIRMWAREEXE 0x003161c4
// SYMBOL: _ZNK12AlibabaCloud3OSS21DownloadObjectRequest23ModifiedSinceConstraintEv
const std::string &AlibabaCloud::OSS::DownloadObjectRequest::ModifiedSinceConstraint() const
{
    return m_modifiedSinceConstraint;
}

// ADDRESS: FIRMWAREEXE 0x003161dc
// SYMBOL: _ZNK12AlibabaCloud3OSS21DownloadObjectRequest25UnmodifiedSinceConstraintEv
const std::string &AlibabaCloud::OSS::DownloadObjectRequest::UnmodifiedSinceConstraint() const
{
    return m_unmodifiedSinceConstraint;
}

// ADDRESS: FIRMWAREEXE 0x003161f4
// SYMBOL: _ZNK12AlibabaCloud3OSS21DownloadObjectRequest23MatchingETagsConstraintEv
const std::vector<std::string> &AlibabaCloud::OSS::DownloadObjectRequest::MatchingETagsConstraint() const
{
    return m_matchingETagsConstraint;
}

// ADDRESS: FIRMWAREEXE 0x0031620c
// SYMBOL: _ZNK12AlibabaCloud3OSS21DownloadObjectRequest26NonmatchingETagsConstraintEv
const std::vector<std::string> &AlibabaCloud::OSS::DownloadObjectRequest::NonmatchingETagsConstraint() const
{
    return m_nonmatchingETagsConstraint;
}

// ADDRESS: FIRMWAREEXE 0x00316224
// SYMBOL: _ZNK12AlibabaCloud3OSS21DownloadObjectRequest24ResponseHeaderParametersEv
const std::string &AlibabaCloud::OSS::DownloadObjectRequest::ResponseHeaderParameters() const
{
    return m_responseHeaderParameters;
}

// ADDRESS: FIRMWAREEXE 0x00325308
// SYMBOL: _ZNK12AlibabaCloud3OSS19UploadObjectRequest12EncodingTypeEv
const std::string &AlibabaCloud::OSS::UploadObjectRequest::EncodingType() const
{
    return m_encodingType;
}

// ADDRESS: FIRMWAREEXE 0x0032540c
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssResult9RequestIdEv
const std::string &AlibabaCloud::OSS::OssResult::RequestId() const
{
    return m_requestId;
}

// ADDRESS: FIRMWAREEXE 0x00325424
// SYMBOL: _ZNK12AlibabaCloud3OSS15OssObjectResult9VersionIdEv
const std::string &AlibabaCloud::OSS::OssObjectResult::VersionId() const
{
    return m_versionId;
}

// ADDRESS: FIRMWAREEXE 0x0032543c
// SYMBOL: _ZNK12AlibabaCloud3OSS29InitiateMultipartUploadResult8UploadIdEv
const std::string &AlibabaCloud::OSS::InitiateMultipartUploadResult::UploadId() const
{
    return m_uploadId;
}

// ADDRESS: FIRMWAREEXE 0x00328e54
// SYMBOL: _ZN12AlibabaCloud3OSS21DownloadObjectRequest26setModifiedSinceConstraintERKSs
void AlibabaCloud::OSS::DownloadObjectRequest::setModifiedSinceConstraint(const std::string &v)
{
    m_modifiedSinceConstraint = v;
}

// ADDRESS: FIRMWAREEXE 0x00328e70
// SYMBOL: _ZN12AlibabaCloud3OSS21DownloadObjectRequest28setUnmodifiedSinceConstraintERKSs
void AlibabaCloud::OSS::DownloadObjectRequest::setUnmodifiedSinceConstraint(const std::string &v)
{
    m_unmodifiedSinceConstraint = v;
}

// ADDRESS: FIRMWAREEXE 0x0032da4c
// SYMBOL: _ZNK12AlibabaCloud3OSS15GetObjectResult8MetadataEv
const AlibabaCloud::OSS::ObjectMetaData &AlibabaCloud::OSS::GetObjectResult::Metadata() const
{
    return m_metadata;
}

// ADDRESS: FIRMWAREEXE 0x0032da64
// SYMBOL: _ZNK12AlibabaCloud3OSS21DownloadObjectRequest13TempFilePathWEv
const std::wstring &AlibabaCloud::OSS::DownloadObjectRequest::TempFilePathW() const
{
    return m_tempFilePathW;
}

// ADDRESS: FIRMWAREEXE 0x003332d0
// SYMBOL: _ZN12AlibabaCloud3OSS16CopyObjectResult7setEtagERKSs
void AlibabaCloud::OSS::CopyObjectResult::setEtag(const std::string &v)
{
    m_ETag = v;
}

// ADDRESS: FIRMWAREEXE 0x003332ec
// SYMBOL: _ZN12AlibabaCloud3OSS16CopyObjectResult15setLastModifiedERKSs
void AlibabaCloud::OSS::CopyObjectResult::setLastModified(const std::string &v)
{
    m_lastModified = v;
}

// ADDRESS: FIRMWAREEXE 0x00333308
// SYMBOL: _ZN12AlibabaCloud3OSS16CopyObjectResult12setVersionIdERKSs
void AlibabaCloud::OSS::CopyObjectResult::setVersionId(const std::string &v)
{
    m_versionId = v;
}

// ADDRESS: FIRMWAREEXE 0x00333324
// SYMBOL: _ZN12AlibabaCloud3OSS16CopyObjectResult12setRequestIdERKSs
void AlibabaCloud::OSS::CopyObjectResult::setRequestId(const std::string &v)
{
    m_requestId = v;
}

// ADDRESS: FIRMWAREEXE 0x00333340
// SYMBOL: _ZNK12AlibabaCloud3OSS22MultiCopyObjectRequest12EncodingTypeEv
const std::string &AlibabaCloud::OSS::MultiCopyObjectRequest::EncodingType() const
{
    return m_encodingType;
}

// ADDRESS: FIRMWAREEXE 0x003501ac
// SYMBOL: _ZNK12AlibabaCloud3OSS6Signer4typeEv
uint32_t AlibabaCloud::OSS::Signer::type() const
{
    return m_type;
}

// ADDRESS: FIRMWAREEXE 0x00350448
// SYMBOL: _ZNK12AlibabaCloud3OSS6Client13configurationEv
const std::string &AlibabaCloud::OSS::Client::configuration() const
{
    return m_configuration;
}

// ADDRESS: FIRMWAREEXE 0x003556b4
// SYMBOL: _ZNK12AlibabaCloud3OSS9SignUtils15CanonicalStringEv
const std::string &AlibabaCloud::OSS::SignUtils::CanonicalString() const
{
    return m_canonicalString;
}

// ADDRESS: FIRMWAREEXE 0x00358374
// SYMBOL: _ZN12AlibabaCloud3OSS15InventoryFilter9setPrefixERKSs
void AlibabaCloud::OSS::InventoryFilter::setPrefix(const std::string &v)
{
    m_prefix = v;
}

// ADDRESS: FIRMWAREEXE 0x00358390
// SYMBOL: _ZN12AlibabaCloud3OSS15InventorySSEKMS8setKeyIdERKSs
void AlibabaCloud::OSS::InventorySSEKMS::setKeyId(const std::string &v)
{
    m_keyId = v;
}

// ADDRESS: FIRMWAREEXE 0x00358420
// SYMBOL: _ZN12AlibabaCloud3OSS29InventoryOSSBucketDestination12setAccountIdERKSs
void AlibabaCloud::OSS::InventoryOSSBucketDestination::setAccountId(const std::string &v)
{
    m_accountId = v;
}

// ADDRESS: FIRMWAREEXE 0x0035843c
// SYMBOL: _ZN12AlibabaCloud3OSS29InventoryOSSBucketDestination10setRoleArnERKSs
void AlibabaCloud::OSS::InventoryOSSBucketDestination::setRoleArn(const std::string &v)
{
    m_roleArn = v;
}

// ADDRESS: FIRMWAREEXE 0x00358458
// SYMBOL: _ZN12AlibabaCloud3OSS29InventoryOSSBucketDestination9setBucketERKSs
void AlibabaCloud::OSS::InventoryOSSBucketDestination::setBucket(const std::string &v)
{
    m_bucket = v;
}

// ADDRESS: FIRMWAREEXE 0x00358474
// SYMBOL: _ZN12AlibabaCloud3OSS29InventoryOSSBucketDestination9setPrefixERKSs
void AlibabaCloud::OSS::InventoryOSSBucketDestination::setPrefix(const std::string &v)
{
    m_prefix = v;
}

// ADDRESS: FIRMWAREEXE 0x0035863c
// SYMBOL: _ZN12AlibabaCloud3OSS22InventoryConfiguration5setIdERKSs
void AlibabaCloud::OSS::InventoryConfiguration::setId(const std::string &v)
{
    m_id = v;
}

// ADDRESS: FIRMWAREEXE 0x00358658
// SYMBOL: _ZN12AlibabaCloud3OSS22InventoryConfiguration12setIsEnabledEb
void AlibabaCloud::OSS::InventoryConfiguration::setIsEnabled(bool v)
{
    m_isEnabled = v;
}

// ADDRESS: FIRMWAREEXE 0x0035b640
// SYMBOL: _ZN12AlibabaCloud3OSS3Tag6setKeyERKSs
void AlibabaCloud::OSS::Tag::setKey(const std::string &v)
{
    m_key = v;
}

// ADDRESS: FIRMWAREEXE 0x0035b65c
// SYMBOL: _ZN12AlibabaCloud3OSS3Tag8setValueERKSs
void AlibabaCloud::OSS::Tag::setValue(const std::string &v)
{
    m_value = v;
}

// ADDRESS: FIRMWAREEXE 0x0035b68c
// SYMBOL: _ZN12AlibabaCloud3OSS19LifeCycleTransition10ExpirationEv
LifeCycleExpiration &AlibabaCloud::OSS::LifeCycleTransition::Expiration()
{
    return m_expiration;
}

// ADDRESS: FIRMWAREEXE 0x0035b6a0
// SYMBOL: _ZN12AlibabaCloud3OSS13LifecycleRule10ExpirationEv
LifeCycleExpiration &AlibabaCloud::OSS::LifecycleRule::Expiration()
{
    return m_expiration;
}

// ADDRESS: FIRMWAREEXE 0x0035b6b8
// SYMBOL: _ZN12AlibabaCloud3OSS13LifecycleRule20AbortMultipartUploadEv
LifeCycleExpiration &AlibabaCloud::OSS::LifecycleRule::AbortMultipartUpload()
{
    return m_abortMultipartUpload;
}

// ADDRESS: FIRMWAREEXE 0x0035b6d0
// SYMBOL: _ZN12AlibabaCloud3OSS13LifecycleRule5setIDERKSs
void AlibabaCloud::OSS::LifecycleRule::setID(const std::string &v)
{
    m_id = v;
}

// ADDRESS: FIRMWAREEXE 0x0035b6ec
// SYMBOL: _ZN12AlibabaCloud3OSS13LifecycleRule9setPrefixERKSs
void AlibabaCloud::OSS::LifecycleRule::setPrefix(const std::string &v)
{
    m_prefix = v;
}

// ADDRESS: FIRMWAREEXE 0x0035b758
// SYMBOL: _ZN12AlibabaCloud3OSS13LifecycleRule27NoncurrentVersionExpirationEv
LifeCycleExpiration &AlibabaCloud::OSS::LifecycleRule::NoncurrentVersionExpiration()
{
    return m_noncurrentVersionExpiration;
}

// ADDRESS: FIRMWAREEXE 0x0035b770
// SYMBOL: _ZN12AlibabaCloud3OSS13LifecycleRule28setExpiredObjectDeleteMarkerEb
void AlibabaCloud::OSS::LifecycleRule::setExpiredObjectDeleteMarker(bool v)
{
    m_hasExpiration = v;
}

// ADDRESS: FIRMWAREEXE 0x0035d4a4
// SYMBOL: _ZN12AlibabaCloud3OSS8CORSRule16setMaxAgeSecondsEi
void AlibabaCloud::OSS::CORSRule::setMaxAgeSeconds(int v)
{
    m_maxAgeSeconds = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fd08
// SYMBOL: _ZN12AlibabaCloud3OSS16QosConfiguration23setTotalUploadBandwidthEx
void AlibabaCloud::OSS::QosConfiguration::setTotalUploadBandwidth(long long v)
{
    m_totalUploadBandwidth = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fd28
// SYMBOL: _ZN12AlibabaCloud3OSS16QosConfiguration26setIntranetUploadBandwidthEx
void AlibabaCloud::OSS::QosConfiguration::setIntranetUploadBandwidth(long long v)
{
    m_intranetUploadBandwidth = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fd48
// SYMBOL: _ZN12AlibabaCloud3OSS16QosConfiguration26setExtranetUploadBandwidthEx
void AlibabaCloud::OSS::QosConfiguration::setExtranetUploadBandwidth(long long v)
{
    m_extranetUploadBandwidth = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fd68
// SYMBOL: _ZN12AlibabaCloud3OSS16QosConfiguration25setTotalDownloadBandwidthEx
void AlibabaCloud::OSS::QosConfiguration::setTotalDownloadBandwidth(long long v)
{
    m_totalDownloadBandwidth = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fd88
// SYMBOL: _ZN12AlibabaCloud3OSS16QosConfiguration28setIntranetDownloadBandwidthEx
void AlibabaCloud::OSS::QosConfiguration::setIntranetDownloadBandwidth(long long v)
{
    m_intranetDownloadBandwidth = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fda8
// SYMBOL: _ZN12AlibabaCloud3OSS16QosConfiguration28setExtranetDownloadBandwidthEx
void AlibabaCloud::OSS::QosConfiguration::setExtranetDownloadBandwidth(long long v)
{
    m_extranetDownloadBandwidth = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fdc8
// SYMBOL: _ZN12AlibabaCloud3OSS16QosConfiguration11setTotalQpsEx
void AlibabaCloud::OSS::QosConfiguration::setTotalQps(long long v)
{
    m_totalQps = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fde8
// SYMBOL: _ZN12AlibabaCloud3OSS16QosConfiguration14setIntranetQpsEx
void AlibabaCloud::OSS::QosConfiguration::setIntranetQps(long long v)
{
    m_intranetQps = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fe08
// SYMBOL: _ZN12AlibabaCloud3OSS16QosConfiguration14setExtranetQpsEx
void AlibabaCloud::OSS::QosConfiguration::setExtranetQps(long long v)
{
    m_extranetQps = v;
}

// ADDRESS: FIRMWAREEXE 0x00360b28
// SYMBOL: _ZNK12AlibabaCloud3OSS19LifeCycleExpiration4DaysEv
uint32_t AlibabaCloud::OSS::LifeCycleExpiration::Days() const
{
    return m_days;
}

// ADDRESS: FIRMWAREEXE 0x00360b40
// SYMBOL: _ZNK12AlibabaCloud3OSS19LifeCycleExpiration17CreatedBeforeDateEv
const std::string &AlibabaCloud::OSS::LifeCycleExpiration::CreatedBeforeDate() const
{
    return m_createdBeforeDate;
}

// ADDRESS: FIRMWAREEXE 0x00360b58
// SYMBOL: _ZNK12AlibabaCloud3OSS19LifeCycleTransition10ExpirationEv
const LifeCycleExpiration &AlibabaCloud::OSS::LifeCycleTransition::Expiration() const
{
    return m_expiration;
}

// ADDRESS: FIRMWAREEXE 0x00360b6c
// SYMBOL: _ZNK12AlibabaCloud3OSS19LifeCycleTransition12StorageClassEv
uint32_t AlibabaCloud::OSS::LifeCycleTransition::StorageClass() const
{
    return m_storageClass;
}

// ADDRESS: FIRMWAREEXE 0x00362d8c
// SYMBOL: _ZNK12AlibabaCloud3OSS18DeleteObjectResult12DeleteMarkerEv
bool AlibabaCloud::OSS::DeleteObjectResult::DeleteMarker() const
{
    return m_deleteMarker;
}

// ADDRESS: FIRMWAREEXE 0x00365054
// SYMBOL: _ZNK12AlibabaCloud3OSS26DeleteObjectVersionsResult5QuietEv
bool AlibabaCloud::OSS::DeleteObjectVersionsResult::Quiet() const
{
    return m_quiet;
}

// ADDRESS: FIRMWAREEXE 0x0036506c
// SYMBOL: _ZNK12AlibabaCloud3OSS26DeleteObjectVersionsResult14DeletedObjectsEv
const std::vector<DeletedObject> &AlibabaCloud::OSS::DeleteObjectVersionsResult::DeletedObjects() const
{
    return m_deletedObjects;
}

// ADDRESS: FIRMWAREEXE 0x00365120
// SYMBOL: _ZN12AlibabaCloud3OSS13DeletedObject6setKeyERKSs
void AlibabaCloud::OSS::DeletedObject::setKey(const std::string &v)
{
    m_key = v;
}

// ADDRESS: FIRMWAREEXE 0x0036513c
// SYMBOL: _ZN12AlibabaCloud3OSS13DeletedObject12setVersionIdERKSs
void AlibabaCloud::OSS::DeletedObject::setVersionId(const std::string &v)
{
    m_versionId = v;
}

// ADDRESS: FIRMWAREEXE 0x00365158
// SYMBOL: _ZN12AlibabaCloud3OSS13DeletedObject24setDeleteMarkerVersionIdERKSs
void AlibabaCloud::OSS::DeletedObject::setDeleteMarkerVersionId(const std::string &v)
{
    m_deleteMarkerVersionId = v;
}

// ADDRESS: FIRMWAREEXE 0x00365174
// SYMBOL: _ZN12AlibabaCloud3OSS13DeletedObject15setDeleteMarkerEb
void AlibabaCloud::OSS::DeletedObject::setDeleteMarker(bool v)
{
    m_deleteMarker = v;
}

// ADDRESS: FIRMWAREEXE 0x0036600c
// SYMBOL: _ZNK12AlibabaCloud3OSS19DeleteObjectsResult5QuietEv
bool AlibabaCloud::OSS::DeleteObjectsResult::Quiet() const
{
    return m_quiet;
}

// ADDRESS: FIRMWAREEXE 0x00366024
// SYMBOL: _ZNK12AlibabaCloud3OSS19DeleteObjectsResult7keyListEv
const std::list<std::string> &AlibabaCloud::OSS::DeleteObjectsResult::keyList() const
{
    return m_keyList;
}

// ADDRESS: FIRMWAREEXE 0x003665fc
// SYMBOL: _ZNK12AlibabaCloud3OSS15PutObjectResult4ETagEv
const std::string &AlibabaCloud::OSS::PutObjectResult::ETag() const
{
    return m_ETag;
}

// ADDRESS: FIRMWAREEXE 0x00366630
// SYMBOL: _ZNK12AlibabaCloud3OSS15PutObjectResult7ContentEv
const std::shared_ptr<std::iostream> &AlibabaCloud::OSS::PutObjectResult::Content() const
{
    return m_content;
}

// ADDRESS: FIRMWAREEXE 0x0036a168
// SYMBOL: _ZN12AlibabaCloud3OSS12OutputFormat19setEnablePayloadCrcEb
void AlibabaCloud::OSS::OutputFormat::setEnablePayloadCrc(bool v)
{
    m_enablePayloadCrc = v;
}

// ADDRESS: FIRMWAREEXE 0x0036a184
// SYMBOL: _ZN12AlibabaCloud3OSS12OutputFormat17setKeepAllColumnsEb
void AlibabaCloud::OSS::OutputFormat::setKeepAllColumns(bool v)
{
    m_keepAllColumns = v;
}

// ADDRESS: FIRMWAREEXE 0x0036a1a0
// SYMBOL: _ZN12AlibabaCloud3OSS12OutputFormat15setOutputHeaderEb
void AlibabaCloud::OSS::OutputFormat::setOutputHeader(bool v)
{
    m_outputHeader = v;
}

// ADDRESS: FIRMWAREEXE 0x0036a1bc
// SYMBOL: _ZN12AlibabaCloud3OSS12OutputFormat16setOutputRawDataEb
void AlibabaCloud::OSS::OutputFormat::setOutputRawData(bool v)
{
    m_outputRawData = v;
}

// ADDRESS: FIRMWAREEXE 0x0036a1d8
// SYMBOL: _ZNK12AlibabaCloud3OSS12OutputFormat13OutputRawDataEv
bool AlibabaCloud::OSS::OutputFormat::OutputRawData() const
{
    return m_outputRawData;
}

// ADDRESS: FIRMWAREEXE 0x0036a1f0
// SYMBOL: _ZNK12AlibabaCloud3OSS12OutputFormat14KeepAllColumnsEv
bool AlibabaCloud::OSS::OutputFormat::KeepAllColumns() const
{
    return m_keepAllColumns;
}

// ADDRESS: FIRMWAREEXE 0x0036a208
// SYMBOL: _ZNK12AlibabaCloud3OSS12OutputFormat16EnablePayloadCrcEv
bool AlibabaCloud::OSS::OutputFormat::EnablePayloadCrc() const
{
    return m_enablePayloadCrc;
}

// ADDRESS: FIRMWAREEXE 0x0036a220
// SYMBOL: _ZNK12AlibabaCloud3OSS12OutputFormat12OutputHeaderEv
bool AlibabaCloud::OSS::OutputFormat::OutputHeader() const
{
    return m_outputHeader;
}

// ADDRESS: FIRMWAREEXE 0x0036a324
// SYMBOL: _ZN12AlibabaCloud3OSS15CSVOutputFormat18setRecordDelimiterERKSs
void AlibabaCloud::OSS::CSVOutputFormat::setRecordDelimiter(const std::string &v)
{
    m_recordDelimiter = v;
}

// ADDRESS: FIRMWAREEXE 0x0036a340
// SYMBOL: _ZN12AlibabaCloud3OSS15CSVOutputFormat17setFieldDelimiterERKSs
void AlibabaCloud::OSS::CSVOutputFormat::setFieldDelimiter(const std::string &v)
{
    m_fieldDelimiter = v;
}

// ADDRESS: FIRMWAREEXE 0x0036a35c
// SYMBOL: _ZNK12AlibabaCloud3OSS15CSVOutputFormat14FieldDelimiterEv
const std::string &AlibabaCloud::OSS::CSVOutputFormat::FieldDelimiter() const
{
    return m_fieldDelimiter;
}

// ADDRESS: FIRMWAREEXE 0x0036a374
// SYMBOL: _ZNK12AlibabaCloud3OSS15CSVOutputFormat15RecordDelimiterEv
const std::string &AlibabaCloud::OSS::CSVOutputFormat::RecordDelimiter() const
{
    return m_recordDelimiter;
}

// ADDRESS: FIRMWAREEXE 0x0036a80c
// SYMBOL: _ZN12AlibabaCloud3OSS16JSONOutputFormat18setRecordDelimiterERKSs
void AlibabaCloud::OSS::JSONOutputFormat::setRecordDelimiter(const std::string &v)
{
    m_recordDelimiter = v;
}

// ADDRESS: FIRMWAREEXE 0x0036a828
// SYMBOL: _ZNK12AlibabaCloud3OSS16JSONOutputFormat15RecordDelimiterEv
const std::string &AlibabaCloud::OSS::JSONOutputFormat::RecordDelimiter() const
{
    return m_recordDelimiter;
}

// ADDRESS: FIRMWAREEXE 0x0036c698
// SYMBOL: _ZNK12AlibabaCloud3OSS29CompleteMultipartUploadResult8LocationEv
const std::string &AlibabaCloud::OSS::CompleteMultipartUploadResult::Location() const
{
    return m_location;
}

// ADDRESS: FIRMWAREEXE 0x0036c6b0
// SYMBOL: _ZNK12AlibabaCloud3OSS29CompleteMultipartUploadResult3KeyEv
const std::string &AlibabaCloud::OSS::CompleteMultipartUploadResult::Key() const
{
    return m_key;
}

// ADDRESS: FIRMWAREEXE 0x0036c6c8
// SYMBOL: _ZNK12AlibabaCloud3OSS29CompleteMultipartUploadResult6BucketEv
const std::string &AlibabaCloud::OSS::CompleteMultipartUploadResult::Bucket() const
{
    return m_bucket;
}

// ADDRESS: FIRMWAREEXE 0x0036c6e0
// SYMBOL: _ZNK12AlibabaCloud3OSS29CompleteMultipartUploadResult4ETagEv
const std::string &AlibabaCloud::OSS::CompleteMultipartUploadResult::ETag() const
{
    return m_ETag;
}

// ADDRESS: FIRMWAREEXE 0x0036c6f8
// SYMBOL: _ZNK12AlibabaCloud3OSS29CompleteMultipartUploadResult12EncodingTypeEv
const std::string &AlibabaCloud::OSS::CompleteMultipartUploadResult::EncodingType() const
{
    return m_encodingType;
}

// ADDRESS: FIRMWAREEXE 0x0036c72c
// SYMBOL: _ZNK12AlibabaCloud3OSS29CompleteMultipartUploadResult7ContentEv
const std::string &AlibabaCloud::OSS::CompleteMultipartUploadResult::Content() const
{
    return m_content;
}

// ADDRESS: FIRMWAREEXE 0x0036ca78
// SYMBOL: _ZN12AlibabaCloud3OSS30InitiateMultipartUploadRequest13setSequentialEb
void AlibabaCloud::OSS::InitiateMultipartUploadRequest::setSequential(bool v)
{
    m_sequential = v;
}

// ADDRESS: FIRMWAREEXE 0x0036ca94
// SYMBOL: _ZN12AlibabaCloud3OSS30InitiateMultipartUploadRequest8MetaDataEv
std::string &AlibabaCloud::OSS::InitiateMultipartUploadRequest::MetaData()
{
    return m_metaData;
}

// ADDRESS: FIRMWAREEXE 0x0036d358
// SYMBOL: _ZN12AlibabaCloud3OSS30CompleteMultipartUploadRequest11setUploadIdERKSs
void AlibabaCloud::OSS::CompleteMultipartUploadRequest::setUploadId(const std::string &v)
{
    m_uploadId = v;
}

// ADDRESS: FIRMWAREEXE 0x0036d558
// SYMBOL: _ZN12AlibabaCloud3OSS30CompleteMultipartUploadRequest8MetaDataEv
std::string &AlibabaCloud::OSS::CompleteMultipartUploadRequest::MetaData()
{
    return m_metaData;
}

// ADDRESS: FIRMWAREEXE 0x0036e2c0
// SYMBOL: _ZNK12AlibabaCloud3OSS20UploadPartCopyResult12LastModifiedEv
const std::string &AlibabaCloud::OSS::UploadPartCopyResult::LastModified() const
{
    return m_lastModified;
}

// ADDRESS: FIRMWAREEXE 0x0036e2d8
// SYMBOL: _ZNK12AlibabaCloud3OSS20UploadPartCopyResult4ETagEv
const std::string &AlibabaCloud::OSS::UploadPartCopyResult::ETag() const
{
    return m_ETag;
}

// ADDRESS: FIRMWAREEXE 0x0036eb0c
// SYMBOL: _ZNK12AlibabaCloud3OSS15ListPartsResult8UploadIdEv
const std::string &AlibabaCloud::OSS::ListPartsResult::UploadId() const
{
    return m_uploadId;
}

// ADDRESS: FIRMWAREEXE 0x0036eb24
// SYMBOL: _ZNK12AlibabaCloud3OSS15ListPartsResult3KeyEv
const std::string &AlibabaCloud::OSS::ListPartsResult::Key() const
{
    return m_key;
}

// ADDRESS: FIRMWAREEXE 0x0036eb3c
// SYMBOL: _ZNK12AlibabaCloud3OSS15ListPartsResult6BucketEv
const std::string &AlibabaCloud::OSS::ListPartsResult::Bucket() const
{
    return m_bucket;
}

// ADDRESS: FIRMWAREEXE 0x0036eb54
// SYMBOL: _ZNK12AlibabaCloud3OSS15ListPartsResult12EncodingTypeEv
const std::string &AlibabaCloud::OSS::ListPartsResult::EncodingType() const
{
    return m_encodingType;
}

// ADDRESS: FIRMWAREEXE 0x0036eb6c
// SYMBOL: _ZNK12AlibabaCloud3OSS15ListPartsResult8MaxPartsEv
uint32_t AlibabaCloud::OSS::ListPartsResult::MaxParts() const
{
    return m_maxParts;
}

// ADDRESS: FIRMWAREEXE 0x0036eb84
// SYMBOL: _ZNK12AlibabaCloud3OSS15ListPartsResult16PartNumberMarkerEv
uint32_t AlibabaCloud::OSS::ListPartsResult::PartNumberMarker() const
{
    return m_partNumberMarker;
}

// ADDRESS: FIRMWAREEXE 0x0036eb9c
// SYMBOL: _ZNK12AlibabaCloud3OSS15ListPartsResult20NextPartNumberMarkerEv
uint32_t AlibabaCloud::OSS::ListPartsResult::NextPartNumberMarker() const
{
    return m_nextPartNumberMarker;
}

// ADDRESS: FIRMWAREEXE 0x0036ebb4
// SYMBOL: _ZNK12AlibabaCloud3OSS15ListPartsResult8PartListEv
const std::vector<Part> &AlibabaCloud::OSS::ListPartsResult::PartList() const
{
    return m_partList;
}

// ADDRESS: FIRMWAREEXE 0x0036ebcc
// SYMBOL: _ZNK12AlibabaCloud3OSS15ListPartsResult11IsTruncatedEv
bool AlibabaCloud::OSS::ListPartsResult::IsTruncated() const
{
    return m_isTruncated;
}

// ADDRESS: FIRMWAREEXE 0x0036ecec
// SYMBOL: _ZN12AlibabaCloud3OSS16ListPartsRequest11setUploadIdERKSs
void AlibabaCloud::OSS::ListPartsRequest::setUploadId(const std::string &v)
{
    m_uploadId = v;
}

// ADDRESS: FIRMWAREEXE 0x0036f1ec
// SYMBOL: _ZNK12AlibabaCloud3OSS20PutLiveChannelResult10PublishUrlEv
const std::string &AlibabaCloud::OSS::PutLiveChannelResult::PublishUrl() const
{
    return m_publishUrl;
}

// ADDRESS: FIRMWAREEXE 0x0036f204
// SYMBOL: _ZNK12AlibabaCloud3OSS20PutLiveChannelResult7PlayUrlEv
const std::string &AlibabaCloud::OSS::PutLiveChannelResult::PlayUrl() const
{
    return m_playUrl;
}

// ADDRESS: FIRMWAREEXE 0x0036f84c
// SYMBOL: _ZNK12AlibabaCloud3OSS21ListLiveChannelResult6MarkerEv
const std::string &AlibabaCloud::OSS::ListLiveChannelResult::Marker() const
{
    return m_marker;
}

// ADDRESS: FIRMWAREEXE 0x0036f864
// SYMBOL: _ZNK12AlibabaCloud3OSS21ListLiveChannelResult7MaxKeysEv
uint32_t AlibabaCloud::OSS::ListLiveChannelResult::MaxKeys() const
{
    return m_maxKeys;
}

// ADDRESS: FIRMWAREEXE 0x0036f87c
// SYMBOL: _ZNK12AlibabaCloud3OSS21ListLiveChannelResult6PrefixEv
const std::string &AlibabaCloud::OSS::ListLiveChannelResult::Prefix() const
{
    return m_prefix;
}

// ADDRESS: FIRMWAREEXE 0x0036f894
// SYMBOL: _ZNK12AlibabaCloud3OSS21ListLiveChannelResult10NextMarkerEv
const std::string &AlibabaCloud::OSS::ListLiveChannelResult::NextMarker() const
{
    return m_nextMarker;
}

// ADDRESS: FIRMWAREEXE 0x0036f8ac
// SYMBOL: _ZNK12AlibabaCloud3OSS21ListLiveChannelResult11IsTruncatedEv
bool AlibabaCloud::OSS::ListLiveChannelResult::IsTruncated() const
{
    return m_isTruncated;
}

// ADDRESS: FIRMWAREEXE 0x0036f8c4
// SYMBOL: _ZNK12AlibabaCloud3OSS21ListLiveChannelResult15LiveChannelListEv
const std::vector<LiveChannelInfo> &AlibabaCloud::OSS::ListLiveChannelResult::LiveChannelList() const
{
    return m_liveChannelList;
}

// ADDRESS: FIRMWAREEXE 0x0037063c
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelStatResult6StatusEv
LiveChannelStatus AlibabaCloud::OSS::GetLiveChannelStatResult::Status() const
{
    return m_status;
}

// ADDRESS: FIRMWAREEXE 0x00370654
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelStatResult13ConnectedTimeEv
const std::string &AlibabaCloud::OSS::GetLiveChannelStatResult::ConnectedTime() const
{
    return m_connectedTime;
}

// ADDRESS: FIRMWAREEXE 0x0037066c
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelStatResult10RemoteAddrEv
const std::string &AlibabaCloud::OSS::GetLiveChannelStatResult::RemoteAddr() const
{
    return m_remoteAddr;
}

// ADDRESS: FIRMWAREEXE 0x00370684
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelStatResult5WidthEv
uint32_t AlibabaCloud::OSS::GetLiveChannelStatResult::Width() const
{
    return m_width;
}

// ADDRESS: FIRMWAREEXE 0x0037069c
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelStatResult6HeightEv
uint32_t AlibabaCloud::OSS::GetLiveChannelStatResult::Height() const
{
    return m_height;
}

// ADDRESS: FIRMWAREEXE 0x003706ec
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelStatResult10VideoCodecEv
const std::string &AlibabaCloud::OSS::GetLiveChannelStatResult::VideoCodec() const
{
    return m_videoCodec;
}

// ADDRESS: FIRMWAREEXE 0x0037073c
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelStatResult10AudioCodecEv
const std::string &AlibabaCloud::OSS::GetLiveChannelStatResult::AudioCodec() const
{
    return m_audioCodec;
}

// ADDRESS: FIRMWAREEXE 0x00370ba0
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelInfoResult11DescriptionEv
const std::string &AlibabaCloud::OSS::GetLiveChannelInfoResult::Description() const
{
    return m_description;
}

// ADDRESS: FIRMWAREEXE 0x00370bb8
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelInfoResult6StatusEv
LiveChannelStatus AlibabaCloud::OSS::GetLiveChannelInfoResult::Status() const
{
    return m_status;
}

// ADDRESS: FIRMWAREEXE 0x00370bd0
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelInfoResult4TypeEv
const std::string &AlibabaCloud::OSS::GetLiveChannelInfoResult::Type() const
{
    return m_type;
}

// ADDRESS: FIRMWAREEXE 0x00370c20
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelInfoResult12PlaylistNameEv
const std::string &AlibabaCloud::OSS::GetLiveChannelInfoResult::PlaylistName() const
{
    return m_playlistName;
}

// ADDRESS: FIRMWAREEXE 0x00370f8c
// SYMBOL: _ZNK12AlibabaCloud3OSS27GetLiveChannelHistoryResult14LiveRecordListEv
const std::vector<AlibabaCloud::OSS::LiveRecord> &AlibabaCloud::OSS::GetLiveChannelHistoryResult::LiveRecordList() const
{
    return m_liveRecordList;
}

// ADDRESS: FIRMWAREEXE 0x003717ac
// SYMBOL: _ZNK12AlibabaCloud3OSS20GetVodPlaylistResult15PlaylistContentEv
const std::string &AlibabaCloud::OSS::GetVodPlaylistResult::PlaylistContent() const
{
    return m_playlistContent;
}

// ADDRESS: FIRMWAREEXE 0x003718fc
// SYMBOL: _ZN12AlibabaCloud3OSS28GenerateRTMPSignedUrlRequest11setPlayListERKSs
void AlibabaCloud::OSS::GenerateRTMPSignedUrlRequest::setPlayList(const std::string &v)
{
    m_playList = v;
}

// ADDRESS: FIRMWAREEXE 0x00371918
// SYMBOL: _ZN12AlibabaCloud3OSS28GenerateRTMPSignedUrlRequest10setExpiresEy
void AlibabaCloud::OSS::GenerateRTMPSignedUrlRequest::setExpires(unsigned long long v)
{
    m_expires = v;
}

// ADDRESS: FIRMWAREEXE 0x00371938
// SYMBOL: _ZNK12AlibabaCloud3OSS28GenerateRTMPSignedUrlRequest8PlayListEv
const std::string &AlibabaCloud::OSS::GenerateRTMPSignedUrlRequest::PlayList() const
{
    return m_playList;
}

} // namespace OSS
} // namespace AlibabaCloud
