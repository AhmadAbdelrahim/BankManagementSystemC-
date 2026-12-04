#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsUser.h"
#include"clsMainScreen.h"
#include"Global.h"

using namespace std;

class clsLoginScreen : protected clsScreen
{
private:

	static bool _Login()
	{
		bool LoginFailed = false;

		string Username, Password;

		short FaildLoginCount = 0;

		do
		{
			if (LoginFailed)
			{
				FaildLoginCount++;

				cout << "\n\n";
				cout << setw(33) << left << "" << "\a\033[1;91m\tUsername or Password incorrect!\033[1;93m Try Again";
				cout << "\n";

				cout << setw(33) << left << "" << "\033[1;93m\tYou Have \033[1;31m" << 3 - FaildLoginCount << "\033[1;33m Attempt(s) To Login.\033[0m";

				system("pause>0");

				system("cls");

				string Title = "\t               Login Screen              ";
				_DrawScreenHeader(Title);
			}

			if (FaildLoginCount == 3)
			{
				cout << setw(33) << left << "" << "\033[1;91m\tSorry! Your locked after 3 failed attempt(s)\033[0m\n\n";

				return false;
			}

			cout << setw(33) << left << "" << "\033[1;92m\tEnter Username: \033[0m";
			cin >> Username;

			cout << setw(33) << left << "" << "\033[1;92m\tEnter Password: \033[0m";
			Password = clsInputValidate::ReadPassword();

			CurrentUser = clsUser::Find(Username, Password);

			LoginFailed = CurrentUser.IsEmpty();

		} while (LoginFailed);

		CurrentUser.RegisterLogIn();

		bool played = PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);
		clsMainScreen::ShowMainMenu();
		return true;
	}

public:

	static bool ShowLoginScreen()
	{
		bool played = PlaySound(TEXT("mixkit-television-news-report-transition-3089.wav"), NULL, SND_ASYNC);

		system("cls");

		string Title = "\t               Login Screen              ";
		_DrawScreenHeader(Title);
		return _Login();
	}
};

