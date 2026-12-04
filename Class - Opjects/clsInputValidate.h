#pragma once
#undef max
#include <iostream>
#include <string>
#include "clsString.h"
#include "clsDate.h"
#include<iomanip>
#include<conio.h>


class clsInputValidate
{

public:
	
	static bool ReadYesOrNo(string ErrorMessage = "\033[1;31mInvalid answer,[Y or N]: \033[0m")
	{
		char Answer;

		cin >> Answer;
		cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer

		while ((toupper(Answer) != 'Y') && (toupper(Answer) != 'N'))
		{
			cout << setw(33) << left << "" << "\t";
			cout << ErrorMessage;
			cin >> Answer;
			cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer
		}
		return toupper(Answer) == 'Y' ? true : false;
	}

	static bool IsNumberBetween(int Number, int From, int To)
	{
		if (Number >= From && Number <= To)
			return true;
		else
			cout << "\033[1;31m";
			return false;
			cout << "\033[0m";
	}

	static bool IsNumberBetween(double Number, double From, double To)
	{
		if (Number >= From && Number <= To)
			return true;
		else
			cout << "\a\033[1;31m";
			return false;
			cout << "\033[0m";
	}

	static bool IsDateBetween(clsDate Date, clsDate From, clsDate To)
	{
		//Date>=From && Date<=To
		if ((clsDate::IsDate1AfterDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From))
			&&
			(clsDate::IsDate1BeforeDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To))
			)
		{
			return true;
		}

		//Date>=To && Date<=From
		if ((clsDate::IsDate1AfterDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To))
			&&
			(clsDate::IsDate1BeforeDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From))
			)
		{
			return true;
		}
		cout << "\a\033[1;31m";
		return false;
		cout << "\033[0m";
	}

	static short ReadShortNumber(string ErrorMessage = "\033[1;91mInvalid Number, Enter again\033[0m\n")
	{
		short Number;
		while (!(cin >> Number))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << setw(33) << left << "" << "\t" << ErrorMessage;
		}
		return Number;
	}

	static int ReadIntNumber(string ErrorMessage = "\033[1;31mInvalid Number, Enter again\033[0m\n")
	{
		int Number;
		while (!(cin >> Number))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << setw(33) << left << "" << "\t" << ErrorMessage;
		}
		return Number;
	}

	static short ReadShortNumberBetween(short From, short To, string ErrorMessage = "\033[1;31mNumber is not within range, Enter again:\033[0m\n")
	{
		int Number = ReadShortNumber();

		while (!IsNumberBetween(Number, From, To))
		{
			cout << setw(33) << left << "" << "\a\t" << ErrorMessage;
			Number = ReadShortNumber();
		}
		return Number;
	}

	static int ReadIntNumberBetween(int From, int To, string ErrorMessage = "\033[1;31mNumber is not within range, Enter again:\033[0m\n")
	{
		int Number = ReadIntNumber();

		while (!IsNumberBetween(Number, From, To))
		{
			cout << setw(33) << left << "" << "\t" << ErrorMessage;
			Number = ReadIntNumber();
		}
		return Number;
	}

	static double ReadFloatNumber(string ErrorMessage = "\033[1;31mInvalid Number, Enter again\033[0m\n")
	{
		float Number;
		while (!(cin >> Number))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << setw(33) << left << "" << "\t" << ErrorMessage;
		}
		return Number;
	}

	static double ReadFloatNumberBetween(double From, double To, string ErrorMessage = "\033[1;31mNumber is not within range, Enter again:\033[0m\n")
	{
		float Number = ReadFloatNumber();

		while (!IsNumberBetween(Number, From, To))
		{
			cout << setw(33) << left << "" << "\t" << ErrorMessage;
			Number = ReadDblNumber();
		}
		return Number;
	}

	static double ReadDblNumber(string ErrorMessage = "\033[1;31mInvalid Number, Enter again\033[0m\n")
	{
		double Number;
		while (!(cin >> Number))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << setw(33) << left << "" << "\t" << ErrorMessage;
		}
		return Number;
	}

	static double ReadDblNumberBetween(double From, double To, string ErrorMessage = "\033[1;31mNumber is not within range, Enter again:\033[0m\n")
	{
		double Number = ReadDblNumber();

		while (!IsNumberBetween(Number, From, To))
		{
			cout << setw(33) << left << "" << "\t" << ErrorMessage;
			Number = ReadDblNumber();
		}
		return Number;
	}

	static bool IsValideDate(clsDate Date)
	{
		return	clsDate::IsValidDate(Date);
	}

	static string ReadString()
	{
		string  S1 = "";
		// Usage of std::ws will extract allthe whitespace character
		getline(cin >> ws, S1);
		return S1;
	}

	static string ReadPassword()
	{
		START:			

			string pass;              //to store password.

			int i = 0;

			char a;                     //a Temp char

			for (i = 0;;)               //infinite loop
			{
				a = getch();            //stores char typed in a

				if ((a >= 'a' && a <= 'z') || (a >= 'A' && a <= 'Z') || (a >= '0' && a <= '9'))
					//check if a is numeric or alphabet
				{
					pass.push_back(a);        //stores a in pass
					++i;
					cout << "*";
				}
				if (a == '\b' && i >= 1)//if user typed backspace and i should be greater than 1.
				{
					cout << "\b \b";    //rub the character behind the cursor.
					--i;
					pass.pop_back();
				}
				if (a == '\r')          //if enter is pressed
				{
					break;              //break the loop
				}
			}

			if (i <= 3)                 //here we can even check for minimum digits needed   
			{
				cout << "\n\n";
				
				cout << setw(33) << left << "" << "\a\t\033[1;91mMinimum 4 digits needed.\n";
				cout << setw(33) << left << "" << "\t\033[1;92mEnter Password Again\033[0m: ";

				getch();                //It was not pausing :p

				goto START;
			}
			return pass;
	}
};