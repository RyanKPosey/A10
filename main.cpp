#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

// Custom exception classes
class invalidMonth : public runtime_error {
public:
    invalidMonth(const string& message) : runtime_error(message) {}
};

class invalidDay : public runtime_error {
public:
    invalidDay(const string& message) : runtime_error(message) {}
};

class invalidYear : public runtime_error {
public:
    invalidYear(const string& message) : runtime_error(message) {}
};

// Helper functions
bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int maxDaysInMonth(int month, int year) {
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    if (month < 1 || month > 12) {
        return -1; // Invalid month
    }
    
    // Check for leap year in February
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    
    return daysInMonth[month - 1];
}

void validateDate(int month, int day, int year) {
    // Validate month
    if (month < 1 || month > 12) {
        throw invalidMonth("Error: invalid month");
    }
    
    // Validate year
    if (year < 1) {
        throw invalidYear("Error: invalid year");
    }
    
    // Validate day
    int maxDays = maxDaysInMonth(month, year);
    if (day < 1 || day > maxDays) {
        string monthStr[] = {"January", "February", "March", "April",
                           "May", "June", "July", "August",
                           "September", "October", "November", "December"};
        
        string message = "Error: invalid day";
        
        // Add specific message for February leap year cases
        if (month == 2) {
            if (isLeapYear(year)) {
                message += " for February";
            } else {
                message += " for February (" + to_string(year) + " is not a leap year)";
            }
        } else {
            message += " for " + monthStr[month - 1];
        }
        
        throw invalidDay(message);
    }
}

string monthName(int month) {
    string months[] = {"January", "February", "March", "April",
                      "May", "June", "July", "August",
                      "September", "October", "November", "December"};
    
    if (month < 1 || month > 12) {
        return "";
    }
    
    return months[month - 1];
}

int main() {
    int m, d, y;
    char dash;
    
    cout << "Enter date of birth (M-DD-YYYY): ";
    
    try {
        cin >> m >> dash >> d >> dash >> y;
        
        validateDate(m, d, y);
        
        cout << "Date of birth: " << monthName(m) << " " << d << ", " << y << endl;
    }
    catch (const invalidMonth& e) {
        cout << "Exception: invalidMonth -- " << m << " is not a valid month." << endl;
    }
    catch (const invalidDay& e) {
        cout << "Exception: invalidDay -- " << e.what() << endl;
    }
    catch (const invalidYear& e) {
        cout << "Exception: invalidYear -- " << e.what() << endl;
    }
    
    return 0;
}
