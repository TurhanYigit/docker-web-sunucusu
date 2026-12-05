#include <cstdio>
#include <iostream>
#include <cstring>
#include <string>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>

int main() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        std::perror("socket hatasi");
        return 1;
    }

    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        std::perror("setsockopt hatasi");
        close(server_fd);
        return 1;
    }

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);

    if (bind(server_fd, reinterpret_cast<sockaddr*>(&address), sizeof(address)) < 0) {
        std::perror("bind hatasi");
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, 16) < 0) {
        std::perror("listen hatasi");
        close(server_fd);
        return 1;
    }

    std::cout << "Sunucu http://0.0.0.0:8080 adresinde baslatildi..." << std::endl;

    const std::string html_body =
        "<!DOCTYPE html>"
        "<html lang=\"tr\">"
        "<head><meta charset=\"UTF-8\"><title>Docker Sunucu</title></head>"
        "<body>"
        "<h1>Merhaba! Docker Konteyneri Basariyla Calisiyor.</h1>"
        "<p>Bu sayfa izole bir Linux konteyneri icindeki C++ sunucusundan gonderildi.</p>"
        "</body>"
        "</html>";

    const std::string http_response =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html; charset=UTF-8\r\n"
        "Content-Length: " + std::to_string(html_body.size()) + "\r\n"
        "Connection: close\r\n"
        "\r\n" +
        html_body;

    while (true) {
        sockaddr_in client_addr{};
        socklen_t client_len = sizeof(client_addr);
        int client_socket = accept(server_fd, reinterpret_cast<sockaddr*>(&client_addr), &client_len);
        if (client_socket < 0) {
            std::perror("accept hatasi");
            continue;
        }

        char buffer[2048] = {0};
        ssize_t bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
        if (bytes_read > 0) {
            std::cout << "Yeni istek alindi (" << bytes_read << " byte)." << std::endl;
        }

        size_t total_sent = 0;
        while (total_sent < http_response.size()) {
            ssize_t sent = send(
                client_socket,
                http_response.data() + total_sent,
                http_response.size() - total_sent,
                0
            );
            if (sent <= 0) {
                std::perror("send hatasi");
                break;
            }
            total_sent += static_cast<size_t>(sent);
        }

        close(client_socket);
    }

    close(server_fd);
    return 0;
}