#include <iostream>
#include <thread>
#include <string>
#include <ctime>
#include <fstream>
#include<regex>
#include <WinSock2.h>
#include <WS2tcpip.h>
#pragma comment (lib, "ws2_32.lib")
using namespace std;

// List of slang words to censor (keep lowercase)
string slangWords[] = { "damn", "hell", "stupid", "idiot", "crap" };
int slangCount = 5;

// Replace slang words with asterisks of the same length
string censorSlang(string text) {
    for (int i = 0; i < slangCount; i++) {
        // \b matches whole words only, icase ignores uppercase/lowercase
        regex pattern("\\b" + slangWords[i] + "\\b", regex_constants::icase);
        text = regex_replace(text, pattern, string(slangWords[i].length(), '*'));
    }
    return text;
}

// Save a line to chatlog.txt
void saveToFile(string text) {
    ofstream file("chatlog.txt", ios::app);
    if (file.is_open()) {
        file << text << "\n";
        file.close();
    }
}

// Returns the current local date and time
string getTimestamp() {
    time_t now = time(nullptr);
    tm t{};
    localtime_s(&t, &now);
    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &t);
    return string(buf);
}

// Thread function: listens for incoming messages
void receiveMessages(SOCKET sock) {
    char buffer[1024];
    while (true) {
        memset(buffer, 0, sizeof(buffer));
        int bytesReceived = recv(sock, buffer, sizeof(buffer) - 1, 0);
        if (bytesReceived <= 0) {
            cout << "\n[Peer disconnected]\n";
            break;
        }
        saveToFile(buffer);
        cout << "\r" << buffer << "\nYou: " << flush;
    }
}

int main() {
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "WSA Startup failed.\n";
        return 1;
    }

    string peerIP, name;
    cout << "=== P2P Chat ===\n";
    cout << "Enter Peer IP (e.g., 127.0.0.1): ";
    getline(cin, peerIP);
    while (true) {
        cout << "Enter Your Name (Max 32 characters): ";
        getline(cin, name);
        if (name.empty()) {
            cout << "Name cannot be empty! Please try again.\n";
        }
        else if (name.length() > 32) {
            cout << "Error: Name cannot exceed 32 characters! (Current: " << name.length() << ")\n";
        }
        else {
            break;
        }
    }

    SOCKET peerSock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in peerAddr{};
    peerAddr.sin_family = AF_INET;
    peerAddr.sin_port = htons(8888);
    inet_pton(AF_INET, peerIP.c_str(), &peerAddr.sin_addr);

    cout << "Connecting to peer at " << peerIP << "...\n";

    if (connect(peerSock, (sockaddr*)&peerAddr, sizeof(peerAddr)) == SOCKET_ERROR) {
        closesocket(peerSock);
        SOCKET listenSock = socket(AF_INET, SOCK_STREAM, 0);
        sockaddr_in serverAddr{};
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(8888);
        serverAddr.sin_addr.s_addr = INADDR_ANY;
        bind(listenSock, (sockaddr*)&serverAddr, sizeof(serverAddr));
        listen(listenSock, 1);
        cout << "Peer not reachable yet. Waiting for peer to connect on port 8888...\n";
        peerSock = accept(listenSock, nullptr, nullptr);
        closesocket(listenSock);
    }

    cout << "\n[Connected! Start chatting]\n";

    thread rxThread(receiveMessages, peerSock);
    rxThread.detach();

    string msg;
    while (true) {
        cout << "You: ";
        getline(cin, msg);
        if (msg.empty()) continue;

        string cleanMsg = censorSlang(msg);
        string finalMsg = "[" + getTimestamp() + "] " + name + ": " + cleanMsg;
        saveToFile(finalMsg);

        int result = send(peerSock, finalMsg.c_str(), (int)finalMsg.length(), 0);
        if (result == SOCKET_ERROR) {
            cout << "Failed to send message. Connection closed.\n";
            break;
        }
    }

    closesocket(peerSock);
    WSACleanup();
    return 0;
}