#include <iostream>
using namespace std;

/*============================
      Command Pattern Components
=============================*/

class Command
{
public:
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual ~Command() {}
};

// Receiver class

class Light
{
public:
    void on()
    {
        cout << "Light is ON" << endl;
    }
    void off()
    {
        cout << "Light is OFF" << endl;
    }
};

class Fan
{
public:
    void on()
    {
        cout << "Fan is ON" << endl;
    }
    void off()
    {
        cout << "Fan is OFF" << endl;
    }
};

// Concrete Command for Light
class LightCommand : public Command
{
private:
    Light *light;

public:
    LightCommand(Light *l)
    {
        light = l;
    }
    void execute() override
    {
        light->on();
    }
    void undo() override
    {
        light->off();
    }
};

// Concrete Command for Fan
class FanCommand : public Command
{
private:
    Fan *fan;

public:
    FanCommand(Fan *f)
    {
        fan = f;
    }

    void execute() override
    {
        fan->on();
    }
    void undo() override
    {
        fan->off();
    }
};

// Invoker class

class RemoteController
{
private:
    static const int numButtons = 4;
    Command *buttons[numButtons];
    bool buttonPressed[numButtons];

public:
    RemoteController()
    {
        for (int i = 0; i < 4; i++)
        {
            buttons[i] = nullptr;
            buttonPressed[i] = false;
        }
    }

    void setCommand(int idx, Command *cmd)
    {
        if (idx >= 0 && idx < numButtons)
        {
            if (buttons[idx] != nullptr)
            {
                delete buttons[idx];
            }
            buttons[idx] = cmd;
            buttonPressed[idx] = false;
        }
    }

    void pressButton(int idx)
    {
        if (idx >= 0 && idx < numButtons && buttons[idx] != nullptr)
        {
            if (buttonPressed[idx] == false)
            {
                buttons[idx]->execute();
            }
            else
            {
                buttons[idx]->undo();
            }
            buttonPressed[idx] = !buttonPressed[idx];
        }
        else
        {
            cout << "No command assigned at button " << idx << endl;
        }
    }
    ~RemoteController()
    {
        for (int i = 0; i < 4; i++)
        {
            if (buttons[i] != NULL)
                delete buttons[i];
        }
    }
};

int main()
{
    Light *livingRoomLight = new Light();
    Fan *ceilingFan = new Fan();

    RemoteController *remote = new RemoteController();

    remote->setCommand(0, new LightCommand(livingRoomLight));
    remote->setCommand(1, new FanCommand(ceilingFan));

    // Simulate button presses (toggle behavior)

    cout << "-- Toggling Light Button--" << endl;
    remote->pressButton(0);
    remote->pressButton(0);

    cout << "-- Toggling Fan Button--" << endl;

    remote->pressButton(1);
    remote->pressButton(1);

    // Pressing unassigned Button
    cout << "Pressing Unassigned Button " << endl;
    remote->pressButton(2);

    // Clean up

    delete remote;
    delete livingRoomLight;
    delete ceilingFan;

    return 0;
}