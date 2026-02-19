// LibraryApp.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include "Book.h"
#include "Reader.h"
#include "Server.h"
#include <iostream>
#include <stdio.h>
#include <sqlite3.h>
#include <vector>


std::vector<Book> books;
std::vector<Reader> readers;
std::vector<std::pair<Book, Reader>> borrowedBooks;

static int createDB(const char* s) {

    sqlite3* DB;
    int exit = 0;

    exit = sqlite3_open(s, &DB);

    sqlite3_close(DB);

    return 0;

}

static int createBookTable(const char* s) {

    sqlite3* DB;
    std::string sql = "CREATE TABLE IF NOT EXISTS BOOKS("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT, "
        "NAME               TEXT NOT NULL, "
        "AUTHOR             TEXT NOT NULL, "
        "PUBLISHINGHOUSE    TEXT NOT NULL, "
        "COPIES             INT NOT NULL );";

    try {

        int exit = 0;
        exit = sqlite3_open(s, &DB);

        char* messageError;
        exit = sqlite3_exec(DB, sql.c_str(), NULL, 0, &messageError);

        if (exit != SQLITE_OK) {
            std::cerr << "Error Create Books Table" << std::endl;
            sqlite3_free(messageError);
        }
        else {
            std::cout << "Books Table Created Successfully!" << std::endl;
        }
        sqlite3_close(DB);

    }
    catch (const std::exception& e) {
        std::cerr << e.what();
    }

    return 0;

}

static int createReaderTable(const char* s) {

    sqlite3* DB;
    std::string sql = "CREATE TABLE IF NOT EXISTS READERS("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT, "
        "NAME          TEXT NOT NULL, "
        "SURNAME       TEXT NOT NULL, "
        "AGE           INT NOT NULL, "
        "EMAIL         TEXT NOT NULL );";

    try {

        int exit = 0;
        exit = sqlite3_open(s, &DB);

        char* messageError;
        exit = sqlite3_exec(DB, sql.c_str(), NULL, 0, &messageError);

        if (exit != SQLITE_OK) {
            std::cerr << "Error Create Readers Table" << std::endl;
            sqlite3_free(messageError);
        }
        else {
            std::cout << "Readers Table Created Successfully!" << std::endl;
        }
        sqlite3_close(DB);

    }
    catch (const std::exception& e) {
        std::cerr << e.what();
    }

    return 0;

}

static int createBorrowedTable(const char* s) {

    sqlite3* DB;
    std::string sql = "CREATE TABLE IF NOT EXISTS BORROWEDBOOKS("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT, "
        "BOOKID INTEGER REFERENCES BOOKS(ID), "
        "READERID INTEGER REFERENCES READERS(ID) );";

    try {

        int exit = 0;
        exit = sqlite3_open(s, &DB);

        char* messageError;
        exit = sqlite3_exec(DB, sql.c_str(), NULL, 0, &messageError);

        if (exit != SQLITE_OK) {
            std::cerr << "Error Create BorrowedBooks Table" << std::endl;
            sqlite3_free(messageError);
        }
        else {
            std::cout << "BorrowedBooks Table Created Successfully!" << std::endl;
        }
        sqlite3_close(DB);

    }
    catch (const std::exception& e) {
        std::cerr << e.what();
    }

    return 0;

}

static int insertBookDataFromVector(const char* s) {

    sqlite3* DB;
    char* messageError;
    int exit = sqlite3_open(s, &DB);
    for (int i = 0; i < books.size(); ++i) {
        std::string sql;
        sql.append("INSERT INTO BOOKS (NAME, AUTHOR, PUBLISHINGHOUSE, COPIES) VALUES ('");
        sql.append(books.at(i).getName());
        sql.append("', '");
        sql.append(books.at(i).getAuthor());
        sql.append("', '");
        sql.append(books.at(i).getPublishingHouse());
        sql.append("', ");
        sql.append(std::to_string(books.at(i).getNumberOfCopies()));
        sql.append(");");

        std::cout << sql << std::endl;

        exit = sqlite3_exec(DB, sql.c_str(), NULL, 0, &messageError);

        if (exit != SQLITE_OK) {
            std::cerr << "Error Insert In Books Table" << std::endl;
            sqlite3_free(messageError);
        }
        else {
            std::cout << "Books Table: Record Created Successfully!" << std::endl;
        }
    }

    return 0;

}

