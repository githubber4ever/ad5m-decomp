#include <stdint.h>
#include <stddef.h>
#include <string>
#include <memory>
#include <iostream>
#include <iterator>

namespace AlibabaCloud {
namespace OSS {

class CompleteMultipartUploadResult {
public:
    CompleteMultipartUploadResult();
    CompleteMultipartUploadResult(const std::string &data);
    CompleteMultipartUploadResult &operator=(const std::string &data);
};

class CopyObjectResult {
public:
    CopyObjectResult();
    CopyObjectResult(const std::string &data);
    CopyObjectResult(const std::shared_ptr<std::iostream> &data);
    CopyObjectResult &operator=(const std::string &data);
};

class DeleteObjectVersionsResult {
public:
    DeleteObjectVersionsResult();
    DeleteObjectVersionsResult(const std::string &data);
    DeleteObjectVersionsResult(const std::shared_ptr<std::iostream> &data);
    DeleteObjectVersionsResult &operator=(const std::string &data);
};

class DeleteObjectsResult {
public:
    DeleteObjectsResult();
    DeleteObjectsResult(const std::string &data);
    DeleteObjectsResult(const std::shared_ptr<std::iostream> &data);
    DeleteObjectsResult &operator=(const std::string &data);
};

class GetBucketAclResult {
public:
    GetBucketAclResult();
    GetBucketAclResult(const std::string &data);
    GetBucketAclResult(const std::shared_ptr<std::iostream> &data);
    GetBucketAclResult &operator=(const std::string &data);
};

class GetBucketCorsResult {
public:
    GetBucketCorsResult();
    GetBucketCorsResult(const std::string &data);
    GetBucketCorsResult(const std::shared_ptr<std::iostream> &data);
    GetBucketCorsResult &operator=(const std::string &data);
};

class GetBucketEncryptionResult {
public:
    GetBucketEncryptionResult();
    GetBucketEncryptionResult(const std::string &data);
    GetBucketEncryptionResult(const std::shared_ptr<std::iostream> &data);
    GetBucketEncryptionResult &operator=(const std::string &data);
};

class GetBucketInfoResult {
public:
    GetBucketInfoResult();
    GetBucketInfoResult(const std::string &data);
    GetBucketInfoResult(const std::shared_ptr<std::iostream> &data);
    GetBucketInfoResult &operator=(const std::string &data);
};

class GetBucketInventoryConfigurationResult {
public:
    GetBucketInventoryConfigurationResult();
    GetBucketInventoryConfigurationResult(const std::string &data);
    GetBucketInventoryConfigurationResult(const std::shared_ptr<std::iostream> &data);
    GetBucketInventoryConfigurationResult &operator=(const std::string &data);
};

class GetBucketLifecycleResult {
public:
    GetBucketLifecycleResult();
    GetBucketLifecycleResult(const std::string &data);
    GetBucketLifecycleResult(const std::shared_ptr<std::iostream> &data);
    GetBucketLifecycleResult &operator=(const std::string &data);
};

class GetBucketLocationResult {
public:
    GetBucketLocationResult();
    GetBucketLocationResult(const std::string &data);
    GetBucketLocationResult(const std::shared_ptr<std::iostream> &data);
    GetBucketLocationResult &operator=(const std::string &data);
};

class GetBucketLoggingResult {
public:
    GetBucketLoggingResult();
    GetBucketLoggingResult(const std::string &data);
    GetBucketLoggingResult(const std::shared_ptr<std::iostream> &data);
    GetBucketLoggingResult &operator=(const std::string &data);
};

class GetBucketPaymentResult {
public:
    GetBucketPaymentResult();
    GetBucketPaymentResult(const std::string &data);
    GetBucketPaymentResult(const std::shared_ptr<std::iostream> &data);
    GetBucketPaymentResult &operator=(const std::string &data);
};

class GetBucketPolicyResult {
public:
    GetBucketPolicyResult();
    GetBucketPolicyResult(const std::string &data);
    GetBucketPolicyResult(const std::shared_ptr<std::iostream> &data);
    GetBucketPolicyResult &operator=(const std::string &data);
};

class GetBucketQosInfoResult {
public:
    GetBucketQosInfoResult();
    GetBucketQosInfoResult(const std::string &data);
    GetBucketQosInfoResult(const std::shared_ptr<std::iostream> &data);
    GetBucketQosInfoResult &operator=(const std::string &data);
};

class GetBucketRefererResult {
public:
    GetBucketRefererResult();
    GetBucketRefererResult(const std::string &data);
    GetBucketRefererResult(const std::shared_ptr<std::iostream> &data);
    GetBucketRefererResult &operator=(const std::string &data);
};

class GetBucketStatResult {
public:
    GetBucketStatResult();
    GetBucketStatResult(const std::string &data);
    GetBucketStatResult(const std::shared_ptr<std::iostream> &data);
    GetBucketStatResult &operator=(const std::string &data);
};

class GetBucketStorageCapacityResult {
public:
    GetBucketStorageCapacityResult();
    GetBucketStorageCapacityResult(const std::string &data);
    GetBucketStorageCapacityResult(const std::shared_ptr<std::iostream> &data);
    GetBucketStorageCapacityResult &operator=(const std::string &data);
};

class GetBucketTaggingResult {
public:
    GetBucketTaggingResult();
    GetBucketTaggingResult(const std::string &data);
    GetBucketTaggingResult(const std::shared_ptr<std::iostream> &data);
    GetBucketTaggingResult &operator=(const std::string &data);
};

class GetBucketVersioningResult {
public:
    GetBucketVersioningResult();
    GetBucketVersioningResult(const std::string &data);
    GetBucketVersioningResult(const std::shared_ptr<std::iostream> &data);
    GetBucketVersioningResult &operator=(const std::string &data);
};

class GetBucketWebsiteResult {
public:
    GetBucketWebsiteResult();
    GetBucketWebsiteResult(const std::string &data);
    GetBucketWebsiteResult(const std::shared_ptr<std::iostream> &data);
    GetBucketWebsiteResult &operator=(const std::string &data);
};

class GetBucketWormResult {
public:
    GetBucketWormResult();
    GetBucketWormResult(const std::string &data);
    GetBucketWormResult(const std::shared_ptr<std::iostream> &data);
    GetBucketWormResult &operator=(const std::string &data);
};

class GetLiveChannelHistoryResult {
public:
    GetLiveChannelHistoryResult();
    GetLiveChannelHistoryResult(const std::string &data);
    GetLiveChannelHistoryResult(const std::shared_ptr<std::iostream> &data);
    GetLiveChannelHistoryResult &operator=(const std::string &data);
};

class GetLiveChannelInfoResult {
public:
    GetLiveChannelInfoResult();
    GetLiveChannelInfoResult(const std::string &data);
    GetLiveChannelInfoResult(const std::shared_ptr<std::iostream> &data);
    GetLiveChannelInfoResult &operator=(const std::string &data);
};

class GetLiveChannelStatResult {
public:
    GetLiveChannelStatResult();
    GetLiveChannelStatResult(const std::string &data);
    GetLiveChannelStatResult(const std::shared_ptr<std::iostream> &data);
    GetLiveChannelStatResult &operator=(const std::string &data);
};

class GetObjectAclResult {
public:
    GetObjectAclResult();
    GetObjectAclResult(const std::string &data);
    GetObjectAclResult(const std::shared_ptr<std::iostream> &data);
    GetObjectAclResult &operator=(const std::string &data);
};

class GetObjectTaggingResult {
public:
    GetObjectTaggingResult();
    GetObjectTaggingResult(const std::string &data);
    GetObjectTaggingResult(const std::shared_ptr<std::iostream> &data);
    GetObjectTaggingResult &operator=(const std::string &data);
};

class GetUserQosInfoResult {
public:
    GetUserQosInfoResult();
    GetUserQosInfoResult(const std::string &data);
    GetUserQosInfoResult(const std::shared_ptr<std::iostream> &data);
    GetUserQosInfoResult &operator=(const std::string &data);
};

class GetVodPlaylistResult {
public:
    GetVodPlaylistResult();
    GetVodPlaylistResult(const std::string &data);
    GetVodPlaylistResult(const std::shared_ptr<std::iostream> &data);
    GetVodPlaylistResult &operator=(const std::string &data);
};

class InitiateMultipartUploadResult {
public:
    InitiateMultipartUploadResult();
    InitiateMultipartUploadResult(const std::string &data);
    InitiateMultipartUploadResult(const std::shared_ptr<std::iostream> &data);
    InitiateMultipartUploadResult &operator=(const std::string &data);
};

class ListBucketInventoryConfigurationsResult {
public:
    ListBucketInventoryConfigurationsResult();
    ListBucketInventoryConfigurationsResult(const std::string &data);
    ListBucketInventoryConfigurationsResult(const std::shared_ptr<std::iostream> &data);
    ListBucketInventoryConfigurationsResult &operator=(const std::string &data);
};

class ListBucketsResult {
public:
    ListBucketsResult();
    ListBucketsResult(const std::string &data);
    ListBucketsResult(const std::shared_ptr<std::iostream> &data);
    ListBucketsResult &operator=(const std::string &data);
};

class ListLiveChannelResult {
public:
    ListLiveChannelResult();
    ListLiveChannelResult(const std::string &data);
    ListLiveChannelResult(const std::shared_ptr<std::iostream> &data);
    ListLiveChannelResult &operator=(const std::string &data);
};

class ListMultipartUploadsResult {
public:
    ListMultipartUploadsResult();
    ListMultipartUploadsResult(const std::string &data);
    ListMultipartUploadsResult(const std::shared_ptr<std::iostream> &data);
    ListMultipartUploadsResult &operator=(const std::string &data);
};

class ListObjectVersionsResult {
public:
    ListObjectVersionsResult();
    ListObjectVersionsResult(const std::string &data);
    ListObjectVersionsResult(const std::shared_ptr<std::iostream> &data);
    ListObjectVersionsResult &operator=(const std::string &data);
};

class ListObjectsResult {
public:
    ListObjectsResult();
    ListObjectsResult(const std::string &data);
    ListObjectsResult(const std::shared_ptr<std::iostream> &data);
    ListObjectsResult &operator=(const std::string &data);
};

class ListObjectsV2Result {
public:
    ListObjectsV2Result();
    ListObjectsV2Result(const std::string &data);
    ListObjectsV2Result(const std::shared_ptr<std::iostream> &data);
    ListObjectsV2Result &operator=(const std::string &data);
};

class ListPartsResult {
public:
    ListPartsResult();
    ListPartsResult(const std::string &data);
    ListPartsResult(const std::shared_ptr<std::iostream> &data);
    ListPartsResult &operator=(const std::string &data);
};

class PutLiveChannelResult {
public:
    PutLiveChannelResult();
    PutLiveChannelResult(const std::string &data);
    PutLiveChannelResult(const std::shared_ptr<std::iostream> &data);
    PutLiveChannelResult &operator=(const std::string &data);
};

class UploadPartCopyResult {
public:
    UploadPartCopyResult();
    UploadPartCopyResult(const std::string &data);
    UploadPartCopyResult &operator=(const std::string &data);
};

// ADDRESS: FIRMWAREEXE 0x0036bed8
CompleteMultipartUploadResult::CompleteMultipartUploadResult(const std::string &data) : CompleteMultipartUploadResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x003684a8
CopyObjectResult::CopyObjectResult(const std::string &data) : CopyObjectResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x003684cc
CopyObjectResult::CopyObjectResult(const std::shared_ptr<std::iostream> &data) : CopyObjectResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x00364b64
DeleteObjectVersionsResult::DeleteObjectVersionsResult(const std::string &data) : DeleteObjectVersionsResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x00364b88
DeleteObjectVersionsResult::DeleteObjectVersionsResult(const std::shared_ptr<std::iostream> &data) : DeleteObjectVersionsResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x00365ca8
DeleteObjectsResult::DeleteObjectsResult(const std::string &data) : DeleteObjectsResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x00365ccc
DeleteObjectsResult::DeleteObjectsResult(const std::shared_ptr<std::iostream> &data) : DeleteObjectsResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x00359e90
GetBucketAclResult::GetBucketAclResult(const std::string &data) : GetBucketAclResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x00359eb4
GetBucketAclResult::GetBucketAclResult(const std::shared_ptr<std::iostream> &data) : GetBucketAclResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035cf20
GetBucketCorsResult::GetBucketCorsResult(const std::string &data) : GetBucketCorsResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035cf44
GetBucketCorsResult::GetBucketCorsResult(const std::shared_ptr<std::iostream> &data) : GetBucketCorsResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035a218
GetBucketEncryptionResult::GetBucketEncryptionResult(const std::string &data) : GetBucketEncryptionResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035a23c
GetBucketEncryptionResult::GetBucketEncryptionResult(const std::shared_ptr<std::iostream> &data) : GetBucketEncryptionResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035955c
GetBucketInfoResult::GetBucketInfoResult(const std::string &data) : GetBucketInfoResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x00359580
GetBucketInfoResult::GetBucketInfoResult(const std::shared_ptr<std::iostream> &data) : GetBucketInfoResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x00357a3c
GetBucketInventoryConfigurationResult::GetBucketInventoryConfigurationResult(const std::string &data) : GetBucketInventoryConfigurationResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x00357a60
GetBucketInventoryConfigurationResult::GetBucketInventoryConfigurationResult(const std::shared_ptr<std::iostream> &data) : GetBucketInventoryConfigurationResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035aa38
GetBucketLifecycleResult::GetBucketLifecycleResult(const std::string &data) : GetBucketLifecycleResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035aa5c
GetBucketLifecycleResult::GetBucketLifecycleResult(const std::shared_ptr<std::iostream> &data) : GetBucketLifecycleResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035d744
GetBucketLocationResult::GetBucketLocationResult(const std::string &data) : GetBucketLocationResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035d768
GetBucketLocationResult::GetBucketLocationResult(const std::shared_ptr<std::iostream> &data) : GetBucketLocationResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035f1b0
GetBucketLoggingResult::GetBucketLoggingResult(const std::string &data) : GetBucketLoggingResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035f1d4
GetBucketLoggingResult::GetBucketLoggingResult(const std::shared_ptr<std::iostream> &data) : GetBucketLoggingResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035a7e8
GetBucketPaymentResult::GetBucketPaymentResult(const std::string &data) : GetBucketPaymentResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035a80c
GetBucketPaymentResult::GetBucketPaymentResult(const std::shared_ptr<std::iostream> &data) : GetBucketPaymentResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035efec
GetBucketPolicyResult::GetBucketPolicyResult(const std::string &data) : GetBucketPolicyResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035f010
GetBucketPolicyResult::GetBucketPolicyResult(const std::shared_ptr<std::iostream> &data) : GetBucketPolicyResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035f760
GetBucketQosInfoResult::GetBucketQosInfoResult(const std::string &data) : GetBucketQosInfoResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035f784
GetBucketQosInfoResult::GetBucketQosInfoResult(const std::shared_ptr<std::iostream> &data) : GetBucketQosInfoResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035a4d8
GetBucketRefererResult::GetBucketRefererResult(const std::string &data) : GetBucketRefererResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035a4fc
GetBucketRefererResult::GetBucketRefererResult(const std::shared_ptr<std::iostream> &data) : GetBucketRefererResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035cc24
GetBucketStatResult::GetBucketStatResult(const std::string &data) : GetBucketStatResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035cc48
GetBucketStatResult::GetBucketStatResult(const std::shared_ptr<std::iostream> &data) : GetBucketStatResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x00357484
GetBucketStorageCapacityResult::GetBucketStorageCapacityResult(const std::string &data) : GetBucketStorageCapacityResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x003574a8
GetBucketStorageCapacityResult::GetBucketStorageCapacityResult(const std::shared_ptr<std::iostream> &data) : GetBucketStorageCapacityResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035d974
GetBucketTaggingResult::GetBucketTaggingResult(const std::string &data) : GetBucketTaggingResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035d998
GetBucketTaggingResult::GetBucketTaggingResult(const std::shared_ptr<std::iostream> &data) : GetBucketTaggingResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035d4f4
GetBucketVersioningResult::GetBucketVersioningResult(const std::string &data) : GetBucketVersioningResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035d518
GetBucketVersioningResult::GetBucketVersioningResult(const std::shared_ptr<std::iostream> &data) : GetBucketVersioningResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035f47c
GetBucketWebsiteResult::GetBucketWebsiteResult(const std::string &data) : GetBucketWebsiteResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035f4a0
GetBucketWebsiteResult::GetBucketWebsiteResult(const std::shared_ptr<std::iostream> &data) : GetBucketWebsiteResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x003576f0
GetBucketWormResult::GetBucketWormResult(const std::string &data) : GetBucketWormResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x00357714
GetBucketWormResult::GetBucketWormResult(const std::shared_ptr<std::iostream> &data) : GetBucketWormResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x00370cdc
GetLiveChannelHistoryResult::GetLiveChannelHistoryResult(const std::string &data) : GetLiveChannelHistoryResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x00370d00
GetLiveChannelHistoryResult::GetLiveChannelHistoryResult(const std::shared_ptr<std::iostream> &data) : GetLiveChannelHistoryResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x00370828
GetLiveChannelInfoResult::GetLiveChannelInfoResult(const std::string &data) : GetLiveChannelInfoResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0037084c
GetLiveChannelInfoResult::GetLiveChannelInfoResult(const std::shared_ptr<std::iostream> &data) : GetLiveChannelInfoResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x003700fc
GetLiveChannelStatResult::GetLiveChannelStatResult(const std::string &data) : GetLiveChannelStatResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x00370120
GetLiveChannelStatResult::GetLiveChannelStatResult(const std::shared_ptr<std::iostream> &data) : GetLiveChannelStatResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x00363150
GetObjectAclResult::GetObjectAclResult(const std::string &data) : GetObjectAclResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x00363174
GetObjectAclResult::GetObjectAclResult(const std::shared_ptr<std::iostream> &data) : GetObjectAclResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x00363580
GetObjectTaggingResult::GetObjectTaggingResult(const std::string &data) : GetObjectTaggingResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x003635a4
GetObjectTaggingResult::GetObjectTaggingResult(const std::shared_ptr<std::iostream> &data) : GetObjectTaggingResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035fe6c
GetUserQosInfoResult::GetUserQosInfoResult(const std::string &data) : GetUserQosInfoResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035fe90
GetUserQosInfoResult::GetUserQosInfoResult(const std::shared_ptr<std::iostream> &data) : GetUserQosInfoResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x003716e0
GetVodPlaylistResult::GetVodPlaylistResult(const std::string &data) : GetVodPlaylistResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x00371704
GetVodPlaylistResult::GetVodPlaylistResult(const std::shared_ptr<std::iostream> &data) : GetVodPlaylistResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0036cdb8
InitiateMultipartUploadResult::InitiateMultipartUploadResult(const std::string &data) : InitiateMultipartUploadResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0036cddc
InitiateMultipartUploadResult::InitiateMultipartUploadResult(const std::shared_ptr<std::iostream> &data) : InitiateMultipartUploadResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0035ddcc
ListBucketInventoryConfigurationsResult::ListBucketInventoryConfigurationsResult(const std::string &data) : ListBucketInventoryConfigurationsResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035ddf0
ListBucketInventoryConfigurationsResult::ListBucketInventoryConfigurationsResult(const std::shared_ptr<std::iostream> &data) : ListBucketInventoryConfigurationsResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x00356828
ListBucketsResult::ListBucketsResult(const std::string &data) : ListBucketsResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0035684c
ListBucketsResult::ListBucketsResult(const std::shared_ptr<std::iostream> &data) : ListBucketsResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0036f2e4
ListLiveChannelResult::ListLiveChannelResult(const std::string &data) : ListLiveChannelResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0036f308
ListLiveChannelResult::ListLiveChannelResult(const std::shared_ptr<std::iostream> &data) : ListLiveChannelResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0036ad5c
ListMultipartUploadsResult::ListMultipartUploadsResult(const std::string &data) : ListMultipartUploadsResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0036ad80
ListMultipartUploadsResult::ListMultipartUploadsResult(const std::shared_ptr<std::iostream> &data) : ListMultipartUploadsResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0036118c
ListObjectVersionsResult::ListObjectVersionsResult(const std::string &data) : ListObjectVersionsResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x003611b0
ListObjectVersionsResult::ListObjectVersionsResult(const std::shared_ptr<std::iostream> &data) : ListObjectVersionsResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x00369158
ListObjectsResult::ListObjectsResult(const std::string &data) : ListObjectsResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0036917c
ListObjectsResult::ListObjectsResult(const std::shared_ptr<std::iostream> &data) : ListObjectsResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x00363a14
ListObjectsV2Result::ListObjectsV2Result(const std::string &data) : ListObjectsV2Result() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x00363a38
ListObjectsV2Result::ListObjectsV2Result(const std::shared_ptr<std::iostream> &data) : ListObjectsV2Result() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0036e404
ListPartsResult::ListPartsResult(const std::string &data) : ListPartsResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0036e428
ListPartsResult::ListPartsResult(const std::shared_ptr<std::iostream> &data) : ListPartsResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0036efc8
PutLiveChannelResult::PutLiveChannelResult(const std::string &data) : PutLiveChannelResult() {
    *this = data;
}

// ADDRESS: FIRMWAREEXE 0x0036efec
PutLiveChannelResult::PutLiveChannelResult(const std::shared_ptr<std::iostream> &data) : PutLiveChannelResult() {
    std::string str;
    if (data) {
        std::istreambuf_iterator<char> isb(*data.get());
        std::istreambuf_iterator<char> end;
        str.assign(isb, end);
    }
    *this = str;
}

// ADDRESS: FIRMWAREEXE 0x0036dfb8
UploadPartCopyResult::UploadPartCopyResult(const std::string &data) : UploadPartCopyResult() {
    *this = data;
}

} // namespace OSS
} // namespace AlibabaCloud
