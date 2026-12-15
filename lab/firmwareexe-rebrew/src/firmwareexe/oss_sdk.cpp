#include <stdint.h>
#include <stddef.h>
#include <string>
#include <map>
#include <memory>
#include <iostream>
#include <functional>

// Attribution: aliyun-oss-cpp-sdk library code (master,
// AlibabaCloud::OSS): core types error/credentials/part/url/http
// accessors; every row bound to this file in
// rebrew-functions.toml is a library row (note
// "aliyun-oss-cpp-sdk (master)"). -O0 -std=gnu++11 -fno-exceptions.
// VA spans 0x001d0a04-0x0036d8cc (incl. the three sourceless-row dtors
// below). Class declarations hoisted in one layout block above;
// definitions VA-ordered (strict .symtab ascending, interleaved
// classes because sibling OSS TUs own interstitial rows, e.g.
// HttpRequest hasCheckCrc64/setCrc64Result/setTransferedBytes
// @0x2f64xx here while ResponseStreamFactory/TransferProgress
// @0x2f63xx live in lib_batch7_oss_sdk.cpp at identical -O0
// flags -- reuniting them needs a rebrew source rehome, out of
// scope for this TU). Consolidation review: .symtab shows original
// OSS TUs are per-.cc (HttpRequest.cc, HttpResponse.cc, Url.cc,
// Credentials.cc, OssError.cc, Error.cc ... _GLOBAL__sub_I_* markers);
// this file intentionally aggregates the -O0 -fno-exceptions LIBRARY
// rows bound here (64 toml rows) class-by-class rather than mirroring
// upstream file splits, since rebrew binds by source file and a split
// would need toml rehomes. OssErrorD1 @0x1d29fc and OssResult D0/D1
// @0x1d0d70/@0x1d0a04 are LIBRARY bodies (upstream OssError.h:40
// defaulted dtor, 4 std::string members; OssResult.h:31 inline
// virtual dtor + requestId_ string) whose toml rows are sourceless
// verdict-only rows (no kind/file/symbol; RELOC 312B/100B/108B,
// similarity 87.4/81.1/80.0) -- same pattern as the zip-crypto
// twins in ff_batch10_serial_free.cpp. Re-probed 2026-12-14
// (rebrew 6.154.0): `library bind-source` refuses .cpp/C++ symbols
// and `source binding rebind` to this .cpp errors "outside the
// target/shared source discovery roots", so these three stay
// unbound until rebrew gains C++ bind-source; bodies stay here
// and test RELOC via ADDRESS/SYMBOL anchors. Do not hand-edit
// toml rows. match-lib --source-dir with the stored -O0
// -std=gnu++11 -fno-exceptions cflags matches 140 symbols from
// this TU (57 EXACT + 83 RELOC, 5304B, incl. implicit std::*
// instantiations already LIBRARY-attributed sourceless elsewhere
// -- do not --apply from this TU, it would collide with those
// rows; dry-run re-verified 2026-12-15, zero rowless VAs).
// Toolchain-archive probes 2026-12-15: libstdc++.a 5 matched
// (3 EXACT + 2 RELOC, 170B, all already LIBRARY), libgcc.a 0,
// libsupc++.a 0, libssp_nonshared.a 0, libatomic.a 0; no
// libc_nonshared.a in the Linaro 4.9.4 tree.
// Every ADDRESS below now
// carries its SYMBOL (verified vs firmwareExe .symtab + toml symbol
// where C1/C2/D1/D2 aliases share a VA, e.g. CredentialsC2/D2).
// TU needs -O0
// -fno-exceptions -std=gnu++11 (stored toml cflags, tested via
// per-function pins); project-default -O2 without -std=gnu++11
// drops std::function/shared_ptr in Linaro 4.9.4 headers.

