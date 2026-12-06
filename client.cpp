#include "common.hpp"

#include <mswsock.h>

#include <cassert>
#include <cstring>

int main(int argc, char** argv) {
    assert(argc == 3);

    WSADATA wsa{};
    int err = WSAStartup(MAKEWORD(2, 2), &wsa);
    assert(err == 0);

    SOCKET cl = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    assert(cl != INVALID_SOCKET);

    sockaddr_in addr = make_addr(DEFAULT_HOST, DEFAULT_PORT);
    err = connect(cl, reinterpret_cast<sockaddr*>(&addr), sizeof(addr));
    assert(err == 0);

    char name[NAME_BUF_SIZE]{};
    std::strncpy(name, argv[1], NAME_BUF_SIZE - 1);

    HANDLE in = CreateFileA(
        argv[2],
        GENERIC_READ,
        FILE_SHARE_READ,
        nullptr,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN,
        nullptr
    );
    assert(in != INVALID_HANDLE_VALUE);

    size_t sent = wloop(err, cl, name, NAME_BUF_SIZE - 1);
    assert(sent == NAME_BUF_SIZE - 1);

    BOOL ok = TransmitFile(cl, in, 0, 0, nullptr, nullptr, 0);
    assert(ok == TRUE);

    CloseHandle(in);
    closesocket(cl);
    WSACleanup();
    return 0;
}
