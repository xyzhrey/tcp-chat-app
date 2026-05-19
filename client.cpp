#include <iostream>
#include <unistd.h>
#include <arpa/inet.h>
#include <thread>

using namespace std;

// Function to receive messages
void receiveMessages(int socket) {

    while(true) {

        char buffer[1024] = {0};

        int bytesReceived = recv(
            socket,
            buffer,
            sizeof(buffer),
            0
        );

        if(bytesReceived <= 0) {

            cout << "\nDisconnected from server.\n";
            break;
        }

        cout << "\nMessage: " << buffer << endl;
    }
}

int main() {

    // Create socket
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if(clientSocket == -1) {

        cout << "Socket creation failed\n";
        return 1;
    }

    // Server address structure
    sockaddr_in serverAddress;

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);

    inet_pton(
        AF_INET,
        "127.0.0.1",
        &serverAddress.sin_addr
    );

    // Connect to server
    if(connect(clientSocket,
               (struct sockaddr*)&serverAddress,
               sizeof(serverAddress)) < 0) {

        cout << "Connection failed\n";
        return 1;
    }

    cout << "Connected to server!\n";

    // Thread for receiving messages
    thread receiveThread(
        receiveMessages,
        clientSocket
    );

    // Sending loop
    while(true) {

        string message;

        getline(cin, message);

        send(clientSocket,
             message.c_str(),
             message.length() + 1,
             0);
    }

    receiveThread.join();

    close(clientSocket);

    return 0;
}
