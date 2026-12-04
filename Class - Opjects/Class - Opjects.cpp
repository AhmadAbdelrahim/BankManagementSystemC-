#include <iostream>
#include "clsLoginScreen.h"

using namespace std;

int main()
{
    //system("color f0");

    while (true)
    {
        if (!clsLoginScreen::ShowLoginScreen())
        {
            break;
        }
    }

    system("pause>0");

    return 0;
}