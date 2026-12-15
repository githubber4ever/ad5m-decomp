// TU layout: AlibabaCloud::OSS default-ctor cluster -O0
// -std=gnu++11 -fno-exceptions (per-function flags in
// rebrew-functions.toml verification rows); bodies in firmwareExe
// .symtab VA order 0x2d7dac..0x37100c. Distinct OSS model classes
// (ObjectMetaData..LiveRecord) sharing only the _M/_S member stubs
// below; sibling OSS ctor/result/method TUs (lib_batch9_oss_ctors_cm*,
// lib_batch9_oss_result_ctors, lib_batch9_oss_methods) stay separate
// -- do not merge with -O2 Qt TUs. Rejoining sibling OSS TUs needs
// rebinding file= entries in rebrew-functions.toml (outside this
// lane's writable scope); -O0 flags must not merge with -O2 Qt TUs.
// Planner audit (tools/cpp_elf_import.py consolidate, STT_FILE):
// this TU's 26 default-ctor VAs scatter across OssClientImpl.cc (5),
// ResumableUploader.cc (1), Client.cc (1), GetBucketLifecycleResult.cc
// (1), PutObjectRequest.cc (2 incl. ObjectMetaData @0x2d7dac) and
// other OSS model TUs, each conflicted by unbound match-lib rows -
// consolidating needs per-TU rehome + new target files, outside
// this lane's scope. Keep VA order; -O0 PIC sibling
// lib_batch9_oss_ctors_def_pic.cpp (-fPIC) stays separate.
// Anchor inventory (26 anchors, VA-ordered): 25 rows bound here
// (file= in toml, LIBRARY RELOC) plus ObjectSummary copy-ctor
// @0x0036477c (RELOC 132B, file-less toml verdict: size/status/
// cflags/verification only) -- the only copy-ctor here; bind via
// the rebrew lane, do not drop the anchor. All 26 share this
// TU's -O0 -fno-exceptions flags.
// AUTO_FIX consolidation (this lane, in-file only): planner audit
// above stands -- 26 default/copy ctors here scatter across
// OssClientImpl.cc/Resumable*/*.cc model TUs (all -O0), each
// conflicted by unbound match-lib rows and needing per-TU
// rehome + new target files (outside this lane's writable
// scope: rebrew-functions.toml and every target TU). No move
// executed; do not merge -O0 here with -O2 Qt TUs, and keep the
// -fPIC sibling lib_batch9_oss_ctors_def_pic.cpp separate.
// Bodies stay in .symtab VA order 0x2d7dac..0x37100c.
#include <stdint.h>
#include <stddef.h>

