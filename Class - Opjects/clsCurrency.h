#pragma once
#include<iostream>
#include<fstream>
#include<string>
#include<vector>
#include"clsString.h"

using namespace std;

class clsCurrency
{
private:

	enum enMode{EmptyMode = 0, UpdateMode = 1};

	enMode _Mode;
	string _Country;
	string _CurrencyCode;
	string _CurrencyName;
	float _Rate;

	static string _ConvertCurrencyObjectToLine(clsCurrency Currency, string seperator = "#//#")
	{
		string DataRecord = "";
		DataRecord += Currency.Country() + seperator;
		DataRecord += Currency.CurrencyCode() + seperator;
		DataRecord += Currency.CurrencyName() + seperator;
		DataRecord += to_string(Currency.Rate());
		
		return DataRecord;
	}

	static void _SaveCurrencyDataToFile(vector<clsCurrency>vCurrency)
	{
		fstream MyFile;
		MyFile.open("Currencies.txt", ios::out);

		if(MyFile.is_open())
		{
			string Dataline;
			for (clsCurrency C : vCurrency)
			{
				Dataline = _ConvertCurrencyObjectToLine(C);
				MyFile << Dataline << endl;
			}
			MyFile.close();
		}
	}

	static vector<clsCurrency> _LoadCurrencyDataFromFile()
	{
		vector<clsCurrency> vCurrency;
		fstream MyFile;
		MyFile.open("Currencies.txt", ios::in);

		if (MyFile.is_open())
		{
			string line;
			while (getline(MyFile, line))
			{
				clsCurrency Currency = _ConvertLineToCurrencyObject(line);
				vCurrency.push_back(Currency);
			}
			MyFile.close();
		}
		return vCurrency;
	}

	void _Update()
	{
		vector<clsCurrency>vCurrency;

		vCurrency = _LoadCurrencyDataFromFile();

		for (clsCurrency &C : vCurrency)
		{
			if (C.CurrencyCode() == CurrencyCode())
			{
				C = *this;
				break;
			}
		}
		_SaveCurrencyDataToFile(vCurrency);
	}

	static clsCurrency _ConvertLineToCurrencyObject(string line, string seperator = "#//#")
	{
		vector<string> vCurrency;

		vCurrency = clsString::Split(line, seperator);

		return clsCurrency(enMode::UpdateMode, vCurrency[0], vCurrency[1], vCurrency[2], stof(vCurrency[3]));
	}

	static clsCurrency _GetEmptyCurrencyObject()
	{
		return clsCurrency(enMode::EmptyMode, "", "", "", 0);
	}

public:

	clsCurrency(enMode Mode, string Country, string CurrencyCode, string CurrencyName, float Rate)
	{
		_Mode = Mode;
		_Country = Country;
		_CurrencyCode = CurrencyCode;
		_CurrencyName = CurrencyName;
		_Rate = Rate;
	}

	static vector <clsCurrency> GetAllUSDRates()
	{
		return _LoadCurrencyDataFromFile();
	}

	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}

	//Read Only
	string Country()
	{
		return _Country;
	}
	//Read Only		
	string CurrencyCode()
	{
		return _CurrencyCode;
	}	
	//Read Only
	string CurrencyName()
	{
		return _CurrencyName;
	}
	
	void UpdateRate(float NewRate)
	{
		_Rate = NewRate;
		_Update();
	}
	float Rate()
	{
		return _Rate;
	}

	static clsCurrency FindByCode(string CurrencyCode)
	{
		CurrencyCode = clsString::UpperAllString(CurrencyCode);

		fstream MyFile;
		MyFile.open("Currencies.txt", ios::in);

		if(MyFile.is_open())
		{
			string line;
			while (getline(MyFile, line))
			{
				clsCurrency Currency = _ConvertLineToCurrencyObject(line);

				if (Currency.CurrencyCode() == CurrencyCode)
				{
					MyFile.close();
					return Currency;
				}
			}
			MyFile.close();
		}
		return _GetEmptyCurrencyObject();
	}

	static clsCurrency FindByCountry(string Country)
	{
		Country = clsString::UpperAllString(Country);

		fstream MyFile;
		MyFile.open("Currencies.txt", ios::in);

		if (MyFile.is_open())
		{
			string line;
			while (getline(MyFile, line))
			{
				clsCurrency Currency = _ConvertLineToCurrencyObject(line);
				if (clsString::UpperAllString(Currency.Country()) == Country)
				{
					MyFile.close();
					return Currency;
				}
			}
			MyFile.close();
		}
		return _GetEmptyCurrencyObject();
	}

	static bool IsCurrencyExist(string CurrencyCode)
	{
		clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
		return (!Currency.IsEmpty());
	}

	static vector<clsCurrency>GetCurrencyList()
	{
		return _LoadCurrencyDataFromFile();
	}
	// تحويل دينار للدولار
	float ConvertToUSD(float Amount)
	{
		return (float)(Amount / Rate());  //الـ Rate اللي ان اواقف عليه حالياً
	}
	// بنحول دينار للدولار ثم نحول الدولار للجنيه .. تحويل دنيار للجنيه
	float ConvertToOtherCurrencty(float Amount, clsCurrency Currency2)
	{
		float AmountInUSD = ConvertToUSD(Amount);  // دي بتحول اي عملة للدولار

		if (Currency2.CurrencyCode() == "USD")
		{
			return AmountInUSD;				//ودي بتخلص هنا لو بدي تحويل اي عملة للدولار
		}
		
		return (float)(AmountInUSD * Currency2.Rate());   // ودي بتحول الدولار للعملة اللي عاوزها
	}
	
};

