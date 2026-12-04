#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsInputValidate.h"
#include"clsDepositScreen.h"
#include"clsWithdrawSrceen.h"
#include"clsTotalBalancesScreen.h"
#include"clsTransferScreen.h"
#include"clsTransferLogListScreen.h"

using namespace std;

class clsTransactionsMenu : protected clsScreen
{
private:

	enum enTransactionsMenuOption {	eDeposit = 1, eWithdraw = 2, eTotalBalances = 3, eTransfer = 4, eTransferLog = 5, eMainMenu = 6,};

	static short _ReadTransactionsMenuOption()
	{
		cout << setw(37) << left << "" << "\033[1;93m\tChoose what do you want to do? [\033[1;92m1 to 6\033[0m]: ";
		short Choice;
		Choice = clsInputValidate::ReadShortNumberBetween(1, 6, "\033[1;91mEnter Number Between\033[0m  [\033[1;92m1 to 6\033[0m]: ");
		return Choice;
	}

	static void _GoBackToTransactionsMenuScreen()
	{
		PlaySound(TEXT("mixkit-typewriter-soft-click-1125.wav"), NULL, SND_ASYNC);

		cout << endl;
		cout << setw(33) << left << "" << "\033[1;90m\tPressy any key to go back to Main Menu...\033[0m";
		system("pause>0");		
		ShowTransactionsMenu();
	}

	static void _GoBackToTransactionsMenuScreen1()
	{
		PlaySound(TEXT("mixkit-typewriter-soft-click-1125.wav"), NULL, SND_ASYNC);

		cout << endl;
		cout << setw(16) << left << "" << "\033[1;90mPressy any key to go back to Main Menu...\033[0m";
		system("pause>0");
		ShowTransactionsMenu();
	}

	static void _ShowDepositScreen()
	{
		//cout << "\n\tDeposit screen will be here...\n";
		clsDepositScreen::ShowDepositSrceen();
	}

	static void _ShowWithDrawScreen()
	{
		//cout << "\n\tWithDraw screen will be here...\n";
		clsWithdrawSrceen::ShowWithdrawSrceen();
	}

	static void _ShowTotalBalancesScreen()
	{
		//cout << "\n\tTotalBalances screen will be here...\n";
		clsTotalBalancesScreen::ShowTotalBalancesScreen();
	}
	
	static void _ShowTransferScreen()
	{
		//cout << "\n\tTransfer screen will be here...\n";
		clsTransferScreen::ShowTransferScreen();
	}

	static void _ShowTransferLogListScreen()
	{
		//cout << "\n\tTransfer screen will be here...\n";
		clsTransferLogListScreen::ShowTransferLogListScreen();
	}

	static void _PerformTransactionsMenuOption(enTransactionsMenuOption TransactionsMenuOption)
	{
		//system("cls");

		switch (TransactionsMenuOption)
		{
			case enTransactionsMenuOption::eDeposit:
			{
				PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

				system("cls");
				_ShowDepositScreen();
				_GoBackToTransactionsMenuScreen();
				break;
			}
			case enTransactionsMenuOption::eWithdraw:
			{
				PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

				system("cls");
				_ShowWithDrawScreen();
				_GoBackToTransactionsMenuScreen();
				break;
			}
			case enTransactionsMenuOption::eTotalBalances:
			{
				PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

				system("cls");
				_ShowTotalBalancesScreen();
				_GoBackToTransactionsMenuScreen1();
				break;
			}
			case enTransactionsMenuOption::eTransfer:
			{
				PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

				system("cls");
				_ShowTransferScreen();
				_GoBackToTransactionsMenuScreen();
				break;
			}
			case enTransactionsMenuOption::eTransferLog:
			{
				PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

				system("cls");
				_ShowTransferLogListScreen();
				_GoBackToTransactionsMenuScreen1();
				break;
			}
			case enTransactionsMenuOption::eMainMenu:
			{
			
			}
		}
	}	
	
public:
	
	static void ShowTransactionsMenu()
	{
		system("cls");

		if (!CheckAccessRights(clsUser::enPermissions::pTranactions))
		{
			return;
		}

		PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);
		
		_DrawScreenHeader("\t           Transactions Screen           ");

		cout << setw(37) << left << "" << "\033[1;96m\t=========================================\033[0m\n";
		cout << setw(37) << left << "" << "\033[1;92m\t\t    Transactions Menu\033[0m\n";
		cout << setw(37) << left << "" << "\033[1;96m\t=========================================\033[0m\n";
				
		cout << setw(37) << left << "" << "\t [\033[1;92m01\033[0m]\033[1;93m Deposit\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m02\033[0m]\033[1;93m Withdraw\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m03\033[0m]\033[1;93m Total Balances\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m04\033[0m]\033[1;93m Transfer\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m05\033[0m]\033[1;93m TransferLog\n";
		cout << setw(37) << left << "" << "\t [\033[1;92m06\033[0m]\033[1;93m Main Menu\033[0m\n";
		cout << setw(37) << left << "" << "\t=========================================\033[0m\n";

		_PerformTransactionsMenuOption((enTransactionsMenuOption)_ReadTransactionsMenuOption());
	}
};