namespace AlibabaCloud {
namespace OSS {

struct caseInsensitiveLess {
    bool operator()(const std::string &lhs, const std::string &rhs) const;
};

typedef std::map<std::string, std::string, caseInsensitiveLess> HeaderCollection;
typedef std::function<std::shared_ptr<std::iostream>()> IOStreamFactory;
typedef std::function<void(size_t, int64_t, int64_t, void *)> TransferProgressHandler;
struct TransferProgress {
    TransferProgressHandler Handler; // +0x00 (16B ARM32 std::function)
    void *UserData;                  // +0x10
}; // 20B, per AlibabaCloud::OSS::TransferProgress (Types.h)

namespace Http {
enum Method {
    Get,
    Head,
    Post,
    Put,
    Delete,
    Connect,
    Options,
    Patch,
    Trace
};
} // namespace Http


class Error {
public:
    Error();
    Error(const std::string &code, const std::string &message);
    ~Error();

    long Status() const;
    const std::string &Code() const;
    const std::string &Message() const;
    const HeaderCollection &Headers() const;

    void setStatus(long status);
    void setCode(const std::string &code);
    void setMessage(const std::string &message);
    void setHeaders(const HeaderCollection &headers);

private:
    long status_;              // +0x00
    std::string code_;         // +0x04
    std::string message_;      // +0x08
    HeaderCollection headers_; // +0x0c
};

class Credentials {
public:
    Credentials(const std::string &accessKeyId, const std::string &accessKeySecret, const std::string &sessionToken = "");
    ~Credentials();

    const std::string &AccessKeyId() const;
    const std::string &AccessKeySecret() const;
    const std::string &SessionToken() const;

    void setAccessKeyId(const std::string &accessKeyId);
    void setAccessKeySecret(const std::string &accessKeySecret);
    void setSessionToken(const std::string &sessionToken);

private:
    std::string accessKeyId_;     // +0x00
    std::string accessKeySecret_; // +0x04
    std::string sessionToken_;    // +0x08
};

// Canonical AlibabaCloud::OSS::Part (third_party/aliyun-oss-cpp-sdk
// sdk/include/alibabacloud/oss/model/Part.h: int32_t partNumber_,
// int64_t size_, uint64_t cRC64_, std::string lastModified_/eTag_;
// accessors PartNumber/Size/CRC64/LastModified/ETag). lib_batch7_oss_sdk.cpp
// spells the same class cRC64_; this TU's CRC64() body reads +0x10
// (int64-sized slot at +0x10 matches uint64_t CRC64() return).
class Part {
public:
    ~Part();

    int32_t PartNumber() const;
    int64_t Size() const;
    uint64_t CRC64() const;
    const std::string &LastModified() const;
    const std::string &ETag() const;

private:
    int32_t partNumber_;       // +0x00
    int64_t size_;             // +0x08
    uint64_t cRC64_;           // +0x10 (canonical cRC64_; CRC64() returns it)
    std::string lastModified_; // +0x18
    std::string eTag_;         // +0x1c
};

class Url {
public:
    bool operator==(const Url &url) const;
    bool operator!=(const Url &url) const;

    std::string scheme() const;
    std::string userName() const;
    std::string password() const;
    std::string host() const;
    std::string path() const;
    int port() const;
    std::string query() const;
    std::string fragment() const;

    bool hasQuery() const;
    bool hasFragment() const;

    void setUserName(const std::string &userName);
    void setPassword(const std::string &password);
    void setPath(const std::string &path);
    void setPort(int port);
    void setQuery(const std::string &query);
    void setFragment(const std::string &fragment);

private:
    std::string scheme_;   // +0x00
    std::string userName_; // +0x04
    std::string password_; // +0x08
    std::string host_;     // +0x0c
    std::string path_;     // +0x10
    int port_;             // +0x14
    std::string query_;    // +0x18
    std::string fragment_; // +0x1c
};

class HttpMessage {
public:
    virtual ~HttpMessage();