static int insertReaderDataFromVector(const char* s) {

    sqlite3* DB;
    char* messageError;
    int exit = sqlite3_open(s, &DB);
    for (int i = 0; i < readers.size(); ++i) {
        std::string sql;
        sql.append("INSERT INTO READERS (NAME, SURNAME, AGE, EMAIL) VALUES ('");
        sql.append(readers.at(i).getName());
        sql.append("', '");
        sql.append(readers.at(i).getSurname());
        sql.append("', ");
        sql.append(std::to_string(readers.at(i).getAge()));
        sql.append(", '");
        sql.append(readers.at(i).getEmail());
        sql.append("');");

        std::cout << sql << std::endl;

        exit = sqlite3_exec(DB, sql.c_str(), NULL, 0, &messageError);

        if (exit != SQLITE_OK) {
            std::cerr << "Error Insert In Readers Table" << std::endl;
            sqlite3_free(messageError);
        }
        else {
            std::cout << "Readers Table: Record Created Successfully!" << std::endl;
        }
    }

    return 0;

}


static int insertBookData(const char* s) {

    sqlite3* DB;
    char* messageError;
    int exit = sqlite3_open(s, &DB);

    /*string sql("INSERT INTO BOOKS (NAME, AUTHOR, PUBLISHINGHOUSE, COPIES) VALUES ('The Lord Of The Rings', 'J.R.R. Tolkien', 'HarperCollins', 15);"
        "INSERT INTO BOOKS (NAME, AUTHOR, PUBLISHINGHOUSE, COPIES) VALUES ('Hamlet', 'William Shakespeare', 'Chiltern Publishing', 12);"
        "INSERT INTO BOOKS (NAME, AUTHOR, PUBLISHINGHOUSE, COPIES) VALUES ('White Fang', 'Jack London', 'Stary Forest Books', 10);"
        "INSERT INTO BOOKS (NAME, AUTHOR, PUBLISHINGHOUSE, COPIES) VALUES ('1929', 'Andrew Ross Sorkin', 'Penguin', 21);"
    );*/
    /*std::string sql;
    sql.append("INSERT INTO BOOKS (NAME, AUTHOR, PUBLISHINGHOUSE, COPIES) VALUES ('");
    sql.append(b.getName());
    sql.append("', '");
    sql.append(b.getAuthor());
    sql.append("', '");
    sql.append(b.getPublishingHouse());
    sql.append("', ");
    sql.append(std::to_string(b.getNumberOfCopies()));
    sql.append(");");*/

    std::string sql;
    sql.append("INSERT INTO BOOKS (NAME, AUTHOR, PUBLISHINGHOUSE, COPIES) VALUES ('");
    std::string name, author, ph, copies;
    std::cout << "Insert name: " << std::endl;
    getline(std::cin, name);
    sql.append(name);
    sql.append("', '");
    std::cout << "Insert author: " << std::endl;
    getline(std::cin, author);
    sql.append(author);
    sql.append("', '");
    std::cout << "Insert publishing house: " << std::endl;
    getline(std::cin, ph);
    sql.append(ph);
    sql.append("', ");
    std::cout << "Insert number of copies: " << std::endl;
    getline(std::cin, copies);
    sql.append(copies);
    sql.append(");");

    std::cout << sql << std::endl;

    exit = sqlite3_exec(DB, sql.c_str(), NULL, 0, &messageError);

    if (exit != SQLITE_OK) {
        std::cerr << "Error Insert" << std::endl;
        sqlite3_free(messageError);
    }
    else {
        std::cout << "Record Created Successfully!" << std::endl;
    }

    return 0;

}

