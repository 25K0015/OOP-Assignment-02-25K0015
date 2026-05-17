#include <iostream>
#include <string>
#include "VehicleAbstract.h"
#include "UserAbstract.h"
#include "ListingAbstract.h"
#include "SearchAbstract.h"
#include "ReviewAbstract.h"
#include "ReportAbstract.h"
using namespace std;
// Made By Shaheer Hassan 25K-0015

// Abstract base class for all vehicles. Car and Bike both inherit from this.
// VehicleAbstract provides the interface that forces every vehicle to implement its own displayDetails and depreciation logic.
class Vehicle : public VehicleAbstract
{
protected:
    string Brand;
    string Model;
    int Year;
    int Mileage;
    double EngineCapacity;
    string FuelType;

public:
    Vehicle() : Brand(""), Model(""), Year(0), Mileage(0), EngineCapacity(0), FuelType("") {} // Default Constructor for Vehicle

    Vehicle(string brand, string model, int year, int mileage, double capacity, string type) : Brand(brand), Model(model), Year(year), Mileage(mileage), EngineCapacity(capacity), FuelType(type) {} // Parameterized Constructor for Vehicle

    // Copy Constructor for Vehicle used because CarListing embeds a Vehicle by value and listings are copied into arrays heavily (market, favorites etc.), so a proper copy must be made
    Vehicle(const Vehicle &other) : Brand(other.Brand), Model(other.Model), Year(other.Year), Mileage(other.Mileage), EngineCapacity(other.EngineCapacity), FuelType(other.FuelType) {}

    Vehicle &operator=(const Vehicle &other) = default;

    virtual void displayDetails() const override
    {
        cout << "Brand: " << Brand << endl
             << "Model: " << Model << endl
             << "Year: " << Year << endl
             << "Fuel Type: " << FuelType << endl
             << "Engine: " << EngineCapacity << "L" << endl
             << "Mileage: " << Mileage << " km" << endl;
    }

    int calculateAge() const override { return 2026 - Year; }

    double calculateDepreciation() const override
    {
        double rate = calculateAge() * 0.10;
        if (rate > 0.80)
            rate = 0.80;
        return rate * 100;
    }

    // Updates the mileage only if the value is greater than the current one.
    void updateMileage(int newMileage)
    {
        if (newMileage >= Mileage)
            Mileage = newMileage;
        else
            cout << "New Mileage cannot be less than current Mileage.\n";
    }

    // Return true for old vehicle, false for new;
    bool Old_or_New()
    {
        return calculateAge() > 10;
    }

    // Compares mileage of this vehicle with another Vehicle object passed by reference
    void CompareMileage(const Vehicle &compare)
    {
        if (Mileage > compare.Mileage)
            cout << "Mileage of " << Brand << " " << Model << " " << Year << " is greater.\n";
        else
            cout << "Mileage of " << compare.Brand << " " << compare.Model << " " << compare.Year << " is greater.\n";
    }

    string getBrand() const override { return Brand; }
    string getModel() const override { return Model; }
    int getYear() const override { return Year; }
    int getMileage() const { return Mileage; }

    // Operator == is used to compare two vehicles by brand and model
    // Reasoning: useful when checking if the same vehicle is listed twice
    bool operator==(const Vehicle &other) const
    {
        return Brand == other.Brand && Model == other.Model;
    }

    // Operator << as friend: lets us print any Vehicle directly with cout
    // Reasoning: cleaner than calling displayDetails() manually everywhere
    friend ostream &operator<<(ostream &out, const Vehicle &v)
    {
        out << v.Brand << " " << v.Model << " (" << v.Year << ")";
        return out;
    }

    virtual ~Vehicle() {}
};

// Car inherits from Vehicle
// Car IS-A Vehicle. It adds no new fields but overrides displayDetails to label it as a car specifically.
class Car : public Vehicle
{
public:
    Car() : Vehicle() {}

    Car(string brand, string model, int year, int mileage, double capacity, string type)
        : Vehicle(brand, model, year, mileage, capacity, type) {}

    Car(const Car &other) : Vehicle(other) {}

    Car &operator=(const Car &other) = default;

    void displayDetails() const override
    {
        Vehicle::displayDetails();
    }

    // Operator >> : reads car details from input stream
    // Reasoning: symmetric with <<, makes input cleaner in main
    friend istream &operator>>(istream &in, Car &c)
    {
        cout << "Brand: ";
        in >> c.Brand;
        cout << "Model: ";
        in >> c.Model;
        cout << "Year: ";
        in >> c.Year;
        cout << "Mileage: ";
        in >> c.Mileage;
        cout << "Engine (L): ";
        in >> c.EngineCapacity;
        cout << "Fuel Type: ";
        in >> c.FuelType;
        return in;
    }

    ~Car() {}
};

// ElectricCar inherits from Car
// ElectricCar IS-A Car. It has all car properties but adds battery-specific fields.
// Depreciation is also different since electric cars lose value differently than petrol cars.
class ElectricCar : public Car
{
private:
    int batteryRange;
    int chargePercent;

public:
    ElectricCar() : Car(), batteryRange(0), chargePercent(0) {}

    ElectricCar(string brand, string model, int year, int mileage, double capacity, int range, int charge) : Car(brand, model, year, mileage, capacity, "Electric"), batteryRange(range), chargePercent(charge) {}

    ElectricCar(const ElectricCar &other) : Car(other), batteryRange(other.batteryRange), chargePercent(other.chargePercent) {}

