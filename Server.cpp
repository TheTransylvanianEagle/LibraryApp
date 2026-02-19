#include "Server.h"
#include "Book.h"
#include "Reader.h"
#include <iostream>
#include <string>
#include <WS2tcpip.h>
#pragma comment (lib, "ws2_32.lib") 

void Server::run() {
    // Initialize WinSock
    WSAData wsData;
    WORD ver = MAKEWORD(2, 2);

    int wsOk = WSAStartup(ver, &wsData);

    if (wsOk != 0) {
        std::cerr << "Can't initialize WinSock!" << std::endl;
        return;
    }

    // Create socket
    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET) {
        std::cerr << "Can't create socket!" << std::endl;
        return;
    }

    // Bind the IP address and port to a socket
    sockaddr_in hint;
    hint.sin_family = AF_INET;
    hint.sin_port = htons(54000);
    hint.sin_addr.S_un.S_addr = INADDR_ANY;

    bind(sock, (sockaddr*)&hint, sizeof(hint));

    // Tell WinSock the socket is for listening
    listen(sock, SOMAXCONN);

    // Wait for a connection
    sockaddr_in client;
    int clientSize = sizeof(client);

    SOCKET clientSock = accept(sock, (sockaddr*)&client, &clientSize);
    if (clientSock == INVALID_SOCKET) {
        std::cerr << "Client socket is not valid!" << std::endl;
        return;
    }

    char host[NI_MAXHOST];
    char service[NI_MAXSERV];

    ZeroMemory(host, NI_MAXHOST); // Client's remote name
    ZeroMemory(service, NI_MAXSERV); // Service/Port the client is connected on

    if (getnameinfo((sockaddr*)&client, sizeof(client), host, NI_MAXHOST, service, NI_MAXSERV, 0) == 0) {
        std::cout << host << " connected on port " << service << std::endl;
    }
    else {
        inet_ntop(AF_INET, &client.sin_addr, host, NI_MAXHOST);
        std::cout << host << " connected on port " << ntohs(client.sin_port) << std::endl;
    }

    // Close listening socket
    closesocket(sock);

    // while loop: accept and echo message back to client
    char buf[4096];

    while (true) {
        ZeroMemory(buf, 4096);

        // Wait for client to send data
        int bytesReceived = recv(clientSock, buf, 4096, 0);
        if (bytesReceived == SOCKET_ERROR) {
            std::cerr << "Error in recv()." << std::endl;
            break;
        }
        if (bytesReceived == 0) {
            std::cout << "Client disconnected." << std::endl;
            break;
        }

        std::string s = std::string(buf, 0, bytesReceived);
        //cout << string(buf, 0, bytesReceived) << endl;
        /*if (string(buf, 0, bytesReceived) == "Hello!") {
            string h = "Hi!\n1\n2";
            memset(buf, 0, sizeof(buf));
            for (int i = 0; i < h.size(); ++i)
            {

                buf[i] = h.at(i);
            }
        }*/

        int nrc = stoi(s);
        std::string h;
        switch (nrc) {
        case 1:
            h = "This is command 1.";
            memset(buf, 0, sizeof(buf));
            for (int i = 0; i < h.size(); ++i)
            {

                buf[i] = h.at(i);
            }
            break;
        case 2:
            h = "This is command 2.";
            memset(buf, 0, sizeof(buf));
            for (int i = 0; i < h.size(); ++i)
            {

                buf[i] = h.at(i);
            }
            break;
        case 3:
            h = "This is command 3.";
            memset(buf, 0, sizeof(buf));
            for (int i = 0; i < h.size(); ++i)
            {

                buf[i] = h.at(i);
            }
            break;
        default:
            h = "The number you typed doesn't relate to a command. Try again.";
            memset(buf, 0, sizeof(buf));
            for (int i = 0; i < h.size(); ++i)
            {

                buf[i] = h.at(i);
            }
            break;
        }

        std::cout << "Client said: " << s << std::endl;

        // Echo message back to client
        /*send(clientSock, buf, bytesReceived + 1, 0);*/ // bytesReceived + 1 contains the NULL buffer
        send(clientSock, buf, h.size() + 1, 0);
    }

    // Close the socket
    closesocket(clientSock);

    // Clean up WinSock
    WSACleanup();

    system("pause");
}

