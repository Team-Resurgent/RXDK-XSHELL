// The FTP protocol and its sockets. Adapted from NexgenRedux's engine/net/ftp.cpp.
// Passive mode only; only machines on the same network are answered.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ftp_server.h"

namespace {

const DWORD kIdle = 300000;       // milliseconds without a word
const DWORD kWaitForData = 20000;
const DWORD kRefuse = 2000;       // after a wrong password
const DWORD kPiece = 16384;
const int kPiecesAtOnce = 24;     // in an update, so that a frame is never long
// Fixed, so that they can be let through a firewall or forwarded.
const WORD kFirstPassivePort = 50000;
const WORD kPassivePorts = 16;

void Close(SOCKET& s)
{
    if (s != INVALID_SOCKET)
        closesocket(s);
    s = INVALID_SOCKET;
}

bool Prepare(SOCKET s)
{
    // The network card holds few packets: offering the other end more room than that
    // makes it send bursts that are partly lost, each costing over a second to send
    // again. Sending has no such limit.
    const int receive = 0x1800, sending = 0x8000;
    u_long on = 1;
    setsockopt(s, SOL_SOCKET, SO_RCVBUF, reinterpret_cast<const char*>(&receive), sizeof(receive));
    setsockopt(s, SOL_SOCKET, SO_SNDBUF, reinterpret_cast<const char*>(&sending), sizeof(sending));
    return ioctlsocket(s, FIONBIO, &on) == 0;
}

SOCKET Listen(WORD port)
{
    SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s == INVALID_SOCKET)
        return s;
    sockaddr_in address = {};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);
    // A port whose last connection is still closing down can be listened on again.
    const BOOL reuse = TRUE;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&reuse), sizeof(reuse));
    if (!Prepare(s) || bind(s, reinterpret_cast<sockaddr*>(&address), sizeof(address)) != 0 ||
        listen(s, 4) != 0)
        Close(s);
    return s;
}

SOCKET Accept(SOCKET listener, DWORD& from)
{
    sockaddr_in address = {};
    int length = sizeof(address);
    SOCKET s = accept(listener, reinterpret_cast<sockaddr*>(&address), &length);
    if (s != INVALID_SOCKET && !Prepare(s))
        Close(s);
    from = ntohl(address.sin_addr.s_addr);
    return s;
}

// How much was taken, which may be none. Closes the socket if the other end has gone.
DWORD Send(SOCKET& s, const char* data, DWORD size)
{
    if (s == INVALID_SOCKET || !size)
        return 0;
    const int sent = send(s, data, static_cast<int>(size), 0);
    if (sent >= 0)
        return static_cast<DWORD>(sent);
    if (WSAGetLastError() != WSAEWOULDBLOCK)
        Close(s);
    return 0;
}

DWORD Receive(SOCKET& s, char* data, DWORD size)
{
    if (s == INVALID_SOCKET)
        return 0;
    const int got = recv(s, data, static_cast<int>(size), 0);
    if (got > 0)
        return static_cast<DWORD>(got);
    if (got == 0 || WSAGetLastError() != WSAEWOULDBLOCK)
        Close(s);
    return 0;
}

bool Local(DWORD ip)
{
    const DWORD a = ip >> 24, b = ip >> 16 & 255;
    return a == 127 || a == 10 || (a == 172 && b >= 16 && b < 32) || (a == 192 && b == 168) ||
           (a == 169 && b == 254);
}

std::string Upper(std::string text)
{
    for (char& c : text)
        c = c >= 'a' && c <= 'z' ? static_cast<char>(c - 32) : c;
    return text;
}

// In the same time whatever the answer.
bool Same(const std::string& a, const std::string& b)
{
    size_t different = a.size() ^ b.size();
    for (size_t i = 0; i < a.size(); ++i)
        different |= static_cast<size_t>(a[i] ^ b[i % (b.empty() ? 1 : b.size())]);
    return different == 0;
}

// "a/../b" and the like from somewhere, made plain. False for what may not be in one.
bool Resolve(const std::string& from, const std::string& path, std::string& out)
{
    std::vector<std::string> parts;
    const std::string whole = !path.empty() && path[0] == '/' ? path : from + "/" + path;
    if (whole.size() > 250)
        return false;
    size_t at = 0;
    while (at < whole.size()) {
        const size_t end = whole.find('/', at);
        const std::string part =
            whole.substr(at, end == std::string::npos ? std::string::npos : end - at);
        at = end == std::string::npos ? whole.size() : end + 1;
        if (part.empty() || part == ".")
            continue;
        if (part == "..") {
            if (!parts.empty())
                parts.pop_back();
            continue;
        }
        for (const char c : part) {
            if (static_cast<unsigned char>(c) < 32 || strchr("\\:*?\"<>|", c))
                return false;
        }
        parts.push_back(part);
    }
    out = "/";
    for (size_t i = 0; i < parts.size(); ++i) {
        if (i)
            out += "/";
        out += parts[i];
    }
    return true;
}