static int insertReaderData(const char* s) {

    sqlite3* DB;
    char* messageError;
    int exit = sqlite3_open(s, &DB);

    /*std::string sql;
    sql.append("INSERT INTO READERS (NAME, SURNAME, AGE, EMAIL) VALUES ('");
    sql.append(r.getName());
    sql.append("', '");
    sql.append(r.getSurname());
    sql.append("', ");
    sql.append(std::to_string(r.getAge()));
    sql.append(", '");
    sql.append(r.getEmail());
    sql.append("');");*/

    std::string sql;
    sql.append("INSERT INTO READERS (NAME, SURNAME, AGE, EMAIL) VALUES ('");
    std::string name, surname, age, email;
    std::cout << "Insert name: " << std::endl;
    getline(std::cin, name);
    sql.append(name);
    sql.append("', '");
    std::cout << "Insert surname: " << std::endl;
    getline(std::cin, surname);
    sql.append(surname);
    sql.append("', ");
    std::cout << "Insert age: " << std::endl;
    getline(std::cin, age);
    sql.append(age);
    sql.append(", '");
    std::cout << "Insert email: " << std::endl;
    getline(std::cin, email);
    sql.append(email);
    sql.append("');");

    std::cout << sql << std::endl;

    exit = sqlite3_exec(DB, sql.c_str(), NULL, 0, &messageError);

    if (exit != SQLITE_OK) {
        std::cerr << "Error Insert" << std::endl;
        sqlite3_free(messageError);
    }
    else {
        std::cout << "Record Created Successfully!" << std::endl;
    }

    return 0;

}

static int insertBorrowedBooks(const char* s) {

    sqlite3* DB;
    char* messageError;
    int exit = sqlite3_open(s, &DB);
    std::string sql("INSERT INTO BORROWEDBOOKS (BOOKID, READERID) VALUES (1, 3);"
        "INSERT INTO BORROWEDBOOKS (BOOKID, READERID) VALUES (2, 4);"
        "INSERT INTO BORROWEDBOOKS (BOOKID, READERID) VALUES (3, 6);");

    exit = sqlite3_exec(DB, sql.c_str(), NULL, 0, &messageError);

    if (exit != SQLITE_OK) {
        std::cerr << "Error Insert" << std::endl;
        sqlite3_free(messageError);
    }
    else {
        std::cout << "Record Created Successfully!" << std::endl;
    }

    return 0;

}

static int updateBookData(const char* s) {

    sqlite3* DB;
    char* messageError;
    int exit = sqlite3_open(s, &DB);

    std::string sql;
    sql.append("UPDATE BOOKS SET ");
    /*sql.append(type);
    if (type == "COPIES") {
        sql.append(" = ");
        sql.append(field);
    }
    else {
        sql.append(" = '");
        sql.append(field);
        sql.append("'");
    }*/

    /*sql.append(" WHERE NAME = '");
    sql.append(b.getName());
    sql.append("'");*/

    std::cout << "What do you want to update? " << std::endl;
    std::cout << "1. Name" << std::endl;
    std::cout << "2. Author " << std::endl;
    std::cout << "3. Publishing house " << std::endl;
    std::cout << "4. Number of copies " << std::endl;
    int option;
    std::cin >> option;
    std::cin.ignore();
    switch (option) {

    case 1:
    {
        sql.append("NAME = '");
        std::string name;
        std::cout << "Insert the new/modified name: " << std::endl;
        getline(std::cin, name);
        sql.append(name);
        break;
    }
    case 2:
    {
        sql.append("AUTHOR = '");
        std::string author;
        std::cout << "Insert the new/modified author: " << std::endl;
        getline(std::cin, author);
        sql.append(author);
        break;
    }
    case 3:
    {
        sql.append("PUBLISHINGHOUSE = '");
        std::string ph;
        std::cout << "Insert the new/modified publishing house: " << std::endl;
        getline(std::cin, ph);
        sql.append(ph);
        break;
    }
    case 4:
    {
        sql.append("COPIES = '");
        std::string copies;
        std::cout << "Insert the new/modified number of copies: " << std::endl;
        getline(std::cin, copies);
        sql.append(copies);
        break;
    }
    default:
    {
        std::cout << "This is not a valid command. Try again.";
    }

    }

    sql.append("' WHERE NAME = '");
    std::string bname;
    std::cout << "For the book: " << std::endl;
    getline(std::cin, bname);
    sql.append(bname);
    sql.append("'");

    std::cout << sql << std::endl;

    exit = sqlite3_exec(DB, sql.c_str(), NULL, 0, &messageError);

    if (exit != SQLITE_OK) {
        std::cerr << "Error Update" << std::endl;
        sqlite3_free(messageError);
    }
    else {
        std::cout << "Update Saved Successfully!" << std::endl;
    }

    return 0;

}

