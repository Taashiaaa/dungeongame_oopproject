#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>
using namespace std;

// Base class (abstraction)
class Character {
private:
    int health;                       // encapsulation
protected:
    string name;
public:
    Character(string n, int h) : health(h), name(n) {}
    virtual ~Character() {}
    virtual int attack() = 0;         // pure virtual function

    void takeDamage(int d) { health = health > d ? health - d : 0; }
    void heal(int h) { health = health + h > 100 ? 100 : health + h; }
    bool isAlive() { return health > 0; }
    int getHealth() { return health; }
    string getName() { return name; }
};

// Inheritance
class Player : public Character {
public:
    Player(string n) : Character(n, 100) {}
    int attack() override { return 15 + rand() % 11; }   // 15 to 25
};

class Zombie : public Character {
public:
    Zombie() : Character("Zombie", 40) {}
    int attack() override { return 5 + rand() % 8; }     // 5 to 12
};

class Dragon : public Character {
public:
    Dragon() : Character("Dragon", 70) {}
    int attack() override { return 10 + rand() % 11; }   // 10 to 20
};

// Reads 1 or 2
int readChoice() {
    int c;
    while (!(cin >> c) || c < 1 || c > 2) {
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter 1 or 2: ";
    }
    return c;
}

// Returns true if the player wins
bool fight(Player& p, Character& m, int& potions) {
    cout << "\nA " << m.getName() << " appears!\n";
    while (p.isAlive() && m.isAlive()) {
        cout << "\nYour health: " << p.getHealth() << "   "
             << m.getName() << " health: " << m.getHealth() << "\n";
        cout << "1. Attack  2. Drink potion (" << potions << " left): ";
        if (readChoice() == 1) {
            int d = p.attack();
            m.takeDamage(d);
            cout << "You hit for " << d << "\n";
        } else if (potions > 0) {
            p.heal(30);
            potions--;
            cout << "You healed 30.\n";
        } else {
            cout << "No potions left!\n";
            continue;
        }
        if (m.isAlive()) {
            int d = m.attack();          // polymorphism
            p.takeDamage(d);
            cout << m.getName() << " hits you for " << d << "\n";
        }
    }
    return p.isAlive();
}

int main() {
    srand(time(0));
    string name;
    cout << "===== DUNGEON ESCAPE =====\nYour name: ";
    cin >> name;

    Player player(name);
    Zombie zombie;
    Dragon dragon;
    int potions = 2;

    cout << "\nRoom 1: two doors. 1. Left  2. Right: ";
    if (readChoice() == 1) {
        cout << "You found an extra potion!\n";
        potions++;
    } else {
        cout << "A trap! You lose 15 health.\n";
        player.takeDamage(15);
    }

    if (fight(player, zombie, potions)) {
        cout << "\nZombie defeated! You found the key.\n";
        if (fight(player, dragon, potions)) {
            cout << "\n" << player.getName() << ", you escaped the dungeon! YOU WIN!\n";
            return 0;
        }
    }
    cout << "\nYou died. GAME OVER.\n";
    return 0;
}