// "Mar  4  2005" or, within the last half year, "Mar  4 12:00", as ls shows them.
void ListDate(const FILETIME& written, char (&text)[16])
{
    static const char* const kMonths[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                          "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    SYSTEMTIME time;
    FILETIME now;
    GetSystemTimeAsFileTime(&now);
    if ((!written.dwLowDateTime && !written.dwHighDateTime) ||
        !FileTimeToSystemTime(&written, &time)) {
        strcpy(text, "Jan  1  2002");
        return;
    }
    const LONGLONG age = (static_cast<LONGLONG>(now.dwHighDateTime) << 32 | now.dwLowDateTime) -
                         (static_cast<LONGLONG>(written.dwHighDateTime) << 32 |
                          written.dwLowDateTime);
    const bool recent = age >= 0 && age < 180 * 864000000000ll;
    if (recent) {
        _snprintf(text, sizeof(text), "%s %2u %02u:%02u", kMonths[time.wMonth - 1], time.wDay,
                  time.wHour, time.wMinute);
    } else {
        _snprintf(text, sizeof(text), "%s %2u  %u", kMonths[time.wMonth - 1], time.wDay,
                  time.wYear);
    }
    text[sizeof(text) - 1] = 0;
}

}  // namespace

bool FtpServer::Start(FtpFiles* files, const char* user, const char* password, WORD port)
{
    Stop();
    m_listener = Listen(port);
    if (m_listener == INVALID_SOCKET)
        return false;
    m_files = files;
    m_user = user;
    m_password = password;
    m_refuseUntil = 0;
    return true;
}

void FtpServer::Stop()
{
    for (Client& client : m_clients)
        Drop(client);
    Close(m_listener);
}

bool FtpServer::Busy() const
{
    for (const Client& client : m_clients) {
        if (client.doing != kNothing && client.data != INVALID_SOCKET)
            return true;
    }
    return false;
}

void FtpServer::Drop(Client& c)
{
    if (c.file)
        m_files->Close(c.file);
    c.file = nullptr;
    Close(c.control);
    Close(c.waiting);
    Close(c.data);
    c.in.clear();
    c.out.clear();
    c.pending.clear();
    c.user.clear();
    c.renaming.clear();
    c.folder = "/";
    c.entered = c.closing = false;
    c.tries = 0;
    c.restart = 0;
    c.doing = kNothing;
}

void FtpServer::Say(Client& c, const char* text)
{
    c.out += text;
    c.out += "\r\n";
}

bool FtpServer::Passive(Client& c, bool extended)
{
    Close(c.data);
    Close(c.waiting);
    WORD port = 0;
    // A port just used may still be winding down, so go round them.
    for (WORD i = 0; i < kPassivePorts && c.waiting == INVALID_SOCKET; ++i) {
        port = static_cast<WORD>(kFirstPassivePort + m_passivePort++ % kPassivePorts);
        c.waiting = Listen(port);
    }
    if (c.waiting == INVALID_SOCKET)
        return false;
    char text[96];
    const DWORD ip = m_address;
    if (extended) {
        _snprintf(text, sizeof(text), "229 Ready (|||%u|)", port);
    } else {
        _snprintf(text, sizeof(text), "227 Ready (%u,%u,%u,%u,%u,%u)",
                  static_cast<unsigned>(ip >> 24), static_cast<unsigned>(ip >> 16 & 255),
                  static_cast<unsigned>(ip >> 8 & 255), static_cast<unsigned>(ip & 255), port >> 8,
                  port & 255);
    }
    text[sizeof(text) - 1] = 0;
    Say(c, text);
    return true;
}