static int updateReaderData(const char* s) {

    sqlite3* DB;
    char* messageError;
    int exit = sqlite3_open(s, &DB);

    std::string sql;
    sql.append("UPDATE READERS SET ");
    /*sql.append(type);
    if (type == "AGE") {
        sql.append(" = ");
        sql.append(field);
    }
    else {
        sql.append(" = '");
        sql.append(field);
        sql.append("'");
    }

    sql.append(" WHERE EMAIL = '");
    sql.append(r.getEmail());
    sql.append("'");*/

    std::cout << "What do you want to update? " << std::endl;
    std::cout << "1. Name" << std::endl;
    std::cout << "2. Surname " << std::endl;
    std::cout << "3. Age " << std::endl;
    std::cout << "4. Email " << std::endl;
    int option;
    std::cin >> option;
    std::cin.ignore();
    switch (option) {

    case 1:
    {
        sql.append("NAME = '");
        std::string name;
        std::cout << "Insert the new/modified name: " << std::endl;
        getline(std::cin, name);
        sql.append(name);
        break;
    }
    case 2:
    {
        sql.append("SURNAME = '");
        std::string surname;
        std::cout << "Insert the new/modified surname: " << std::endl;
        getline(std::cin, surname);
        sql.append(surname);
        break;
    }
    case 3:
    {
        sql.append("AGE = '");
        std::string age;
        std::cout << "Insert the new/modified age: " << std::endl;
        getline(std::cin, age);
        sql.append(age);
        break;
    }
    case 4:
    {
        sql.append("EMAIL = '");
        std::string email;
        std::cout << "Insert the new/modified email: " << std::endl;
        getline(std::cin, email);
        sql.append(email);
        break;
    }
    default:
    {
        std::cout << "This is not a valid command. Try again.";
    }

    }

    sql.append("' WHERE EMAIL = '");
    std::string bname;
    std::cout << "For the reader with the email address: " << std::endl;
    getline(std::cin, bname);
    sql.append(bname);
    sql.append("'");

    std::cout << sql << std::endl;

    exit = sqlite3_exec(DB, sql.c_str(), NULL, 0, &messageError);

    if (exit != SQLITE_OK) {
        std::cerr << "Error Update" << std::endl;
        sqlite3_free(messageError);
    }
    else {
        std::cout << "Update Saved Successfully!" << std::endl;
    }

    return 0;

}

static int callback(void* NotUsed, int argc, char** argv, char** azColName) {

    for (int i = 0; i < argc; ++i) {
        std::cout << azColName[i] << ": " << argv[i] << std::endl;
    }

    std::cout << std::endl;

    return 0;

}

static int deleteBookData(const char* s) {

    sqlite3* DB;
    int exit = sqlite3_open(s, &DB);

    std::string sql;
    sql.append("DELETE FROM BOOKS WHERE NAME = '");
    /*sql.append(b.getName());
    sql.append("'");*/

    std::cout << "Insert the name of the book you want to delete: " << std::endl;
    std::string name;
    getline(std::cin, name);
    sql.append(name);
    sql.append("'");

    std::cout << sql << std::endl;

    sqlite3_exec(DB, sql.c_str(), callback, NULL, NULL);

    return 0;

}

static int deleteReaderData(const char* s) {

    sqlite3* DB;
    int exit = sqlite3_open(s, &DB);

    std::string sql;
    sql.append("DELETE FROM READERS WHERE EMAIL = '");
    /*sql.append(r.getEmail());
    sql.append("'");*/

    std::cout << "Insert the email address of the reader you want to delete: " << std::endl;
    std::string email;
    getline(std::cin, email);
    sql.append(email);
    sql.append("'");

    std::cout << sql << std::endl;

    sqlite3_exec(DB, sql.c_str(), callback, NULL, NULL);

    return 0;

}

