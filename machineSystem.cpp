#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Product {
public:
    string code;
    string name;
    string category;
    double price;
    int stock;

    Product(string c, string n, string cat, double p, int s)
        : code(c), name(n), category(cat), price(p), stock(s) {}
};

class Machine {
private:
    vector<Product> list;
public:
    Machine() {
        list.push_back(Product("D1", "Orange Juice", "Cold Drinks", 1.80, 4));
        list.push_back(Product("D2", "Sparkling Water", "Cold Drinks", 1.20, 5));
        list.push_back(Product("H1", "Hot Chocolate", "Hot Drinks", 2.10, 5));
        list.push_back(Product("H2", "Green Tea", "Hot Drinks", 1.70, 4));
        list.push_back(Product("S1", "Granola Bar", "Snacks", 1.30, 5));
        list.push_back(Product("S2", "Salted Nuts", "Snacks", 1.50, 5));
        list.push_back(Product("S3", "Protein Bites", "Snacks", 1.90, 4));
    }

    void display() {
        string c = "";
        cout << "\n===== VENDING MACHINE MENU =====\n";
        for (auto &p : list) {
            if (p.category != c) {
                c = p.category;
                cout << "\n-- " << c << " --\n";
            }
            cout << p.code << " - " << p.name << " (GBP " << p.price << ")  Stock: " << p.stock << "\n";
        }
        cout << "\nEnter code or 0 to finish: ";
    }

    bool codeValid(string code) {
        for (auto &p : list) {
            if (p.code == code) return true;
        }
        return false;
    }

    Product* getProduct(string code) {
        for (auto &p : list) {
            if (p.code == code) return &p;
        }
        return nullptr;
    }

    string suggestion(string category) {
        if (category == "Hot Drinks") return "Suggestion: Granola Bar (GBP 1.30)";
        if (category == "Cold Drinks") return "Suggestion: Salted Nuts (GBP 1.50)";
        if (category == "Snacks") return "Suggestion: Sparkling Water (GBP 1.20)";
        return "";
    }
};

int main() {
    Machine m;
    double money;
    cout << "Insert money (GBP): ";
    cin >> money;

    bool active = true;
    while (active) {
        m.display();
        string input;
        cin >> input;

        if (input == "0") {
            active = false;
            break;
        }

        if (!m.codeValid(input)) {
            cout << "Invalid code.\n";
            continue;
        }

        Product* p = m.getProduct(input);

        if (p->stock <= 0) {
            cout << "Item unavailable.\n";
            continue;
        }

        if (money < p->price) {
            cout << "Insufficient funds.\n";
            continue;
        }

        p->stock--;
        money -= p->price;

        cout << "\nDispensing: " << p->name << "\n";
        cout << "Remaining balance: GBP " << money << "\n";
        cout << m.suggestion(p->category) << "\n";

        char again;
        cout << "Buy another item? (y/n): ";
        cin >> again;
        if (again == 'n' || again == 'N') active = false;
    }

    cout << "\nReturning change: GBP " << money << "\n";
    cout << "Thank you for using the machine.\n";
    return 0;
}
