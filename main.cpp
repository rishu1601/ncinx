#include <iostream>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h> 
using namespace std;

int client_count = 0;

bool receive_client_message(int client_fd, char* buffer, int bytes) {
    if (bytes == 0) {
        cout << "Client disconnected" << endl;
        return false;
    }
    cout << "Received: " << string(buffer, bytes) << endl;
    return true;
}

void handle_client(int client_fd, const sockaddr_in& address) {
    cout << "Client Information:\n";
    cout << "IP: " << inet_ntoa(address.sin_addr) << endl;
    cout << "Port: " << ntohs(address.sin_port) << endl;

    char buffer[1024];

    while (true) {
        int bytes = recv(client_fd, buffer, sizeof(buffer), 0);
        bool isClientConnected = receive_client_message(client_fd, buffer, bytes);
        if (!isClientConnected) {
            break;
        }
        send(client_fd, buffer, bytes, 0);
    }
}

int main() {

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);  // ipv4, stream tcp, 0 -> tcp protocol

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; // listen to all ip addresses
    address.sin_port = htons(8080);

    bind(server_fd, (sockaddr*)&address, sizeof(address));

    listen(server_fd, 128);

    cout << "Server listening on port 8080\n";

    while(true) {
        int client_fd = accept(server_fd, NULL, NULL);
        client_count++;
        cout << "Client #" << client_count << " connected" << endl;
        handle_client(client_fd, address);
        close(client_fd);
    }

    return 0;
}