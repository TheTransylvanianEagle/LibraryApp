#include "Reader.h"
#include <string>
#include <iostream>


std::string Reader::getName() {

	return name;

}

std::string Reader::getSurname() {

	return surname;

}

std::string Reader::getEmail() {

	return email;

}

int Reader::getAge() {

	return age;

}

void Reader::setName(std::string n) {

	name = n;

}

void Reader::setSurname(std::string s) {

	surname = s;

}

void Reader::setEmail(std::string e) {

	email = e;

}

void Reader::setAge(int a) {

	age = a;

}

Reader::Reader() {

}

Reader::Reader(std::string n, std::string s, int a, std::string e) {

	name = n;
	surname = s;
	age = a;
	email = e;

}

void Reader::displayReader() {

	std::cout << getName() << " " << getSurname() << " " << getAge() << " " << getEmail();

}
