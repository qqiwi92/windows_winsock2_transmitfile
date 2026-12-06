#include "common.hpp"

#include <cassert>
#include <cstdio>

int main() {
    WSADATA wsa{};
    int err = WSAStartup(MAKEWORD(2, 2), &wsa);
    assert(err == 0);

    SOCKET srv = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    assert(srv != INVALID_SOCKET);

    sockaddr_in addr = make_addr(DEFAULT_HOST, DEFAULT_PORT);
    err = bind(srv, reinterpret_cast<sockaddr*>(&addr), sizeof(addr));
    assert(err == 0);

    err = listen(srv, SOMAXCONN);
    assert(err == 0);

    while (true) {
        SOCKET cl = accept(srv, nullptr, nullptr);
        assert(cl != INVALID_SOCKET);

        char name[NAME_BUF_SIZE]{};
        size_t got = rloop(err, cl, name, NAME_BUF_SIZE - 1);
        assert(got == NAME_BUF_SIZE - 1);

        HANDLE out = CreateFileA(
            name,
            GENERIC_WRITE,
            0,
            nullptr,
            CREATE_ALWAYS,
            FILE_ATTRIBUTE_NORMAL,
            nullptr
        );
        assert(out != INVALID_HANDLE_VALUE);

        char buf[65536];
        while (true) {
            int n = recv(cl, buf, sizeof(buf), 0);
            assert(n >= 0);
            if (n == 0) {
                break;
            }
            DWORD written = 0;
            BOOL ok = WriteFile(out, buf, static_cast<DWORD>(n), &written, nullptr);
            assert(ok && written == static_cast<DWORD>(n));
        }

        CloseHandle(out);
        closesocket(cl);
    }

    closesocket(srv);
    WSACleanup();
    return 0;
}
