#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsUser.h"

using namespace std;

class clsLoginRegisterListScreen : protected clsScreen
{
private:

    static void _PrintRegisterRecordLine(clsUser::stLoginRegisterRecord Record)
    {
        cout << setw(8) << left << "";
        cout << "\033[1;96m";
        cout << "| " << setw(35) << left << Record.DateTime;
        cout << "| " << setw(23) << left << Record.UserName;
        cout << "| " << setw(20) << left << Record.Password;
        cout << "| " << setw(20) << left << Record.Permissions;
        cout << "\033[0m";
    }

public:
	static void ShowLoginRegisterScreen()
	{
        if (!CheckAccessRights(clsUser::enPermissions::pShowLogInRegister))
        {
            return;
        }

        PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

        vector <clsUser::stLoginRegisterRecord> vRecord = clsUser::GetLoginRegisterList();

		string Title = "\t        Login Register List Screen       ";
        
        //string SubTitle = "\t\t(" + to_string(vLoginRegisterRecord.size()) + ") Record(s).";
		
        _DrawScreenHeader(Title);

        cout << "\033[1;32m\n\t\t\t\t\t\tRegister List (" << vRecord.size() << ") Record(s)" << "\033[0m";

        cout << "\033[1;33m";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________"
            "______________________________________________\n\n";
        cout << "\033[0m";

        cout << "\033[1;31m";
        cout << setw(8) << left << "";
        cout << "| " << left << setw(35) << "Date/Time";
        cout << "| " << left << setw(23) << "Username";
        cout << "| " << left << setw(20) << "Password";
        cout << "| " << left << setw(20) << "Permission";
        cout << "\033[0m";
        cout << "\033[1;33m";
        cout << setw(8) << left << "" << "\t_______________________________________________________"
            "______________________________________________\n\n";
        cout << "\033[0m";

        if (vRecord.size() == 0)
        {
            cout << "\t\t\t\tNo Register Available In the System!";
        }
        else
        {
            for (clsUser::stLoginRegisterRecord Record : vRecord)
            {
                _PrintRegisterRecordLine(Record);
                cout << "\n";
            }
            cout << "\033[1;33m";
            cout << setw(8) << left << "" << "_______________________________________________________"
                "______________________________________________\n";
            cout << "\033[0m";
        }
	}
};