void FtpServer::Command(Client& c, const std::string& line)
{
    const size_t space = line.find(' ');
    const std::string word = Upper(line.substr(0, space));
    const std::string rest = space == std::string::npos ? std::string() : line.substr(space + 1);
    if (word == "USER") {
        c.user = rest;
        c.entered = false;
        Say(c, "331 And the password?");
        return;
    }
    if (word == "PASS") {
        // Wrong answers slow everyone down, so that guessing is no use.
        if (m_refuseUntil && static_cast<int>(m_now - m_refuseUntil) < 0) {
            Say(c, "421 Too soon after a wrong password");
            c.closing = true;
        } else if (Same(c.user, m_user) && Same(rest, m_password)) {
            c.entered = true;
            Say(c, "230 Come in");
        } else {
            ++c.tries;
            m_refuseUntil = m_now + kRefuse;
            Say(c, c.tries >= 3 ? "421 No" : "530 No");
            c.closing = c.tries >= 3;
        }
        return;
    }
    if (word == "QUIT") {
        Say(c, "221 Goodbye");
        c.closing = true;
        return;
    }
    if (word == "SYST") {
        Say(c, "215 UNIX Type: L8");
        return;
    }
    if (word == "FEAT") {
        Say(c, "211-What there is\r\n SIZE\r\n MDTM\r\n REST STREAM\r\n EPSV\r\n UTF8\r\n211 End");
        return;
    }
    if (word == "NOOP" || word == "OPTS") {
        Say(c, "200 Yes");
        return;
    }
    if (!c.entered) {
        Say(c, "530 Say who you are first");
        return;
    }
    const bool listing = word == "LIST" || word == "NLST";
    std::string path;
    // Some programs ask for the listing with options.
    if (!Resolve(c.folder, listing && !rest.empty() && rest[0] == '-' ? std::string() : rest,
                 path)) {
        Say(c, "553 Not a path");
        return;
    }
    const bool changes = word == "STOR" || word == "DELE" || word == "MKD" || word == "RMD" ||
                         word == "RNFR" || word == "RNTO" || word == "XMKD" || word == "XRMD";
    // The drives themselves are not for changing.
    if (changes && path.find('/', 1) == std::string::npos) {
        Say(c, "550 Not there");
        return;
    }
    FtpEntry entry;
    char text[320];
    if (word == "PWD" || word == "XPWD") {
        Say(c, ("257 \"" + c.folder + "\"").c_str());
    } else if (word == "CWD" || word == "XCWD" || word == "CDUP" || word == "XCUP") {
        if (word == "CDUP" || word == "XCUP")
            Resolve(c.folder, "..", path);
        const bool ok = path == "/" || (m_files->Find(path, entry) && entry.folder);
        if (ok)
            c.folder = path;
        Say(c, ok ? "250 Yes" : "550 There is no such folder");
    } else if (word == "TYPE" || word == "MODE" || word == "STRU" || word == "ALLO") {
        Say(c, "200 Yes");
    } else if (word == "PASV" || word == "EPSV") {
        if (!Passive(c, word == "EPSV"))
            Say(c, "425 It couldn't");
    } else if (word == "REST") {
        c.restart = strtoull(rest.c_str(), nullptr, 10);
        Say(c, "350 From there");
    } else if (word == "SIZE") {
        if (m_files->Find(path, entry) && !entry.folder) {
            _snprintf(text, sizeof(text), "213 %I64u", entry.size);
            text[sizeof(text) - 1] = 0;
            Say(c, text);
        } else {
            Say(c, "550 There is no such file");
        }
    } else if (word == "MDTM") {
        SYSTEMTIME time;
        if (m_files->Find(path, entry) && !entry.folder &&
            FileTimeToSystemTime(&entry.written, &time)) {
            _snprintf(text, sizeof(text), "213 %04u%02u%02u%02u%02u%02u", time.wYear, time.wMonth,
                      time.wDay, time.wHour, time.wMinute, time.wSecond);
            text[sizeof(text) - 1] = 0;
            Say(c, text);
        } else {
            Say(c, "550 There is no such file");
        }
    } else if (listing) {
        std::vector<FtpEntry> entries;
        if (c.doing != kNothing || !m_files->List(path, entries)) {
            Say(c, "550 It can't be listed");
            return;
        }
        c.pending.clear();
        for (const FtpEntry& e : entries) {
            if (word == "NLST") {
                c.pending += e.name + "\r\n";
                continue;
            }
            char date[16];
            ListDate(e.written, date);
            _snprintf(text, sizeof(text), "%srwxr-xr-x 1 xbox xbox %I64u %s ",
                      e.folder ? "d" : "-", e.size, date);
            text[sizeof(text) - 1] = 0;
            c.pending += text;
            c.pending += e.name + "\r\n";
        }
        c.doing = kListing;
        c.asked = m_now;
        Say(c, "150 Here it comes");
    } else if (word == "RETR" || word == "STOR") {
        const bool write = word == "STOR";
        if (c.doing != kNothing) {
            Say(c, "450 One at a time");
            return;
        }
        c.file = m_files->Open(path, write);
        if (c.file && c.restart && (write || !m_files->Seek(c.file, c.restart))) {
            m_files->Close(c.file);
            c.file = nullptr;
        }
        c.restart = 0;
        if (!c.file) {
            Say(c, "550 It can't be opened");
            return;
        }
        c.doing = write ? kReceiving : kSending;
        c.asked = m_now;
        c.pending.clear();
        Say(c, "150 Ready");
    } else if (word == "DELE" || word == "RMD" || word == "XRMD") {
        Say(c, m_files->Remove(path, word != "DELE") ? "250 Gone" : "550 It couldn't be");
    } else if (word == "MKD" || word == "XMKD") {
        if (m_files->MakeFolder(path))
            Say(c, ("257 \"" + path + "\"").c_str());
        else
            Say(c, "550 It couldn't be");
    } else if (word == "RNFR") {
        const bool ok = m_files->Find(path, entry);
        c.renaming = ok ? path : std::string();
        Say(c, ok ? "350 And to what?" : "550 There is no such thing");
    } else if (word == "RNTO") {
        Say(c, !c.renaming.empty() && m_files->Rename(c.renaming, path) ? "250 Done"
                                                                        : "550 It couldn't be");
        c.renaming.clear();
    } else {
        // Not PORT: that would have it call on machines that someone else names.
        Say(c, "502 It can't do that");
    }
}

