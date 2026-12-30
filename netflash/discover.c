// Find one NetFlash server on the local Ethernet segment. Only use the
// source IP of the reply. The digest identifies the current HTTP snapshot.
#include <arpa/inet.h>
#include <poll.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

static long long millis(void) {
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    return (long long)now.tv_sec * 1000 + now.tv_nsec / 1000000;
}

int main(void) {
    static const char query[] = "PowerXP NetFlash/3?";
    static const char prefix[] = "PowerXP NetFlash/3 ";
    struct sockaddr_in dest = {
        .sin_family = AF_INET,
        .sin_port = htons(8075),
        .sin_addr.s_addr = htonl(INADDR_BROADCAST),
    };
    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    int yes = 1;
    if (fd < 0 || setsockopt(fd, SOL_SOCKET, SO_BROADCAST, &yes, sizeof(yes))) return 1;
    struct pollfd pfd = { .fd = fd, .events = POLLIN };
    char address[INET_ADDRSTRLEN] = "", digest[65] = "";
    for (int attempt = 0; attempt < 3; ++attempt) {
        if (sendto(fd, query, strlen(query), 0, (void *)&dest, sizeof(dest)) < 0) return 1;
        long long until = millis() + 800;
        for (;;) {
            int left = (int)(until - millis());
            if (left <= 0 || poll(&pfd, 1, left) <= 0) break;
            struct sockaddr_in peer;
            socklen_t len = sizeof(peer);
            char buf[128], ip[INET_ADDRSTRLEN];
            ssize_t n = recvfrom(fd, buf, sizeof(buf), 0, (void *)&peer, &len);
            if (n < 0) return 1;
            if (peer.sin_port != dest.sin_port || n != (ssize_t)strlen(prefix) + 64 ||
                memcmp(buf, prefix, strlen(prefix))) continue;
            buf[n] = 0;
            char *hash = buf + strlen(prefix);
            if (strspn(hash, "0123456789abcdef") != 64 ||
                !inet_ntop(AF_INET, &peer.sin_addr, ip, sizeof(ip))) continue;
            if (*address && (strcmp(address, ip) || strcmp(digest, hash))) {
                fprintf(stderr, "Multiple NetFlash servers or builds found. Choose by IP.\n");
                return 1;
            }
            strcpy(address, ip);
            strcpy(digest, hash);
        }
        if (*address) {
            printf("%s %s\n", address, digest);
            return 0;
        }
    }
    return 1;
}
