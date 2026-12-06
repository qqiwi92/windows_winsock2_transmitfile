#pragma once

#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>

#include <cstddef>
#include <cstdint>

constexpr const char* DEFAULT_HOST = "127.0.0.1";
constexpr uint16_t DEFAULT_PORT = 9000;
constexpr size_t NAME_BUF_SIZE = 64;

inline size_t rloop(int& err, SOCKET s, char* buf, size_t len) {
    size_t total = 0;
    err = 0;
    while (total < len) {
        int n = recv(s, buf + total, static_cast<int>(len - total), 0);
        if (n <= 0) {
            err = (n < 0) ? WSAGetLastError() : 0;
            break;
        }
        total += static_cast<size_t>(n);
    }
    return total;
}

inline size_t wloop(int& err, SOCKET s, const char* buf, size_t len) {
    size_t total = 0;
    err = 0;
    while (total < len) {
        int n = send(s, buf + total, static_cast<int>(len - total), 0);
        if (n <= 0) {
            err = (n < 0) ? WSAGetLastError() : 0;
            break;
        }
        total += static_cast<size_t>(n);
    }
    return total;
}

inline sockaddr_in make_addr(const char* ip, uint16_t port) {
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, ip, &addr.sin_addr);
    return addr;
}
