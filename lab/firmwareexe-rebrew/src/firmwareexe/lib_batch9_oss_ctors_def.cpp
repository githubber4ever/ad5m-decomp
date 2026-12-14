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
struct _S { uint32_t d_; _S(); };

// ObjectMetaData (0x002d7dac, 1 functions)
// Canonical names per lib_batch9_oss_dtors.cpp: m_userMetaData_ +0x00,
// m_httpMetaData_ +0x18 (ctor 0x2d7dac: map C1 at +0x00/+0x18, bl
// 0x2d7e28); 5-word pad between is the MapCI value/node storage head.
class ObjectMetaData {
public:
    ObjectMetaData();
private:
    _M m_userMetaData_;
    uint8_t p0_[20];
    _M m_httpMetaData_;
};
// ADDRESS: FIRMWAREEXE 0x002d7dac
// SYMBOL: _ZN12AlibabaCloud3OSS14ObjectMetaDataC1Ev
AlibabaCloud::OSS::ObjectMetaData::ObjectMetaData() {}

// TransferProgress (0x002dd9fc, 1 functions)
// Canonical (lib_batch9_oss_dtors.cpp/lib_batch9_oss_methods.cpp):
// std::function<void(size_t,int64_t,int64_t,void*)> handler 16B
// @+0x00 (_M placeholder) + void* userData @+0x10. Default ctor
// @0x2dd9fc bls only the +0x00 handler ctor (0x2dda68); userData
// left untouched, so trailing word stays uint32_t filler spelling
// (size/offset identical, no codegen change). Member names are the
// bare upstream Types.h struct fields (Handler/UserData), matching
// lib_batch9_oss_ctors_cm.cpp's copy-ctor TU; former m_handler_/
// m_userData_ invented an m_ prefix upstream does not have.
class TransferProgress {
public:
    TransferProgress();
private:
    _M Handler;
    uint32_t UserData;
};
// ADDRESS: FIRMWAREEXE 0x002dd9fc
// SYMBOL: _ZN12AlibabaCloud3OSS16TransferProgressC1Ev
AlibabaCloud::OSS::TransferProgress::TransferProgress() {}

// Tag (0x0030338c, 1 functions)
// Canonical names per lib_batch9_oss_dtors.cpp/lib_batch7_oss_sdk.cpp:
// m_key_ +0x00 (Key()), m_value_ +0x04 (Value()).
class Tag {
public:
    Tag();
private:
    _S m_key_;
    _S m_value_;
};
// ADDRESS: FIRMWAREEXE 0x0030338c
// SYMBOL: _ZN12AlibabaCloud3OSS3TagC1Ev
AlibabaCloud::OSS::Tag::Tag() {}

// DownloadRecord (0x00316464, 1 functions)
// Upstream ResumableDownloader.h DownloadRecord: opType/bucket/key/
// filePath/mtime strings (+0x00..+0x10), size/partSize uint64 @+0x14/
// +0x18 (p0_ 20B), parts vector @+0x24, md5Sum @+0x28 (p1_ 8B =
// rangeStart/rangeEnd int64), m5_ string. Renames are offset-identical
// to m0_..m5_ (ctor calls string C1 at each slot); no access in TU.
class DownloadRecord {
public:
    DownloadRecord();
private:
    _S m_opType_;
    _S m_bucket_;
    _S m_key_;
    _S m_filePath_;
    _S m_mtime_;
    uint8_t p0_[20];
    _M parts_; // vector<PartRecord> per lib_batch9_oss_dtors.cpp
    uint8_t p1_[8];
    _S m_md5Sum_;
};
// ADDRESS: FIRMWAREEXE 0x00316464
// SYMBOL: _ZN12AlibabaCloud3OSS14DownloadRecordC1Ev
AlibabaCloud::OSS::DownloadRecord::DownloadRecord() {}