    void displayDetails() const override
    {
        cout << "Brand: " << Brand << endl
             << "Model: " << Model << endl
             << "Year: " << Year << endl
             << "Fuel Type: " << FuelType << endl
             << "Engine: " << EngineCapacity << "L" << endl
             << "Mileage: " << Mileage << " km" << endl
             << "Battery Range: " << batteryRange << " km" << endl
             << "Current Charge: " << chargePercent << "%" << endl;
    }

    double calculateDepreciation() const override
    {
        // Electric cars depreciate at 12% per year due to battery degradation concerns
        double rate = calculateAge() * 0.12;
        if (rate > 0.80)
            rate = 0.80;
        return rate * 100;
    }

    int getBatteryRange() const { return batteryRange; }
    int getChargePercent() const { return chargePercent; }

    // Operator == for ElectricCar: same brand/model AND same battery range means same variant
    bool operator==(const ElectricCar &other) const
    {
        return Brand == other.Brand && Model == other.Model && batteryRange == other.batteryRange;
    }

    friend ostream &operator<<(ostream &out, const ElectricCar &ec)
    {
        out << ec.Brand << " " << ec.Model << " EV (" << ec.Year << ") Range: " << ec.batteryRange << " km";
        return out;
    }

    ~ElectricCar() {}
};

// Bike inherits from Vehicle
// Bike IS-A Vehicle. It has an extra bikeType field (sport, cruiser etc.) and overrides displayDetails.
class Bike : public Vehicle
{
private:
    string bikeType;

public:
    Bike() : Vehicle(), bikeType("") {}

    Bike(string brand, string model, int year, int mileage, double capacity, string fuel, string type) : Vehicle(brand, model, year, mileage, capacity, fuel), bikeType(type) {}

    Bike(const Bike &other) : Vehicle(other), bikeType(other.bikeType) {}

    void displayDetails() const override
    {
        cout << "Brand: " << Brand << endl
             << "Model: " << Model << endl
             << "Year: " << Year << endl
             << "Fuel Type: " << FuelType << endl
             << "Engine: " << EngineCapacity << "L" << endl
             << "Mileage: " << Mileage << " km" << endl
             << "Bike Type: " << bikeType << endl;
    }

    double calculateDepreciation() const override
    {
        // Bikes depreciate faster: 15% per year instead of 10%
        double rate = calculateAge() * 0.15;
        if (rate > 0.85)
            rate = 0.85;
        return rate * 100;
    }

    string getBikeType() const { return bikeType; }

    // Operator == for bikes: compares by brand, model, and bike type
    bool operator==(const Bike &other) const
    {
        return Brand == other.Brand && Model == other.Model && bikeType == other.bikeType;
    }

    // Operator << for Bike output
    friend ostream &operator<<(ostream &out, const Bike &b)
    {
        out << b.Brand << " " << b.Model << " [" << b.bikeType << "] (" << b.Year << ")";
        return out;
    }

    ~Bike() {}
};

// Stores a rating and comment for a seller or listing.
class Review
{
private:
    string reviewerName;
    int rating;
    string comment;
    bool deleted;
    string reviewDate;

public:
    Review() : rating(0), deleted(false), reviewDate("Unknown") {} // Default Constructor for Review

    Review(string r, int rat, string c, string date = "2026") : reviewerName(r), rating(rat), comment(c), deleted(false), reviewDate(date) {} // Parameterized Constructor for Review

    void displayReview() const
    {
        if (!deleted) // Check if the review is deleted or not. If not then print the details of the review otherwise print that the review is removed.
            cout << "Reviewer: " << reviewerName << endl
                 << "Rating: " << rating << "/5" << endl
                 << "Comment: " << comment << endl
                 << "Date: " << reviewDate << endl;
        else
            cout << "Review removed\n";
    }

    void updateReview(string newComment)
    {
        comment = newComment;
        cout << "Review updated.\n";
    }

    void deleteReview()
    {
        deleted = true;
        cout << "Review removed.\n";
    }

    int getRating() const { return rating; }
    bool isPositive() const { return rating >= 4; }

    // Operator + : combines two reviews and averages the rating
    // Reasoning: useful for generating a merged review summary for a listing
    Review operator+(const Review &other) const
    {
        int avgRating = (rating + other.rating) / 2;
        string combined = comment + " " + other.comment;
        return Review("Combined", avgRating, combined);
    }

    // Operator << for review output
    friend ostream &operator<<(ostream &out, const Review &r)
    {
        if (!r.deleted) // Check if the review is deleted or not. If not then print the details of the review otherwise print that the review is removed.
            out << r.reviewerName << " gave " << r.rating << "/5: " << r.comment;
        else
            out << "[Review removed]";
        return out;
    }
};

// Forward declaration needed for friend declarations below
class CarListing;
class Marketplace;

// Friend function declaration: comparePrices accesses private price of two CarListings
// Reasoning: price is private, but we need to compare two listings directly without exposing setters
bool comparePrices(const CarListing &a, const CarListing &b);

// CarListing inherits from ListingAbstract and ReviewAbstract
// CarListing IS-A ListingAbstract: must implement displayListing, updatePrice, markAsSold.
// CarListing IS-A ReviewAbstract: must implement addReview and displayReviews.
class CarListing : public ListingAbstract, public ReviewAbstract
{
private:
    int listingID;
    Car Car_Details; // CarListing Has-A Car object as a data member(Composition), The Car object is created and destroyed with the CarListing.
    double price;
    string description, condition;
    bool approved, sold;
    static int idCounter; // A static member belongs to the whole Class, not an object. We need one counter that keeps incrementing as new listings are created
    static int totalSold; // Static memeber that tracks total sold listings across ALL CarListing objects
    Review reviews[20];   // CarListing Has-A Review object array as a data member(Composition), The Review object is created and destroyed with the CarListing.
    int reviewCount;

