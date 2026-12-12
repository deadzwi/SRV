#include <winsock2.h>
#include <iostream>
#include <string>

constexpr bool tcp = LAB_TCP;
constexpr bool server = LAB_SERVER;
constexpr int port = tcp ? 54000 : 54001;
constexpr int limit = 1000;

bool sendLine(SOCKET sock, std::string text) {
    text += '\n';
    int sent = 0;
    while (sent < int(text.size())) {
        int n = send(sock, text.data() + sent, int(text.size()) - sent, 0);
        if (n <= 0) return false;
        sent += n;
    }
    return true;
}

bool receiveLine(SOCKET sock, std::string& text) {
    text.clear();
    char c;
    while (recv(sock, &c, 1, 0) == 1) {
        if (c == '\n') return true;
        if (text.size() == limit) return false;
        text += c;
    }
    return false;
}

bool runServer(SOCKET sock, sockaddr_in address) {
    if (bind(sock, (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR) return false;
    if (tcp && listen(sock, 1) == SOCKET_ERROR) return false;

    const char* protocol = tcp ? "TCP" : "UDP";
    std::cout << protocol << " сервер слушает 127.0.0.1:" << port << std::endl;
    SOCKET client = sock;
    if (tcp) {
        client = accept(sock, nullptr, nullptr);
        if (client == INVALID_SOCKET) return false;
    }

    std::string text;
    bool ok = false;
    while (true) {
        if (tcp) {
            if (!receiveLine(client, text)) break;
        } else {
            char buffer[limit];
            int n = recvfrom(sock, buffer, limit, 0, nullptr, nullptr);
            if (n == SOCKET_ERROR) break;
            text.assign(buffer, n);
        }
        std::cout << protocol << " сервер получил: " << text << std::endl;
        if (tcp && !sendLine(client, text)) break;
        if (text == "/exit") {
            std::cout << protocol << " сервер завершён по /exit.\n";
            ok = true;
            break;
        }
    }
    if (tcp) closesocket(client);
    return ok;
}

bool runClient(SOCKET sock, sockaddr_in address) {
    if (tcp) {
        if (connect(sock, (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR) return false;
        std::cout << "TCP клиент подключён к 127.0.0.1:" << port << std::endl;
    } else {
        std::cout << "UDP клиент отправляет на 127.0.0.1:" << port << std::endl;
    }

    std::string text;
    while (std::getline(std::cin, text)) {
        if (text.empty() || text.size() > limit) {
            std::cout << "Введите сообщение размером от 1 до 1000 байт.\n";
            continue;
        }
        if (tcp) {
            std::string reply;
            if (!sendLine(sock, text) || !receiveLine(sock, reply)) return false;
            std::cout << "TCP клиент получил эхо: " << reply << '\n';
        } else {
            int n = sendto(sock, text.data(), int(text.size()), 0,
                           (sockaddr*)&address, sizeof(address));
            if (n == SOCKET_ERROR) return false;
            std::cout << "UDP клиент отправил: " << text << '\n';
        }
        if (text == "/exit") break;
    }
    return true;
}

int main() {
    WSADATA data;
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0) {
        std::cerr << "Не удалось запустить Winsock.\n";
        return 1;
    }

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    SOCKET sock = socket(AF_INET, tcp ? SOCK_STREAM : SOCK_DGRAM, 0);
    bool ok = false;
    if (sock != INVALID_SOCKET) {
        ok = server ? runServer(sock, address) : runClient(sock, address);
        closesocket(sock);
    }
    if (!ok) std::cerr << "Не удалось выполнить обмен. Проверьте запуск сервера и клиента.\n";
    WSACleanup();
    return ok ? 0 : 1;
}
