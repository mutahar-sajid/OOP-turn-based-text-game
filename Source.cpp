#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const string SAVE_FILE = "battlequest_save.txt";
const int SPECIAL_COST = 30;
const int MAX_ENERGY = 100;

int readInt(const string& prompt) {
    int value;
    cout << prompt;
    if (!(cin >> value)) {
        cin.clear();
        cin.ignore(1000, '\n');
        throw "Please enter a valid number.";
    }
    return value;
}

bool askYesNo(const string& prompt) {
    char ans;
    while (true) {
        cout << prompt;
        cin >> ans;
        if (ans == 'y' || ans == 'Y') return true;
        if (ans == 'n' || ans == 'N') return false;
        cout << "  ! Please type y or n.\n";
    }
}
class Weapon {
    string name;
    int bonus;
public:
    Weapon(string name, int bonus) : name(name), bonus(bonus) {}
    string getName() const { return name; }
    int getBonus() const { return bonus; }
};

class Potion {
    int healAmount;
public:
    Potion(int healAmount = 40) : healAmount(healAmount) {}
    int getHealAmount() const { return healAmount; }
};

class Inventory {
    Potion potions[10];
    int count;
public:
    Inventory() : count(0) {}

    void addPotion(const Potion& p) {
        if (count < 10) potions[count++] = p;
    }

    Potion usePotion() {
        if (count == 0) throw "You have no potions left!";
        return potions[--count];
    }

    int getPotionCount() const { return count; }
};
class Fighter {
protected:
    string name;
    int health;
    int maxHealth;
public:
    Fighter(string name, int maxHealth) : name(name), health(maxHealth), maxHealth(maxHealth) {
    }
    virtual ~Fighter() {}

	virtual int attack() const = 0; // Pure virtual function

    void takeDamage(int amount) {
        health -= amount;
        if (health < 0) health = 0;
    }

    void heal(int amount) {
        health += amount;
        if (health > maxHealth) health = maxHealth;
    }

    bool isAlive() const { return health > 0; }
    string getName() const { return name; }
    int getHealth() const { return health; }
    int getMaxHealth() const { return maxHealth; }
};

class Character : public Fighter {
protected:
    int level;
    int energy;
    Weapon weapon;
    Inventory inventory;

    int calcDamage(int base) const {
        return base + level * 2 + weapon.getBonus();
    }
public:
    Character(string name, int baseHP, int level, Weapon weapon) : Fighter(name, baseHP + (level - 1) * 15),level(level), energy(50), weapon(weapon) {
    }

    virtual int specialAttack() = 0;
    virtual string getClassName() const = 0;

    void gainEnergy(int amount) {
        energy += amount;
        if (energy > MAX_ENERGY) energy = MAX_ENERGY;
    }

    void spendEnergy(int amount) {
        if (energy < amount) 
            throw "Not enough energy!";
        energy -= amount;
    }

    void usePotion() {
        Potion p = inventory.usePotion();
        heal(p.getHealAmount());
        cout << "  " << name << " drinks a potion and heals " << p.getHealAmount() << " HP.\n";
    }

    void addPotion() { inventory.addPotion(Potion()); }

    void levelUp() {
        level++;
        maxHealth += 15;
        health = maxHealth;
    }

    int getLevel() const { return level; }
    int getEnergy() const { return energy; }
    int getPotionCount() const { return inventory.getPotionCount(); }

    void showStats() const {
        cout << "\n--- " << name << " the " << getClassName() << " ---\n"
            << "Level " << level << " | HP " << health << "/" << maxHealth
            << " | Energy " << energy << "/" << MAX_ENERGY << "\n"
            << "Weapon: " << weapon.getName() << " (+" << weapon.getBonus() << " dmg)"
            << " | Potions: " << inventory.getPotionCount() << "\n";
    }
};

class Warrior : public Character {
public:
    Warrior(string name, int level)
        : Character(name, 120, level, Weapon("Iron Sword", 3)) {
    }

    int attack() const override {
        cout << "  " << name << " slashes with the " << weapon.getName() << "!\n";
        return calcDamage(12);
    }
    int specialAttack() override {
        spendEnergy(SPECIAL_COST);
        cout << "  " << name << " uses POWER STRIKE!\n";
        return calcDamage(12) * 2;
    }
    string getClassName() const override { return "Warrior"; }
};