    const HeaderCollection &Headers() const;
    void removeHeader(const std::string &name);

protected:
    HeaderCollection headers_;          // +0x04 (24 bytes)
    std::shared_ptr<std::iostream> body_; // +0x1c (8 bytes)
};

// HttpRequest spelled in full below (hoisted layout block);
// forward-declared here so HttpResponse's shared_ptr member and
// request() accessor name it (upstream HttpResponse.h likewise
// holds std::shared_ptr<HttpRequest>).
class HttpRequest;

class HttpResponse : public HttpMessage {
public:
    const HttpRequest &request() const;
    int statusCode() const;
    void setStatusCode(int code);
    std::string statusMsg() const;
    void setStatusMsg(std::string &msg);
    void setStatusMsg(const char *msg);

private:
    std::shared_ptr<HttpRequest> request_; // +0x24
    int statusCode_;                       // +0x2c
    std::string statusMsg_;                // +0x30
};

// Canonical per upstream OssResult.h (third_party/aliyun-oss-cpp-sdk
// sdk/include/alibabacloud/oss/OssResult.h): protected bool
// parseDone_ + std::string requestId_ (vptr+0x00, parseDone_+0x04,
// requestId_+0x08; ParseDone ldrb [this,#4], RequestId adds #8 --
// cf. lib_batch9_oss_result_ctors.cpp m_parseDone/m_requestId
// spellings of the same slots). Renamed here to the evidenced
// upstream member names; offsets/types unchanged.
class OssResult {
public:
    bool ParseDone();
    const std::string &RequestId() const;
    virtual ~OssResult();

private:
    bool parseDone_;            // +0x04 (after vptr; upstream parseDone_)
    std::string requestId_;     // +0x08 (upstream requestId_)
};

// ============================================================
// Class layouts hoisted (continued): OssError / HttpRequest
// declarations moved here so this TU has one layout block;
// definitions below stay VA-ordered (.symtab ascending).
// ============================================================

class OssError {
public:
    OssError() {}
    OssError(const std::string &code, const std::string &message)
        : code_(code), message_(message) {}

    const std::string &RequestId() const;
    void setCode(const std::string &code);
    void setCode(const char *code);
    void setMessage(const std::string &message);
    void setMessage(const char *message);
    void setRequestId(const std::string &requestId);
    void setRequestId(const char *requestId);
    void setHost(const char *host);
    ~OssError();

private:
    std::string code_;       // +0x00
    std::string message_;    // +0x04
    std::string requestId_;  // +0x08
    std::string host_;       // +0x0c
};
class HttpRequest : public HttpMessage {
public:
    Http::Method method() const;
    void setMethod(Http::Method method);
    Url url() const;
    void setUrl(const Url &url);