    // Friend function: accesses private price field directly for comparison
    friend bool comparePrices(const CarListing &a, const CarListing &b);

    // Friend class: AdminAudit can read private fields for deep reporting
    friend class AdminAudit;

public:
    CarListing() : listingID(0), price(0), description(""), condition("Used"), approved(false), sold(false), reviewCount(0) {}

    CarListing(Car c, double p, string d, string cond)
        : listingID(++idCounter), Car_Details(c), price(p), description(d), condition(cond), approved(false), sold(false), reviewCount(0) {}

    void displayListing() const override
    { // Displays the listing of the car. Kept it constant to make sure no value is changed
        cout << "Listing ID: " << listingID << endl;
        Car_Details.displayDetails();
        cout << "Condition: " << condition << endl
             << "Price: PKR " << price << endl
             << "Description: " << description << endl
             << "Status: ";
        if (sold)
        {
            cout << "Sold\n";
        }
        else if (approved)
        {
            cout << "Approved\n";
        }
        else
        {
            cout << "Pending\n";
        }
    }

    // This function will approve the car
    void approveListing()
    {
        approved = true;
        cout << "Listing " << listingID << " approved.\n";
    }

    // Updates the price. but price should be valid
    void updatePrice(double newPrice) override
    {
        if (newPrice > 0)
        {
            price = newPrice;
            cout << "Price changed to: PKR " << price << endl;
        }
        else
        {
            cout << "Invalid price. Please try again.\n";
        }
    }

    void updateDescription(string newDesc) // This function will update the description of the car listing
    {
        description = newDesc;
        cout << "Description updated.\n";
    }

    // This function will mark the car as sold
    void markAsSold() override
    {
        sold = true;
        totalSold++;
        cout << "Listing " << listingID << " is now marked as sold.\n";
    }

    void addReview(string name, int rating, string comment)
    {
        if (reviewCount < 20) // Check if we have space for more reviews. If yes then add the review to the reviews array otherwise print that maximum reviews are reached.
        {
            reviews[reviewCount++] = Review(name, rating, comment);
            cout << "Review added successfully.\n";
        }
        else
        {
            cout << "Maximum reviews reached.\n";
        }
    }

    void displayReviews() const
    {
        if (reviewCount == 0) // If there are no reviews for the listing then print that there are no reviews yet. Otherwise, loop through the reviews array and display each review.
        {
            cout << "No reviews yet.\n";
            return;
        }
        for (int i = 0; i < reviewCount; i++)
            reviews[i].displayReview();
    }

    static int getTotalSold() { return totalSold; }

    bool isApproved() const { return approved; }
    int getID() const override { return listingID; }
    bool isSold() const override { return sold; }
    double getPrice() const override { return price; }
    string getBrand() const { return Car_Details.getBrand(); }
    string getModel() const { return Car_Details.getModel(); }
    int getYear() const { return Car_Details.getYear(); }
    int getMileage() const { return Car_Details.getMileage(); }

    // Operator == : compares two listings by their ID
    // Reasoning: each listing has a unique ID so this is the most reliable equality check
    bool operator==(const CarListing &other) const // Reason for Boolean return type: operator== should return true if the two listings are the same (same ID) and false otherwise. This allows us to easily compare listings in the marketplace or when managing favorites.
    {
        return listingID == other.listingID;
    }

    // Operator < : compares listings by price (cheaper = less)
    // Reasoning: needed for price-based sorting or comparisons in the marketplace
    bool operator<(const CarListing &other) const
    {
        return price < other.price;
    }

    // Operator > : opposite of <
    bool operator>(const CarListing &other) const
    {
        return price > other.price;
    }

    // Operator << : prints a brief listing summary
    // Reasoning: lets Admin or Marketplace dump listing info to cout cleanly
    friend ostream &operator<<(ostream &out, const CarListing &cl)
    {
        out << "Listing #" << cl.listingID << " " << cl.Car_Details.getBrand()
            << " " << cl.Car_Details.getModel() << " PKR " << cl.price;
        return out;
    }
};

int CarListing::idCounter = 0;
int CarListing::totalSold = 0;

// Friend function definition: directly accesses private price of both listings
// Reasoning: price comparison is a common operation and this avoids making the getter do extra work
bool comparePrices(const CarListing &a, const CarListing &b)
{
    return a.price < b.price;
}

// AdminAudit is a friend class of CarListing
// Reasoning: audit needs raw access to sold status, price, and approval without going through public interface
class AdminAudit
{
public:
    void auditListing(const CarListing &cl)
    {
        cout << "AUDIT >> ID: " << cl.listingID
             << " Price: " << cl.price
             << " Approved: ";
        if (cl.approved)
        {
            cout << "Yes";
        }
        else
        {
            cout << "No";
        }
        cout << " Sold: ";
        if (cl.sold)
        {
            cout << "Yes";
        }
        else
        {
            cout << "No";
        }
        cout << endl;
    }
};

