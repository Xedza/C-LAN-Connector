#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <iostream>

int main() {
    int s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_port = htons(9999);
    inet_pton(AF_INET, "192.168.1.10", &a.sin_addr);

    connect(s, (sockaddr*)&a, sizeof(a));

    std::string m;

    while (true) {
        std::getline(std::cin, m);
        send(s, m.c_str(), m.size(), 0);
    }

    close(s);
}