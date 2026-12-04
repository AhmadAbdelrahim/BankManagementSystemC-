#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsBankClient.h"
#include"clsInputValidate.h"

using namespace std;

class clsFindClientScreen : protected clsScreen
{
private:

    static void _PrintClient1(clsBankClient Client)
    {
        cout << endl;
        cout << setw(33) << left << "" << "\tClient Card: \033[1;91m" << Client.FullName() << "\033[0m\n";
        cout << setw(33) << left << "" << "\033[1;91m\t====================================\033[0m\n";
        //cout << setw(33) << left << "" << "\tAcc. Number: " << "\033[1;91m" << Client.AccountNumber() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tPassword   : " << "\033[1;91m" << Client.PinCode << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tFirst Name : " << "\033[1;91m" << Client.FirstName << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tLast Name  : " << "\033[1;91m" << Client.LastName << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tFull Name  : " << "\033[1;91m" << Client.FullName() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tEmail      : " << "\033[1;91m" << Client.Email << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tPhone      : " << "\033[1;91m" << Client.Phone << "\033[0m" << endl;       
        cout << setw(33) << left << "" << "\tBalance    : " << "\033[1;91m" << Client.AccountBalance << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\033[1;91m\t====================================\033[0m\n";
    }

    static void _PrintClient2(clsBankClient Client)
    {
        cout << endl;
        cout << setw(33) << left << "" << "\tClient Card: \033[1;92m" << Client.FullName() << "\033[0m\n";
        cout << setw(33) << left << "" << "\033[1;92m\t====================================\033[0m\n";
        //cout << setw(33) << left << "" << "\tAcc. Number: " << "\033[1;92m" << Client.AccountNumber() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tPassword   : " << "\033[1;92m" << Client.PinCode << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tFirst Name : " << "\033[1;92m" << Client.FirstName << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tLast Name  : " << "\033[1;92m" << Client.LastName << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tFull Name  : " << "\033[1;92m" << Client.FullName() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tEmail      : " << "\033[1;92m" << Client.Email << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tPhone      : " << "\033[1;92m" << Client.Phone << "\033[0m" << endl;       
        cout << setw(33) << left << "" << "\tBalance    : " << "\033[1;92m" << Client.AccountBalance << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\033[1;92m\t====================================\033[0m\n";
    }

public:

	static void ShowFindClientScreen()
	{
        if (!CheckAccessRights(clsUser::enPermissions::pFindClient))
        {
            return;
        }

        PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

		string Title = "\t            Find Client Screen           ";
		_DrawScreenHeader(Title);

        string AccountNumber = "", PinCode = "";
        
        cout << setw(33) << left << "" << "\033[1;93m\tPlease Enter Account Number: \033[0m";
        cout << "\033[1;92m"; AccountNumber = clsInputValidate::ReadString(); cout << "\033[1;0m";

       /* while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << endl;
            cout << setw(33) << left << "" << "\033[1;31m\tAccount number is not found, choose another one: \033[0m";
            AccountNumber = clsInputValidate::ReadString();
        }
        */
        clsBankClient Client1 = clsBankClient::Find(AccountNumber);

        if (!Client1.IsEmpty())
        {
            cout << endl;
            cout << setw(33) << left << "" << "\033[1;32m\tAccount Number has been found...\033[0m\n";
            PlaySound(TEXT("mixkit-magic-festive-melody-2986.wav"), NULL, SND_ASYNC);

            _PrintClient2(Client1);
        }
        else
        {
            cout << endl;
            cout << setw(33) << left << "" << "\033[1;31m\tAccount Number counld not be found...\033[0m\n";
            PlaySound(TEXT("mixkit-game-show-buzz-in-3090.wav"), NULL, SND_ASYNC);

            _PrintClient1(Client1);
        }        
	}
};