// Base class for all platform users. Implements UserAbstract (Inheritance Relationship 8).
// User IS-A UserAbstract: must implement displayProfile, getRole, getName, getID, login, logout.
class User : public UserAbstract
{
protected:
    int User_Id;
    string name;
    string password;
    bool loggedIn;
    static int idCounter;
    static int totalUsers;

public:
    User() : User_Id(++idCounter), loggedIn(false) { totalUsers++; }                                    // Default Constructor for User that auto-assigns a unique ID and increments total user count
    User(string n) : User_Id(++idCounter), name(n), password("1234"), loggedIn(false) { totalUsers++; } // Parameterized Constructor for User that takes a name, auto-assigns ID, sets a default password, and increments total user count

    void displayProfile() const override // Displays the profile of the user. It shows the user ID, name, and whether they are currently logged in or not.
    {
        cout << "User ID: " << User_Id << endl
             << "Name: " << name << endl
             << "Status: ";
        if (loggedIn)
        {
            cout << "Online";
        }
        else
        {
            cout << "Offline";
        }
        cout << endl;
    }

    string getRole() const override { return "User"; }

    void login() override
    {
        loggedIn = true;
        cout << name << " logged in.\n";
    }

    void logout() override
    {
        loggedIn = false;
        cout << name << " logged out.\n";
    }

    void updateName(string newName)
    {
        name = newName;
        cout << "Name updated to: " << name << endl;
    }

    void changePassword(string newPass)
    {
        password = newPass;
        cout << "Password changed successfully.\n";
    }

    static int getTotalUsers() { return totalUsers; }

    int getID() const override { return User_Id; }
    string getName() const override { return name; }

    // Operator == : compares users by ID
    // Reasoning: two User objects are the same person if their IDs match
    bool operator==(const User &other) const
    {
        return User_Id == other.User_Id;
    }

    // Operator << : prints user summary
    friend ostream &operator<<(ostream &out, const User &u)
    {
        out << u.name << " (ID: " << u.User_Id << ") [";
        if (u.loggedIn)
        {
            out << "Online";
        }
        else
        {
            out << "Offline";
        }
        out << "]";
        return out;
    }
};

int User::idCounter = 0;
int User::totalUsers = 0;

// Represents a message sent from Buyer to Seller.
class Message
{
private:
    string sender;
    string receiver;
    string msg;
    bool isRead;
    bool deleted;

public:
    Message() : sender(""), receiver(""), msg(""), isRead(false), deleted(false) {}

    Message(string s, string r, string c) : sender(s), receiver(r), msg(c), isRead(false), deleted(false) {}

    void displayMessage() const
    {
        if (!deleted)
        {
            cout << "From: " << sender << endl
                 << "To: " << receiver << endl
                 << "Message: " << msg << endl
                 << "Read: ";
            if (isRead)
            {
                cout << "Yes";
            }
            else
            {
                cout << "No";
            }
            cout << endl;
        }
        else
            cout << "[Message deleted]\n";
    }

    void markAsRead() { isRead = true; }

    void editMessage(string newContent)
    {
        msg = newContent;
        cout << "Message updated.\n";
    }

    void deleteMessage()
    {
        deleted = true;
        msg = "";
        cout << "Message deleted.\n";
    }

    bool isMessageRead() const { return isRead; }
};

// SearchFilter implements SearchAbstract
// SearchFilter IS-A SearchAbstract: it must implement search(), getTotalSearches(), getLastSearchType()
class SearchFilter : public SearchAbstract
{
private:
    CarListing filteredResults[100]; // Array to store filtered search results. This allows us to keep track of the current search results and display them if needed.
    int filteredCount;
    string lastSearchType;
    int totalSearchesPerformed;

public:
    SearchFilter() : filteredCount(0), lastSearchType(""), totalSearchesPerformed(0) {} // Default Constructor for SearchFilter that initializes the filtered count, last search type, and total searches performed.

    // Pure virtual override: generic keyword search that checks brand and model
    void search(const string &keyword) const override
    {
        cout << "Searching for: " << keyword << endl;
    }

    int getTotalSearches() const override { return totalSearchesPerformed; }
    string getLastSearchType() const override { return lastSearchType; }

    // Overloaded filter functions (function overloading)
    void filterByBrand(CarListing listings[], int count, string Brand)
    {
        lastSearchType = "Brand";
        totalSearchesPerformed++;
        cout << "Search Results for Brand: " << Brand << endl;
        bool found = false;
        for (int i = 0; i < count; i++)
        { // using loop to go through each car and if brand matches then print out the details of that particular car.
            if (listings[i].getBrand() == Brand)
            {
                listings[i].displayListing();
                found = true;
            }
        }
        if (!found) // If no listing is found for the given brand then print that no listings are found for that brand.
            cout << "No listings found for Brand: " << Brand << endl;
    }

    void filterByModel(CarListing listings[], int count, string Model) // Same concept as searching by brand but now we are searching by model.
    {
        lastSearchType = "Model";
        totalSearchesPerformed++;
        cout << "Search Results for Model: " << Model << endl;
        bool found = false;
        for (int i = 0; i < count; i++)
        { // Same concept as searching by brand
            if (listings[i].getModel() == Model)
            {
                listings[i].displayListing();
                found = true;
            }
        }
        if (!found)
            cout << "No listings found for Model: " << Model << endl;
    }

