#include <stdint.h>
#include <stddef.h>
#include <string>
#include <map>
#include <memory>
#include <iostream>
#include <functional>

// AlibabaCloud OSS core types: error/credentials/part/url/http
// accessors. -O0 -std=gnu++11 -fno-exceptions.
// VA spans 0x002d6834-0x0036d8cc.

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

private:
    std::string code_;       // +0x00
    std::string message_;    // +0x04
    std::string requestId_;  // +0x08
    std::string host_;       // +0x0c
};

// ADDRESS: FIRMWAREEXE 0x00315ba4
const std::string &OssError::RequestId() const
{
    return requestId_;
}

// ADDRESS: FIRMWAREEXE 0x00315bbc
void OssError::setCode(const std::string &code)
{
    code_ = code;
}

// ADDRESS: FIRMWAREEXE 0x00315bd8
void OssError::setCode(const char *code)
{
    code_ = code;
}

// ADDRESS: FIRMWAREEXE 0x00315bf4
void OssError::setMessage(const std::string &message)
{
    message_ = message;
}

// ADDRESS: FIRMWAREEXE 0x00315c10
void OssError::setMessage(const char *message)
{
    message_ = message;
}

// ADDRESS: FIRMWAREEXE 0x00315c2c
void OssError::setRequestId(const std::string &requestId)
{
    requestId_ = requestId;
}

// ADDRESS: FIRMWAREEXE 0x00315c48
void OssError::setRequestId(const char *requestId)
{
    requestId_ = requestId;
}

// ADDRESS: FIRMWAREEXE 0x00315c64
void OssError::setHost(const char *host)
{
    host_ = host;
}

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

// ADDRESS: FIRMWAREEXE 0x002d6834
long Error::Status() const
{
    return status_;
}

// ADDRESS: FIRMWAREEXE 0x0031623c
const std::string &Error::Code() const
{
    return code_;
}

// ADDRESS: FIRMWAREEXE 0x002d684c
const std::string &Error::Message() const
{
    return message_;
}

// ADDRESS: FIRMWAREEXE 0x00316254
const HeaderCollection &Error::Headers() const
{
    return headers_;
}

// ADDRESS: FIRMWAREEXE 0x00350d60
void Error::setStatus(long status)
{
    status_ = status;
}

// ADDRESS: FIRMWAREEXE 0x00350d78
void Error::setCode(const std::string &code)
{
    code_ = code;
}

// ADDRESS: FIRMWAREEXE 0x00350d94
void Error::setMessage(const std::string &message)
{
    message_ = message;
}

// ADDRESS: FIRMWAREEXE 0x00350db0
void Error::setHeaders(const HeaderCollection &headers)
{
    headers_ = headers;
}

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

// ADDRESS: FIRMWAREEXE 0x002f47c4
Credentials::Credentials(const std::string &accessKeyId, const std::string &accessKeySecret, const std::string &sessionToken)
    : accessKeyId_(accessKeyId),
      accessKeySecret_(accessKeySecret),
      sessionToken_(sessionToken)
{
}

// ADDRESS: FIRMWAREEXE 0x002f4800
Credentials::~Credentials()
{
}

// ADDRESS: FIRMWAREEXE 0x002f4830
const std::string &Credentials::AccessKeyId() const
{
    return accessKeyId_;
}

// ADDRESS: FIRMWAREEXE 0x002f4844
const std::string &Credentials::AccessKeySecret() const
{
    return accessKeySecret_;
}

// ADDRESS: FIRMWAREEXE 0x002f485c
const std::string &Credentials::SessionToken() const
{
    return sessionToken_;
}

// ADDRESS: FIRMWAREEXE 0x002f4874
void Credentials::setAccessKeyId(const std::string &accessKeyId)
{
    accessKeyId_ = accessKeyId;
}

// ADDRESS: FIRMWAREEXE 0x002f4890
void Credentials::setAccessKeySecret(const std::string &accessKeySecret)
{
    accessKeySecret_ = accessKeySecret;
}

// ADDRESS: FIRMWAREEXE 0x002f48ac
void Credentials::setSessionToken(const std::string &sessionToken)
{
    sessionToken_ = sessionToken;
}

class Part {
public:
    ~Part();

    int32_t PartNumber() const;
    int64_t Size() const;
    uint64_t CRC64() const;
    const std::string &ETag() const;

private:
    int32_t partNumber_;       // +0x00
    int64_t size_;             // +0x08
    uint64_t crc64_;           // +0x10
    std::string lastModified_; // +0x18
    std::string eTag_;         // +0x1c
};

// ADDRESS: FIRMWAREEXE 0x0031e640
Part::~Part()
{
}

// ADDRESS: FIRMWAREEXE 0x00325368
int32_t Part::PartNumber() const
{
    return partNumber_;
}

// ADDRESS: FIRMWAREEXE 0x00325380
int64_t Part::Size() const
{
    return size_;
}

// ADDRESS: FIRMWAREEXE 0x0032539c
uint64_t Part::CRC64() const
{
    return crc64_;
}

// ADDRESS: FIRMWAREEXE 0x0036d8cc
const std::string &Part::ETag() const
{
    return eTag_;
}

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

// ADDRESS: FIRMWAREEXE 0x002f8d80
bool Url::operator!=(const Url &url) const
{
    return !(*this == url);
}

