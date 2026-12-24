#include <iostream>
#include <thread>
#include <chrono>
using namespace std;

const int WORK_SECONDS = 5;       // 25 * 60 in the real app
const int BREAK_SECONDS = 3;      // 5 * 60 in the real app
const int SESSIONS = 4;           // Number of sessions
const int LONG_BREAK_SECONDS = 6; // For long break sessions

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
    cout << seconds << endl;
} // prints one time, like 01:05

void countdown(int totalSeconds)
{
    while (totalSeconds >= 0)
    {
        printClock(totalSeconds);
        this_thread::sleep_for(chrono::seconds(1));
        totalSeconds--;
    }

    cout << "Time's up!" << endl;
} // runs the loop, calls printClock

int main()
{
    for (int i = 0; i < SESSIONS; i++)
    {
        cout << "Session " << i + 1 << " of " << SESSIONS << endl;
        cout << "Work!" << endl;
        countdown(WORK_SECONDS);
        if (i == SESSIONS - 1)
        {
            cout << "LONG BREAK!" << endl;
            countdown(LONG_BREAK_SECONDS);
        }
        else
        {
            cout << "Break!" << endl;
            countdown(BREAK_SECONDS);
        }
    }

    return 0;
}