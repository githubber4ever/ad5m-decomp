#include <stdint.h>
#include <stddef.h>
#include <string>
#include <vector>
#include <list>
#include <memory>
#include <iostream>

namespace AlibabaCloud {
namespace OSS {

enum CannedAccessControlList { CannedAccessControlList_Default = 0 };
enum InventoryFormat { InventoryFormat_Default = 0 };
enum InventoryFrequency { InventoryFrequency_Default = 0 };
enum InventoryIncludedObjectVersions { InventoryIncludedObjectVersions_Default = 0 };
enum RequestPayer { RequestPayer_Default = 0 };
enum RuleStatus { RuleStatus_Default = 0 };
enum StorageClass { StorageClass_Default = 0 };
enum TierType { TierType_Default = 0 };

class InputFormat;

class Client {
public:
    std::string serviceName() const;
    uint64_t getRequestDateOffset() const;
private:
    uint8_t pad0_[0x8];
    uint64_t m_requestDateOffset; // +0x08, returned by getRequestDateOffset()
    std::string m_serviceName;     // +0x10, returned by serviceName()
};

class CompleteMultipartUploadResult {
public:
    uint64_t CRC64() const;
private:
    uint8_t pad0_[0x28];
    uint64_t field_28_;
};

class DeleteObjectVersionsRequest {
public:
    void setRequestPayer(RequestPayer v);
private:
    uint8_t pad0_[0x4c];
    RequestPayer field_4c_;
};

class DeleteObjectsRequest {
public:
    void setRequestPayer(RequestPayer v);
private:
    uint8_t pad0_[0x48];
    RequestPayer field_48_;
};

class DownloadObjectRequest {
public:
    void setRange(long long a, long long b);
private:
    uint8_t pad0_[0x6c];
    bool m_hasRange; // +0x6c, set true by setRange()
    uint8_t pad1_[0x3];
    int64_t m_rangeStart; // +0x70, first setRange() argument
    int64_t m_rangeEnd;   // +0x78, second setRange() argument
};

class GenerateRTMPSignedUrlRequest {
public:
    uint64_t Expires() const;
private:
    uint8_t pad0_[0x40];
    uint64_t field_40_;
};

class GetLiveChannelInfoResult {
public:
    uint64_t FragCount() const;
    uint64_t FragDuration() const;
private:
    uint8_t pad0_[0x20];
    uint64_t m_fragDuration; // +0x20, returned by FragDuration()
    uint64_t m_fragCount;    // +0x28, returned by FragCount()
};

class GetLiveChannelStatResult {
public:
    uint64_t AudioBandWidth() const;
    uint64_t FrameRate() const;
    uint64_t VideoBandWidth() const;
    uint64_t SampleRate() const;
private:
    uint8_t pad0_[0x20];
    uint64_t m_frameRate;     // +0x20, returned by FrameRate()
    uint64_t m_videoBandWidth; // +0x28, returned by VideoBandWidth()
    uint8_t pad1_[0x8];
    uint64_t m_sampleRate;    // +0x38, returned by SampleRate()
    uint64_t m_audioBandWidth; // +0x40, returned by AudioBandWidth()
};

class GetObjectByUrlRequest {
public:
    std::shared_ptr<std::iostream> Body() const;
private:
};

class GetObjectRequest {
public:
private:
    uint8_t pad0_[0x40];
    int64_t field_40_;
    int64_t field_48_;
    bool field_50_;
};

class InventoryConfiguration {
public:
    void setSchedule(const InventoryFrequency &v);
    void setIncludedObjectVersions(const InventoryIncludedObjectVersions &v);
private:
    uint8_t pad0_[0x2c];
    InventoryFrequency field_2c_;
    InventoryIncludedObjectVersions field_30_;
};

class InventoryOSSBucketDestination {
public:
    void setFormat(InventoryFormat v);
private:
    InventoryFormat field_0_;
};

class LifeCycleExpiration {
public:
    void setCreatedBeforeDate(const std::string &v);
private:
    unsigned int field_0_;
    std::string field_4_;
};

class LifeCycleTransition {
public:
    void setStorageClass(StorageClass v);
private:
    uint8_t pad0_[0x8];
    StorageClass field_8_;
};

class LifecycleRule {
public:
    void setStatus(RuleStatus v);
private:
    uint8_t pad0_[0x8];
    RuleStatus field_8_;
};

class ListPartsRequest {
public:
    void setPartNumberMarker(unsigned int v);
private:
    uint8_t pad0_[0x4c];
    unsigned int field_4c_;
    bool field_50_;
};

class OssObjectRequest {
public:
    void setRequestPayer(RequestPayer v);
private:
    uint8_t pad0_[0x38];
    RequestPayer field_38_;
};

class OssRequest {
public:
    int validate() const;
private:
};

class OssResumableBaseRequest {
public:
    void setRequestPayer(RequestPayer v);
    uint64_t TrafficLimit() const;
    uint64_t PartSize() const;
    uint64_t ObjectSize() const;
private:
    uint8_t pad0_[0x38];
    uint64_t field_38_;
    uint64_t field_40_;
    uint8_t pad1_[0x10];
    RequestPayer field_58_;
    uint8_t pad2_[0x4];
    uint64_t field_60_;
};

class OutputFormat {
public:
    int validate() const;
private:
};

class PutObjectByUrlRequest {
public:
    std::shared_ptr<std::iostream> Body() const;
private:
    uint8_t pad0_[0x30];
    std::shared_ptr<std::iostream> m_body; // +0x30, returned by Body()
};

class PutObjectRequest {
public:
    std::shared_ptr<std::iostream> Body() const;
private:
    uint8_t pad0_[0x40];
    std::shared_ptr<std::iostream> m_body; // +0x40, returned by Body()
};

class RestoreObjectRequest {
public:
    void setTierType(TierType v);
private:
    uint8_t pad0_[0x44];
    TierType field_44_;
    bool field_48_;
};

class SelectObjectRequest {
public:
    uint64_t MaxSkippedRecordsAllowed() const;
    void setInputFormat(InputFormat &v);
    void setSkippedRecords(bool a, unsigned long long b);
    void setOutputFormat(OutputFormat &v);
private:
    uint8_t pad0_[0xa8];
    bool m_skippedRecords; // +0xa8, first setSkippedRecords() argument
    uint8_t pad1_[0x7];
    uint64_t m_maxSkippedRecordsAllowed; // +0xb0, returned by MaxSkippedRecordsAllowed()
    InputFormat* m_inputFormat;   // +0xb8, set by setInputFormat()
    OutputFormat* m_outputFormat; // +0xbc, set by setOutputFormat()
};

class ServiceRequest {
public:
    std::string Path() const;
private:
    uint8_t pad0_[0x8];
    std::string m_path; // +0x08, returned by Path()
};

class SetBucketAclRequest {
public:
    void setAcl(CannedAccessControlList v);
private:
    uint8_t pad0_[0x38];
    CannedAccessControlList field_38_;
};

class Signer {
public:
    std::string name() const;
    std::string version() const;
private:
    uint8_t pad0_[0x8];
    std::string m_name;    // +0x08, returned by name()
    std::string m_version; // +0x0c, returned by version()
};

class UploadPartRequest {
public:
    void setContentLength(unsigned long long v);
    std::shared_ptr<std::iostream> Body() const;
private:
    uint8_t pad0_[0x48];
    std::shared_ptr<std::iostream> m_body; // +0x48, returned by Body()
    unsigned long long m_contentLength;    // +0x50, set by setContentLength()
    bool m_hasContentLength;               // +0x58, set true by setContentLength()
};

// ADDRESS: FIRMWAREEXE 0x00350460
// SYMBOL: _ZNK12AlibabaCloud3OSS6Client11serviceNameEv
std::string AlibabaCloud::OSS::Client::serviceName() const { return m_serviceName; }

// ADDRESS: FIRMWAREEXE 0x00350c4c
// SYMBOL: _ZNK12AlibabaCloud3OSS6Client20getRequestDateOffsetEv
uint64_t AlibabaCloud::OSS::Client::getRequestDateOffset() const { return m_requestDateOffset; }

// ADDRESS: FIRMWAREEXE 0x0036c710
// SYMBOL: _ZNK12AlibabaCloud3OSS29CompleteMultipartUploadResult5CRC64Ev
uint64_t AlibabaCloud::OSS::CompleteMultipartUploadResult::CRC64() const { return field_28_; }

// ADDRESS: FIRMWAREEXE 0x00309060
// SYMBOL: _ZN12AlibabaCloud3OSS27DeleteObjectVersionsRequest15setRequestPayerENS0_12RequestPayerE
void AlibabaCloud::OSS::DeleteObjectVersionsRequest::setRequestPayer(RequestPayer v) { field_4c_ = v; }

// ADDRESS: FIRMWAREEXE 0x00307538
// SYMBOL: _ZN12AlibabaCloud3OSS20DeleteObjectsRequest15setRequestPayerENS0_12RequestPayerE
void AlibabaCloud::OSS::DeleteObjectsRequest::setRequestPayer(RequestPayer v) { field_48_ = v; }

// ADDRESS: FIRMWAREEXE 0x00328e24
// SYMBOL: _ZN12AlibabaCloud3OSS21DownloadObjectRequest8setRangeExx
void AlibabaCloud::OSS::DownloadObjectRequest::setRange(long long a, long long b) { m_rangeStart = a; m_rangeEnd = b; m_hasRange = true; }

// ADDRESS: FIRMWAREEXE 0x00371950
// SYMBOL: _ZNK12AlibabaCloud3OSS28GenerateRTMPSignedUrlRequest7ExpiresEv
uint64_t AlibabaCloud::OSS::GenerateRTMPSignedUrlRequest::Expires() const { return field_40_; }

// ADDRESS: FIRMWAREEXE 0x00370c04
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelInfoResult9FragCountEv
uint64_t AlibabaCloud::OSS::GetLiveChannelInfoResult::FragCount() const { return m_fragCount; }

// ADDRESS: FIRMWAREEXE 0x00370be8
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelInfoResult12FragDurationEv
uint64_t AlibabaCloud::OSS::GetLiveChannelInfoResult::FragDuration() const { return m_fragDuration; }

// ADDRESS: FIRMWAREEXE 0x00370720
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelStatResult14AudioBandWidthEv
uint64_t AlibabaCloud::OSS::GetLiveChannelStatResult::AudioBandWidth() const { return m_audioBandWidth; }

// ADDRESS: FIRMWAREEXE 0x003706b4
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelStatResult9FrameRateEv
uint64_t AlibabaCloud::OSS::GetLiveChannelStatResult::FrameRate() const { return m_frameRate; }

// ADDRESS: FIRMWAREEXE 0x003706d0
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelStatResult14VideoBandWidthEv
uint64_t AlibabaCloud::OSS::GetLiveChannelStatResult::VideoBandWidth() const { return m_videoBandWidth; }

// ADDRESS: FIRMWAREEXE 0x00370704
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelStatResult10SampleRateEv
uint64_t AlibabaCloud::OSS::GetLiveChannelStatResult::SampleRate() const { return m_sampleRate; }

// ADDRESS: FIRMWAREEXE 0x00307330
// SYMBOL: _ZNK12AlibabaCloud3OSS21GetObjectByUrlRequest4BodyEv
std::shared_ptr<std::iostream> AlibabaCloud::OSS::GetObjectByUrlRequest::Body() const { return nullptr; }

// ADDRESS: FIRMWAREEXE 0x003586ec
// SYMBOL: _ZN12AlibabaCloud3OSS22InventoryConfiguration11setScheduleERKNS0_18InventoryFrequencyE
void AlibabaCloud::OSS::InventoryConfiguration::setSchedule(const InventoryFrequency &v) { field_2c_ = v; }

// ADDRESS: FIRMWAREEXE 0x00358708
// SYMBOL: _ZN12AlibabaCloud3OSS22InventoryConfiguration25setIncludedObjectVersionsERKNS0_31InventoryIncludedObjectVersionsE
void AlibabaCloud::OSS::InventoryConfiguration::setIncludedObjectVersions(const InventoryIncludedObjectVersions &v) { field_30_ = v; }

// ADDRESS: FIRMWAREEXE 0x00358408
// SYMBOL: _ZN12AlibabaCloud3OSS29InventoryOSSBucketDestination9setFormatENS0_15InventoryFormatE
void AlibabaCloud::OSS::InventoryOSSBucketDestination::setFormat(InventoryFormat v) { field_0_ = v; }

// ADDRESS: FIRMWAREEXE 0x0036045c
// SYMBOL: _ZN12AlibabaCloud3OSS19LifeCycleExpiration20setCreatedBeforeDateERKSs
void AlibabaCloud::OSS::LifeCycleExpiration::setCreatedBeforeDate(const std::string &v) { field_4_ = v; field_0_ = 0; }

// ADDRESS: FIRMWAREEXE 0x003604c4
// SYMBOL: _ZN12AlibabaCloud3OSS19LifeCycleTransition15setStorageClassENS0_12StorageClassE
void AlibabaCloud::OSS::LifeCycleTransition::setStorageClass(StorageClass v) { field_8_ = v; }

// ADDRESS: FIRMWAREEXE 0x0035b708
// SYMBOL: _ZN12AlibabaCloud3OSS13LifecycleRule9setStatusENS0_10RuleStatusE
void AlibabaCloud::OSS::LifecycleRule::setStatus(RuleStatus v) { field_8_ = v; }

// ADDRESS: FIRMWAREEXE 0x0036ed58
// SYMBOL: _ZN12AlibabaCloud3OSS16ListPartsRequest19setPartNumberMarkerEj
void AlibabaCloud::OSS::ListPartsRequest::setPartNumberMarker(unsigned int v) { field_4c_ = v; field_50_ = true; }

// ADDRESS: FIRMWAREEXE 0x002dc510
// SYMBOL: _ZN12AlibabaCloud3OSS16OssObjectRequest15setRequestPayerENS0_12RequestPayerE
void AlibabaCloud::OSS::OssObjectRequest::setRequestPayer(RequestPayer v) { field_38_ = v; }

// ADDRESS: FIRMWAREEXE 0x002dc308
// SYMBOL: _ZNK12AlibabaCloud3OSS10OssRequest8validateEv
int AlibabaCloud::OSS::OssRequest::validate() const { return 0; }

// ADDRESS: FIRMWAREEXE 0x002dc998
// SYMBOL: _ZN12AlibabaCloud3OSS23OssResumableBaseRequest15setRequestPayerENS0_12RequestPayerE
void AlibabaCloud::OSS::OssResumableBaseRequest::setRequestPayer(RequestPayer v) { field_58_ = v; }

// ADDRESS: FIRMWAREEXE 0x002dc9e8
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest12TrafficLimitEv
uint64_t AlibabaCloud::OSS::OssResumableBaseRequest::TrafficLimit() const { return field_60_; }

// ADDRESS: FIRMWAREEXE 0x002dc85c
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest8PartSizeEv
uint64_t AlibabaCloud::OSS::OssResumableBaseRequest::PartSize() const { return field_38_; }

// ADDRESS: FIRMWAREEXE 0x002dc898
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest10ObjectSizeEv
uint64_t AlibabaCloud::OSS::OssResumableBaseRequest::ObjectSize() const { return field_40_; }

// ADDRESS: FIRMWAREEXE 0x0036a238
// SYMBOL: _ZNK12AlibabaCloud3OSS12OutputFormat8validateEv
int AlibabaCloud::OSS::OutputFormat::validate() const { return 0; }

// ADDRESS: FIRMWAREEXE 0x00307d0c
// SYMBOL: _ZNK12AlibabaCloud3OSS21PutObjectByUrlRequest4BodyEv
std::shared_ptr<std::iostream> AlibabaCloud::OSS::PutObjectByUrlRequest::Body() const { return m_body; }

// ADDRESS: FIRMWAREEXE 0x002d7828
// SYMBOL: _ZNK12AlibabaCloud3OSS16PutObjectRequest4BodyEv
std::shared_ptr<std::iostream> AlibabaCloud::OSS::PutObjectRequest::Body() const { return m_body; }

// ADDRESS: FIRMWAREEXE 0x00308c80
// SYMBOL: _ZN12AlibabaCloud3OSS20RestoreObjectRequest11setTierTypeENS0_8TierTypeE
void AlibabaCloud::OSS::RestoreObjectRequest::setTierType(TierType v) { field_44_ = v; field_48_ = true; }

// ADDRESS: FIRMWAREEXE 0x003669b8
// SYMBOL: _ZNK12AlibabaCloud3OSS19SelectObjectRequest24MaxSkippedRecordsAllowedEv
uint64_t AlibabaCloud::OSS::SelectObjectRequest::MaxSkippedRecordsAllowed() const { return m_maxSkippedRecordsAllowed; }

// ADDRESS: FIRMWAREEXE 0x00366a28
// SYMBOL: _ZN12AlibabaCloud3OSS19SelectObjectRequest14setInputFormatERNS0_11InputFormatE
void AlibabaCloud::OSS::SelectObjectRequest::setInputFormat(InputFormat &v) { m_inputFormat = &v; }

// ADDRESS: FIRMWAREEXE 0x003669d4
// SYMBOL: _ZN12AlibabaCloud3OSS19SelectObjectRequest17setSkippedRecordsEby
void AlibabaCloud::OSS::SelectObjectRequest::setSkippedRecords(bool a, unsigned long long b) { m_skippedRecords = a; m_maxSkippedRecordsAllowed = b; }

// ADDRESS: FIRMWAREEXE 0x00366a44
// SYMBOL: _ZN12AlibabaCloud3OSS19SelectObjectRequest15setOutputFormatERNS0_12OutputFormatE
void AlibabaCloud::OSS::SelectObjectRequest::setOutputFormat(OutputFormat &v) { m_outputFormat = &v; }

// ADDRESS: FIRMWAREEXE 0x002dd678
// SYMBOL: _ZNK12AlibabaCloud3OSS14ServiceRequest4PathEv
std::string AlibabaCloud::OSS::ServiceRequest::Path() const { return m_path; }

// ADDRESS: FIRMWAREEXE 0x00303968
// SYMBOL: _ZN12AlibabaCloud3OSS19SetBucketAclRequest6setAclENS0_23CannedAccessControlListE
void AlibabaCloud::OSS::SetBucketAclRequest::setAcl(CannedAccessControlList v) { field_38_ = v; }

// ADDRESS: FIRMWAREEXE 0x0035018c
// SYMBOL: _ZNK12AlibabaCloud3OSS6Signer4nameEv
std::string AlibabaCloud::OSS::Signer::name() const { return m_name; }

// ADDRESS: FIRMWAREEXE 0x003501c4
// SYMBOL: _ZNK12AlibabaCloud3OSS6Signer7versionEv
std::string AlibabaCloud::OSS::Signer::version() const { return m_version; }

// ADDRESS: FIRMWAREEXE 0x0030b3f4
// SYMBOL: _ZN12AlibabaCloud3OSS17UploadPartRequest16setContentLengthEy
void AlibabaCloud::OSS::UploadPartRequest::setContentLength(unsigned long long v) { m_contentLength = v; m_hasContentLength = true; }

// ADDRESS: FIRMWAREEXE 0x0030b494
// SYMBOL: _ZNK12AlibabaCloud3OSS17UploadPartRequest4BodyEv
std::shared_ptr<std::iostream> AlibabaCloud::OSS::UploadPartRequest::Body() const { return m_body; }

} // namespace OSS
} // namespace AlibabaCloud
