#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/time.h>
#include <errno.h>

typedef struct {
    const char *username;
    const char *password;
} Credential;

// ADD YOUR CREDENTIALS HERE
Credential credentials[] = {
    {"YOUR_USERNAME", "YOUR_PASSWORD"},
    // {"user2", "pass2"},
};

#define LOGIN_IP "172.16.16.16"
#define LOGIN_PORT 8090
#define CHECK_IP "8.8.8.8"
#define CHECK_PORT 53

int is_online() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) return 0;
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(CHECK_PORT);
    inet_pton(AF_INET, CHECK_IP, &serv_addr.sin_addr);
    struct timeval tv;
    tv.tv_sec = 1; tv.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&tv, sizeof tv);
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&tv, sizeof tv);
    int result = connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    close(sock);
    return result == 0;
}

int attempt_login(const char *user, const char *pass) {
    printf("[*] Attempting login for: %s\n", user);
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) return 0;
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(LOGIN_PORT);
    inet_pton(AF_INET, LOGIN_IP, &serv_addr.sin_addr);
    struct timeval tv;
    tv.tv_sec = 3; tv.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&tv, sizeof tv);
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&tv, sizeof tv);
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("[!] Could not connect to gateway %s\n", LOGIN_IP);
        close(sock);
        return 0;
    }
    char body[512];
    int body_len = snprintf(body, sizeof(body), "mode=191&username=%s&password=%s&a=1770281847784&producttype=0", user, pass);
    char request[2048];
    int req_len = snprintf(request, sizeof(request),
        "POST /login.xml HTTP/1.1\r\n"
        "Host: %s:%d\r\n"
        "User-Agent: Mozilla/5.0 (X11; Linux x86_64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/143.0.0.0 Safari/537.36\r\n"
        "Accept: */*\r\n"
        "Accept-Language: en-GB,en;q=0.5\r\n"
        "Cache-Control: no-cache\r\n"
        "Connection: close\r\n"
        "Content-Type: application/x-www-form-urlencoded\r\n"
        "Origin: http://%s:%d\r\n"
        "Pragma: no-cache\r\n"
        "Referer: http://%s:%d/httpclient.html\r\n"
        "Content-Length: %d\r\n"
        "\r\n"
        "%s", LOGIN_IP, LOGIN_PORT, LOGIN_IP, LOGIN_PORT, LOGIN_IP, LOGIN_PORT, body_len, body);
    send(sock, request, req_len, 0);
    char response[4096];
    int bytes = recv(sock, response, sizeof(response) - 1, 0);
    close(sock);
    if (bytes > 0) {
        response[bytes] = '\0';
        if (strstr(response, "LIVE") || strstr(response, "You are signed in")) {
            printf("[+] Success: %s is now signed in.\n", user);
            return 1;
        } else {
            char *msg = strstr(response, "<message><![CDATA[");
            if (msg) {
                msg += 18;
                char *end = strstr(msg, "]]></message>");
                if (end) *end = '\0';
                printf("[-] Failed: %s\n", msg);
            } else {
                printf("[-] Failed: Unknown response from server.\n");
            }
        }
    } else {
        printf("[!] No response from server.\n");
    }
    return 0;
}

int main() {
    printf("[v] Checking internet connectivity...\n");
    if (is_online()) {
        printf("[+] Already online. Exiting.\n");
        return 0;
    }
    int num_creds = sizeof(credentials) / sizeof(credentials[0]);
    for (int i = 0; i < num_creds; i++) {
        if (attempt_login(credentials[i].username, credentials[i].password)) {
            printf("[v] Verifying connectivity...\n");
            usleep(500000);
            if (is_online()) {
                printf("[+] Internet access verified. Success!\n");
                return 0;
            } else {
                printf("[!] Signed in but no internet access yet. Trying next credential...\n");
            }
        }
    }
    printf("[!] Could not establish internet connection with provided credentials.\n");
    return 1;
}
