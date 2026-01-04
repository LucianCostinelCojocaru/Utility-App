#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <iomanip>
#include <limits>

using namespace std;

struct Product {
    int code;
    string name;
    string category;
    double price;
    int stock;
};

class Inventory {
private:
    map<int, Product> products;

public:
    Inventory() {
        products[110] = {110, "Herbal Tea", "Hot Drinks", 1.75, 4};
        products[111] = {111, "Americano", "Hot Drinks", 2.10, 3};
        products[210] = {210, "Sparkling Water", "Cold Drinks", 1.20, 5};
        products[211] = {211, "Lemonade", "Cold Drinks", 1.35, 5};
        products[310] = {310, "Protein Bar", "Health Snacks", 1.90, 6};
        products[311] = {311, "Dried Fruit", "Health Snacks", 1.50, 6};
        products[312] = {312, "Mixed Nuts", "Health Snacks", 2.00, 4};
    }

    void displayMenu() const {
        cout << "\n====== AVAILABLE ITEMS ======\n";
        string lastCategory;
        for (const auto &pair : products) {
            const Product &p = pair.second;
            if (p.category != lastCategory) {
                lastCategory = p.category;
                cout << "\n-- " << lastCategory << " --\n";
            }
            cout << p.code << " : " << p.name
                 << " (£" << fixed << setprecision(2) << p.price << ")"
                 << "  Stock: " << p.stock << "\n";
        }
        cout << "\nEnter product code (0 to finish): ";
    }

    bool exists(int code) const {
        return products.find(code) != products.end();
    }

    bool inStock(int code) const {
        auto it = products.find(code);
        if (it == products.end()) return false;
        return it->second.stock > 0;
    }

    double getPrice(int code) const {
        auto it = products.find(code);
        if (it == products.end()) return 0.0;
        return it->second.price;
    }

    string getName(int code) const {
        auto it = products.find(code);
        if (it == products.end()) return "";
        return it->second.name;
    }

    string getCategory(int code) const {
        auto it = products.find(code);
        if (it == products.end()) return "";
        return it->second.category;
    }

    void reduceStock(int code) {
        auto it = products.find(code);
        if (it != products.end() && it->second.stock > 0) {
            it->second.stock--;
        }
    }

    string suggestionFor(int code) const {
        string cat = getCategory(code);
        if (cat == "Hot Drinks") return "Suggestion: Add a Protein Bar (£1.90)";
        if (cat == "Cold Drinks") return "Suggestion: Try Dried Fruit (£1.50)";
        if (cat == "Health Snacks") return "Suggestion: Pair with Sparkling Water (£1.20)";
        return "";
    }
};

bool readInt(int &out) {
    string line;
    if (!getline(cin, line)) return false;
    try {
        size_t pos;
        int val = stoi(line, &pos);
        if (pos != line.size()) return false;
        out = val;
        return true;
    } catch (...) {
        return false;
    }
}

bool readDouble(double &out) {
    string line;
    if (!getline(cin, line)) return false;
    try {
        size_t pos;
        double val = stod(line, &pos);
        if (pos != line.size()) return false;
        out = val;
        return true;
    } catch (...) {
        return false;
    }
}

int main() {
    Inventory inv;
    double balance = 0.0;

    cout << "Insert money (£): ";
    while (true) {
        if (!readDouble(balance) || balance <= 0.0) {
            cout << "Invalid amount. Please enter a positive number (e.g. 2.50): ";
            continue;
        }
        break;
    }

    bool sessionActive = true;
    while (sessionActive) {
        inv.displayMenu();

        int code;
        if (!readInt(code)) {
            cout << "Invalid entry. Please enter a numeric product code.\n";
            continue;
        }

        if (code == 0) {
            break; 
        }

        if (!inv.exists(code)) {
            cout << "No product matches that code. Try again.\n";
            continue;
        }

        if (!inv.inStock(code)) {
            cout << "Sorry, " << inv.getName(code) << " is out of stock.\n";
            continue;
        }

        double price = inv.getPrice(code);
        if (balance + 1e-9 < price) { 
            double needed = price - balance;
            cout << "Insufficient balance. You need an additional £"
                 << fixed << setprecision(2) << needed << ".\n";
            cout << "Would you like to add more money? (y/n): ";
            string resp;
            getline(cin, resp);
            if (!resp.empty() && (resp[0] == 'y' || resp[0] == 'Y')) {
                cout << "Enter additional amount (£): ";
                double extra;
                if (!readDouble(extra) || extra <= 0.0) {
                    cout << "Invalid amount. Returning to menu.\n";
                    continue;
                }
                balance += extra;
                cout << "New balance: £" << fixed << setprecision(2) << balance << "\n";
                if (balance + 1e-9 < price) {
                    cout << "Still insufficient funds for this item.\n";
                    continue;
                }
            } else {
                continue;
            }
        }

        inv.reduceStock(code);
        cout << "\nDispensing: " << inv.getName(code) << "\n";
        balance -= price;
        cout << "Remaining balance: £" << fixed << setprecision(2) << balance << "\n";

        string suggestion = inv.suggestionFor(code);
        if (!suggestion.empty()) {
            cout << suggestion << "\n";
        }

        cout << "Would you like another item? (y/n): ";
        string more;
        getline(cin, more);
        if (!more.empty() && (more[0] == 'n' || more[0] == 'N')) {
            sessionActive = false;
        }
    }

    cout << "\nReturning change: £" << fixed << setprecision(2) << balance << "\n";
    cout << "Transaction complete. Thank you.\n";
    return 0;
}
