#ifndef REPORTABSTRACT_H
#define REPORTABSTRACT_H

class CarListing;

class ReportAbstract {
public:
    virtual void generateReport(CarListing listings[], int count) = 0;
    virtual ~ReportAbstract() {}
};

#endif