static int selectBorrowedBooksData(const char* s) {

    sqlite3* DB;

    int exit = sqlite3_open(s, &DB);

    std::string sql = "SELECT * FROM BORROWEDBOOKS";

    sqlite3_exec(DB, sql.c_str(), callback, NULL, NULL);

    return 0;

}

static int selectBookData(const char* s) {

    sqlite3* DB;

    int exit = sqlite3_open(s, &DB);

    std::string sql = "SELECT * FROM BOOKS";

    sqlite3_exec(DB, sql.c_str(), callback, NULL, NULL);

    return 0;

}

static int selectReaderData(const char* s) {

    sqlite3* DB;

    int exit = sqlite3_open(s, &DB);

    std::string sql = "SELECT * FROM READERS";

    sqlite3_exec(DB, sql.c_str(), callback, NULL, NULL);

    return 0;

}

void addBook(const char* s) {

    std::cout << "Add a new book: " << std::endl;
    std::string n, a, ph, nc;
    std::cout << "Name: " << std::endl;
    getline(std::cin, n);
    std::cout << "Author: " << std::endl;
    getline(std::cin, a);
    std::cout << "Publishing book: " << std::endl;
    getline(std::cin, ph);
    std::cout << "Number of copies: " << std::endl;
    getline(std::cin, nc);
    int nr = stoi(nc);
    Book b(n, a, ph, nr);
    books.push_back(b);
    std::cout << "Book added successfully!" << std::endl;


}

void removeBook(const char* s) {

    std::cout << "Type the name and the publishing house of the book you want to remove: " << std::endl;
    std::string n, ph;
    std::cout << "Name: " << std::endl;
    getline(std::cin, n);
    std::cout << "Publishing book: " << std::endl;
    getline(std::cin, ph);
    bool ok = false;
    for (int i = 0; i < books.size(); ++i) {
        if (books.at(i).getName() == n && books.at(i).getPublishingHouse() == ph) {
            ok = true;
            /*deleteBookData(s, books.at(i));*/
            books.erase(books.begin() + i);
            break;
        }
    }
    if (!ok) {
        std::cout << "The book you've typed doesn't exist in our database. Try again." << std::endl;
    }

}

void editBook(const char* s) {

    std::cout << "Type the name and the publishing house of the book you want to remove: " << std::endl;
    std::string n, ph;
    std::cout << "Name: " << std::endl;
    getline(std::cin, n);
    std::cout << "Publishing book: " << std::endl;
    getline(std::cin, ph);
    bool ok = false;
    for (int i = 0; i < books.size(); ++i) {
        if (books.at(i).getName() == n && books.at(i).getPublishingHouse() == ph) {
            ok = true;
            std::cout << "What do you want to update? " << std::endl;
            std::cout << "1. Name" << std::endl;
            std::cout << "2. Author " << std::endl;
            std::cout << "3. Publishing house " << std::endl;
            std::cout << "4. Number of copies " << std::endl;
            int option;
            std::cin >> option;
            std::cin.ignore();
            switch (option) {
            case 1:
            {
                std::string name;
                std::cout << "Insert the new/modified name: " << std::endl;
                getline(std::cin, name);
                books.at(i).setName(name);
                /*updateBookData(s, books.at(i), books.at(i).getName(), "NAME");*/
                break;
            }
            case 2:
            {
                std::string author;
                std::cout << "Insert the new/modified author: " << std::endl;
                getline(std::cin, author);
                books.at(i).setAuthor(author);
                /*updateBookData(s, books.at(i), books.at(i).getAuthor(), "AUTHOR");*/
                break;
            }
            case 3:
            {
                std::string ph;
                std::cout << "Insert the new/modified publishing house: " << std::endl;
                getline(std::cin, ph);
                books.at(i).setPublishingHouse(ph);
                /*updateBookData(s, books.at(i), books.at(i).getPublishingHouse(), "PUBLISHINGHOUSE");*/
                break;
            }
            case 4:
            {
                int copies;
                std::cout << "Insert the new/modified number of copies: " << std::endl;
                std::cin >> copies;
                books.at(i).setNumberOfCopies(copies);
                /*updateBookData(s, books.at(i), std::to_string(books.at(i).getNumberOfCopies()), "COPIES");*/
                break;
            }
            default:
            {
                std::cout << "This is not a valid option. Try again." << std::endl;
                break;
            }
            }
            break;
        }
    }
    if (!ok) {
        std::cout << "The book you've typed doesn't exist in our database. Try again." << std::endl;
    }

}

