#pragma once
#include <string>


class Reader
{

public:

	std::string getName();
	std::string getSurname();
	int getAge();
	std::string getEmail();
	void setName(std::string n);
	void setSurname(std::string s);
	void setAge(int a);
	void setEmail(std::string e);
	Reader();
	Reader(std::string n, std::string s, int a, std::string e);
	void displayReader();

private:

	std::string name;
	std::string surname;
	int age;
	std::string email;

};

