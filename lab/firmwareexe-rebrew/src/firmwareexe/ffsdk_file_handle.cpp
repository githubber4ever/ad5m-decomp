namespace ffsdk {

class FileHandle {
public:
    int m_handle;
    bool m_autoClose;

    FileHandle(int handle, bool autoClose);
    int handle() const;
    bool autoClose() const;
    void setAutoClose(bool autoClose);
};

// ADDRESS: FIRMWAREEXE 0x002a2cec
FileHandle::FileHandle(int handle, bool autoClose)
    : m_handle(handle), m_autoClose(autoClose)
{
}

// ADDRESS: FIRMWAREEXE 0x002a2d38
int FileHandle::handle() const
{
    return m_handle;
}

// ADDRESS: FIRMWAREEXE 0x002a2d50
bool FileHandle::autoClose() const
{
    return m_autoClose;
}

// ADDRESS: FIRMWAREEXE 0x002a2d68
void FileHandle::setAutoClose(bool autoClose)
{
    m_autoClose = autoClose;
}

} // namespace ffsdk