void addReader(const char* s) {

    std::cout << "Add a new reader: " << std::endl;
    std::string n, sn, a, e;
    std::cout << "Name: " << std::endl;
    getline(std::cin, n);
    std::cout << "Surname: " << std::endl;
    getline(std::cin, sn);
    std::cout << "Age: " << std::endl;
    getline(std::cin, a);
    std::cout << "Email: " << std::endl;
    getline(std::cin, e);
    int age = stoi(a);
    Reader r(n, sn, age, e);
    readers.push_back(r);
    std::cout << "Reader added successfully!" << std::endl;

    /*insertReaderData(s, r);*/


}

void removeReader(const char* s) {

    std::cout << "Type the name, the surname and the email address of the reader you want to remove: " << std::endl;
    std::string n, sn, e;
    std::cout << "Name: " << std::endl;
    getline(std::cin, n);
    std::cout << "Surname: " << std::endl;
    getline(std::cin, sn);
    std::cout << "Email: " << std::endl;
    getline(std::cin, e);

    bool ok = false;
    for (int i = 0; i < readers.size(); ++i) {
        if (readers.at(i).getName() == n && readers.at(i).getSurname() == sn && readers.at(i).getEmail() == e) {
            ok = true;
            /*deleteReaderData(s, readers.at(i));*/
            readers.erase(readers.begin() + i);
            break;
        }
    }
    if (!ok) {
        std::cout << "The reader you've typed doesn't exist in our database. Try again." << std::endl;
    }

}

void editReader(const char* s) {

    std::cout << "Type the name, the surname and the email address of the reader you want to remove: " << std::endl;
    std::string n, sn, e;
    std::cout << "Name: " << std::endl;
    getline(std::cin, n);
    std::cout << "Surname: " << std::endl;
    getline(std::cin, sn);
    std::cout << "Email: " << std::endl;
    getline(std::cin, e);

    bool ok = false;
    for (int i = 0; i < readers.size(); ++i) {
        if (readers.at(i).getName() == n && readers.at(i).getSurname() == sn && readers.at(i).getEmail() == e) {
            ok = true;
            std::cout << "What do you want to update? " << std::endl;
            std::cout << "1. Name" << std::endl;
            std::cout << "2. Surname" << std::endl;
            std::cout << "3. Age" << std::endl;
            std::cout << "4. Email" << std::endl;
            int option;
            std::cin >> option;
            std::cin.ignore();
            switch (option) {
            case 1:
            {
                std::string name;
                std::cout << "Insert the new/modified name: " << std::endl;
                getline(std::cin, name);
                readers.at(i).setName(name);
                /*updateReaderData(s, readers.at(i), readers.at(i).getName(), "NAME");*/
                break;
            }
            case 2:
            {
                std::string surname;
                std::cout << "Insert the new/modified surname: " << std::endl;
                getline(std::cin, surname);
                readers.at(i).setSurname(surname);
                /*updateReaderData(s, readers.at(i), readers.at(i).getSurname(), "SURNAME");*/
                break;
            }
            case 3:
            {
                int age;
                std::cout << "Insert the new/modified age: " << std::endl;
                std::cin >> age;
                readers.at(i).setAge(age);
                /*updateReaderData(s, readers.at(i), std::to_string(readers.at(i).getAge()), "AGE");*/
                break;
            }
            case 4:
            {
                std::string email;
                std::cout << "Insert the new/modified email: " << std::endl;
                getline(std::cin, email);
                readers.at(i).setEmail(email);
                /*updateReaderData(s, readers.at(i), readers.at(i).getEmail(), "EMAIL");*/
                break;
            }
            default:
            {
                std::cout << "This is not a valid option. Try again." << std::endl;
                break;
            }
            }
            break;
        }
    }
    if (!ok) {
        std::cout << "The reader you've typed doesn't exist in our database. Try again." << std::endl;
    }

}

