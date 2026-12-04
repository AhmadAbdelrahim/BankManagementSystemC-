#pragma once
#include<iostream>
#include<iomanip>
#include"clsInputValidate.h"
#include"clsScreen.h"
#include"Windows.h"
#include"clsCurrenciesListScreen.h"
#include"clsFindCurrencyScreen.h"
#include"clsUpdateCurrencyRateScreen.h"
#include"clsCurrencyCalculatorScreen.h"

using namespace std;

class clsCurrencyExchangeMainScreen : protected clsScreen
{
	enum enCurrenciesMainMenuOptions {
		eListCurrencies = 1, eFindCurrency = 2, eUpdateCurrencyRate = 3,
		eCurrencyCalculator = 4, eMainMenu = 5
	};

	static short _ReadCurrenciesMainMenuOptions()
	{
		cout << setw(37) << left << "" << "\033[1;93m\tChoose what do you want to do? [\033[1;92m1 to 5\033[0m]: ";
		short Choice;
		Choice = clsInputValidate::ReadShortNumberBetween(1, 5, "\033[1;91mEnter Number Between\033[0m  [\033[1;92m1 to 5\033[0m]: ");
		return Choice;
	}

	static void _GoBackToCurrenciesMenu1()
	{
		PlaySound(TEXT("mixkit-typewriter-soft-click-1125.wav"), NULL, SND_ASYNC);

		cout << "\033[1;90m\n\tPressy any key to go back to currencies Menu...\033[0m";
		system("pause>0");
		ShowCurrenciesMenu();
	}

	static void _GoBackToCurrenciesMenu2()
	{
		PlaySound(TEXT("mixkit-typewriter-soft-click-1125.wav"), NULL, SND_ASYNC);

		cout << endl;
		cout << setw(33) << left << "" << "\033[1;90m\tPressy any key to go back to currencies Menu...\033[0m";
		system("pause>0");
		ShowCurrenciesMenu();
	}

	static void _ShowCurrenciesListScreen()
	{
		//cout << "\n\tList Currencies screen will be here...\n";
		clsCurrenciesListScreen::ShowCurrenciesListScreen();
	}

	static void _ShowFindCurrencyScreen()
	{
		//cout << "\n\tFind Currency screen will be here...\n";
		clsFindCurrencyScreen::ShowFindCurrencyScreen();		
	}

	static void _ShowUpdateCurrencyRateScreen()
	{
		//cout << "\n\tUpdate Rate screen will be here...\n";
		clsUpdateCurrencyRateScreen::ShowUpdateCurrencyRateScreen();
	}

	static void _ShowCurrencyCalculatorScreen()
	{
		//cout << "\n\tCurrency Calculator screen will be here...\n";
		clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();		
	}	

	static void _PerformCurrenciesMainMenuOptions(enCurrenciesMainMenuOptions CurrenciesMainMenuOptions)
	{
		switch (CurrenciesMainMenuOptions)
		{
		case enCurrenciesMainMenuOptions::eListCurrencies:
		{
			PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

			system("cls");
			_ShowCurrenciesListScreen();
			_GoBackToCurrenciesMenu1();
			break;
		}
		case enCurrenciesMainMenuOptions::eFindCurrency:
		{
			PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

			system("cls");
			_ShowFindCurrencyScreen();
			_GoBackToCurrenciesMenu2();
			break;
		}
		case enCurrenciesMainMenuOptions::eUpdateCurrencyRate:
		{
			PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

			system("cls");
			_ShowUpdateCurrencyRateScreen();
			_GoBackToCurrenciesMenu2();
			break;
		}
		case enCurrenciesMainMenuOptions::eCurrencyCalculator:
		{
			PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

			system("cls");
			_ShowCurrencyCalculatorScreen();
			_GoBackToCurrenciesMenu2();
			break;
		}		
		case enCurrenciesMainMenuOptions::eMainMenu:
		{
			//do nothing here the main screen will handle it :-) ;
		}
		}
	}

public:

	static void ShowCurrenciesMenu()
	{
		system("cls");

		if (!CheckAccessRights(clsUser::enPermissions::pManageUsers))
		{
			return;
		}

		PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

		_DrawScreenHeader("\t      Currency Exchange Main Screen      ");

		cout << "\033[1;93m";
		cout << setw(37) << left << "" << "\t=========================================\n";
		cout << "\033[0m";

		cout << "\033[1;92m";
		cout << setw(37) << left << "" << "\t\t Currency Exchange Menu\n";
		cout << "\033[0m";

		cout << "\033[1;93m";
		cout << setw(37) << left << "" << "\t=========================================\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m01\033[0m]\033[1;93m List Currencies\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m02\033[0m]\033[1;93m Find Currency\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m03\033[0m]\033[1;93m Update Rate\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m04\033[0m]\033[1;93m Currency Calculator\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m05\033[0m]\033[1;93m Main Menu\n";
		cout << setw(37) << left << "" << "\t=========================================\n";
		cout << "\033[0m";

		_PerformCurrenciesMainMenuOptions((enCurrenciesMainMenuOptions)_ReadCurrenciesMainMenuOptions());
	}
};

