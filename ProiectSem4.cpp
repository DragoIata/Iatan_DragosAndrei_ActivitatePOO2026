#include <iostream>
#include <string>

using namespace std;

class ExceptionCustom : public exception {
public:
	ExceptieCustom(const char* mesaj) :exceptie(mesaj) {}
};