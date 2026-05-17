#ifndef VEHICLEABSTRACT_H
#define VEHICLEABSTRACT_H

#include <string>
using namespace std;

class VehicleAbstract {
public:
    virtual void displayDetails() const = 0;
    virtual double calculateDepreciation() const = 0;
    virtual int calculateAge() const = 0;
    virtual string getBrand() const = 0;
    virtual string getModel() const = 0;
    virtual int getYear() const = 0;
    virtual ~VehicleAbstract() {}
};

#endif