    void filterByYear(CarListing listings[], int count, int Year) // Same concept as searching by brand but now we are searching by year.
    {
        lastSearchType = "Year";
        totalSearchesPerformed++;
        cout << "Results for Year: " << Year << endl;
        bool found = false;
        for (int i = 0; i < count; i++)
        { // Same concept as searching by brand.
            if (listings[i].getYear() == Year)
            {
                listings[i].displayListing();
                found = true;
            }
        }
        if (!found)
            cout << "No listings found for Year: " << Year << endl;
    }

    void filterByPrice(CarListing listings[], int count, double minPrice, double maxPrice) // Same concept as searching by brand but now we are searching by price range. We check if the price of the listing falls within the given range and if yes then we print out the details of that listing.
    {
        lastSearchType = "Price";
        totalSearchesPerformed++;
        cout << "Results in Price Range: " << minPrice << " - " << maxPrice << endl;
        bool found = false;
        for (int i = 0; i < count; i++)
        { // Searching if the price falls within the given range. If yes then print out the details
            if (listings[i].getPrice() >= minPrice && listings[i].getPrice() <= maxPrice)
            {
                listings[i].displayListing();
                found = true;
            }
        }
        if (!found)
            cout << "No listings in this price range.\n";
    }

    void filterByMileage(CarListing listings[], int count, int maxMileage) // Same concept as searching by brand but now we are searching by mileage. We check if the mileage of the listing is less than or equal to the given mileage and if yes then we print out the details of that listing.
    {
        lastSearchType = "Mileage";
        totalSearchesPerformed++;
        cout << "Results with Mileage <= " << maxMileage << " km" << endl;
        bool found = false;
        for (int i = 0; i < count; i++)
        { // Searching by a given mileage.
            if (listings[i].getMileage() <= maxMileage)
            {
                listings[i].displayListing();
                found = true;
            }
        }
        if (!found)
            cout << "No listings within Mileage limit.\n";
    }

    void displayFilteredResults() const // This function will display the filtered results of the search. It will show the number of results found and then loop through the filteredResults array to display each listing.
    {
        cout << "Filtered Results (" << filteredCount << ")" << endl;
        for (int i = 0; i < filteredCount; i++)
            filteredResults[i].displayListing();
    }
};

// Seller inherits from User
// Seller IS-A User: a seller is a user with extra capabilities like posting listings.
// Previously Seller had aggregation with User; now it properly inherits.
class Seller : public User
{
private:
    CarListing listings[20]; // Seller Has-A CarListing array as a data member(Composition), The CarListing objects are created and destroyed with the Seller.
    int listingCount;
    double totalRevenue;
    bool isVerified;

public:
    Seller() : User(), listingCount(0), totalRevenue(0), isVerified(false) {}
    Seller(string name) : User(name), listingCount(0), totalRevenue(0), isVerified(false) {}

    string getRole() const override { return "Seller"; }

    void displayProfile() const override
    {
        User::displayProfile();
        cout << "Role: Seller" << endl
             << "Total Listings: " << listingCount << endl
             << "Verified: ";
        if (isVerified)
        {
            cout << "Yes";
        }
        else
        {
            cout << "No";
        }
        cout << endl;
    }

    void addListing(CarListing l) // This function will add a new listing to the seller's listings array. It checks if we have space for more listings and if yes then it adds the listing to the array and increments the listing count. If we have reached the maximum number of listings then it prints that max listings are reached.
    {
        if (listingCount < 20)
        {
            listings[listingCount++] = l;
            cout << "Listing added by " << getName() << ".\n";
        }
        else
        {
            cout << "Max listings reached.\n";
        }
    }

    void deleteListing(int id) // This function will delete a listing from the seller's listings array based on the given listing ID.
    {
        for (int i = 0; i < listingCount; i++)
        {
            if (listings[i].getID() == id)
            {
                for (int j = i; j < listingCount - 1; j++)
                { // Shift all listings after the deleted one to the left to fill the gap. This effectively removes the listing from the array.
                    listings[j] = listings[j + 1];
                }
                    listingCount--;
                
                cout << "Listing #" << id << " deleted.\n";
                return;
            }
        }
        cout << "Listing #" << id << " not found.\n";
    }

    void updateListingPrice(int id, double newPrice)
    {
        for (int i = 0; i < listingCount; i++)
        {
            if (listings[i].getID() == id)
            {
                listings[i].updatePrice(newPrice);
                return;
            }
        }
        cout << "Listing #" << id << " not found.\n";
    }

    void viewListings() const
    {
        for (int i = 0; i < listingCount; i++)
            listings[i].displayListing();
    }

    void verifySeller()
    {
        isVerified = true;
        cout << getName() << " is now a Verified Seller.\n";
    }

    int getTotalListings() const { return listingCount; }
    CarListing *getListings() { return listings; } // Returns a pointer to the seller's listings array. This allows other classes (like Admin) to access the seller's listings directly for management or reporting purposes.
    int getCount() const { return listingCount; }
    bool getIsVerified() const { return isVerified; }
};

// Buyer inherits from User . Previously Buyer had aggregation with User; now it properly inherits.
// Buyer IS-A User: a buyer is a user who can browse, favorite, and message sellers.
class Buyer : public User
{
private:
    CarListing favorites[20];
    int favCount;
    Message inbox[20];
    int messageCount;

public:
    Buyer() : User(), favCount(0), messageCount(0) {}
    Buyer(string name) : User(name), favCount(0), messageCount(0) {}

    string getRole() const override { return "Buyer"; }

