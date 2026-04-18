#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <iostream>

int main() {
    int s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_port = htons(9999);
    a.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&a, sizeof(a));
    listen(s, 1);

    int c = accept(s, nullptr, nullptr);

    char b[1024];

    while (true) {
        int n = recv(c, b, 1024, 0);
        if (n <= 0) break;

        b[n] = 0;
        std::cout << b << "\n";
    }

    close(s);
}