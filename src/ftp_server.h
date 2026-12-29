// A small FTP server, driven from the main loop: nothing here waits. Adapted from
// NexgenRedux's (engine/net/ftp.cpp), which is Team Resurgent's own.
#pragma once
#include <string>
#include <vector>

#include <xtl.h>
#include <winsockx.h>

struct FtpEntry {
    std::string name;
    ULONGLONG size = 0;
    bool folder = false;
    FILETIME written = {};  // UTC; zero for a drive
};

// What it serves. Paths are like "/E/Games/thing.xbe", without "." or "..", and "/"
// lists what there is.
class FtpFiles {
public:
    virtual bool List(const std::string& path, std::vector<FtpEntry>& out) = 0;
    virtual bool Find(const std::string& path, FtpEntry& out) = 0;
    // Null if it can't.
    virtual void* Open(const std::string& path, bool write) = 0;
    virtual bool Seek(void* file, ULONGLONG at) = 0;
    // How much of it; less at the end, or if it can't.
    virtual DWORD Read(void* file, void* data, DWORD size) = 0;
    virtual DWORD Write(void* file, const void* data, DWORD size) = 0;
    virtual void Close(void* file) = 0;
    virtual bool Remove(const std::string& path, bool folder) = 0;
    virtual bool MakeFolder(const std::string& path) = 0;
    virtual bool Rename(const std::string& from, const std::string& to) = 0;
};

// Plain sockets must be running before Start: see network.cpp.
class FtpServer {
public:
    bool Start(FtpFiles* files, const char* user, const char* password, WORD port);
    void Stop();
    bool Running() const { return m_listener != INVALID_SOCKET; }
    // A transfer is under way, so it is worth coming back soon.
    bool Busy() const;
    // `address` is this console's, the highest byte first; `now` is in milliseconds.
    void Update(DWORD address, DWORD now);

private:
    enum Doing { kNothing, kListing, kSending, kReceiving };

    struct Client {
        SOCKET control = INVALID_SOCKET, waiting = INVALID_SOCKET, data = INVALID_SOCKET;
        DWORD other = 0;  // its address
        std::string in, out, user, folder = "/", renaming, pending;
        bool entered = false, closing = false;
        DWORD tries = 0;
        Doing doing = kNothing;
        void* file = nullptr;
        ULONGLONG restart = 0;
        DWORD heard = 0, asked = 0;
    };

    static const int kClients = 4;

    void Say(Client& client, const char* text);
    void Command(Client& client, const std::string& line);
    bool Passive(Client& client, bool extended);
    void Transfer(Client& client);
    void Finish(Client& client, const char* text);
    void Drop(Client& client);

    FtpFiles* m_files = nullptr;
    std::string m_user, m_password;
    SOCKET m_listener = INVALID_SOCKET;
    Client m_clients[kClients];
    DWORD m_address = 0, m_now = 0, m_refuseUntil = 0;
    WORD m_passivePort = 0;
};
