#pragma once
#include <string>

class Book
{

public:

	std::string getName();
	std::string getAuthor();
	std::string getPublishingHouse();
	int getNumberOfCopies();
	void setName(std::string n);
	void setAuthor(std::string a);
	void setPublishingHouse(std::string ph);
	void setNumberOfCopies(int nr);
	Book();
	Book(std::string n, std::string a, std::string ph, int nr);
	void displayBook();

private:

	std::string name;
	std::string author;
	std::string publishingHouse;
	int numberOfCopies;

};