namespace AlibabaCloud {
namespace OSS {

// _M()/_S() are declared-only stubs: their call sites are the RELOC
// placeholders for the real std::map/std::string member ctors (binary
// ctors are WEAK, e.g. ObjectMetaData C1 0x2d7dac size 36). Do not
// inline them away. _S is std::string (SSs, ARM PLT stub 0x2eac8,
// blx); _M is std::map<string,string,...> (bl to map C1). Mixed-member
// ctors (Error, LifecycleRule, ...) need both to match bl vs blx.
// None of the classes in this TU have a _ZTV* in firmwareExe .symtab
// (no vtable in .rodata/.data.rel.ro), so no polymorphic base stub.
struct _M { uint32_t d_; _M(); };
struct _S { uint32_t d_; _S(); _S(const _S &); };

// ObjectMetaData (0x002d7dac, 1 functions)
// Upstream ObjectMetaData.h: userMetaData_ +0x00, metaData_ +0x18
// (ctor 0x2d7dac: map C1 at +0x00/+0x18, bl 0x2d7e28); 5-word pad
// between is the MapCI value/node storage head. Accessor TU
// lib_batch7_oss_sdk.cpp spells HttpMetaData at +0x18 (metaData_).
class ObjectMetaData {
public:
    ObjectMetaData();
private:
    // Canonical per lib_batch9_oss_dtors.cpp ObjectMetaData
    // (D1 @0x2d7dd0: m_userMetaData_ @+0x00 MapCI 24B to
    // m_httpMetaData_ @+0x18; lib_batch7_oss_sdk.cpp spells the
    // +0x18 map HttpMetaData/metaData_). _M heads here keep ctor
    // codegen (map C1 at +0x00/+0x18, blx string PLT); the 20B
    // tail of the first map is a named pad.
    _M userMetaData_;
    uint8_t userMetaData_tail_[20]; // +0x04..+0x18 (map tail, dtors TU MapCI 24B)
    _M metaData_; // +0x18 m_httpMetaData_
};
// ADDRESS: FIRMWAREEXE 0x002d7dac
// SYMBOL: _ZN12AlibabaCloud3OSS14ObjectMetaDataC1Ev
AlibabaCloud::OSS::ObjectMetaData::ObjectMetaData() {}

// TransferProgress (0x002dd9fc, 1 functions)
// Canonical (lib_batch9_oss_dtors.cpp/lib_batch9_oss_methods.cpp/
// lib_batch9_oss_ctors_cm.cpp:110): std::function<void(size_t,
// int64_t,int64_t,void*)> handler 16B @+0x00 (_M placeholder) +
// void* UserData @+0x10 (upstream Types.h:202). Default ctor
// @0x2dd9fc bls only the +0x00 handler ctor (0x2dda68); UserData
// left untouched, so the typed void* spelling (4B, same offset) is
// codegen-identical to the former uint32_t filler. Member names
// are the bare upstream Types.h fields (Handler/UserData),
// matching the copy-ctor TU; former m_handler_/m_userData_
// invented an m_ prefix upstream does not have.
class TransferProgress {
public:
    TransferProgress();
private:
    _M Handler;
    void *UserData;
};
// ADDRESS: FIRMWAREEXE 0x002dd9fc
// SYMBOL: _ZN12AlibabaCloud3OSS16TransferProgressC1Ev
AlibabaCloud::OSS::TransferProgress::TransferProgress() {}

// Tag (0x0030338c, 1 functions)
// Upstream model/Tagging.h Tag: key_ +0x00 (Key()), value_ +0x04
// (Value()); ctor 0x30338c string-C1s at +0/+4 in this order.
class Tag {
public:
    Tag();
private:
    _S key_;
    _S value_;
};
// ADDRESS: FIRMWAREEXE 0x0030338c
// SYMBOL: _ZN12AlibabaCloud3OSS3TagC1Ev
AlibabaCloud::OSS::Tag::Tag() {}

// DownloadRecord (0x00316464, 1 functions)
// Upstream ResumableDownloader.h DownloadRecord: opType/bucket/key/
// filePath/mtime strings (+0x00..+0x10), size/partSize uint64 @+0x18/
// +0x20 (pad_sizeAlign_[4] align splice @+0x14), parts vector @+0x28, md5Sum
// @+0x34 (parts_tail_[8] @+0x2c is the parts tail, not the range pair, which
// dtors TU places after md5Sum @+0x38/+0x40 and this TU omits).
// Renames are offset-identical to m0_..m5_ (ctor calls string C1 at
// each slot); no access in TU.
class DownloadRecord {
public:
    DownloadRecord();
private:
    _S opType;
    _S bucket;
    _S key;
    _S filePath;
    _S mtime;
    // +0x14..+0x28 carved per lib_batch9_oss_dtors.cpp DownloadRecord
    // (D1 @0x3164bc: m_size_/m_partSize_ uint64 @+0x18/+0x20 trivial,
    // m_parts_ @+0x28, m_md5Sum_ @+0x34). 8B words for the uint64 pair
    // (align 4 in dtors TU via pad_sizeAlign_[4] @+0x14); parts_tail_[8] below
    // is the m_parts_ tail @+0x2c..+0x34 (dtors m_rangeStart_/
    // m_rangeEnd_ @+0x38/+0x40 past md5Sum omitted here: ctor touches
    // only through md5Sum).
    uint8_t pad_sizeAlign_[4]; // +0x14 (dtors TU pad_sizeAlign_)
    uint64_t m_size_;     // +0x18
    uint64_t m_partSize_; // +0x20
    _M parts; // +0x28 m_parts_ (PartRecord vector per dtors TU D1 @0x3164bc)
    uint8_t parts_tail_[8]; // +0x2c..+0x34 (m_parts_ tail; md5Sum follows)
    _S md5Sum; // +0x34 m_md5Sum_ there
};
// ADDRESS: FIRMWAREEXE 0x00316464
// SYMBOL: _ZN12AlibabaCloud3OSS14DownloadRecordC1Ev
AlibabaCloud::OSS::DownloadRecord::DownloadRecord() {}

// MultiCopyRecord (0x0031660c, 1 functions)
// Upstream ResumableCopier.h MultiCopyRecord: opType/uploadID/
// srcBucket/srcKey/bucket/key/mtime strings (+0x00..+0x18), size/
// partSize uint64 @+0x20/+0x28 (pad_sizeAlign_[4] align splice @+0x1c), md5Sum
// @+0x30. Offset-identical to former m0_..m7_; no access in TU.
class MultiCopyRecord {
public:
    MultiCopyRecord();
private:
    _S opType;
    _S uploadID;
    _S srcBucket;
    _S srcKey;
    _S bucket;
    _S key;
    _S mtime;
    // Per lib_batch9_oss_dtors.cpp MultiCopyRecord (D1 @0x31666c:
    // m_size_/m_partSize_ uint64 @+0x20/+0x28, m_md5Sum_ @+0x30).
    uint8_t pad_sizeAlign_[4]; // +0x1c (dtors TU pad_sizeAlign_)
    uint64_t m_size_;     // +0x20
    uint64_t m_partSize_; // +0x28
    _S md5Sum;
};
// ADDRESS: FIRMWAREEXE 0x0031660c
// SYMBOL: _ZN12AlibabaCloud3OSS15MultiCopyRecordC1Ev
AlibabaCloud::OSS::MultiCopyRecord::MultiCopyRecord() {}

// OssError (0x003168b8, 1 functions)
class OssError {
public:
    OssError();
private:
    // Canonical per oss_sdk.cpp accessors: code_/message_/requestId_/host_
    _S code_;
    _S message_;
    _S requestId_;
    _S host_;
};
// ADDRESS: FIRMWAREEXE 0x003168b8
// SYMBOL: _ZN12AlibabaCloud3OSS8OssErrorC1Ev
AlibabaCloud::OSS::OssError::OssError() {}

// Owner (0x00316a24, 1 functions; copy ctor @0x00315e5c declared
// here for ObjectSummary's copy, defined in the copy/move TU)
class Owner {
public:
    Owner();
    Owner(const Owner &);
private:
    // Upstream Owner.h: std::string id_, displayName_ (binary
    // 0x316a24 calls string C1 at +0,+4 in this order).
    _S id_;
    _S displayName_;
};
// ADDRESS: FIRMWAREEXE 0x00316a24
// SYMBOL: _ZN12AlibabaCloud3OSS5OwnerC1Ev
AlibabaCloud::OSS::Owner::Owner() {}

// Bucket (0x00316a48, 1 functions)
class Bucket {
public:
    Bucket();
private:
    // Upstream model/Bucket.h order (location_/name_/creationDate_/
    // intranetEndpoint_/extranetEndpoint_/storageClass_/owner_);
    // ctor @0x316a48 string-C1s at +0/+4/+8/+0xc/+0x10 then Owner
    // C1 at +0x18. storageClass_ is the +0x14 enum word.
    _S location_;
    _S name_;
    _S creationDate_;
    _S intranetEndpoint_;
    _S extranetEndpoint_;
    uint32_t storageClass_; // +0x14
    Owner owner_;           // +0x18
};
// ADDRESS: FIRMWAREEXE 0x00316a48
// SYMBOL: _ZN12AlibabaCloud3OSS6BucketC1Ev
AlibabaCloud::OSS::Bucket::Bucket() {}

// UploadRecord (0x0032557c, 1 functions)
// Upstream ResumableUploader.h UploadRecord: opType/uploadID/
// filePath/bucket/key/mtime strings (+0x00..+0x14), size/partSize
// uint64 @+0x18/+0x20 (no align splice; uint64 align 4 here),
// md5Sum @+0x28. Offset-identical to former m0_..m6_; no access in TU.
class UploadRecord {
public:
    UploadRecord();
private:
    _S opType;
    _S uploadID;
    _S filePath;
    _S bucket;
    _S key;
    _S mtime;
    // Per lib_batch9_oss_dtors.cpp UploadRecord (D1 @0x316d44:
    // m_size_/m_partSize_ uint64 @+0x18/+0x20, m_md5Sum_ @+0x28).
    uint64_t m_size_;     // +0x18
    uint64_t m_partSize_; // +0x20
    _S md5Sum;
};
// ADDRESS: FIRMWAREEXE 0x0032557c
// SYMBOL: _ZN12AlibabaCloud3OSS12UploadRecordC1Ev
AlibabaCloud::OSS::UploadRecord::UploadRecord() {}

// Error (0x00351054, 1 functions)
// Upstream client/Error.h: long status_ +0x00, code_/message_
// strings +0x04/+0x08, HeaderCollection headers_ +0x0c (ctor
// 0x351054: string C1 at +4/+8, map C1 at +0xc). Trimmed _S/_M
// spelling; int32_t is LP32 long. Ctor leaves +0 untouched (stock
// default ctor does not init status_, unlike the 2-arg ctor).
class Error {
public:
    Error();
private:
    int32_t status_; // +0x00 (upstream long status_)
    _S code_;
    _S message_;
    _M headers_;
};
// ADDRESS: FIRMWAREEXE 0x00351054
// SYMBOL: _ZN12AlibabaCloud3OSS5ErrorC1Ev
AlibabaCloud::OSS::Error::Error() {}

// LifeCycleTransition (0x0035b7a8, 1 functions)
// Upstream LifecycleRule.h: LifeCycleExpiration expiration_ @+0x00
// (8B) + StorageClass storageClass_ @+0x08 (lib_batch8_oss_sdk.cpp
// setStorageClass, lib_batch7_oss_sdk.cpp StorageClass() loads
// +0x08). Default ctor calls only the expiration ctor (26B, 1
// reloc), so the storageClass word stays uninitialized spell-out:
// name now matches upstream without changing ctor codegen.
class LifeCycleTransition {
public:
    LifeCycleTransition();
private:
    _M expiration_; // +0x00 LifeCycleExpiration (4B _M head)
    uint32_t storageClass_; // +0x08 StorageClass (uninitialized, as stock)
};
// ADDRESS: FIRMWAREEXE 0x0035b7a8
// SYMBOL: _ZN12AlibabaCloud3OSS19LifeCycleTransitionC1Ev
AlibabaCloud::OSS::LifeCycleTransition::LifeCycleTransition() {}

// Tagging (0x0035dcc0, 1 functions)
class Tagging {
public:
    Tagging();
private:
    _M tagSet_; // upstream Tagging.h vector<Tag> (+0x00)
};
// ADDRESS: FIRMWAREEXE 0x0035dcc0
// SYMBOL: _ZN12AlibabaCloud3OSS7TaggingC1Ev
AlibabaCloud::OSS::Tagging::Tagging() {}

// LifecycleRule (0x003604dc, 1 functions)
class LifecycleRule {
public:
    LifecycleRule();
private:
    // Upstream LifecycleRule.h order: id_/prefix_/status_/
    // expiration_/transitionList_/abortMultipartUpload_/tagSet_/
    // expiredObjectDeleteMarker_/noncurrentVersionExpiration_/
    // noncurrentVersionTransitionList_ (trimmed _M heads here).
    _S id_;
    _S prefix_;
    uint32_t status_; // +0x08 RuleStatus
    // Pads carved per lib_batch9_oss_dtors.cpp LifecycleRule (D1
    // @0x31c9f4: expiration +0x0c LifeCycleExpiration 8B, transitions
    // +0x14, abortMultipartUpload expiration +0x20, tags +0x28,
    // expiredDeleteMarker bool +0x34). _M heads keep ctor codegen;
    // 8B expiration spans are _M head + 4B tail pad (expiration_tail_/abortMultipartUpload_tail_).
    _M expiration_;
    uint8_t expiration_tail_[4]; // +0x10..+0x14 (LifeCycleExpiration 8B span)
    _M transitionList_;
    uint8_t transitionList_tail_[8]; // +0x18..+0x20 (transitionList sub-object span)
    _M abortMultipartUpload_;
    uint8_t abortMultipartUpload_tail_[4]; // +0x24..+0x28
    _M tagSet_;
    uint8_t tagSet_tail_[8]; // +0x2c..+0x34 (tagSet sub-object span)
    uint8_t expiredObjectDeleteMarker_; // +0x34 bool
    uint8_t p1_[3]; // +0x35..+0x37 (dtors TU LifecycleRule p1_ spelling)
    _M noncurrentVersionExpiration_;
    uint8_t noncurrentVersionExpiration_tail_[4]; // +0x3c..+0x40
    _M noncurrentVersionTransitionList_;
};
// ADDRESS: FIRMWAREEXE 0x003604dc
// SYMBOL: _ZN12AlibabaCloud3OSS13LifecycleRuleC1Ev
AlibabaCloud::OSS::LifecycleRule::LifecycleRule()
    : status_(0), expiredObjectDeleteMarker_(0) {}

// InventoryFilter (0x00360ea8, 1 functions)
// Upstream InventoryConfiguration.h: std::string prefix_ @+0x00
// (setPrefix body in lib_batch7_oss_sdk.cpp; _M was the 4B map stub
// for that string ctor). Typed as _S (string PLT) at same offset.
class InventoryFilter {
public:
    InventoryFilter();
private:
    _S prefix_;
};
// ADDRESS: FIRMWAREEXE 0x00360ea8
// SYMBOL: _ZN12AlibabaCloud3OSS15InventoryFilterC1Ev
AlibabaCloud::OSS::InventoryFilter::InventoryFilter() {}

// InventorySSEKMS (0x00360ef8, 1 functions)
// Upstream InventoryConfiguration.h: std::string keyId_ @+0x00
// (lib_batch7_oss_sdk.cpp/lib_batch9_oss_methods.cpp setKeyId).
class InventorySSEKMS {
public:
    InventorySSEKMS();
private:
    _S keyId_;
};
// ADDRESS: FIRMWAREEXE 0x00360ef8
// SYMBOL: _ZN12AlibabaCloud3OSS15InventorySSEKMSC1Ev
AlibabaCloud::OSS::InventorySSEKMS::InventorySSEKMS() {}

// InventoryOSSBucketDestination (0x00360fc4, 1 functions)
class InventoryOSSBucketDestination {
public:
    InventoryOSSBucketDestination();
private:
    uint32_t format_; // +0x00 InventoryFormat enum
    _S accountId_;
    _S roleArn_;
    _S bucket_;
    _S prefix_;
    _M encryption_;
};
// ADDRESS: FIRMWAREEXE 0x00360fc4
// SYMBOL: _ZN12AlibabaCloud3OSS29InventoryOSSBucketDestinationC1Ev
AlibabaCloud::OSS::InventoryOSSBucketDestination::
    InventoryOSSBucketDestination() : format_(0) {}

// InventoryConfiguration (0x00361010, 1 functions)
// Upstream InventoryConfiguration.h order: id_ string @+0x00,
// isEnabled_ bool @+0x04, filter_ (InventoryFilter 4B) @+0x08,
// destination_ (InventoryDestination 0x20) @+0x0c..+0x2b,
// schedule_ enum @+0x2c (lib_batch8_oss_sdk.cpp setSchedule),
// includedObjectVersions_ enum @+0x30, optionalFields_ vector
// @+0x34. Ctor 0x361010 inits id/filter/destination/schedule/
// included/optional in that order; stays _M/_S-trimmed here (f4_/f5_
// are the two enums, f6_ the optionalFields vector) so byte shape
// is unchanged -- names now match upstream/accessor TUs.
class InventoryConfiguration {
public:
    InventoryConfiguration();
private:
    _S id_; // +0x00
    uint8_t isEnabled_; // +0x04 bool
    uint8_t reserved05_[3]; // +0x05..+0x07 (methods TU m_reserved05)
    // filter_/destination_ per lib_batch9_oss_methods.cpp
    // InventoryConfiguration (m_filter @+0x08 4B, m_destination
    // @+0x0c 0x20 -> +0x2c). _M heads here: ctor emits only their
    // head calls in this TU's trimmed spelling (see class comment).
    _M filter_;
    _M destination_;
    uint8_t destination_tail_[28]; // +0x10..+0x2c (destination sub-object tail)
    uint32_t schedule_;
    uint32_t includedObjectVersions_;
    _M optionalFields_;
};
// ADDRESS: FIRMWAREEXE 0x00361010
// SYMBOL: _ZN12AlibabaCloud3OSS22InventoryConfigurationC1Ev
AlibabaCloud::OSS::InventoryConfiguration::InventoryConfiguration()
    : isEnabled_(0), schedule_(0), includedObjectVersions_(0) {}

// InventoryDestination (0x003610c4, 1 functions)
// Upstream InventoryConfiguration.h: sole member
// InventoryOSSBucketDestination_ @+0x00 (0x20 object, ctor forwards
// to it @0x3610c4). _M f0_ was its 4B-stub head; keep _M spelling
// (ctor emits only its head call here) under upstream name.
class InventoryDestination {
public:
    InventoryDestination();
private:
    _M InventoryOSSBucketDestination_;
};
// ADDRESS: FIRMWAREEXE 0x003610c4
// SYMBOL: _ZN12AlibabaCloud3OSS20InventoryDestinationC1Ev
AlibabaCloud::OSS::InventoryDestination::InventoryDestination() {}

// ObjectVersionSummary (0x0036215c, 1 functions)
// Upstream ListObjectVersionsResult.h ObjectVersionSummary: key_/
// versionid_/eTag_/lastModified_/storageClass_/type_ strings
// @+0x00..+0x14, size_ int64 + isLatest_ bool @+0x18 (tail pad
// 3B @+0x21..+0x23),
// owner_ @+0x24. Ctor 0x36215c calls Owner C1 at tail, not map C1.
class ObjectVersionSummary {
public:
    ObjectVersionSummary();
private:
    _S key_;
    _S versionid_;
    _S eTag_;
    _S lastModified_;
    _S storageClass_;
    _S type_;
    // Per lib_batch9_oss_dtors.cpp ObjectVersionSummary (D1
    // @0x31e3f0: m_size_ int64 @+0x18, m_isLatest_ bool @+0x20).
    int64_t m_size_;       // +0x18 (int64 per dtors TU)
    bool m_isLatest_;      // +0x20
    uint8_t pad0_[3];      // +0x21..+0x23 tail pad (dtors TU pad0_ spelling)
    Owner owner_;
};
// ADDRESS: FIRMWAREEXE 0x0036215c
// SYMBOL: _ZN12AlibabaCloud3OSS20ObjectVersionSummaryC1Ev
AlibabaCloud::OSS::ObjectVersionSummary::ObjectVersionSummary() {}

// DeleteMarkerSummary (0x003621b4, 1 functions)
// Upstream ListObjectVersionsResult.h DeleteMarkerSummary: key_/
// versionid_/lastModified_ strings @+0x00..+0x08, isLatest_ bool
// @+0x0c (pad0_ word), owner_ @+0x10.
class DeleteMarkerSummary {
public:
    DeleteMarkerSummary();
private:
    _S key_;
    _S versionid_;
    _S lastModified_;
    // Per lib_batch9_oss_dtors.cpp DeleteMarkerSummary (D1
    // @0x31e4a0: m_isLatest_ bool @+0x0c).
    bool m_isLatest_; // +0x0c
    uint8_t pad0_[3]; // +0x0d..+0x0f tail pad (dtors TU pad0_ spelling)
    Owner owner_;
};
// ADDRESS: FIRMWAREEXE 0x003621b4
// SYMBOL: _ZN12AlibabaCloud3OSS19DeleteMarkerSummaryC1Ev
AlibabaCloud::OSS::DeleteMarkerSummary::DeleteMarkerSummary() {}

// ObjectSummary (0x00364574, 1 functions)
// Upstream ListObjectsResult.h ObjectSummary: key_/eTag_ strings
// @+0x00/+0x04, size_ int64 @+0x08 (m_size_), lastModified_/
// storageClass_/type_ strings @+0x10/+0x14/+0x18, owner_ @+0x1c
// (ctor 0x364574: Owner C1 bl 0x316a24 at +0x1c). restoreInfo_
// string @+0x20 omitted: ctor touches only through owner_ here.
class ObjectSummary {
public:
    ObjectSummary();
    ObjectSummary(const ObjectSummary &);
private:
    _S key_;
    _S eTag_;
    // +0x08 (oss_dtors ObjectSummary, D1 @0x2ee6d0)
    int64_t m_size_;
    _S lastModified_;
    _S storageClass_;
    _S type_;
    Owner owner_;
};
// ADDRESS: FIRMWAREEXE 0x00364574
// SYMBOL: _ZN12AlibabaCloud3OSS13ObjectSummaryC1Ev
AlibabaCloud::OSS::ObjectSummary::ObjectSummary() {}

// ADDRESS: FIRMWAREEXE 0x0036477c
// SYMBOL: _ZN12AlibabaCloud3OSS13ObjectSummaryC1ERKS1_
AlibabaCloud::OSS::ObjectSummary::ObjectSummary(const AlibabaCloud::OSS::ObjectSummary &other)
    : key_(other.key_), eTag_(other.eTag_), m_size_(other.m_size_),
      lastModified_(other.lastModified_), storageClass_(other.storageClass_),
      type_(other.type_), owner_(other.owner_) {}

// DeletedObject (0x003650ec, 1 functions)
// Upstream DeleteObjectVersionsResult.h DeletedObject: key_
// +0x00, versionId_ +0x04, deleteMarkerVersionId_ +0x08,
// deleteMarker bool +0x0c (ctor 0x3650ec: strb [r3,#0xc]).
class DeletedObject {
public:
    DeletedObject();
private:
    _S key_;
    _S versionId_;
    _S deleteMarkerVersionId_;
    uint8_t deleteMarker_;
};
// ADDRESS: FIRMWAREEXE 0x003650ec
// SYMBOL: _ZN12AlibabaCloud3OSS13DeletedObjectC1Ev
AlibabaCloud::OSS::DeletedObject::DeletedObject() : deleteMarker_(0) {}

// MultipartUpload (0x0036b67c, 1 functions)
class MultipartUpload {
public:
    MultipartUpload();
private:
    // Upstream ListMultipartUploadsResult.h MultipartUpload is a
    // class with public bare fields Key/UploadId/Initiated (no
    // trailing-underscore members, no InitiatedDate/InitiatedBy);
    // ctor @0x36b67c here inits only those three strings
    // (+0/+4/+8, 38B) -- adding a fourth string grows to 46B
    // SIZE_MISMATCH (verified), so it stays unspelled here.
    // lib_batch9_oss_dtors MultipartUpload: m0_..m3_ at same offsets.
    // Former m_key_/m_uploadId_/m_initiatedDate_ invented both the
    // m_ prefix and the InitiatedDate name upstream does not have.
    _S Key;
    _S UploadId;
    _S Initiated;
};
// ADDRESS: FIRMWAREEXE 0x0036b67c
// SYMBOL: _ZN12AlibabaCloud3OSS15MultipartUploadC1Ev
AlibabaCloud::OSS::MultipartUpload::MultipartUpload() {}

// LiveChannelInfo (0x0036f944, 1 functions)
class LiveChannelInfo {
public:
    LiveChannelInfo();
private:
    _S name_;
    _S description_;
    _S status_;
    _S lastModified_;
    _S publishUrl_;
    _S playUrl_;
};
// ADDRESS: FIRMWAREEXE 0x0036f944
// SYMBOL: _ZN12AlibabaCloud3OSS15LiveChannelInfoC1Ev
AlibabaCloud::OSS::LiveChannelInfo::LiveChannelInfo() {}

// LiveRecord (0x0037100c, 1 functions)
class LiveRecord {
public:
    LiveRecord();
private:
    // Upstream GetLiveChannelHistoryResult.h struct fields are
    // the bare startTime/endTime/remoteAddr (+0/+4/+8); ctor
    // @0x37100c string-C1s at +0/+4/+8. lib_batch9_oss_dtors
    // LiveRecord keeps m0_..m2_ at same offsets. Former
    // m_startTime_/m_endTime_/m_remoteAddr_ invented an m_ prefix
    // and trailing underscore upstream does not have.
    _S startTime;
    _S endTime;
    _S remoteAddr;
};
// ADDRESS: FIRMWAREEXE 0x0037100c
// SYMBOL: _ZN12AlibabaCloud3OSS10LiveRecordC1Ev
AlibabaCloud::OSS::LiveRecord::LiveRecord() {}

} // namespace OSS
} // namespace AlibabaCloud
