#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsMainScreen.h"
#include"clsInputValidate.h"
#include"clsUsersListScreen.h"
#include"clsAddNewUserScreen.h"
#include"clsDeleteUserScreen.h"
#include"clsUpdateUserScreen.h"
#include"clsFindUserScreen.h"

bool clsUpdateUserScreen::_updateFirstName = false;
bool clsUpdateUserScreen::_updateLastName = false;
bool clsUpdateUserScreen::_updateFullName = false;
bool clsUpdateUserScreen::_updateEmail = false;
bool clsUpdateUserScreen::_updatePhone = false;
bool clsUpdateUserScreen::_updatePassword = false;
bool clsUpdateUserScreen::_updatePermission = false;

using namespace std;

class clsManageUsersScreen : protected clsScreen
{
	enum enManageMenuOptions {eUserList = 1, eAddNewUser = 2, eDeleteUser = 3, 
		eUpdateUser = 4, eFindUser = 5, eMainMenu = 6};

	static short _ReadManageUserMenuOptions()
	{		
		cout << setw(37) << left << "" << "\033[1;93m\tChoose what do you want to do? [\033[1;92m1 to 6\033[0m]: ";
		short Choice;		
		Choice = clsInputValidate::ReadShortNumberBetween(1, 6, "\033[1;91mEnter Number Between\033[0m  [\033[1;92m1 to 6\033[0m]: ");
		return Choice;
	}

	static void _GoBackToMainMenu1()
	{
		cout << "\033[1;90m\n\tPressy any key to go back to Main Menu...\033[0m";
		system("pause>0");
		PlaySound(TEXT("mixkit-typewriter-soft-click-1125.wav"), NULL, SND_ASYNC);

		ShowManageUsersMenu();
	}

	static void _GoBackToMainMenu2()
	{		
		cout << endl;
		cout << setw(33) << left << "" << "\033[1;90m\tPressy any key to go back to Main Menu...\033[0m";
		system("pause>0");
		PlaySound(TEXT("mixkit-typewriter-soft-click-1125.wav"), NULL, SND_ASYNC);

		ShowManageUsersMenu();
	}

	static void _ShowUsersListScreen()
	{
		//cout << "\n\tUsers list screen will be here...\n";
		clsUsersListScreen::ShowUsersList();
	}

	static void _ShowAddNewUserScreen()
	{
		//cout << "\n\tAdd New User screen will be here...\n";
		clsAddNewUserScreen::ShowAddNewUserScreen();
	}

	static void _ShowDeleteUserScreen()
	{
		//cout << "\n\tDelete User screen will be here...\n";
		clsDeleteUserScreen::ShowDeleteUserScreen();
	}

	static void _ShowUpdateUserInfoScreen()
	{
		//cout << "\n\tUpdate User Info screen will be here...\n";
		clsUpdateUserScreen::ShowUpdateUserScreen();
	}

	static void _ShowFindUserScreen()
	{
		//cout << "\n\tFind User screen will be here...\n";
		clsFindUserScreen::ShowFindUserScreen();
	}		

	static void _PerformManageUsersMenuOptions(enManageMenuOptions MainMenuOption)
	{
		switch (MainMenuOption)
		{
			case enManageMenuOptions::eUserList:
			{
				PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

				system("cls");
				_ShowUsersListScreen();
				_GoBackToMainMenu1();
				break;
			}
			case enManageMenuOptions::eAddNewUser:
			{
				PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

				system("cls");
				_ShowAddNewUserScreen();
				_GoBackToMainMenu2();
				break;
			}
			case enManageMenuOptions::eDeleteUser:
			{
				PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

				system("cls");
				_ShowDeleteUserScreen();
				_GoBackToMainMenu2();
				break;
			}
			case enManageMenuOptions::eUpdateUser:
			{
				PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

				system("cls");
				_ShowUpdateUserInfoScreen();
				_GoBackToMainMenu2();
				break;
			}
			case enManageMenuOptions::eFindUser:
			{
				PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

				system("cls");
				_ShowFindUserScreen();
				_GoBackToMainMenu2();				
				break;
			}
			case enManageMenuOptions::eMainMenu:
			{
				//do nothing here the main screen will handle it :-) ;
			}
		}
	}

public:

	static void ShowManageUsersMenu()
	{
		system("cls");

		if (!CheckAccessRights(clsUser::enPermissions::pManageUsers))
		{
			return;
		}

		PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

		_DrawScreenHeader("\t           Manage Users Screen           ");

		cout << "\033[1;33m";
		cout << setw(37) << left << "" << "\t=========================================\n";
		cout << "\033[0m";

		cout << "\033[1;32m";
		cout << setw(37) << left << "" << "\t\t    Manage Users Menu\n";
		cout << "\033[0m";

		cout << "\033[1;33m";
		cout << setw(37) << left << "" << "\t=========================================\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m01\033[0m]\033[1;93m  List Users\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m02\033[0m]\033[1;93m  Add New User\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m03\033[0m]\033[1;93m  Delete User\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m04\033[0m]\033[1;93m  Update User\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m05\033[0m]\033[1;93m  Find User\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m06\033[0m]\033[1;93m  Main Menu\n";		
		cout << setw(37) << left << "" << "\t=========================================\n";
		cout << "\033[0m";

		_PerformManageUsersMenuOptions((enManageMenuOptions)_ReadManageUserMenuOptions());
	}
};