void FtpServer::Finish(Client& c, const char* text)
{
    if (c.file)
        m_files->Close(c.file);
    c.file = nullptr;
    Close(c.data);
    Close(c.waiting);
    c.pending.clear();
    c.doing = kNothing;
    Say(c, text);
}

void FtpServer::Transfer(Client& c)
{
    static char piece[kPiece];
    if (c.data == INVALID_SOCKET) {
        // Gone while receiving means the whole file has come.
        if (c.waiting == INVALID_SOCKET) {
            Finish(c, c.doing == kReceiving ? "226 All of it" : "426 They went");
            return;
        }
        DWORD from;
        c.data = Accept(c.waiting, from);
        // Only whoever asked.
        if (c.data != INVALID_SOCKET && from != c.other)
            Close(c.data);
        if (c.data == INVALID_SOCKET) {
            if (m_now - c.asked > kWaitForData)
                Finish(c, "425 Nobody came for it");
            return;
        }
        Close(c.waiting);
    }
    c.heard = m_now;
    for (int i = 0; i < kPiecesAtOnce; ++i) {
        if (c.doing == kReceiving) {
            const DWORD got = Receive(c.data, piece, sizeof(piece));
            if (got && m_files->Write(c.file, piece, got) != got) {
                Finish(c, "452 There is no room");
                return;
            }
            if (!got) {
                if (c.data == INVALID_SOCKET)
                    Finish(c, "226 All of it");
                return;
            }
            continue;
        }
        if (c.pending.empty()) {
            const DWORD got = c.doing == kListing ? 0 : m_files->Read(c.file, piece, sizeof(piece));
            if (!got) {
                Finish(c, "226 That is all");
                return;
            }
            c.pending.assign(piece, got);
        }
        const DWORD sent = Send(c.data, c.pending.data(), static_cast<DWORD>(c.pending.size()));
        c.pending.erase(0, sent);
        if (c.data == INVALID_SOCKET) {
            Finish(c, "426 They went");
            return;
        }
        if (!sent)
            return;
    }
}

void FtpServer::Update(DWORD address, DWORD now)
{
    m_address = address;
    m_now = now;
    if (!Running())
        return;
    for (int tries = 0; tries < kClients; ++tries) {
        DWORD from;
        SOCKET fresh = Accept(m_listener, from);
        if (fresh == INVALID_SOCKET)
            break;
        Client* room = nullptr;
        for (Client& client : m_clients) {
            if (client.control == INVALID_SOCKET)
                room = &client;
        }
        if (!room || !Local(from)) {
            Close(fresh);
            continue;
        }
        Drop(*room);
        room->control = fresh;
        room->other = from;
        room->heard = now;
        Say(*room, "220 XShell");
    }
    for (Client& c : m_clients) {
        if (c.control == INVALID_SOCKET)
            continue;
        char piece[512];
        const DWORD got = Receive(c.control, piece, sizeof(piece));
        if (got) {
            c.heard = now;
            c.in.append(piece, got);
        }
        size_t end;
        while (!c.closing && (end = c.in.find('\n')) != std::string::npos) {
            std::string line = c.in.substr(0, end);
            c.in.erase(0, end + 1);
            while (!line.empty() && (line[line.size() - 1] == '\r' || line[line.size() - 1] == ' '))
                line.erase(line.size() - 1);
            Command(c, line);
        }
        if (c.doing != kNothing)
            Transfer(c);
        if (!c.out.empty())
            c.out.erase(0, Send(c.control, c.out.data(), static_cast<DWORD>(c.out.size())));
        if (c.control == INVALID_SOCKET || (c.closing && c.out.empty()) || c.in.size() > 4096 ||
            c.out.size() > 65536 || now - c.heard > kIdle)
            Drop(c);
    }
}
