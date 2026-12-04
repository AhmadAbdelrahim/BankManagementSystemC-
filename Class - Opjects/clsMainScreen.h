#pragma once
#include<iostream>
#include<iomanip>
#include<Windows.h>
#include"clsScreen.h"
#include"clsInputValidate.h"
#include"clsClientListScreen.h"
#include"clsAddNewClientScreen.h"
#include"clsDeleteClientScreen.h"
#include"clsUpdateClientScreen.h"
#include"clsFindClientScreen.h"
#include"clsTransactionsMenu.h"
#include"clsManageUsersScreen.h"
#include"Global.h"
#include"clsLoginRegisterListScreen.h"
#include"clsCurrencyExchangeMainScreen.h"

bool clsUpdateClientScreen::_updateFirstName = false;
bool clsUpdateClientScreen::_updateLastName = false;
bool clsUpdateClientScreen::_updateFullName = false;
bool clsUpdateClientScreen::_updateEmail = false;
bool clsUpdateClientScreen::_updatePhone = false;
bool clsUpdateClientScreen::_updatePassword = false;
bool clsUpdateClientScreen::_updateBalance = false;

using namespace std;

class clsMainScreen : protected clsScreen
{
	enum enMainMenuOptions{eClientList = 1, eAddNewClient = 2, eDeleteClient = 3, eUpdateClient =4,
		eFindClient = 5, eTransactions = 6, eManageUsers = 7, eLoginRegister = 8, eCurrencyExchange = 9, eLogout = 10 };

	static short _ReadMainMenuOptions()
	{
		cout << setw(37) << left << "" << "\033[1;93m\tChoose what do you want to do? [\033[1;92m1 to 10\033[0m]: ";
		short Choice;

		Choice = clsInputValidate::ReadShortNumberBetween(1, 10, "\033[1;91mEnter Number Between\033[0m [\033[1;92m1 to 10\033[0m]: ");

		return Choice;
	}

	static void _GoBackToMainMenu1()
	{
		cout << "\033[1;90m\n\tPressy any key to go back to Main Menu...\033[0m";
		system("pause>0");
		PlaySound(TEXT("mixkit-typewriter-soft-click-1125.wav"), NULL, SND_ASYNC);

		ShowMainMenu();
	}

	static void _GoBackToMainMenu2()
	{
		cout << endl;
		cout << setw(33) << left << "" << "\033[1;90m\tPressy any key to go back to Main Menu...\033[0m";
		system("pause>0");
		PlaySound(TEXT("mixkit-typewriter-soft-click-1125.wav"), NULL, SND_ASYNC);

		ShowMainMenu();
	}

	static void _ShowClientListScreen()
	{
		//cout << "\n\tClient list screen will be here...\n";
		clsClientListScreen::ShowClientsList();
	}

	static void _ShowAddNewClientScreen()
	{
		//cout << "\n\tAdd New Client screen will be here...\n";
		clsAddNewClientScreen::ShowAddNewClientScreen();
	}

	static void _ShowDeleteClientScreen()
	{
		//cout << "\n\tDelete Client screen will be here...\n";
		clsDeleteClientScreen::ShowDeleteClientScreen();
	}

	static void _ShowUpdateClientInfoScreen()
	{
		//cout << "\n\tUpdate Client Info screen will be here...\n";
		clsUpdateClientScreen::ShowUpdateClientScreen();
	}

	static void _ShowFindClientScreen()
	{
		//cout << "\n\tFind Client screen will be here...\n";
		clsFindClientScreen::ShowFindClientScreen();
	}

	static void _ShowTransactionsMenu()
	{
		//cout << "\n\tTransactions screen will be here...\n";
		clsTransactionsMenu::ShowTransactionsMenu();
	}

	static void _ShowManageUsersMenu()
	{
		//cout << "\n\tManage Users screen will be here...\n";
		clsManageUsersScreen::ShowManageUsersMenu();
	}

	static void _ShowLoginRegisterScreen()
	{
		//cout << "\n\tManage Users screen will be here...\n";
		clsLoginRegisterListScreen::ShowLoginRegisterScreen();
	}

	static void _ShowCurrencyExchangeMainScreen()
	{
		//cout << "\n\tCurrency Exchange screen will be here...\n";
		clsCurrencyExchangeMainScreen::ShowCurrenciesMenu();
	}