// MultiCopyRecord (0x0031660c, 1 functions)
// Upstream ResumableCopier.h MultiCopyRecord: opType/uploadID/
// srcBucket/srcKey/bucket/key/mtime strings (+0x00..+0x18), size/
// partSize uint64 @+0x1c/+0x20 (p0_ 20B), md5Sum @+0x24. Offset-
// identical to former m0_..m7_; no access in TU.
class MultiCopyRecord {
public:
    MultiCopyRecord();
private:
    _S m_opType_;
    _S m_uploadID_;
    _S m_srcBucket_;
    _S m_srcKey_;
    _S m_bucket_;
    _S m_key_;
    _S m_mtime_;
    uint8_t p0_[20];
    _S m_md5Sum_;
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

// Owner (0x00316a24, 1 functions)
class Owner {
public:
    Owner();
private:
    // Upstream Owner.h: std::string id_, displayName_ (binary
    // 0x316a24 calls string C1 at +0,+4 in this order).
    _S m_id_;
    _S m_displayName_;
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
    // C1 at +0x18. storageClass_ is the +0x14 enum word (p0_).
    // lib_batch9_oss_dtors.cpp Bucket keeps m0_..m4_ at same offsets.
    _S m_location_;
    _S m_name_;
    _S m_creationDate_;
    _S m_intranetEndpoint_;
    _S m_extranetEndpoint_;
    uint32_t m_storageClass_; // +0x14
    Owner owner_;             // +0x18
};
// ADDRESS: FIRMWAREEXE 0x00316a48
// SYMBOL: _ZN12AlibabaCloud3OSS6BucketC1Ev
AlibabaCloud::OSS::Bucket::Bucket() {}

// UploadRecord (0x0032557c, 1 functions)
// Upstream ResumableUploader.h UploadRecord: opType/uploadID/
// filePath/bucket/key/mtime strings (+0x00..+0x14), size/partSize
// uint64 @+0x18/+0x1c (p0_ 16B), md5Sum @+0x20. Offset-identical to
// former m0_..m6_; no access in TU.
class UploadRecord {
public:
    UploadRecord();
private:
    _S m_opType_;
    _S m_uploadID_;
    _S m_filePath_;
    _S m_bucket_;
    _S m_key_;
    _S m_mtime_;
    uint8_t p0_[16];
    _S m_md5Sum_;
};
// ADDRESS: FIRMWAREEXE 0x0032557c
// SYMBOL: _ZN12AlibabaCloud3OSS12UploadRecordC1Ev
AlibabaCloud::OSS::UploadRecord::UploadRecord() {}

// Error (0x00351054, 1 functions)
// Canonical names per lib_batch9_oss_dtors.cpp (oss_sdk.cpp accessors):
// m_status_ int +0x00, m_code_ +0x04, m_message_ +0x08, m_headers_ +0x0c
// (ctor 0x351054: string C1 at +4/+8, map C1 at +0xc). Trimmed spelling.
class Error {
public:
    Error();
private:
    int32_t m_status_; // +0x00 (dtors canonical; ctor leaves +0 untouched)
    _S m_code_;
    _S m_message_;
    _M m_headers_;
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
    _M m_tags_; // vector<Tag> per dtors (+0x00)
};
// ADDRESS: FIRMWAREEXE 0x0035dcc0
// SYMBOL: _ZN12AlibabaCloud3OSS7TaggingC1Ev
AlibabaCloud::OSS::Tagging::Tagging() {}

// LifecycleRule (0x003604dc, 1 functions)
class LifecycleRule {
public:
    LifecycleRule();
private:
    _S m_id_;
    _S m_prefix_;
    uint32_t m_status_; // +0x08 (dtors status pad)
    _M m_expiration_;
    uint8_t p0_[4];
    _M m_transitions_;
    uint8_t p1_[8];
    _M m_abortMultipartUpload_;
    uint8_t p2_[4];
    _M m_tags_;
    uint8_t p3_[8];
    uint8_t m_expiredDeleteMarker_; // +0x34 (dtors bool)
    uint8_t p4_[3];
    _M m_noncurrentVersionExpiration_;
    uint8_t p5_[4];
    _M m_noncurrentVersionTransitions_;
};
// ADDRESS: FIRMWAREEXE 0x003604dc
// SYMBOL: _ZN12AlibabaCloud3OSS13LifecycleRuleC1Ev
AlibabaCloud::OSS::LifecycleRule::LifecycleRule() : m_status_(0), m_expiredDeleteMarker_(0) {}

// InventoryFilter (0x00360ea8, 1 functions)
// Upstream InventoryConfiguration.h: std::string prefix_ @+0x00
// (setPrefix body in lib_batch7_oss_sdk.cpp; _M was the 4B map stub
// for that string ctor). Typed as _S (string PLT) at same offset.
class InventoryFilter {
public:
    InventoryFilter();
private:
    _S m_prefix_;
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
    _S m_keyId_;
};
// ADDRESS: FIRMWAREEXE 0x00360ef8
// SYMBOL: _ZN12AlibabaCloud3OSS15InventorySSEKMSC1Ev
AlibabaCloud::OSS::InventorySSEKMS::InventorySSEKMS() {}

// InventoryOSSBucketDestination (0x00360fc4, 1 functions)
class InventoryOSSBucketDestination {
public:
    InventoryOSSBucketDestination();
private:
    uint32_t m_format_; // +0x00 enum (methods TU m_format)
    _S m_accountId_;
    _S m_roleArn_;
    _S m_bucket_;
    _S m_prefix_;
    _M m_encryption_;
};
// ADDRESS: FIRMWAREEXE 0x00360fc4
// SYMBOL: _ZN12AlibabaCloud3OSS29InventoryOSSBucketDestinationC1Ev
AlibabaCloud::OSS::InventoryOSSBucketDestination::InventoryOSSBucketDestination() : m_format_(0) {}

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
    _S m_id_; // +0x00 (methods TU m_id)
    uint8_t m_isEnabled_; // +0x04 bool (methods TU m_isEnabled)
    uint8_t p0_[3];
    _M m_filter_;
    _M m_destination_;
    uint8_t p1_[28];
    uint32_t m_schedule_;
    uint32_t m_includedObjectVersions_;
    _M m_optionalFields_;
};
// ADDRESS: FIRMWAREEXE 0x00361010
// SYMBOL: _ZN12AlibabaCloud3OSS22InventoryConfigurationC1Ev
AlibabaCloud::OSS::InventoryConfiguration::InventoryConfiguration() : m_isEnabled_(0), m_schedule_(0), m_includedObjectVersions_(0) {}

