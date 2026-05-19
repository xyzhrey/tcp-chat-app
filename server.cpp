#include <iostream>
#include <unistd.h>
#include <arpa/inet.h>
#include <vector>
#include <thread>
#include <algorithm>

using namespace std;

// Vector to store connected clients
vector<int> clients;

// Function to broadcast messages
void broadcastMessage(string message, int senderSocket) {

    for(int client : clients) {

        // Don't send back to sender
        if(client != senderSocket) {

            send(client,
                 message.c_str(),
                 message.length() + 1,
                 0);
        }
    }
}

// Function to handle each client
void handleClient(int clientSocket) {

    while(true) {

        char buffer[1024] = {0};

        int bytesReceived = recv(
            clientSocket,
            buffer,
            sizeof(buffer),
            0
        );

        // Client disconnected
        if(bytesReceived <= 0) {

            cout << "Client disconnected.\n";

            close(clientSocket);

            // Remove client from vector
            clients.erase(
                remove(clients.begin(),
                       clients.end(),
                       clientSocket),
                clients.end()
            );

            break;
        }

        cout << "Client says: " << buffer << endl;

        // Broadcast to other clients
        broadcastMessage(buffer, clientSocket);
    }
}

int main() {

    // Create socket
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if(serverSocket == -1) {

        cout << "Socket creation failed\n";
        return 1;
    }

    // Server address structure
    sockaddr_in serverAddress;

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    int bindResult = ::bind(
        serverSocket,
        (struct sockaddr*)&serverAddress,
        sizeof(serverAddress)
    );

    if(bindResult < 0) {

        cout << "Bind failed\n";
        return 1;
    }

    // Listen for clients
    listen(serverSocket, 5);

    cout << "Server listening on port 8080...\n";

    // Accept clients continuously
    while(true) {

        int clientSocket = accept(serverSocket, NULL, NULL);

        if(clientSocket < 0) {

            cout << "Client connection failed\n";
            continue;
        }

        cout << "Client connected!\n";

        // Store client socket
        clients.push_back(clientSocket);

        // Create thread for client
        thread clientThread(handleClient, clientSocket);

        // Run independently
        clientThread.detach();
    }

    close(serverSocket);

    return 0;
}