    void displayProfile() const override
    {
        User::displayProfile(); // Displays the profile of the buyer by calling the base class displayProfile and then printing the role, number of favorites, and number of messages.
        cout << "Role: Buyer" << endl
             << "Favorites: " << favCount << endl
             << "Messages: " << messageCount << endl;
    }

    void addToFavorites(CarListing listing)
    {
        if (favCount < 20)
        {
            favorites[favCount++] = listing;
            cout << "Added to favorites.\n";
        }
        else
        {
            cout << "Favorites list full.\n";
        }
    }

    void removeFromFavorites(int id)
    {
        for (int i = 0; i < favCount; i++)
        {
            if (favorites[i].getID() == id)
            {
                for (int j = i; j < favCount - 1; j++) // Same concept as deleting a listing from the seller's listings array. We shift all favorites after the removed one to the left to fill the gap and then decrement the favorite count.
                    favorites[j] = favorites[j + 1];
                favCount--;
                cout << "Removed from favorites.\n";
                return;
            }
        }
        cout << "Listing not found in favorites.\n";
    }

    void sendMessage(string seller, string msg)
    {
        if (messageCount < 20)
        {
            inbox[messageCount++] = Message(getName(), seller, msg);
            cout << "Message sent to " << seller << ".\n";
        }
        else
        {
            cout << "Inbox full.\n";
        }
    }

    void viewFavorites() const
    {
        cout << getName() << "'s Favorites\n";
        if (favCount == 0)
        {
            cout << "No favorites saved.\n";
            return;
        }
        for (int i = 0; i < favCount; i++)
            favorites[i].displayListing();
    }

    void viewMessages() const
    {
        cout << getName() << "'s Messages\n";
        if (messageCount == 0)
        {
            cout << "No messages.\n";
            return;
        }
        for (int i = 0; i < messageCount; i++)
            inbox[i].displayMessage();
    }
};

// Forward declaration so Admin can reference Marketplace (Admin is a friend class of Marketplace)
class Marketplace;

// Admin inherits from User and ReportAbstract
// Admin IS-A User: admin is a user with management authority over the whole platform.
// Admin IS-A ReportAbstract: admin is the one responsible for generating marketplace reports.
class Admin : public User, public ReportAbstract
{
private:
    bool isActive;
    static int adminCount;

public:
    Admin() : User("Admin"), isActive(true) { adminCount++; }
    Admin(string name) : User(name), isActive(true) { adminCount++; }

    string getRole() const override { return "Admin"; }

    void displayProfile() const override
    {
        User::displayProfile();
        cout << "Role: Admin" << endl
             << "Active: ";
        if (isActive)
        {
            cout << "Yes";
        }
        else
        {
            cout << "No";
        }
        cout << endl;
    }

    void deactivate()
    {
        isActive = false;
        cout << getName() << "'s admin account has been deactivated.\n";
    }

    void approveListing(CarListing &l)
    {
        l.approveListing();
    }

    void removeListing(CarListing listings[], int &count, int id)
    {
        for (int i = 0; i < count; i++)
        {
            if (listings[i].getID() == id)
            {
                for (int j = i; j < count - 1; j++)
                    listings[j] = listings[j + 1];
                count--;
                cout << "Admin removed Listing #" << id << ".\n";
                return;
            }
        }
        cout << "Listing #" << id << " not found.\n";
    }

    // blockUser is a friend function scenario: it calls logout on User directly
    // But here we just use the public logout since User is inherited
    void blockUser(User &u)
    {
        u.logout();
        cout << "Admin blocked user: " << u.getName() << endl;
    }

    void viewAllListings(Marketplace &m);

    void generateReport(Marketplace &m);

    void generateReport(CarListing[], int) override {}

    static int getAdminCount() { return adminCount; }
    bool getIsActive() const { return isActive; }
};

int Admin::adminCount = 0;

// Global friend function: transfers a listing from a Seller to the Marketplace
// Reasoning: this operation needs access to Seller's private listings[] and Marketplace's private listings[]
// so making it a friend of both avoids breaking encapsulation through extra getters
void transferListing(Seller &s, Marketplace &m, int index);

// Marketplace owns all listings centrally. Uses SearchFilter by composition.
class Marketplace
{
private:
    CarListing listings[100];
    int listingCount;
    SearchFilter filter;
    const int maxCapacity = 100;
    const int maxPriceLimit = 99999999;
    const int minYear = 1900;

    // Friend function: transferListing needs access to private listings[] directly
    friend void transferListing(Seller &s, Marketplace &m, int index);

    // Friend class: Admin is the platform manager so it gets direct access to private listings[] and listingCount
    // Reasoning: an admin should have root level access to marketplace internals without going through public getters
    friend class Admin;

public:
    Marketplace() { listingCount = 0; }

    void addListing(CarListing l)
    {
        if (listingCount < maxCapacity)
            listings[listingCount++] = l;
        else
            cout << "Marketplace full.\n";
    }

    void deleteListing(int id)
    {
        for (int i = 0; i < listingCount; i++)
        {
            if (listings[i].getID() == id)
            {
                for (int j = i; j < listingCount - 1; j++)
                    listings[j] = listings[j + 1];
                listingCount--;
                cout << "Listing #" << id << " deleted.\n";
                return;
            }
        }
        cout << "Listing #" << id << " not found.\n";
    }

    void displayAll() const
    {
        if (listingCount == 0)
        {
            cout << "No listings available.\n";
            return;
        }
        for (int i = 0; i < listingCount; i++)
            listings[i].displayListing();
    }

