#include <iostream>
#include <string>

using namespace std;

class Character
{
public:
    virtual string getAbility() = 0;
    virtual ~Character() {}
};

class Mario : public Character
{
public:
    string getAbility()
    {
        return "Mario";
    }
};

class CharacterDecorator : public Character
{
protected:
    Character *character;

public:
    CharacterDecorator(Character *c)
    {
        this->character = c;
    }
};

class HeightUp : public CharacterDecorator
{
public:
    HeightUp(Character *c) : CharacterDecorator(c) {}
    string getAbility()
    {
        return character->getAbility() + " with Height Up";
    }
};

class GunPower : public CharacterDecorator
{
public:
    GunPower(Character *c) : CharacterDecorator(c) {}
    string getAbility()
    {
        return character->getAbility() + " with Gun Power";
    }
};

class StarPowerUp : public CharacterDecorator
{
public:
    StarPowerUp(Character *c) : CharacterDecorator(c) {}
    string getAbility()
    {
        return character->getAbility() + " with Star Power Up";
    }
};

int main()
{
    // Create a basic Mario character.
    Character *mario = new Mario();
    cout << "Basic Character: " << mario->getAbility() << endl;

    // Decorate Mario with a HeightUp power-up.
    mario = new HeightUp(mario);
    cout << "After HeightUp: " << mario->getAbility() << endl;

    // Decorate Mario further with a GunPowerUp.
    mario = new GunPower(mario);
    cout << "After GunPowerUp: " << mario->getAbility() << endl;

    // Finally, add a StarPowerUp decoration.
    mario = new StarPowerUp(mario);
    cout << "After StarPowerUp: " << mario->getAbility() << endl;

    delete mario;

    return 0;
}