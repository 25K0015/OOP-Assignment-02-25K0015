#ifndef REVIEWABSTRACT_H
#define REVIEWABSTRACT_H

#include <string>
using namespace std;

class ReviewAbstract {
public:
    virtual void addReview(string name, int rating, string comment) = 0;
    virtual void displayReviews() const = 0;
    virtual ~ReviewAbstract() {}
};

#endif