    void searchByBrand(string Brand) { filter.filterByBrand(listings, listingCount, Brand); }
    void searchByModel(string Model) { filter.filterByModel(listings, listingCount, Model); }
    void searchByYear(int Year) { filter.filterByYear(listings, listingCount, Year); }
    void searchByPrice(double minPrice, double maxPrice) { filter.filterByPrice(listings, listingCount, minPrice, maxPrice); }
    void searchByMileage(int maxMileage) { filter.filterByMileage(listings, listingCount, maxMileage); }

    void updateListingPrice(int id, double newPrice)
    {
        if (newPrice > maxPriceLimit)
        {
            cout << "Price exceeds maximum limit.\n";
            return;
        }
        for (int i = 0; i < listingCount; i++)
        {
            if (listings[i].getID() == id)
            {
                listings[i].updatePrice(newPrice);
                return;
            }
        }
        cout << "Listing #" << id << " not found.\n";
    }

    void updateListingDescription(int id, string newDesc)
    {
        for (int i = 0; i < listingCount; i++)
        {
            if (listings[i].getID() == id)
            {
                listings[i].updateDescription(newDesc);
                return;
            }
        }
        cout << "Listing #" << id << " not found.\n";
    }

    int getTotalListings() const { return listingCount; }
    CarListing *getListings() { return listings; }
    int getCount() const { return listingCount; }
    int getMinYear() { return minYear; }
    int getMaxPrice() { return maxPriceLimit; }
};

// transferListing is a friend of both Seller and Marketplace

// Admin::viewAllListings and generateReport defined here because Admin is a friend of Marketplace
// and needs the full Marketplace definition to access its private members directly
void Admin::viewAllListings(Marketplace &m)
{
    cout << "All Listings (" << m.listingCount << " total):\n";
    for (int i = 0; i < m.listingCount; i++)
        m.listings[i].displayListing();
}

void Admin::generateReport(Marketplace &m) // This function will generate a report for the marketplace. It counts the number of approved, pending, and sold listings by directly accessing the private listings[] array of the Marketplace. It then prints out the report including total listings, approved, pending, sold, total users, and total sold ever.
{
    int approved = 0, pending = 0, sold = 0;
    for (int i = 0; i < m.listingCount; i++)
    {
        if (m.listings[i].isSold())
        {
            sold++;
        }
        else if (m.listings[i].isApproved())
        {
            approved++;
        }
        else
        {
            pending++;
        }
    }
    cout << "Marketplace Admin Report:\n"
         << "Total Listings : " << m.listingCount << endl
         << "Approved       : " << approved << endl
         << "Pending        : " << pending << endl
         << "Sold           : " << sold << endl
         << "Total Users    : " << User::getTotalUsers() << endl
         << "Total Sold Ever: " << CarListing::getTotalSold() << endl;
}
// It directly accesses Marketplace's private listings[] to push a seller's listing in
void transferListing(Seller &s, Marketplace &m, int index)
{
    CarListing *sellerListings = s.getListings(); // Gets a pointer to the seller's listings array. This allows us to access the seller's listings directly without needing a public getter for each listing.
    if (index >= 0 && index < s.getCount())       // Checks if the given index is valid for the seller's listings array. If it is valid then we proceed to transfer the listing to the marketplace.
    {
        if (m.listingCount < 100)
        {
            m.listings[m.listingCount++] = sellerListings[index];
            cout << "Listing transferred from " << s.getName() << " to Marketplace.\n";
        }
        else
        {
            cout << "Marketplace is full.\n";
        }
    }
    else
    {
        cout << "Invalid listing index.\n";
    }
}

