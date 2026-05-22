#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsBankClient.h"
#include"clsUser.h"
using namespace std;

class clsLoginRegisterScreen:protected	clsScreen
{
private:
       static void _LoginRegisterData(clsUser::stLoginRegister Client)
        {
           cout << setw(17) << left << ""
               << "| " << setw(20) << left << Client.DateTime
               << "| " << setw(15) << left << Client.UserName
               << "| " << setw(12) << left << Client.Password
               << "| " << setw(12) << left << Client.Permission;
        }
public:
    static void ShowLoginRegistersScreen()
    {
        if (!CheckAccessRights(clsUser::pLoginRegister))return;
        vector<clsUser::stLoginRegister>vRegisters = clsUser::_GetLoginRegisters();

        string Title = "\t  Login Register List Screen";
        string SubTitle = "\t    (" + to_string(vRegisters.size()) + ") Client(s).";

        _DrawScreenHeader(Title, SubTitle);

        cout << setw(25) << left << ""
            << "\n\t\t_______________________________________________________"
            << "__________________________\n"
            << endl;

        cout << setw(17) << ""
            << "| " << left << setw(20) << "Date"
            << "| " << left << setw(15) << "Username"
            << "| " << left << setw(12) << "Password"
            << "| " << left << setw(12) << "Permission";

        cout << setw(25) << left << ""
            << "\n\t\t_______________________________________________________"
            << "__________________________\n"
            << endl;



        if (vRegisters.size() == 0)
            cout << "\t\t\t\tNo Clients Available In the System!";
        else

            for (clsUser::stLoginRegister& Register : vRegisters)
            {
                _LoginRegisterData(Register);
                cout << endl;
            }

        cout << setw(25) << left << "" << "\n\t\t_______________________________________________________";
        cout << "__________________________\n" << endl;
    }
};

