#include <iostream>
#include "clsScreen.h"
#include "clsPerson.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsTransferScreen :protected clsScreen
{
private:
    static void _PrintClient(clsBankClient Client)
	{
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nAcc. Number : " << Client.AccountNumber();
        cout << "\nBalance     : " << Client.AccountBalance;
        cout << "\n___________________\n";
	}
    static string _ReadAccountNumber(string massage="")
    {
        string accountnum;
        cout << massage;
        accountnum = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(accountnum))
        {
            cout << "Account  number is not found, enter another one: ";
            accountnum = clsInputValidate::ReadString();
        }
        return accountnum;
    }

    static float _ReadAmount(clsBankClient SourceClient)
    {
        float amount;
        cout << "Enter amount to transfer: ";
        amount = clsInputValidate::ReadFloatNumber();
        while (amount > SourceClient.AccountBalance)
        {
            cout << "Insufficent funds , Enter another amount ";
            amount = clsInputValidate::ReadFloatNumber();
        }
        return amount;
    }
public:
    static void ShowTransferScreen()
    {
        char c;
        _DrawScreenHeader("Transfer Screen");
        clsBankClient Source = clsBankClient::Find(_ReadAccountNumber("Enter account number to transfer From: "));
        _PrintClient(Source);
        clsBankClient destination = clsBankClient::Find(_ReadAccountNumber("Enter account number to transfer to: "));
        _PrintClient(destination);
        float amount = _ReadAmount(Source);
        cout << "Are you sure you want to perform this operation? y/n? ";
        cin >> c;
        if (toupper(c) == 'Y')
        {
            Source.Transfer(amount, destination);
            cout << "\nTrnsfer done succesfully\n";
        }
        _PrintClient(Source);
        _PrintClient(destination);
    }
};