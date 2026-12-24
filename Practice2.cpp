#include <iostream>
using namespace std;

const int WORK_SECONDS = 5;
const int BREAK_SECONDS = 3;
const int LONG_BREAK_SECONDS = 6;
const int SESSIONS = 4;

enum class Mode
{
    Work,
    Break,
    LongBreak
};

struct Timer
{
    Mode currMode = Mode::Work;
    int secondsLeft = WORK_SECONDS;
    bool running = false;
    int FinSess = 0;
};

void nextMode(Timer &t)
{
    if (t.currMode == Mode::Work)
    {
        t.FinSess += 1;
        if (t.FinSess % SESSIONS == 0)
        {
            t.currMode = Mode::LongBreak;
            t.secondsLeft = LONG_BREAK_SECONDS;
        }
        else
        {
            t.currMode = Mode::Break;
            t.secondsLeft = BREAK_SECONDS;
        }
    }
    else
    {
        t.currMode = Mode::Work;
        t.secondsLeft = WORK_SECONDS;
    }
}

void toggle(Timer &t)
{
    t.running = !t.running;
}

void tick(Timer &t)
{
    if (t.running && t.secondsLeft > 0)
    {
        t.secondsLeft = t.secondsLeft - 1;
    }
}

void printClock(int totalSeconds)
{
    int minutes = totalSeconds / 60;
    int seconds = totalSeconds % 60;
    if (minutes < 10)
    {
        cout << "0";
    }
    cout << minutes << ":";
    if (seconds < 10)
    {
        cout << "0";
    }
    cout << seconds;
} // prints one time, like 01:05

void printTimer(Timer t)
{
    if (t.currMode == Mode::Work)
    {
        cout << "WORK ";
    }
    else if (t.currMode == Mode::Break)
    {
        cout << "BREAK ";
    }
    else
        cout << "LONG BREAK ";
    printClock(t.secondsLeft);
    if (!t.running)
    {
        cout << " (paused)";
    }
    cout << endl;
}

int main()
{
    Timer t;
    toggle(t);
    printTimer(t);

    for (int i = 0; i < 8; i++)
    {
        nextMode(t);
        printTimer(t);
    }
    return 0;
}