// Menu based system:
// Keeps looping until user types 0
int main()
{
    Marketplace market;
    Admin admin("SuperAdmin");
    Buyer buyer("Hammad");
    Seller seller("Hamdan");

    int choice;

    do
    {
        cout << "\nCAR MARKETPLACE\n";
        cout << "1.  Add Car Listing\n";
        cout << "2.  View All Listings\n";
        cout << "3.  Approve Listing by ID\n";
        cout << "4.  Search by Brand\n";
        cout << "5.  Search by Year\n";
        cout << "6.  Filter by Price Range\n";
        cout << "7.  Filter by Mileage\n";
        cout << "8.  Send Message to Seller\n";
        cout << "9.  Add to Favorites\n";
        cout << "10. View Favorites\n";
        cout << "11. Add Review\n";
        cout << "12. View Reviews\n";
        cout << "13. Admin: Remove Listing\n";
        cout << "14. Admin: Generate Report\n";
        cout << "15. Search by Model\n";
        cout << "16. Update Listing Price\n";
        cout << "17. Update Listing Description\n";
        cout << "18. View My Profile (Buyer)\n";
        cout << "19. View My Profile (Seller)\n";
        cout << "20. Admin: Audit All Listings\n";
        cout << "0.  Exit\n";
        cout << "Please enter the number of the function you would like to do: ";
        cin >> choice;

        if (choice == 1)
        {
            string Brand, Model, fuel, desc, cond;
            int Year, Mileage;
            double engine, price;
            cout << "Kindly enter the Brand: ";
            cin >> Brand;
            cout << "Kindly enter the Model: ";
            cin >> Model;
            cout << "Kindly enter the Year: ";
            cin >> Year;
            if (Year < market.getMinYear())
            {
                cout << "Invalid year.\n";
                continue;
            }
            cout << "Kindly enter the Mileage (km): ";
            cin >> Mileage;
            cout << "Kindly enter the Engine (L): ";
            cin >> engine;
            cout << "Kindly enter the Fuel Type: ";
            cin >> fuel;
            cout << "Kindly enter the Condition (New/Used): ";
            cin >> cond;
            cout << "Kindly enter the Price (PKR): ";
            cin >> price;
            if (price > market.getMaxPrice())
            {
                cout << "Price too high.\n";
                continue;
            }
            cout << "Kindly enter the Description: ";
            cin.ignore();
            getline(cin, desc); // This is to consume the leftover newline character from previous input before reading the description line.

            Car car(Brand, Model, Year, Mileage, engine, fuel);
            CarListing listing(car, price, desc, cond);
            market.addListing(listing);
            cout << "Listing Added Successfully. ID: " << listing.getID() << "\n";
        }

        else if (choice == 2)
        {
            market.displayAll();
        }

        else if (choice == 3)
        {
            int id;
            cout << "Enter Listing ID to approve: ";
            cin >> id;
            CarListing *all = market.getListings();
            int cnt = market.getCount();
            bool found = false;
            for (int i = 0; i < cnt; i++)
            {
                if (all[i].getID() == id)
                {
                    admin.approveListing(all[i]);
                    found = true;
                    break;
                }
            }
            if (!found)
                cout << "Listing not found.\n";
        }

        else if (choice == 4)
        {
            string Brand;
            cout << "Enter Brand: ";
            cin >> Brand;
            market.searchByBrand(Brand);
        }

        else if (choice == 5)
        {
            int Year;
            cout << "Enter Year: ";
            cin >> Year;
            market.searchByYear(Year);
        }

        else if (choice == 6)
        {
            double minPrice, maxPrice;
            cout << "Min Price: ";
            cin >> minPrice;
            cout << "Max Price: ";
            cin >> maxPrice;
            market.searchByPrice(minPrice, maxPrice);
        }

        else if (choice == 7)
        {
            int maxMil;
            cout << "Max Mileage (km): ";
            cin >> maxMil;
            market.searchByMileage(maxMil);
        }

        else if (choice == 8)
        {
            string msg;
            cout << "Enter message: ";
            cin >> msg;
            buyer.sendMessage("Seller", msg);
            buyer.viewMessages();
        }

        else if (choice == 9)
        {
            int id;
            cout << "Enter Listing ID to favorite: ";
            cin >> id;
            CarListing *all = market.getListings();
            int cnt = market.getCount();
            bool found = false;
            for (int i = 0; i < cnt; i++)
            {
                if (all[i].getID() == id)
                {
                    buyer.addToFavorites(all[i]);
                    found = true;
                    break;
                }
            }
            if (!found)
                cout << "Listing not found.\n";
        }

        else if (choice == 10)
        {
            buyer.viewFavorites();
        }

        else if (choice == 11)
        {
            int id;
            cout << "Enter Listing ID to review: ";
            cin >> id;
            CarListing *all = market.getListings();
            int cnt = market.getCount();
            bool found = false;
            for (int i = 0; i < cnt; i++)
            {
                if (all[i].getID() == id)
                {
                    string name, comment;
                    int rating;
                    cout << "Reviewer Name: ";
                    cin >> name;
                    cout << "Rating (1-5): ";
                    cin >> rating;
                    cout << "Comment: ";
                    cin.ignore();
                    getline(cin, comment);
                    all[i].addReview(name, rating, comment);
                    found = true;
                    break;
                }
            }
            if (!found)
                cout << "Listing not found.\n";
        }

        else if (choice == 12)
        {
            CarListing *all = market.getListings();
            int cnt = market.getCount();
            if (cnt == 0)
            {
                cout << "No listings available.\n";
            }
            for (int i = 0; i < cnt; i++)
            {
                cout << "Listing ID: " << all[i].getID() << endl;
                all[i].displayReviews();
            }
        }

        else if (choice == 13)
        {
            int id;
            cout << "Enter Listing ID to remove: ";
            cin >> id;
            market.deleteListing(id);
        }

        else if (choice == 14)
        {
            admin.generateReport(market);
        }

        else if (choice == 15)
        {
            string Model;
            cout << "Enter Model: ";
            cin >> Model;
            market.searchByModel(Model);
        }

        else if (choice == 16)
        {
            int id;
            double newPrice;
            cout << "Enter Listing ID to update price: ";
            cin >> id;
            cout << "Enter new price (PKR): ";
            cin >> newPrice;
            market.updateListingPrice(id, newPrice);
        }

        else if (choice == 17)
        {
            int id;
            string newDesc;
            cout << "Enter Listing ID to update description: ";
            cin >> id;
            cout << "Enter new description: ";
            cin.ignore();
            getline(cin, newDesc);
            market.updateListingDescription(id, newDesc);
        }

        else if (choice == 18)
        {
            buyer.displayProfile();
        }

        else if (choice == 19)
        {
            seller.displayProfile();
        }

        else if (choice == 20)
        {
            AdminAudit auditor;
            CarListing *all = market.getListings(); // Gets a pointer to the marketplace's listings array. This allows us to access all listings directly for auditing without needing a public getter for each listing.
            int cnt = market.getCount();
            if (cnt == 0)
            {
                cout << "No listings to audit.\n";
            }
            for (int i = 0; i < cnt; i++)
                auditor.auditListing(all[i]);
        }

    } while (choice != 0);

    cout << "You are exiting Pkawheels. Thank you for your time.";
    return 0;
}