void borrowBook() {

    std::string book, name, surname;
    Book b;
    Reader r;
    bool ok;
    while (true) {
        ok = true;
        std::cout << "Type the name and the surname of the reader: " << std::endl;
        std::cout << "Name: ";
        getline(std::cin, name);
        std::cout << "Surname: ";
        getline(std::cin, surname);
        for (int i = 0; i < readers.size(); ++i) {
            if (readers.at(i).getName() == name && readers.at(i).getSurname() == surname) {
                ok = false;
                r = readers.at(i);
                break;
            }
        }
        if (!ok) {
            break;
        }
        else {
            std::cout << "Error! Reader not found. Try again." << std::endl;
        }
    }
    while (true) {
        ok = true;
        std::cout << "Type the name of the book: ";
        getline(std::cin, book);
        for (int i = 0; i < books.size(); ++i) {
            if (books.at(i).getName() == book && books.at(i).getNumberOfCopies() > 0) {
                ok = false;
                b = books.at(i);
                books.at(i).setNumberOfCopies(books.at(i).getNumberOfCopies() - 1);
                break;
            }
        }
        if (!ok) {
            break;
        }
        else {
            std::cout << "Error! Book not found. Try again." << std::endl;
        }
    }
    borrowedBooks.push_back(std::make_pair(b, r));
    std::cout << "Entry saved successfully! " << std::endl;

}

void returnBook() {

    std::string book, name, surname;
    Book b;
    Reader r;
    bool ok;
    while (true) {
        ok = true;
        std::cout << "Type the name and the surname of the reader: " << std::endl;
        std::cout << "Name: ";
        getline(std::cin, name);
        std::cout << "Surname: ";
        getline(std::cin, surname);
        std::cout << "Type the name of the returned book: ";
        getline(std::cin, book);
        for (int i = 0; i < borrowedBooks.size(); ++i) {
            if (borrowedBooks[i].first.getName() == book && borrowedBooks[i].second.getName() == name &&
                borrowedBooks[i].second.getSurname() == surname) {
                ok = false;
                for (int j = 0; j < books.size(); ++j) {
                    if (books.at(j).getName() == book) {
                        books.at(j).setNumberOfCopies(books.at(j).getNumberOfCopies() + 1);
                    }
                }
                borrowedBooks.erase(borrowedBooks.begin() + i);
                break;
            }
        }
        if (!ok) {
            break;
        }
        else {
            std::cout << "Error! Book or reader not found in the list. Try again." << std::endl;
        }
    }
    std::cout << "Entry removed successfully! " << std::endl;

}

