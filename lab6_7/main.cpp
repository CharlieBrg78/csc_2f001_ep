#include <iostream>
#include <string>
#include <map>
#include "treemap.h"

/* Answers (part II)

   A better interface
   Q1: with references the key and value are not copied when we call set_at / at.
       For a std::string a copy means copying the whole char array (and malloc/free
       if the string is long), so it's faster.
   Q2: operator[] returns a reference to the value stored in the node, so the = writes
       the balance directly inside the node_t.

   Complex keys and values
   Q1: 42 is converted to a double, then to an account_t with the account_t(double)
       constructor.
   Q3: map["Tyrion"] = 2 converts 2 into an account_t with the same constructor, and
       printing the value uses our operator << for account_t (same in display).
   Q4: treemap_t only uses <, == and << on the keys, and lanister_t overloads them.
*/

struct account_t {
    double balance;
    std::string note;

    account_t() : balance { 0 }, note { "" } {}
    account_t(double balance) : balance { balance }, note { "" } {}
};

std::ostream& operator<<(std::ostream& os, const account_t& account) {
    os << account.balance << "€";
    if (account.note != "")
        os << " (" << account.note << ")";
    return os;
}

struct lanister_t {
    std::string name;

    lanister_t() : name { "" } {}
    lanister_t(const char* name) : name { name } {}

    bool operator<(const lanister_t& lanister) const {
        return name < lanister.name;
    }

    bool operator==(const lanister_t& lanister) const {
        return name == lanister.name;
    }
};

std::ostream& operator<<(std::ostream& os, const lanister_t& lanister) {
    return os << lanister.name << " Lanister";
}

int main() {
    treemap_t<std::string, double>::pair_t pair { "Tyrion", 2.0 };
    std::cout << pair.key << ": " << pair.value << "€" << std::endl;

    treemap_t<std::string, double> map;
    std::string name;

    name = "Tyrion";
    map.lookup(&map.root, nullptr, &name, true);
    name = "Jaime";
    map.lookup(&map.root, nullptr, &name, true);
    name = "Cersei";
    map.lookup(&map.root, nullptr, &name, true);

    map.set_at("Tyrion", 2);
    map.set_at("Jaime", 15);
    map.set_at("Cersei", 63);
    map.set_at("Tywin", 75);
    map.set_at("Kevan", 48);
    map.set_at("Lancel", 70);
    map.set_at("Alton", 54);
    map.set_at("Martyn", 32);
    map.set_at("Willem", 6);

    std::cout << map.at("Kevan") << std::endl;

    std::cout << std::endl;
    map.display();

    std::cout << std::endl;
    for (auto it = map.begin(); it.cur != nullptr; it.next()) {
        std::cout << it.cur->key << " => " << it.cur->value << std::endl;
    }

    map["Tyrion"] = 2;
    map["Jaime"] = 15;
    map["Cersei"] = 63;
    map["Tywin"] = 75;
    map["Kevan"] = 48;
    map["Lancel"] = 70;
    map["Alton"] = 54;
    map["Martyn"] = 32;
    map["Willem"] = 6;

    std::cout << std::endl;
    for (auto& [key, value] : map) {
        std::cout << key << " => " << value << std::endl;
    }

    std::cout << std::endl;
    account_t a = 42;
    a.note = "best client ever";
    std::cout << a << std::endl;

    treemap_t<lanister_t, account_t> bank;
    bank["Tyrion"] = 2;
    bank["Jaime"] = 15;
    bank["Cersei"] = 63;
    bank["Tywin"] = 75;
    bank["Kevan"] = 48;
    bank["Lancel"] = 70;
    bank["Alton"] = 54;
    bank["Martyn"] = 32;
    bank["Willem"] = 6;

    std::cout << std::endl;
    for (auto& [key, value] : bank) {
        std::cout << key << " => " << value << std::endl;
    }
    std::cout << std::endl;
    bank.display();

    std::map<lanister_t, account_t> bank2;
    bank2["Tyrion"] = 2;
    bank2["Jaime"] = 15;
    bank2["Cersei"] = 63;
    bank2["Tywin"] = 75;
    bank2["Kevan"] = 48;
    bank2["Lancel"] = 70;
    bank2["Alton"] = 54;
    bank2["Martyn"] = 32;
    bank2["Willem"] = 6;

    std::cout << std::endl;
    for (auto& [key, value] : bank2) {
        std::cout << key << " => " << value << std::endl;
    }

    return 0;
}
