#include "Book.h"
#include <string>
#include <vector>
#include <iostream>

std::string Book::getName() {

	return name;

}

std::string Book::getAuthor() {

	return author;

}

std::string Book::getPublishingHouse() {

	return publishingHouse;

}

int Book::getNumberOfCopies() {

	return numberOfCopies;

}

void Book::setName(std::string n) {

	name = n;

}

void Book::setAuthor(std::string a) {

	author = a;

}

void Book::setPublishingHouse(std::string ph) {

	publishingHouse = ph;

}

void Book::setNumberOfCopies(int nr) {

	numberOfCopies = nr;

}

Book::Book() {

}

Book::Book(std::string n, std::string a, std::string ph, int nr) {

	name = n;
	author = a;
	publishingHouse = ph;
	numberOfCopies = nr;

}

void Book::displayBook() {

	if (getNumberOfCopies() > 0) {
		std::cout << getName() << " " << getAuthor() << " " << getPublishingHouse() << " " << getNumberOfCopies();
	}

}