// InventoryDestination (0x003610c4, 1 functions)
// Upstream InventoryConfiguration.h: sole member
// InventoryOSSBucketDestination_ @+0x00 (0x20 object, ctor forwards
// to it @0x3610c4). _M f0_ was its 4B-stub head; keep _M spelling
// (ctor emits only its head call here) under upstream name.
class InventoryDestination {
public:
    InventoryDestination();
private:
    _M m_ossBucketDestination_;
};
// ADDRESS: FIRMWAREEXE 0x003610c4
// SYMBOL: _ZN12AlibabaCloud3OSS20InventoryDestinationC1Ev
AlibabaCloud::OSS::InventoryDestination::InventoryDestination() {}

// ObjectVersionSummary (0x0036215c, 1 functions)
// Upstream ListObjectVersionsResult.h ObjectVersionSummary: key_/
// versionid_/eTag_/lastModified_/storageClass_/type_ strings
// @+0x00..+0x14, size_ int64 + isLatest_ bool @+0x18 (p0_ 12B),
// owner_ @+0x24. Ctor 0x36215c calls Owner C1 at tail, not map C1.
class ObjectVersionSummary {
public:
    ObjectVersionSummary();
private:
    _S m_key_;
    _S m_versionId_;
    _S m_eTag_;
    _S m_lastModified_;
    _S m_storageClass_;
    _S m_type_;
    uint8_t p0_[12];
    Owner owner_;
};
// ADDRESS: FIRMWAREEXE 0x0036215c
// SYMBOL: _ZN12AlibabaCloud3OSS20ObjectVersionSummaryC1Ev
AlibabaCloud::OSS::ObjectVersionSummary::ObjectVersionSummary() {}

// DeleteMarkerSummary (0x003621b4, 1 functions)
// Upstream ListObjectVersionsResult.h DeleteMarkerSummary: key_/
// versionid_/lastModified_ strings @+0x00..+0x08, isLatest_ bool
// @+0x0c (p0_ word), owner_ @+0x10.
class DeleteMarkerSummary {
public:
    DeleteMarkerSummary();
private:
    _S m_key_;
    _S m_versionId_;
    _S m_lastModified_;
    uint8_t p0_[4];
    Owner owner_;
};
// ADDRESS: FIRMWAREEXE 0x003621b4
// SYMBOL: _ZN12AlibabaCloud3OSS19DeleteMarkerSummaryC1Ev
AlibabaCloud::OSS::DeleteMarkerSummary::DeleteMarkerSummary() {}

// ObjectSummary (0x00364574, 1 functions)
// Upstream ListObjectsResult.h ObjectSummary: key_/eTag_ strings
// @+0x00/+0x04, size_ int64 @+0x08 (p0_ 8B), lastModified_/
// storageClass_/type_ strings @+0x10/+0x14/+0x18, owner_ @+0x1c
// (ctor 0x364574: Owner C1 bl 0x316a24 at +0x1c).
class ObjectSummary {
public:
    ObjectSummary();
private:
    _S m_key_;
    _S m_eTag_;
    uint8_t p0_[8];
    _S m_lastModified_;
    _S m_storageClass_;
    _S m_type_;
    Owner owner_;
};
// ADDRESS: FIRMWAREEXE 0x00364574
// SYMBOL: _ZN12AlibabaCloud3OSS13ObjectSummaryC1Ev
AlibabaCloud::OSS::ObjectSummary::ObjectSummary() {}

// DeletedObject (0x003650ec, 1 functions)
// Canonical names per lib_batch9_oss_dtors.cpp/lib_batch7_oss_sdk.cpp:
// m_key_ +0x00, m_versionId_ +0x04, m_deleteMarkerVersionId_ +0x08,
// m_deleteMarker bool +0x0c (ctor 0x3650ec: strb [r3,#0xc]).
class DeletedObject {
public:
    DeletedObject();
private:
    _S m_key_;
    _S m_versionId_;
    _S m_deleteMarkerVersionId_;
    uint8_t m_deleteMarker_;
};
// ADDRESS: FIRMWAREEXE 0x003650ec
// SYMBOL: _ZN12AlibabaCloud3OSS13DeletedObjectC1Ev
AlibabaCloud::OSS::DeletedObject::DeletedObject() : m_deleteMarker_(0) {}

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