class Mage : public Character {
public:
    Mage(string name, int level)
        : Character(name, 80, level, Weapon("Oak Staff", 2)) {
    }

    int attack() const override {
        cout << "  " << name << " fires a magic bolt from the " << weapon.getName() << "!\n";
        return calcDamage(10);
    }
    int specialAttack() override {
        spendEnergy(SPECIAL_COST);
        cout << "  " << name << " casts FIREBALL!\n";
        return calcDamage(30);
    }
    string getClassName() const override { return "Mage"; }
};

class Archer : public Character {
public:
    Archer(string name, int level)
        : Character(name, 100, level, Weapon("Short Bow", 2)) {
    }

    int attack() const override {
        cout << "  " << name << " shoots an arrow from the " << weapon.getName() << "!\n";
        return calcDamage(10);
    }
    int specialAttack() override {
        spendEnergy(SPECIAL_COST);
        cout << "  " << name << " uses DOUBLE SHOT!\n";
        return calcDamage(10) * 2;
    }
    string getClassName() const override { return "Archer"; }
};

class Enemy : public Fighter {
protected:
    int damage;
public:
    Enemy(string name, int health, int damage)
        : Fighter(name, health), damage(damage) {
    }
};

class Goblin : public Enemy {
public:
    Goblin(int round) : Enemy("Goblin", 40 + round * 25, 6 + round * 3) {}
    int attack() const override {
        cout << "  The Goblin stabs with a rusty dagger!\n";
        return damage;
    }
};

class Orc : public Enemy {
public:
    Orc(int round) : Enemy("Orc", 70 + round * 35, 10 + round * 4) {}
    int attack() const override {
        cout << "  The Orc swings a heavy club!\n";
        return damage;
    }
};

class Dragon : public Enemy {
public:
    Dragon(int round) : Enemy("Dragon", 110 + round * 45, 14 + round * 6) {}
    int attack() const override {
        cout << "  The Dragon breathes FIRE!\n";
        return damage;
    }
};

struct SaveData {
    string name, heroClass;
    int victories, potions;
};

class SaveManager {
    string fileName;
public:
    SaveManager(string fileName) : fileName(fileName) {}

    bool saveExists() const {
        ifstream file(fileName);
        return file.good();
    }

    void save(const Character& hero, int victories) const {
        ofstream file(fileName);
        if (!file) throw "Could not open file for saving.";
        file << "BATTLEQUEST\n"
            << hero.getName() << "\n"
            << hero.getClassName() << "\n"
            << victories << "\n"
            << hero.getPotionCount() << "\n";
    }

    SaveData load() const {
        ifstream file(fileName);
        if (!file) throw "No save file found.";

        string header;
        SaveData data;
        getline(file, header);
        getline(file, data.name);
        getline(file, data.heroClass);
        file >> data.victories >> data.potions;

        if (!file || header != "BATTLEQUEST" || data.victories < 0 || data.potions < 0) {
            throw "Save file is damaged or invalid.";
        }
        return data;
    }
};
class Game {
    Character* hero;
    int victories;
    SaveManager saveManager;

    Character* createHero(const string& heroClass, const string& name, int level) const {
        if (heroClass == "Warrior") return new Warrior(name, level);
        if (heroClass == "Mage")    return new Mage(name, level);
        if (heroClass == "Archer")  return new Archer(name, level);
        throw "Unknown hero class.";
    }

    Enemy* createEnemy() const {
        int step = victories % 5;
        int round = victories / 5;
        if (step < 2) return new Goblin(round);
        if (step < 4) return new Orc(round);
        return new Dragon(round);
    }

    void startNewGame() {
        string name;
        cout << "\nName your hero: ";
        getline(cin >> ws, name);

        cout << "1. Warrior (120 HP)\n2. Mage (80 HP)\n3. Archer (100 HP)\n";
        int choice = readInt("Choose your class: ");

        string heroClass;
        if (choice == 1)      heroClass = "Warrior";
        else if (choice == 2) heroClass = "Mage";
        else if (choice == 3) heroClass = "Archer";
        else throw "Please choose 1, 2 or 3.";

        hero = createHero(heroClass, name, 1);
        victories = 0;
        hero->addPotion();
        hero->addPotion();
        cout << "Welcome, " << name << " the " << heroClass << "!\n";
    }