int main()
{
    const char* bookDir = "C:\\Users\\tudor\\Desktop\\SQLiteCPP\\BOOKS.db";
    const char* readerDir = "C:\\Users\\tudor\\Desktop\\SQLiteCPP\\READERS.db";
    const char* borrowedBooksDir = "C:\\Users\\tudor\\Desktop\\SQLiteCPP\\BORROWEDBOOKS.db";
    sqlite3* DB;

    Book b1("Hamlet", "William Shakespeare", "Chiltern Publishing", 12);
    Book b2("White Fang", "Jack London", "Stary Forest Books", 1);
    Book b3("The Lord Of The Rings", "J.R.R. Tolkien", "HarperCollins", 15);
    Book b4("The Merry Adventures of Robin Hood", "Howard Pyle", "Barnes & Noble", 19);
    Book b5("1929", "Andrew Ross Sorkin", "Penguin", 27);

    Reader r1("Nicholas", "Williams", 37, "nickwilliams@gmail.com");
    Reader r2("Juliet", "Morrison", 28, "july97@gmail.com");
    Reader r3("George", "Russell", 27, "georgerussell63@gmail.com");
    Reader r4("Michael", "Andrews", 40, "andrewsmichael@yahoo.com");
    Reader r5("Lisa", "Stevens", 38, "lisastevens7@yahoo.com");
    Reader r6("Alice", "Hawthorne", 64, "hawthornealice@gmail.com");

    books.push_back(b1);
    books.push_back(b2);
    books.push_back(b3);
    books.push_back(b4);
    books.push_back(b5);
    readers.push_back(r1);
    readers.push_back(r2);
    readers.push_back(r3);
    readers.push_back(r4);
    readers.push_back(r5);
    readers.push_back(r6);

    borrowedBooks.push_back(std::make_pair(b2, r3));
    borrowedBooks.push_back(std::make_pair(b5, r6));
    borrowedBooks.push_back(std::make_pair(b3, r5));
    // If you run this program for the first time, uncomment the code lines below in order to create and add data to the database.
    /*createDB(bookDir);
    createDB(readerDir);
    createBookTable(bookDir);
    createReaderTable(readerDir);
    insertBookDataFromVector(bookDir);
    insertReaderDataFromVector(readerDir);
    selectBookData(bookDir);
    selectReaderData(readerDir);
    createDB(borrowedBooksDir);
    createBorrowedTable(borrowedBooksDir);
    insertBorrowedBooks(borrowedBooksDir);*/


    while (true) {
        int command;
        std::cout << "====MENU====" << std::endl;
        std::cout << "1. Add a book" << std::endl;
        std::cout << "2. Remove a book" << std::endl;
        std::cout << "3. Update book details" << std::endl;
        std::cout << "4. View books" << std::endl;
        std::cout << "5. Add a reader" << std::endl;
        std::cout << "6. Remove a reader" << std::endl;
        std::cout << "7. Update reader details" << std::endl;
        std::cout << "8. View readers" << std::endl;
        std::cout << "9. Borrowed books" << std::endl;
        std::cout << "10. Borrow a book" << std::endl;
        std::cout << "11. Return a book" << std::endl;
        std::cout << "100. Exit" << std::endl;
        std::cout << "Enter a command: ";
        std::cin >> command;
        std::cin.ignore();
        switch (command) {
        case 1:
            /*addBook(bookDir);*/
            insertBookData(bookDir);
            break;
        case 2:
            /*removeBook(bookDir);*/
            deleteBookData(bookDir);
            break;
        case 3:
            /*editBook(bookDir);*/
            updateBookData(bookDir);
            break;
        case 4: 
            std::cout << "====BOOKS====" << std::endl;
            /*for (int i = 0; i < books.size(); ++i) {
                books.at(i).displayBook();
                std::cout << std::endl;
            }*/
            selectBookData(bookDir);
            break;
        case 5:
            /*addReader(readerDir);*/
            insertReaderData(readerDir);
            break;
        case 6:
            /*removeReader(readerDir);*/
            deleteReaderData(readerDir);
            break;
        case 7:
            /*editReader(readerDir);*/
            updateReaderData(readerDir);
            break;
        case 8:
            std::cout << "====READERS====" << std::endl;
            /*for (int i = 0; i < readers.size(); ++i) {
                readers.at(i).displayReader();
                std::cout << std::endl;
            }*/
            selectReaderData(readerDir);
            break;
        case 9:
            /*std::cout << "====BORROWED BOOKS====" << std::endl;
            for (int i = 0; i < borrowedBooks.size(); ++i) {
                std::cout << i + 1 << ". " << borrowedBooks[i].first.getName() << " borrowed by: "
                << borrowedBooks[i].second.getName() << " " << borrowedBooks[i].second.getSurname() << std::endl;
            }*/
            selectBorrowedBooksData(borrowedBooksDir);
            break;
        case 10:
            borrowBook();
            break;
        case 11:
            returnBook();
            break;
        case 100:
            std::cout << "You chose to close the menu. See you soon! ";
            return 0;
        default:
            std::cout << "This is not a valid command. Try again." << std::endl;
            break;
        }
    }

    /*vector<string> strings = { "Frodo", "Gandalf", "Bilbo", "Mithrandir", "Sam" };
    for (int i = 0; i < strings.size(); ++i) {
        cout << strings.at(i) << endl;
    }
    for (int i = 0; i < strings.size(); ++i) {
        if (strings.at(i) == "Gandalf" || strings.at(i) == "Mithrandir") {
            strings.erase(strings.begin() + i);
        }
    }
    cout << "==============================" << endl;
    for (int i = 0; i < strings.size(); ++i) {
        cout << strings.at(i) << endl;
    }*/

    
}


