#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsBankClient.h"
#include"clsInputValidate.h"

using namespace std;

class clsDeleteClientScreen : protected clsScreen
{
private:
    static void _PrintClient(clsBankClient Client)
    {
        cout << endl;
        cout << setw(33) << left << "" << "\tClient Card: \033[1;91m" << Client.FullName() << "\033[0m\n";
        cout << setw(33) << left << "" << "\033[1;93m\t====================================\033[0m\n";
        cout << setw(33) << left << "" << "\tAcc. Number: " << "\033[40;92m" << Client.AccountNumber() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tPassword   : " << "\033[40;91m" << Client.PinCode << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tFirst Name : " << "\033[40;91m" << Client.FirstName << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tLast Name  : " << "\033[40;91m" << Client.LastName << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tFull Name  : " << "\033[40;91m" << Client.FullName() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tEmail      : " << "\033[40;91m" << Client.Email << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tPhone      : " << "\033[40;91m" << Client.Phone << "\033[0m" << endl;        
        cout << setw(33) << left << "" << "\tBalance    : " << "\033[40;91m" << Client.AccountBalance << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\033[1;93m\t====================================\033[0m\n";
    }

public:
    static void ShowDeleteClientScreen()
    {
        if (!CheckAccessRights(clsUser::enPermissions::pDeleteClient))
        {
            return;
        }

        PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

        string Title = "\t           Delete Client Screen          ";
        _DrawScreenHeader(Title);

        string AccountNumber = "";

        cout << setw(33) << left << "" << "\033[1;31m\tPlease Enter Account Number: \033[0m";
        cout << "\033[1;92m"; AccountNumber = clsInputValidate::ReadString(); cout << "\033[1;0m";

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << endl;
            cout << setw(33) << left << "" << "\033[1;91m\a\tAccount number was not found,\033[0m\n";
            cout << setw(33) << left << "" << "\033[1;93m\tEnter another one: \033[0m";

            cout << "\033[1;92m"; AccountNumber = clsInputValidate::ReadString(); cout << "\033[1;0m";
        }

        clsBankClient Client1 = clsBankClient::Find(AccountNumber);
        _PrintClient(Client1);

        cout << endl;
        cout << setw(33) << left << "" << "\033[1;31m\tDo you want to delete this client?\033[0m[Y/N]: ";
        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {
            if (Client1.Delete())
            {
                cout << "\n";
                cout << setw(33) << left << "" << "\033[1;41m\t   Client Deleted Successfully...   \033[0m";
                PlaySound(TEXT("mixkit-cartoon-toy-whistle-616.wav"), NULL, SND_ASYNC);
                system("pause>0");
                cout << "\n";
                _PrintClient(Client1);
            }
            else
            {
                cout << "\n";
                cout << setw(33) << left << "" << "\033[1;31m\tError! Client Was not Deleted\033[0m\n";
            }
        }
    }
};