//void Server::addBook() {
//
//    std::cout << "Add a new book: " << std::endl;
//    std::string n, a, ph, nc;
//    std::cout << "Name: " << std::endl;
//    getline(std::cin, n);
//    std::cout << "Author: " << std::endl;
//    getline(std::cin, a);
//    std::cout << "Publishing book: " << std::endl;
//    getline(std::cin, ph);
//    std::cout << "Number of copies: " << std::endl;
//    getline(std::cin, nc);
//    int nr = stoi(nc);
//    Book b(n, a, ph, nr);
//    books.push_back(b);
//    std::cout << "Book added successfully!" << std::endl;
//
//}
//
//void Server::removeBook() {
//
//    std::cout << "Type the name of the book you want to erase and the publishing house: " << std::endl;
//    std::string n, ph;
//    std::cout << "Name: " << std::endl;
//    getline(std::cin, n);
//    std::cout << "Publishing book: " << std::endl;
//    getline(std::cin, ph);
//    bool ok = false;
//    for (int i = 0; i < books.size(); ++i) {
//        if (books.at(i).getName() == n && books.at(i).getPublishingHouse() == ph) {
//            ok = true;
//            books.erase(books.begin() + i);
//            break;
//        }
//    }
//    if (!ok) {
//        std::cout << "The book you've typed doesn't exist in our database. Try again." << std::endl;
//    }
//
//}
//
//void Server::addReader() {
//
//    std::cout << "Add a new reader: " << std::endl;
//    std::string n, s, a, e;
//    std::cout << "Name: " << std::endl;
//    getline(std::cin, n);
//    std::cout << "Surname: " << std::endl;
//    getline(std::cin, s);
//    std::cout << "Age: " << std::endl;
//    getline(std::cin, a);
//    std::cout << "Email: " << std::endl;
//    getline(std::cin, e);
//    int age = stoi(a);
//    Reader r(n, s, age, e);
//    readers.push_back(r);
//    std::cout << "Reader added successfully!" << std::endl;
//
//}
//
//void Server::removeReader() {
//
//    std::cout << "Type the name and the surname of the reader you want to remove: " << std::endl;
//    std::string n, s;
//    std::cout << "Name: " << std::endl;
//    getline(std::cin, n);
//    std::cout << "Surname: " << std::endl;
//    getline(std::cin, s);
//    bool ok = false;
//    for (int i = 0; i < readers.size(); ++i) {
//        if (readers.at(i).getName() == n && readers.at(i).getSurname() == s) {
//            ok = true;
//            readers.erase(readers.begin() + i);
//            break;
//        }
//    }
//    if (!ok) {
//        std::cout << "The reader you've typed doesn't exist in our database. Try again." << std::endl;
//    }
//
//}
//
//void Server::borrowBook() {
//
//    std::string book, name, surname;
//    Book b;
//    Reader r;
//    bool ok;
//    while (true) {
//        ok = true;
//        std::cout << "Type the name and the surname of the reader: " << std::endl;
//        std::cout << "Name: ";
//        getline(std::cin, name);
//        std::cout << "Surname: ";
//        getline(std::cin, surname);
//        for (int i = 0; i < readers.size(); ++i) {
//            if (readers.at(i).getName() == name && readers.at(i).getSurname() == surname) {
//                ok = false;
//                r = readers.at(i);
//                break;
//            }
//        }
//        if (!ok) {
//            break;
//        }
//        else {
//            std::cout << "Error! Reader not found. Try again." << std::endl;
//        }
//    }
//    while (true) {
//        ok = true;
//        std::cout << "Type the name of the book: ";
//        getline(std::cin, book);
//        for (int i = 0; i < books.size(); ++i) {
//            if (books.at(i).getName() == book && books.at(i).getNumberOfCopies() > 0) {
//                ok = false;
//                b = books.at(i);
//                books.at(i).setNumberOfCopies(books.at(i).getNumberOfCopies() - 1);
//                break;
//            }
//        }
//        if (!ok) {
//            break;
//        }
//        else {
//            std::cout << "Error! Book not found. Try again." << std::endl;
//        }
//    }
//    borrowedBooks.push_back(make_pair(b, r));
//    std::cout << "Entry saved successfully! " << std::endl;
//
//}
//
//void Server::returnBook() {
//
//    std::string book, name, surname;
//    Book b;
//    Reader r;
//    bool ok;
//    while (true) {
//        ok = true;
//        std::cout << "Type the name and the surname of the reader: " << std::endl;
//        std::cout << "Name: ";
//        getline(std::cin, name);
//        std::cout << "Surname: ";
//        getline(std::cin, surname);
//        std::cout << "Type the name of the returned book: ";
//        getline(std::cin, book);
//        for (int i = 0; i < borrowedBooks.size(); ++i) {
//            if (borrowedBooks[i].first.getName() == book && borrowedBooks[i].second.getName() == name &&
//                borrowedBooks[i].second.getSurname() == surname) {
//                ok = false;
//                for (int j = 0; j < books.size(); ++j) {
//                    if (books.at(j).getName() == book) {
//                        books.at(j).setNumberOfCopies(books.at(j).getNumberOfCopies() + 1);
//                    }
//                }
//                borrowedBooks.erase(borrowedBooks.begin() + i);
//                break;
//            }
//        }
//        if (!ok) {
//            break;
//        }
//        else {
//            std::cout << "Error! Book or reader not found in the list. Try again." << std::endl;
//        }
//    }
//    std::cout << "Entry removed successfully! " << std::endl;
//
//}