    void loadGame() {
        try {
            SaveData data = saveManager.load();
            int level = 1 + data.victories / 2;
            hero = createHero(data.heroClass, data.name, level);
            victories = data.victories;
            for (int i = 0; i < data.potions; i++) hero->addPotion();
            cout << "Welcome back, " << data.name << "!\n";
        }
        catch (const char* msg) {
            delete hero;
            hero = nullptr;
            cout << "  ! Could not load save: " << msg << " Starting new game.\n";
        }
    }
    void strike(Fighter& attacker, Fighter& target) {
        int dmg = attacker.attack();
        target.takeDamage(dmg);
        cout << "  " << target.getName() << " takes " << dmg << " damage.\n";
    }

    void heroTurn(Enemy& enemy) {
        while (true) {
            try {
                cout << "\n1. Attack (+10 energy)  2. Special (" << SPECIAL_COST << " energy)  3. Potion\n";
                int choice = readInt("Your move: ");

                if (choice == 1) {
                    strike(*hero, enemy);
                    hero->gainEnergy(10);
                }
                else if (choice == 2) {
                    int dmg = hero->specialAttack();
                    enemy.takeDamage(dmg);
                    cout << "  " << enemy.getName() << " takes " << dmg << " damage.\n";
                }
                else if (choice == 3) {
                    hero->usePotion();
                }
                else {
                    throw "Please choose 1, 2 or 3.";
                }
                return;
            }
            catch (const char* msg) {
                cout << "  ! " << msg << "\n";
            }
        }
    }

    bool fight() {
        Enemy* enemy = createEnemy();
        cout << "\n*** Enemy ahead: " << enemy->getName() << "! ***\n";

        while (hero->isAlive() && enemy->isAlive()) {
            cout << "\n" << hero->getName() << " HP: " << hero->getHealth() << "/" << hero->getMaxHealth()
                << " | Energy: " << hero->getEnergy() << " | Potions: " << hero->getPotionCount() << "\n";
            cout << enemy->getName() << " HP: " << enemy->getHealth() << "/" << enemy->getMaxHealth() << "\n";

            heroTurn(*enemy);
            if (enemy->isAlive()) strike(*enemy, *hero);
        }

        bool won = hero->isAlive();
        if (!won) {
            cout << "\n*** " << hero->getName() << " was defeated by the " << enemy->getName() << "! ***\n"
                << "Victories: " << victories << "\n";
        }
        else {
            victories++;
            cout << "\n*** Victory! Total victories: " << victories << " ***\n";
            hero->heal(15);
            if (victories % 2 == 0) {
                hero->levelUp();
                hero->addPotion();
                cout << "  LEVEL UP! Now level " << hero->getLevel() << " with a new potion!\n";
            }
            saveManager.save(*hero, victories);
        }

        delete enemy;
        return won;
    }

public:
    Game() : hero(nullptr), victories(0), saveManager(SAVE_FILE) {}
    ~Game() { delete hero; }

    void run() {
        cout << "==============================\n"
            << "        BATTLE QUEST\n"
            << "==============================\n";

        if (saveManager.saveExists() && askYesNo("Saved game found. Continue? (y/n): ")) {
            loadGame();
        }
        while (!hero) {
            try {
                startNewGame();
            }
            catch (const char* msg) {
                cout << "  ! " << msg << "\n";
            }
        }

        bool running = true;
        while (running) {
            try {
                cout << "\n1. Fight next enemy\n2. Show hero\n3. Save and quit\n";
                int choice = readInt("Choose: ");

                if (choice == 1)      running = fight();
                else if (choice == 2) hero->showStats();
                else if (choice == 3) {
                    saveManager.save(*hero, victories);
                    cout << "Game saved. Goodbye!\n";
                    running = false;
                }
                else {
                    throw "Please choose 1, 2 or 3.";
                }
            }
            catch (const char* msg) {
                cout << "  ! " << msg << "\n";
            }
        }
    }
};

int main() {
    Game game;
    game.run();
    return 0;
}