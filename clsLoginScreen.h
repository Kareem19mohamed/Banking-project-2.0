#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include <iomanip>
#include "clsMainScreen.h"
#include "Global.h"

class clsLoginScreen :protected clsScreen
{

private:

    static  bool _Login()
    {
        bool LoginFaild = false;
        short count = 3;
        string Username, Password;
        do
        {


            cout << "Enter Username? ";
            cin >> Username;

            cout << "Enter Password? ";
            cin >> Password;

            CurrentUser = clsUser::Find(Username, Password);

            LoginFaild = CurrentUser.IsEmpty();

            if (LoginFaild)
            {
                cout << "\nInvlaid Username/Password!\n\n";
                count--;
                cout << "\You have "<<count<<" Trials to login\n\n";
                if (count == 0)
                {
                    cout << "\n You are locked after 3 failed trials\n\n";
                    return false;
                }
            }
        } while (LoginFaild);
        CurrentUser.RegisterLogin();
        clsMainScreen::ShowMainMenue();

    }

public:


    static bool ShowLoginScreen()
    {
        system("cls");
        _DrawScreenHeader("\t  Login Screen");
        return _Login();

    }

};

