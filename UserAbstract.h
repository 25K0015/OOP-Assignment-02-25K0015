#ifndef USERABSTRACT_H
#define USERABSTRACT_H

#include <string>
using namespace std;

class UserAbstract {
public:
    virtual void displayProfile() const = 0;
    virtual string getRole() const = 0;
    virtual string getName() const = 0;
    virtual int getID() const = 0;
    virtual void login() = 0;
    virtual void logout() = 0;
    virtual ~UserAbstract() {}
};

#endif