// ADDRESS: FIRMWAREEXE 0x002f8edc
std::string Url::fragment() const
{
    return fragment_;
}

// ADDRESS: FIRMWAREEXE 0x002f9158
bool Url::hasFragment() const
{
    return !fragment_.empty();
}

// ADDRESS: FIRMWAREEXE 0x002f917c
bool Url::hasQuery() const
{
    return !query_.empty();
}

// ADDRESS: FIRMWAREEXE 0x002f91a0
std::string Url::host() const
{
    return host_;
}

// ADDRESS: FIRMWAREEXE 0x002f92a8
int Url::port() const
{
    return port_;
}

// ADDRESS: FIRMWAREEXE 0x002f92c0
std::string Url::password() const
{
    return password_;
}

// ADDRESS: FIRMWAREEXE 0x002f92e0
std::string Url::path() const
{
    return path_;
}

// ADDRESS: FIRMWAREEXE 0x002f9300
std::string Url::query() const
{
    return query_;
}

// ADDRESS: FIRMWAREEXE 0x002f9320
std::string Url::scheme() const
{
    return scheme_;
}

// ADDRESS: FIRMWAREEXE 0x002f9558
void Url::setFragment(const std::string &fragment)
{
    fragment_ = fragment;
}

// ADDRESS: FIRMWAREEXE 0x002f95e4
void Url::setPassword(const std::string &password)
{
    password_ = password;
}

// ADDRESS: FIRMWAREEXE 0x002f9600
void Url::setPath(const std::string &path)
{
    path_ = path;
}

// ADDRESS: FIRMWAREEXE 0x002f961c
void Url::setPort(int port)
{
    port_ = port;
}

// ADDRESS: FIRMWAREEXE 0x002f9634
void Url::setQuery(const std::string &query)
{
    query_ = query;
}

// ADDRESS: FIRMWAREEXE 0x002f9764
void Url::setUserName(const std::string &userName)
{
    userName_ = userName;
}

// ADDRESS: FIRMWAREEXE 0x002f9984
std::string Url::userName() const
{
    return userName_;
}

class HttpMessage {
public:
    virtual ~HttpMessage();

    const HeaderCollection &Headers() const;
    void removeHeader(const std::string &name);

protected:
    HeaderCollection headers_;          // +0x04 (24 bytes)
    std::shared_ptr<std::iostream> body_; // +0x1c (8 bytes)
};

// ADDRESS: FIRMWAREEXE 0x00352a8c
const HeaderCollection &HttpMessage::Headers() const
{
    return headers_;
}

// ADDRESS: FIRMWAREEXE 0x003529c4
void HttpMessage::removeHeader(const std::string &name)
{
    headers_.erase(name);
}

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
    int64_t TransferedBytes() const;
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

// ADDRESS: FIRMWAREEXE 0x002f8630
Http::Method HttpRequest::method() const
{
    return method_;
}

// ADDRESS: FIRMWAREEXE 0x002f8648
void HttpRequest::setMethod(Http::Method method)
{
    method_ = method;
}

// ADDRESS: FIRMWAREEXE 0x002f867c
Url HttpRequest::url() const
{
    return url_;
}

// ADDRESS: FIRMWAREEXE 0x002f8660
void HttpRequest::setUrl(const Url &url)
{
    url_ = url;
}

// ADDRESS: FIRMWAREEXE 0x002f6410
bool HttpRequest::hasCheckCrc64() const
{
    return hasCheckCrc64_;
}

// ADDRESS: FIRMWAREEXE 0x00315abc
void HttpRequest::setCheckCrc64(bool enable)
{
    hasCheckCrc64_ = enable;
}

// ADDRESS: FIRMWAREEXE 0x00315ad8
uint64_t HttpRequest::Crc64Result() const
{
    return crc64Result_;
}

// ADDRESS: FIRMWAREEXE 0x002f6428
void HttpRequest::setCrc64Result(uint64_t crc)
{
    crc64Result_ = crc;
}

// ADDRESS: FIRMWAREEXE 0x00315af4
int64_t HttpRequest::TransferedBytes() const
{
    return transferedBytes_;
}

// ADDRESS: FIRMWAREEXE 0x002f6448
void HttpRequest::setTransferedBytes(int64_t value)
{
    transferedBytes_ = value;
}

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

// ADDRESS: FIRMWAREEXE 0x002f8a58
const HttpRequest &HttpResponse::request() const
{
    return *request_;
}

// ADDRESS: FIRMWAREEXE 0x002f8a74
void HttpResponse::setStatusCode(int code)
{
    statusCode_ = code;
}

// ADDRESS: FIRMWAREEXE 0x002f8a8c
int HttpResponse::statusCode() const
{
    return statusCode_;
}

// ADDRESS: FIRMWAREEXE 0x002f8aa4
void HttpResponse::setStatusMsg(std::string &msg)
{
    statusMsg_ = msg;
}

// ADDRESS: FIRMWAREEXE 0x002f8ac0
void HttpResponse::setStatusMsg(const char *msg)
{
    statusMsg_ = msg;
}

// ADDRESS: FIRMWAREEXE 0x002f8adc
std::string HttpResponse::statusMsg() const
{
    return statusMsg_;
}

} // namespace OSS
} // namespace AlibabaCloud
