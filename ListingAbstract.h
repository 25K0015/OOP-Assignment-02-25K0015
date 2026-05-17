#ifndef LISTINGABSTRACT_H
#define LISTINGABSTRACT_H

#include <string>
using namespace std;

class ListingAbstract {
public:
    virtual void displayListing() const = 0;
    virtual void updatePrice(double newPrice) = 0;
    virtual void markAsSold() = 0;
    virtual bool isSold() const = 0;
    virtual int getID() const = 0;
    virtual double getPrice() const = 0;
    virtual ~ListingAbstract() {}
};

#endif
