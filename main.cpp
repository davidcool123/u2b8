#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

enum class HeroClass  { Warrior, Mage, Ranger };
enum class EnemyType  { Goblin, Skeleton, Troll, Dragon };
enum class BattleResult { Victory, Defeat, Ongoing };

struct Hero {
    string    name;
    HeroClass heroClass;
    int       hp;
    int       maxHP;
    int       attack;
    int       level;
};

struct Enemy {
    string    name;
    EnemyType type;
    int       hp;
    int       maxHP;
    int       attack;
};

string heroClassName(HeroClass c);
string enemyTypeName(EnemyType t);
void   printHero(const Hero &h);
void   printEnemy(const Enemy &e);
void   printParty(const vector<Hero> &party);
void   takeDamage(Hero &h, int dmg);
void   takeDamage(Enemy &e, int dmg);
bool   isAlive(const Hero &h);
bool   isAlive(const Enemy &e);
int    rollDice(int sides);
int    calcDamage(int baseAttack);
Hero   createHero(string name, HeroClass cls);
Enemy  createEnemy(string name, EnemyType type);
BattleResult fight(Hero &hero, Enemy &enemy);

string heroClassName(HeroClass c) {
    if (c == HeroClass::Warrior) return "Warrior";
    if (c == HeroClass::Mage)    return "Mage";
    if (c == HeroClass::Ranger)  return "Ranger";
    return "Unknown";
}

string enemyTypeName(EnemyType t) {
    if (t == EnemyType::Goblin)   return "Goblin";
    if (t == EnemyType::Skeleton) return "Skeleton";
    if (t == EnemyType::Troll)    return "Troll";
    if (t == EnemyType::Dragon)   return "Dragon";
    return "Unknown";
}

void printHero(const Hero &h) {
    cout << "[" << h.name << " | " << heroClassName(h.heroClass) << "]  "
         << "HP: " << h.hp << "/" << h.maxHP << "  "
         << "ATK: " << h.attack << "  "
         << "LVL: " << h.level << endl;
}

void printEnemy(const Enemy &e) {
    cout << "{" << e.name << " | " << enemyTypeName(e.type) << "}  "
         << "HP: " << e.hp << "/" << e.maxHP << "  "
         << "ATK: " << e.attack << endl;
}

void printParty(const vector<Hero> &party) {
    cout << "=== Party ===" << endl;
    for (const auto &hero : party) {
        printHero(hero);
    }
}

void takeDamage(Hero &h, int dmg) {
    h.hp -= dmg;
    if (h.hp < 0) h.hp = 0;
}

void takeDamage(Enemy &e, int dmg) {
    e.hp -= dmg;
    if (e.hp < 0) e.hp = 0;
}

bool isAlive(const Hero &h) {
    return h.hp > 0;
}

bool isAlive(const Enemy &e) {
    return e.hp > 0;
}

int rollDice(int sides) {
    return (rand() % sides) + 1;
}

int calcDamage(int baseAttack) {
    return rollDice(6) + baseAttack;
}

Hero createHero(string name, HeroClass cls) {
    Hero h;
    h.name = name;
    h.heroClass = cls;
    h.level = 1;

    if (cls == HeroClass::Warrior) {
        h.maxHP = 110;
        h.attack = 18;
    } else if (cls == HeroClass::Mage) {
        h.maxHP = 80;
        h.attack = 14;
    } else if (cls == HeroClass::Ranger) {
        h.maxHP = 90;
        h.attack = 12;
    }

    h.hp = h.maxHP;
    return h;
}

Enemy createEnemy(string name, EnemyType type) {
    Enemy e;
    e.name = name;
    e.type = type;

    if (type == EnemyType::Goblin) {
        e.maxHP = 45;
        e.attack = 7;
    } else if (type == EnemyType::Skeleton) {
        e.maxHP = 60;
        e.attack = 10;
    } else if (type == EnemyType::Troll) {
        e.maxHP = 90;
        e.attack = 14;
    } else if (type == EnemyType::Dragon) {
        e.maxHP = 130;
        e.attack = 20;
    }

    e.hp = e.maxHP;
    return e;
}

BattleResult fight(Hero &hero, Enemy &enemy) {
    cout << "\n--- " << hero.name << " vs " << enemy.name << " ---" << endl;

    int round = 1;
    while (isAlive(hero) && isAlive(enemy)) {
        cout << "Round " << round << ": ";

        int heroDmg = calcDamage(hero.attack);
        takeDamage(enemy, heroDmg);
        cout << hero.name << " deals " << heroDmg << " dmg. "
             << enemy.name << " HP: " << enemy.hp << "  |  ";

        if (!isAlive(enemy)) break;

        int enemyDmg = calcDamage(enemy.attack);
        takeDamage(hero, enemyDmg);
        cout << enemy.name << " deals " << enemyDmg << " dmg. "
             << hero.name << " HP: " << hero.hp << endl;

        round++;
    }

    cout << endl;
    if (isAlive(hero)) {
        cout << hero.name << " wins!" << endl;
        return BattleResult::Victory;
    } else {
        cout << hero.name << " is defeated." << endl;
        return BattleResult::Defeat;
    }
}


int main() {
    srand(time(0));

    vector<Hero> party;
    party.push_back(createHero("Aria",  HeroClass::Mage));
    party.push_back(createHero("Brom",  HeroClass::Warrior));
    party.push_back(createHero("Celia", HeroClass::Ranger));

    printParty(party);

    vector<Enemy> enemies;
    enemies.push_back(createEnemy("Grub",    EnemyType::Goblin));
    enemies.push_back(createEnemy("Rattler", EnemyType::Skeleton));
    enemies.push_back(createEnemy("Krag",    EnemyType::Troll));

    cout << "\n=== ENEMIES ===" << endl;
    for (int i = 0; i < enemies.size(); i++) {
        cout << "Enemy " << (i + 1) << ": ";
        printEnemy(enemies[i]);
    }

    cout << "\n========== GAUNTLET BEGINS ==========" << endl;
    printParty(party);

    int partyWins = 0;

    for (int e = 0; e < enemies.size(); e++) {
        cout << "\n*** Enemy " << (e + 1) << ": ";
        printEnemy(enemies[e]);

        for (int h = 0; h < party.size(); h++) {
            if (!isAlive(party[h])) {
                cout << party[h].name << " is already defeated — skipping." << endl;
                continue;
            }

            BattleResult result = fight(party[h], enemies[e]);
            if (result == BattleResult::Victory) {
                partyWins++;
                break;
            }
        }
    }

    cout << "\n========== GAUNTLET OVER ==========" << endl;
    printParty(party);
    cout << "Party wins: " << partyWins << " / " << enemies.size() << endl;

    if (partyWins == (int)enemies.size())
        cout << "The party clears the dungeon!" << endl;
    else
        cout << "The dungeon claims the party..." << endl;

    return 0;
}

// blehhhhhh