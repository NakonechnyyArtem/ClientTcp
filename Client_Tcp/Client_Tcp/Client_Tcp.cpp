#include <WinSock2.h>
#include <iostream>
#include <thread>
#include <string>
#include <WS2tcpip.h>
#pragma comment(lib, "ws2_32.lib")

using namespace std;

void recieveMessage(SOCKET sock) {
	char buffer[1024];
	while (true) {
		memset(buffer, 0, sizeof(buffer));
		recv(sock, buffer, sizeof(buffer), 0);
		cout << buffer << endl;
	}
}

int main()
{
	WSADATA wsa;
	WSAStartup(MAKEWORD(2, 2), &wsa);
	SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
	sockaddr_in server;
	server.sin_family = AF_INET;
	server.sin_port = htons(12345);
	server.sin_addr.s_addr = InetPton(AF_INET, L"127.0.0.1", &server.sin_addr);
	connect(sock, (sockaddr*)&server, sizeof(server));
	string name;
	cout << "Enter name: ";
	cin >> name;
	cin.ignore();
	string login = "LOGIN" + name;
	send(sock, login.c_str(), login.size(), 0);
	thread(recieveMessage, sock).detach();
	while (true) {
		string msg;
		getline(cin, msg);
		send(sock, msg.c_str(), msg.size(), 0);
	}
	
}