	static void _Logout()
	{		
		cout << "\n\n\n\n";
		PlaySound(TEXT("mixkit-melodic-race-countdown-1955.wav"), NULL, SND_ASYNC);
		cout << setw(33) << left << "" << "\t\033[1;33m====================================\033[0m\n";
		cout << setw(33) << left << "" << "\t\033[1;33m||\033[0m\033[1;31m Are you sure you want to Exit?\033[0m \033[1;33m||\033[0m\n";
		cout << setw(33) << left << "" << "\t\033[1;33m====================================\033[0m\n";

		cout << setw(33) << left << "" << "\t\t\t[Y/N]: ";
		
		if(clsInputValidate::ReadYesOrNo())
		{
			CurrentUser = clsUser::Find("", "");
		}
		else
			ShowMainMenu();
		//clsLoginScreen::ShowLoginScreen();     // This is wrong if we put this, it called "Circular Reference"
	}

	static void _PerformMainMenuOptions(enMainMenuOptions MainMenuOption)
	{
		switch (MainMenuOption)
		{
			case enMainMenuOptions::eClientList:
			{
				//PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

				system("cls");
				_ShowClientListScreen();
				_GoBackToMainMenu1();
				break;
			}
			case enMainMenuOptions::eAddNewClient:
			{
				//PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

				system("cls");
				_ShowAddNewClientScreen();
				_GoBackToMainMenu2();
				break;
			}
			case enMainMenuOptions::eDeleteClient:
			{
				//PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

				system("cls");
				_ShowDeleteClientScreen();
				_GoBackToMainMenu2();
				break;
			}
			case enMainMenuOptions::eUpdateClient:
			{
				//PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

				system("cls");
				_ShowUpdateClientInfoScreen();
				_GoBackToMainMenu2();
				break;
			}
			case enMainMenuOptions::eFindClient:
			{
				//PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

				system("cls");
				_ShowFindClientScreen();
				_GoBackToMainMenu2();
				break;
			}
			case enMainMenuOptions::eTransactions:
			{
				//PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

				system("cls");
				_ShowTransactionsMenu();
				_GoBackToMainMenu2();
				break;
			}
			case enMainMenuOptions::eManageUsers:
			{
				//PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

				system("cls");
				_ShowManageUsersMenu();
				_GoBackToMainMenu2();
				break;
			}		
			case enMainMenuOptions::eLoginRegister:
			{
				//PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

				system("cls");
				_ShowLoginRegisterScreen();
				_GoBackToMainMenu1();
				break;
			}
			case enMainMenuOptions::eCurrencyExchange:
			{
				//PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

				system("cls");
				_ShowCurrencyExchangeMainScreen();
				_GoBackToMainMenu2();
				break;
			}
			case enMainMenuOptions::eLogout:
			{
				system("cls");
				_Logout();
				break;
			}
		}
	}

public:

	static void ShowMainMenu()
	{
		system("cls");
		_DrawScreenHeader("\t              Main Screen                ");
		
		cout << "\033[1;33m";		
		cout << setw(37) << left << "" << "\t=========================================\n";
		cout << "\033[0m";
		
		cout << "\033[1;32m";
		cout << setw(37) << left << "" << "\t\t\tMain Menu\n";
		cout << "\033[0m";
		
		cout << "\033[1;93m";
		cout << setw(37) << left << "" << "\t=========================================\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m01\033[0m]\033[1;93m Show Client List\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m02\033[0m]\033[1;93m Add New Client\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m03\033[0m]\033[1;93m Delete Client\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m04\033[0m]\033[1;93m Update Client Info\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m05\033[0m]\033[1;93m Find Client\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m06\033[0m]\033[1;93m Transactions\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m07\033[0m]\033[1;93m Manage Users\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m08\033[0m]\033[1;93m Login Register\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m09\033[0m]\033[1;93m Currency Exchange\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m10\033[0m]\033[1;93m Logout\n";
		cout << setw(37) << left << "" << "\t=========================================\n";
		cout << "\033[0m";
			
		_PerformMainMenuOptions((enMainMenuOptions)_ReadMainMenuOptions());
	}
};
