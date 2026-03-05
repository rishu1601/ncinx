#include <iostream>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h> 
using namespace std;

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

        char buffer[1024];
        int bytes = recv(client_fd, buffer, sizeof(buffer), 0);

        if(bytes == 0) {
            cout << "Client disconnected" << endl;
            continue;
        }

        cout << "Received: " << string(buffer, bytes) << endl;

        cout << "Client Information: " << endl;
        cout << "IP: " << inet_ntoa(address.sin_addr) << endl;
        cout << "Port: " << ntohs(address.sin_port) << endl;

        send(client_fd, buffer, bytes, 0);

        close(client_fd);
    }

    return 0;
}