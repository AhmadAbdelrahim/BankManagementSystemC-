#pragma once
#include<iostream>
#include"Global.h"
#include"clsDate.h"
#include<iomanip>
#include<Windows.h>

using namespace std;

class clsScreen
{
protected:

	static void _DrawScreenHeader(string Title, string SubTitle = "")
	{
		cout << "\n\t\t\t\t\t\033[1;41m=========================================\033[0m\n";
		cout << "\t\t\t\t\033[1;44m" << Title << "\033[0m";
		if (SubTitle != "")
		{
			cout << "\n\t\t\t\t\t" << SubTitle;
		}
		cout << "\n\t\t\t\t\t\033[1;41m=========================================\033[0m\n\n";

		cout << setw(33) << left << "" << "\tUser: \033[1;92m" << CurrentUser.UserName << "\033[0m\n";
		cout << setw(33) << left << "" << "\tDate: \033[1;92m" << clsDate::DateToString(clsDate());			    // Date only
		cout << setw(5) << right << "" << "\033[1;93m| By: Ahmad AbdulRaim\033[0m\n";

		//cout << setw(33) << left << "" << "\tDate: " << clsDate::GetSystemDateTimeString() << endl;  // Date & Time

		cout << setw(33) << left << "" << "\t-----------------------------------------";
		cout << "\n\n";
	}

	static bool CheckAccessRights(clsUser::enPermissions Permission)
	{
		if (!CurrentUser.CheckAccessPermission(Permission))
		{
			cout << "\n";


			cout << setw(33) << left << "" << "\t\033[1;33m==========================================\033[0m\n";
			cout << setw(33) << left << "" << "\t\033[1;33m||\033[1;31m             Access Denied,           \033[0m\033[1;33m||\n";
			cout << setw(33) << left << "" << "\t\033[1;33m||\033[1;31m You don't have permission to do this,\033[0m\033[1;33m||\n";
			cout << setw(33) << left << "" << "\t\033[1;33m||\033[1;31m       Please contact your admin.     \033[0m\033[1;33m||\n";
			cout << setw(33) << left << "" << "\t\033[1;33m==========================================\033[0m\n";

			PlaySound(TEXT("mixkit-game-show-wrong-answer-buzz-950.wav"), NULL, SND_ASYNC);

			return false;
		}
		else
			return true;
	}



	//"Access Denied! Contact Your Admin"

};