    bool hasCheckCrc64() const;
    void setCheckCrc64(bool enable);
    uint64_t Crc64Result() const;
    void setCrc64Result(uint64_t crc);
    // Upstream HttpRequest.h (third_party/.../http/HttpRequest.h):
    // uint64_t TransferedBytes() const (getter only; setter takes
    // int64_t upstream -- kept). Return type is not mangled for
    // this non-template member, so the anchored symbol/codegen are
    // unaffected; slot transferedBytes_ stays int64_t at +0x78.
    uint64_t TransferedBytes() const;
    void setTransferedBytes(int64_t value);
    const IOStreamFactory &ResponseStreamFactory() const;
    void setResponseStreamFactory(const IOStreamFactory &factory);
    const AlibabaCloud::OSS::TransferProgress &TransferProgress() const; // _ZNK12AlibabaCloud3OSS11HttpRequest16TransferProgressEv
    void setTransferProgress(const AlibabaCloud::OSS::TransferProgress &arg);
    bool chunkedEncoding() const;
    void setChunkedEncoding(bool value);

private:
    Http::Method method_;       // +0x24
    Url url_;                   // +0x28 (32 bytes -> 0x48)
    // +0x48 responseStreamFactory_: returned at +0x48 by
    // ResponseStreamFactory (0x2f63e0: adds r3,#72); ctor calls
    // std::function<shared_ptr<ios>()> ctor at +0x48 (0x2f8564).
    IOStreamFactory responseStreamFactory_; // +0x48 (16B -> 0x58)
    // +0x58 transferProgress_: returned at +0x58 by TransferProgress()
    // (0x2f63f8: adds r3,#88); ctor calls TransferProgress ctor at +0x58.
    AlibabaCloud::OSS::TransferProgress transferProgress_; // +0x58 (20B -> 0x6c)
    bool hasCheckCrc64_;        // +0x6c
    uint64_t crc64Result_;      // +0x70
    int64_t transferedBytes_;   // +0x78
    bool chunkedEncoding_;      // +0x80 (upstream HttpRequest.h; inline-only in binary, no out-of-line symbol)
};

// VA-ordered definitions (.symtab ascending; class decls hoisted above)


// --- appClient.cpp cluster @0x1d0a04..0x2d6834 (STT_FILE; VA-ordered, -O0 LIBRARY) ---
// ADDRESS: FIRMWAREEXE 0x001d0a04
// SYMBOL: _ZN12AlibabaCloud3OSS9OssResultD1Ev
// ADDRESS: FIRMWAREEXE 0x001d0d70
// SYMBOL: _ZN12AlibabaCloud3OSS9OssResultD0Ev
AlibabaCloud::OSS::OssResult::~OssResult() {}

// ADDRESS: FIRMWAREEXE 0x001d29fc
// SYMBOL: _ZN12AlibabaCloud3OSS8OssErrorD1Ev
AlibabaCloud::OSS::OssError::~OssError() {}


// --- ClientConfiguration.cc cluster @0x2d6834..0x2f47c4 (STT_FILE; VA-ordered, -O0 LIBRARY) ---
// ADDRESS: FIRMWAREEXE 0x002d6834
// SYMBOL: _ZNK12AlibabaCloud3OSS5Error6StatusEv
long AlibabaCloud::OSS::Error::Status() const
{
    return status_;
}

// ADDRESS: FIRMWAREEXE 0x002d684c
// SYMBOL: _ZNK12AlibabaCloud3OSS5Error7MessageEv
const std::string &AlibabaCloud::OSS::Error::Message() const
{
    return message_;
}


// --- Credentials.cc cluster @0x2f47c4..0x2f6410 (STT_FILE; VA-ordered, -O0 LIBRARY) ---
// ADDRESS: FIRMWAREEXE 0x002f47c4
// SYMBOL: _ZN12AlibabaCloud3OSS11CredentialsC2ERKSsS3_S3_
AlibabaCloud::OSS::Credentials::Credentials(const std::string &accessKeyId, const std::string &accessKeySecret, const std::string &sessionToken)
    : accessKeyId_(accessKeyId),
      accessKeySecret_(accessKeySecret),
      sessionToken_(sessionToken)
{
}

// ADDRESS: FIRMWAREEXE 0x002f4800
// SYMBOL: _ZN12AlibabaCloud3OSS11CredentialsD2Ev
AlibabaCloud::OSS::Credentials::~Credentials()
{
}

// ADDRESS: FIRMWAREEXE 0x002f4830
// SYMBOL: _ZNK12AlibabaCloud3OSS11Credentials11AccessKeyIdEv
const std::string &AlibabaCloud::OSS::Credentials::AccessKeyId() const
{
    return accessKeyId_;
}

// ADDRESS: FIRMWAREEXE 0x002f4844
// SYMBOL: _ZNK12AlibabaCloud3OSS11Credentials15AccessKeySecretEv
const std::string &AlibabaCloud::OSS::Credentials::AccessKeySecret() const
{
    return accessKeySecret_;
}

// ADDRESS: FIRMWAREEXE 0x002f485c
// SYMBOL: _ZNK12AlibabaCloud3OSS11Credentials12SessionTokenEv
const std::string &AlibabaCloud::OSS::Credentials::SessionToken() const
{
    return sessionToken_;
}

// ADDRESS: FIRMWAREEXE 0x002f4874
// SYMBOL: _ZN12AlibabaCloud3OSS11Credentials14setAccessKeyIdERKSs
void AlibabaCloud::OSS::Credentials::setAccessKeyId(const std::string &accessKeyId)
{
    accessKeyId_ = accessKeyId;
}

// ADDRESS: FIRMWAREEXE 0x002f4890
// SYMBOL: _ZN12AlibabaCloud3OSS11Credentials18setAccessKeySecretERKSs
void AlibabaCloud::OSS::Credentials::setAccessKeySecret(const std::string &accessKeySecret)
{
    accessKeySecret_ = accessKeySecret;
}

// ADDRESS: FIRMWAREEXE 0x002f48ac
// SYMBOL: _ZN12AlibabaCloud3OSS11Credentials15setSessionTokenERKSs
void AlibabaCloud::OSS::Credentials::setSessionToken(const std::string &sessionToken)
{
    sessionToken_ = sessionToken;
}


// --- CurlHttpClient.cc cluster @0x2f6410..0x2f8630 (STT_FILE; VA-ordered, -O0 LIBRARY) ---
// ADDRESS: FIRMWAREEXE 0x002f6410
// SYMBOL: _ZNK12AlibabaCloud3OSS11HttpRequest13hasCheckCrc64Ev
bool AlibabaCloud::OSS::HttpRequest::hasCheckCrc64() const
{
    return hasCheckCrc64_;
}

// ADDRESS: FIRMWAREEXE 0x002f6428
// SYMBOL: _ZN12AlibabaCloud3OSS11HttpRequest14setCrc64ResultEy
void AlibabaCloud::OSS::HttpRequest::setCrc64Result(uint64_t crc)
{
    crc64Result_ = crc;
}

// ADDRESS: FIRMWAREEXE 0x002f6448
// SYMBOL: _ZN12AlibabaCloud3OSS11HttpRequest18setTransferedBytesEx
void AlibabaCloud::OSS::HttpRequest::setTransferedBytes(int64_t value)
{
    transferedBytes_ = value;
}


// --- HttpRequest.cc cluster @0x2f8630..0x2f8a58 (STT_FILE; VA-ordered, -O0 LIBRARY) ---
// ADDRESS: FIRMWAREEXE 0x002f8630
// SYMBOL: _ZNK12AlibabaCloud3OSS11HttpRequest6methodEv
Http::Method AlibabaCloud::OSS::HttpRequest::method() const
{
    return method_;
}

// ADDRESS: FIRMWAREEXE 0x002f8648
// SYMBOL: _ZN12AlibabaCloud3OSS11HttpRequest9setMethodENS0_4Http6MethodE
void AlibabaCloud::OSS::HttpRequest::setMethod(Http::Method method)
{
    method_ = method;
}

// ADDRESS: FIRMWAREEXE 0x002f8660
// SYMBOL: _ZN12AlibabaCloud3OSS11HttpRequest6setUrlERKNS0_3UrlE
void AlibabaCloud::OSS::HttpRequest::setUrl(const Url &url)
{
    url_ = url;
}

// ADDRESS: FIRMWAREEXE 0x002f867c
// SYMBOL: _ZNK12AlibabaCloud3OSS11HttpRequest3urlEv
Url AlibabaCloud::OSS::HttpRequest::url() const
{
    return url_;
}


// --- HttpResponse.cc cluster @0x2f8a58..0x2f8d80 (STT_FILE; VA-ordered, -O0 LIBRARY) ---
// ADDRESS: FIRMWAREEXE 0x002f8a58
// SYMBOL: _ZNK12AlibabaCloud3OSS12HttpResponse7requestEv
const HttpRequest &AlibabaCloud::OSS::HttpResponse::request() const
{
    return *request_;
}

// ADDRESS: FIRMWAREEXE 0x002f8a74
// SYMBOL: _ZN12AlibabaCloud3OSS12HttpResponse13setStatusCodeEi
void AlibabaCloud::OSS::HttpResponse::setStatusCode(int code)
{
    statusCode_ = code;
}

// ADDRESS: FIRMWAREEXE 0x002f8a8c
// SYMBOL: _ZNK12AlibabaCloud3OSS12HttpResponse10statusCodeEv
int AlibabaCloud::OSS::HttpResponse::statusCode() const
{
    return statusCode_;
}

// ADDRESS: FIRMWAREEXE 0x002f8aa4
// SYMBOL: _ZN12AlibabaCloud3OSS12HttpResponse12setStatusMsgERSs
void AlibabaCloud::OSS::HttpResponse::setStatusMsg(std::string &msg)
{
    statusMsg_ = msg;
}

// ADDRESS: FIRMWAREEXE 0x002f8ac0
// SYMBOL: _ZN12AlibabaCloud3OSS12HttpResponse12setStatusMsgEPKc
void AlibabaCloud::OSS::HttpResponse::setStatusMsg(const char *msg)
{
    statusMsg_ = msg;
}

// ADDRESS: FIRMWAREEXE 0x002f8adc
// SYMBOL: _ZNK12AlibabaCloud3OSS12HttpResponse9statusMsgEv
std::string AlibabaCloud::OSS::HttpResponse::statusMsg() const
{
    return statusMsg_;
}


// --- Url.cc cluster @0x2f8d80..0x315abc (STT_FILE; VA-ordered, -O0 LIBRARY) ---
// ADDRESS: FIRMWAREEXE 0x002f8d80
// SYMBOL: _ZNK12AlibabaCloud3OSS3UrlneERKS1_
bool AlibabaCloud::OSS::Url::operator!=(const Url &url) const
{
    return !(*this == url);
}

// ADDRESS: FIRMWAREEXE 0x002f8edc
// SYMBOL: _ZNK12AlibabaCloud3OSS3Url8fragmentEv
std::string AlibabaCloud::OSS::Url::fragment() const
{
    return fragment_;
}

// ADDRESS: FIRMWAREEXE 0x002f9158
// SYMBOL: _ZNK12AlibabaCloud3OSS3Url11hasFragmentEv
bool AlibabaCloud::OSS::Url::hasFragment() const
{
    return !fragment_.empty();
}

// ADDRESS: FIRMWAREEXE 0x002f917c
// SYMBOL: _ZNK12AlibabaCloud3OSS3Url8hasQueryEv
bool AlibabaCloud::OSS::Url::hasQuery() const
{
    return !query_.empty();
}

// ADDRESS: FIRMWAREEXE 0x002f91a0
// SYMBOL: _ZNK12AlibabaCloud3OSS3Url4hostEv
std::string AlibabaCloud::OSS::Url::host() const
{
    return host_;
}

// ADDRESS: FIRMWAREEXE 0x002f92a8
// SYMBOL: _ZNK12AlibabaCloud3OSS3Url4portEv
int AlibabaCloud::OSS::Url::port() const
{
    return port_;
}

// ADDRESS: FIRMWAREEXE 0x002f92c0
// SYMBOL: _ZNK12AlibabaCloud3OSS3Url8passwordEv
std::string AlibabaCloud::OSS::Url::password() const
{
    return password_;
}

// ADDRESS: FIRMWAREEXE 0x002f92e0
// SYMBOL: _ZNK12AlibabaCloud3OSS3Url4pathEv
std::string AlibabaCloud::OSS::Url::path() const
{
    return path_;
}

// ADDRESS: FIRMWAREEXE 0x002f9300
// SYMBOL: _ZNK12AlibabaCloud3OSS3Url5queryEv
std::string AlibabaCloud::OSS::Url::query() const
{
    return query_;
}

// ADDRESS: FIRMWAREEXE 0x002f9320
// SYMBOL: _ZNK12AlibabaCloud3OSS3Url6schemeEv
std::string AlibabaCloud::OSS::Url::scheme() const
{
    return scheme_;
}

// ADDRESS: FIRMWAREEXE 0x002f9558
// SYMBOL: _ZN12AlibabaCloud3OSS3Url11setFragmentERKSs
void AlibabaCloud::OSS::Url::setFragment(const std::string &fragment)
{
    fragment_ = fragment;
}

// ADDRESS: FIRMWAREEXE 0x002f95e4
// SYMBOL: _ZN12AlibabaCloud3OSS3Url11setPasswordERKSs
void AlibabaCloud::OSS::Url::setPassword(const std::string &password)
{
    password_ = password;
}

// ADDRESS: FIRMWAREEXE 0x002f9600
// SYMBOL: _ZN12AlibabaCloud3OSS3Url7setPathERKSs
void AlibabaCloud::OSS::Url::setPath(const std::string &path)
{
    path_ = path;
}

// ADDRESS: FIRMWAREEXE 0x002f961c
// SYMBOL: _ZN12AlibabaCloud3OSS3Url7setPortEi
void AlibabaCloud::OSS::Url::setPort(int port)
{
    port_ = port;
}

// ADDRESS: FIRMWAREEXE 0x002f9634
// SYMBOL: _ZN12AlibabaCloud3OSS3Url8setQueryERKSs
void AlibabaCloud::OSS::Url::setQuery(const std::string &query)
{
    query_ = query;
}

// ADDRESS: FIRMWAREEXE 0x002f9764
// SYMBOL: _ZN12AlibabaCloud3OSS3Url11setUserNameERKSs
void AlibabaCloud::OSS::Url::setUserName(const std::string &userName)
{
    userName_ = userName;
}

// ADDRESS: FIRMWAREEXE 0x002f9984
// SYMBOL: _ZNK12AlibabaCloud3OSS3Url8userNameEv
std::string AlibabaCloud::OSS::Url::userName() const
{
    return userName_;
}


// --- OssClientImpl.cc cluster @0x315abc..0x325368 (STT_FILE; VA-ordered, -O0 LIBRARY) ---
// ADDRESS: FIRMWAREEXE 0x00315abc
// SYMBOL: _ZN12AlibabaCloud3OSS11HttpRequest13setCheckCrc64Eb
void AlibabaCloud::OSS::HttpRequest::setCheckCrc64(bool enable)
{
    hasCheckCrc64_ = enable;
}

// ADDRESS: FIRMWAREEXE 0x00315ad8
// SYMBOL: _ZNK12AlibabaCloud3OSS11HttpRequest11Crc64ResultEv
uint64_t AlibabaCloud::OSS::HttpRequest::Crc64Result() const
{
    return crc64Result_;
}

// ADDRESS: FIRMWAREEXE 0x00315af4
// SYMBOL: _ZNK12AlibabaCloud3OSS11HttpRequest15TransferedBytesEv
uint64_t AlibabaCloud::OSS::HttpRequest::TransferedBytes() const
{
    return transferedBytes_;
}

// ADDRESS: FIRMWAREEXE 0x00315ba4
// SYMBOL: _ZNK12AlibabaCloud3OSS8OssError9RequestIdEv
const std::string &AlibabaCloud::OSS::OssError::RequestId() const
{
    return requestId_;
}

// ADDRESS: FIRMWAREEXE 0x00315bbc
// SYMBOL: _ZN12AlibabaCloud3OSS8OssError7setCodeERKSs
void AlibabaCloud::OSS::OssError::setCode(const std::string &code)
{
    code_ = code;
}

// ADDRESS: FIRMWAREEXE 0x00315bd8
// SYMBOL: _ZN12AlibabaCloud3OSS8OssError7setCodeEPKc
void AlibabaCloud::OSS::OssError::setCode(const char *code)
{
    code_ = code;
}

// ADDRESS: FIRMWAREEXE 0x00315bf4
// SYMBOL: _ZN12AlibabaCloud3OSS8OssError10setMessageERKSs
void AlibabaCloud::OSS::OssError::setMessage(const std::string &message)
{
    message_ = message;
}

// ADDRESS: FIRMWAREEXE 0x00315c10
// SYMBOL: _ZN12AlibabaCloud3OSS8OssError10setMessageEPKc
void AlibabaCloud::OSS::OssError::setMessage(const char *message)
{
    message_ = message;
}

// ADDRESS: FIRMWAREEXE 0x00315c2c
// SYMBOL: _ZN12AlibabaCloud3OSS8OssError12setRequestIdERKSs
void AlibabaCloud::OSS::OssError::setRequestId(const std::string &requestId)
{
    requestId_ = requestId;
}

// ADDRESS: FIRMWAREEXE 0x00315c48
// SYMBOL: _ZN12AlibabaCloud3OSS8OssError12setRequestIdEPKc
void AlibabaCloud::OSS::OssError::setRequestId(const char *requestId)
{
    requestId_ = requestId;
}

// ADDRESS: FIRMWAREEXE 0x00315c64
// SYMBOL: _ZN12AlibabaCloud3OSS8OssError7setHostEPKc
void AlibabaCloud::OSS::OssError::setHost(const char *host)
{
    host_ = host;
}

// ADDRESS: FIRMWAREEXE 0x0031623c
// SYMBOL: _ZNK12AlibabaCloud3OSS5Error4CodeEv
const std::string &AlibabaCloud::OSS::Error::Code() const
{
    return code_;
}

// ADDRESS: FIRMWAREEXE 0x00316254
// SYMBOL: _ZNK12AlibabaCloud3OSS5Error7HeadersEv
const HeaderCollection &AlibabaCloud::OSS::Error::Headers() const
{
    return headers_;
}

// ADDRESS: FIRMWAREEXE 0x0031e640
// SYMBOL: _ZN12AlibabaCloud3OSS4PartD1Ev
AlibabaCloud::OSS::Part::~Part()
{
}


// --- ResumableUploader.cc cluster @0x325368..0x350d60 (STT_FILE; VA-ordered, -O0 LIBRARY) ---
// ADDRESS: FIRMWAREEXE 0x00325368
// SYMBOL: _ZNK12AlibabaCloud3OSS4Part10PartNumberEv
int32_t AlibabaCloud::OSS::Part::PartNumber() const
{
    return partNumber_;
}

// ADDRESS: FIRMWAREEXE 0x00325380
// SYMBOL: _ZNK12AlibabaCloud3OSS4Part4SizeEv
int64_t AlibabaCloud::OSS::Part::Size() const
{
    return size_;
}

// ADDRESS: FIRMWAREEXE 0x0032539c
// SYMBOL: _ZNK12AlibabaCloud3OSS4Part5CRC64Ev
uint64_t AlibabaCloud::OSS::Part::CRC64() const
{
    return cRC64_;
}


// --- Client.cc cluster @0x350d60..0x3529c4 (STT_FILE; VA-ordered, -O0 LIBRARY) ---
// ADDRESS: FIRMWAREEXE 0x00350d60
// SYMBOL: _ZN12AlibabaCloud3OSS5Error9setStatusEl
void AlibabaCloud::OSS::Error::setStatus(long status)
{
    status_ = status;
}

// ADDRESS: FIRMWAREEXE 0x00350d78
// SYMBOL: _ZN12AlibabaCloud3OSS5Error7setCodeERKSs
void AlibabaCloud::OSS::Error::setCode(const std::string &code)
{
    code_ = code;
}

// ADDRESS: FIRMWAREEXE 0x00350d94
// SYMBOL: _ZN12AlibabaCloud3OSS5Error10setMessageERKSs
void AlibabaCloud::OSS::Error::setMessage(const std::string &message)
{
    message_ = message;
}

// ADDRESS: FIRMWAREEXE 0x00350db0
// SYMBOL: _ZN12AlibabaCloud3OSS5Error10setHeadersERKSt3mapISsSsNS0_19caseInsensitiveLessESaISt4pairIKSsSsEEE
void AlibabaCloud::OSS::Error::setHeaders(const HeaderCollection &headers)
{
    headers_ = headers;
}


// --- HttpMessage.cc cluster @0x3529c4..0x36d8cc (STT_FILE; VA-ordered, -O0 LIBRARY) ---
// ADDRESS: FIRMWAREEXE 0x003529c4
// SYMBOL: _ZN12AlibabaCloud3OSS11HttpMessage12removeHeaderERKSs
void AlibabaCloud::OSS::HttpMessage::removeHeader(const std::string &name)
{
    headers_.erase(name);
}

// ADDRESS: FIRMWAREEXE 0x00352a8c
// SYMBOL: _ZNK12AlibabaCloud3OSS11HttpMessage7HeadersEv
const HeaderCollection &AlibabaCloud::OSS::HttpMessage::Headers() const
{
    return headers_;
}


// --- CompleteMultipartUploadRequest.cc cluster @0x36d8cc (STT_FILE; VA-ordered, -O0 LIBRARY) ---
// ADDRESS: FIRMWAREEXE 0x0036d8cc
// SYMBOL: _ZNK12AlibabaCloud3OSS4Part4ETagEv
const std::string &AlibabaCloud::OSS::Part::ETag() const
{
    return eTag_;
}

} // namespace OSS
} // namespace AlibabaCloud
