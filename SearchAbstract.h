#ifndef SEARCHABSTRACT_H
#define SEARCHABSTRACT_H

#include <string>
using namespace std;

class SearchAbstract {
public:
    virtual void search(const string& keyword) const = 0;
    virtual int getTotalSearches() const = 0;
    virtual string getLastSearchType() const = 0;
    virtual ~SearchAbstract() {}
};

#endif
