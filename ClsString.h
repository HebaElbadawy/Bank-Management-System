#pragma once
#include <iostream>
#include<vector>
using namespace std;
class clsString
{
private:
	string _Value;
public:
	clsString()
	{
		_Value = "";
	}
	clsString(string Value)
	{
		_Value = Value;
	}
	void SetValue(string Value) {
		_Value = Value;
	}
	string GetValue()
	{
		return _Value;
	}
	__declspec(property(get = GetValue, put = SetValue)) string
		Value;

	static short CountWords(string S1)
	{
		string delim = " "; // delimiter
		short Counter = 0;
		short pos = 0;
		string sWord; // define a string variable
		// use find() function to get the position of the
		//delimiters
		while ((pos = S1.find(delim)) != std::string::npos)
		{
			sWord = S1.substr(0, pos); // store the word
			if (sWord != "")
			{
				Counter++;
			}
			//erase() until positon and move to next word.
			S1.erase(0, pos + delim.length());
		}
		if (S1 != "")
		{
			Counter++; // it counts the last word of the string.
		}
		return Counter;
	}
	short CountWords()
	{
		return CountWords(_Value);
	};

	static void PrintFirstNameistLetterOfEachWord(string s1)
	{
		bool isFirstNameistLetter = true;

		for (short i = 0; i < s1.length(); i++)
		{
			if (s1[i] != ' ' && isFirstNameistLetter)
			{
				cout << s1[i] << endl;
			}

			isFirstNameistLetter = (s1[i] == ' ' ? true : false);
		}

	}

	void PrintFirstNameistLetterOfEachWord()
	{
		PrintFirstNameistLetterOfEachWord(_Value);
	}

	static string UpperFirstNameistLetterOfEachWord(string s1)
	{
		bool isFirstNameistLetter = true;


		for (short i = 0; i < s1.length(); i++)
		{
			if (s1[i] != ' ' && isFirstNameistLetter)
			{
				s1[i] = toupper(s1[i]);
			}

			isFirstNameistLetter = (s1[i] == ' ' ? true : false);
		}
		return s1;
	}

	string UpperFirstNameistLetterOfEachWord()
	{
		return UpperFirstNameistLetterOfEachWord(_Value);
	}

	static string lowerFirstNameistLetterOfEachWord(string s1)
	{
		bool isFirstNameistLetter = true;

		for (short i = 0; i < s1.length(); i++)
		{
			if (s1[i] != ' ' && isFirstNameistLetter)
			{
				s1[i] = tolower(s1[i]);
			}

			isFirstNameistLetter = (s1[i] == ' ' ? true : false);
		}
		return s1;
	}

	string lowerFirstNameistLetterOfEachWord()
	{
		return lowerFirstNameistLetterOfEachWord(_Value);
	}

	static string UpperAllString(string s1)
	{

		for (short i = 0; i < s1.length(); i++)
		{

			s1[i] = toupper(s1[i]);

		}
		return s1;
	}

	string UpperAllString()
	{
		return UpperAllString(_Value);
	}


	static string LowerAllLetterOfString(string s1)
	{

		for (short i = 0; i < s1.length(); i++)
		{
			s1[i] = tolower(s1[i]);
		}
		return s1;
	}

	string LowerAllLetterOfString()
	{
		return LowerAllLetterOfString(_Value);
	}

	static char Invertlettercase(char char1)
	{
		return isupper(char1) ? tolower(char1) : toupper(char1);
	}

	static string InvertLetterCaseinString(string s1)
	{

		for (short i = 0; i < s1.length(); i++)
		{

			s1[i] = Invertlettercase(s1[i]);
		}
		return s1;
	}

	string InvertLetterCaseinString()
	{
		return InvertLetterCaseinString(_Value);
	}

	enum enWhatToCount { SmallLetter = 1, CapitalLetter = 2, All = 3 };
	/*short setchoiceCpOrSm()
	{
		short ChoiceCapitalOrSmall;
		cout << "Please Enter Your Choise :(  SmallLetter = 1, CapitalLetter = 2, All = 3 )\n";
		cin >> ChoiceCapitalOrSmall;
		return ChoiceCapitalOrSmall;
	}*/

	static enWhatToCount SetChoice()
	{
		short ChoiceCapitalOrSmall;
		cout << "Please Enter Your Choise :(  SmallLetter = 1, CapitalLetter = 2, All = 3 )\n";
		cin >> ChoiceCapitalOrSmall;
		return static_cast<enWhatToCount>(ChoiceCapitalOrSmall);
	}
	static short CountLetter(string s1, enWhatToCount WhatToCount = enWhatToCount::All)
	{
		if (WhatToCount == enWhatToCount::All)
		{
			return s1.length();
		}
		short counter = 0;

		for (short i = 0; i < s1.length(); i++)
		{
			if (WhatToCount == enWhatToCount::CapitalLetter && isupper(s1[i]))
			{
				cout << s1[i] << endl;
				counter++;
			}

			if (WhatToCount == enWhatToCount::SmallLetter && islower(s1[i]))
			{
				cout << s1[i] << endl;
				counter++;
			}


		}
		return counter;
	}

	short CountLetter()
	{
		return CountLetter(_Value, SetChoice());
	}

	static char  ReadCharcter()
	{
		char ch1;
		cout << "please enter a Character ? \n";
		cin >> ch1;
		return ch1;
	}
	static short Ceckletter(string s1, char char1)
	{
		short counter = 0;

		for (short i = 0; i < s1.length(); i++)
		{
			if (s1[i] == char1)
			{
				counter++;
			}
		}
		return counter;
	}

	short Ceckletter()
	{
		return Ceckletter(_Value, ReadCharcter());
	}
	static bool MatchCase()
	{
		bool CheckMatchCase;
		cout << "Do You Want Match Case Or Not\n";
		cin >> CheckMatchCase;
		return CheckMatchCase;
	}
	static short CheckAndCountletter(string s1, char char1, bool Matchcase = true)
	{
		short counter = 0;

		for (short i = 0; i < s1.length(); i++)
		{
			if (Matchcase)
			{
				if (s1[i] == char1)
					counter++;
			}
			else
			{
				if (toupper(s1[i]) == toupper(char1))
					counter++;
			}

		}
		return counter;
	}

	short CheckAndCountletter()
	{
		return  CheckAndCountletter(_Value, ReadCharcter(), MatchCase());

	}
	static bool IsVowel(char ch1)
	{
		ch1 = tolower(ch1);
		return ((ch1 == 'a') || (ch1 == 'e') || (ch1 == 'i') || (ch1 == 'o') ||
			(ch1 == 'u'));
	}

	static short CountVowels(string s1)
	{
		short counter = 0;

		for (short i = 0; i < s1.length(); i++)
		{
			if (IsVowel(s1[i]))

				counter++;
		}
		return counter;
	}

	short CountVowels()
	{
		return CountVowels(_Value);
	}
	static void PrintVowels(string s1)
	{
		cout << "\nVowels Letter In String  :  \n";

		for (short i = 0; i < s1.length(); i++)
		{
			if (IsVowel(s1[i]))

				cout << s1[i] << "  ";
		}
		cout << endl;
	}
	void PrintVowels()
	{
		PrintVowels(_Value);
	}
	static void PrintEachWordInString(string s1)
	{
		string delim = " ";
		short pos = 0;
		string Sword;
		cout << "\nYour String Words are : \n\n";
		while ((pos = s1.find(delim)) != std::string::npos)
		{
			Sword = s1.substr(0, pos);
			if (Sword != " ")
			{
				cout << Sword << endl;
			}
			s1.erase(0, pos + delim.length());
		}
		if (s1 != " ")
		{
			cout << s1 << endl;
		}
	}
	void PrintEachWordInString()
	{
		PrintEachWordInString(_Value);
	}

	static string ReadDelim()
	{
		string Delim;
		cout << "\nplease Enter A Delimter in String \n";
		cin >> Delim;
		return Delim;
	}
	static vector<string> SplitString(string S1, string Delim)
	{

		vector<string> vString;

		short pos = 0;
		string sWord; // define a string variable  

		// use find() function to get the position of the delimiters  
		while ((pos = S1.find(Delim)) != std::string::npos)
		{
			sWord = S1.substr(0, pos); // store the word   
			 //if (sWord != "")
			 //{
			vString.push_back(sWord);
			//}

			S1.erase(0, pos + Delim.length());  /* erase() until positon and move to next word. */
		}

		if (S1 != "")
		{
			vString.push_back(S1); // it adds last word of the string.
		}

		return vString;

	}
	vector <string> SplitString()
	{
		return SplitString(_Value , ReadDelim());
	}

	static string TrimLeft(string s1)
	{
		for (short i = 0; i < s1.length(); i++)
		{
			if (s1[i] != ' ')
			{
				return s1.substr(i, s1.length() -
					i);
			}
		}
		return " ";
	}

	string TrimLeft()
	{
		return TrimLeft(_Value);
	}
	static string TrimRight(string s1)
	{
		for (short i = s1.length() - 1; i >= 0; i--)
		{
			if (s1[i] != ' ')
			{
				return s1.substr(0, i + 1);
			}
		}
		return " ";
	}
	string TrimRight()
	{
		return TrimRight(_Value);
	}

	static string Trim(string s1)
	{
		return (TrimLeft(TrimRight(s1)));
	}
	string Trim()
	{
		return Trim(_Value);
	}

	string ReadDelimYouWant()
	{
		string Delim;
		cout << "please Enter A Delimter You Want  in String \n";
		cin >> Delim;
		return Delim;
	}

	static string JoinString(vector<string> vstring, string delim)
	{
		string s1 = " ";

		for (string& s : vstring)
		{
			s1 = s1 + s + delim;
		}

		return (s1.substr(0, s1.length() - delim.length()));
	}

	string JoinString()
	{
		return JoinString(this->SplitString(), ReadDelimYouWant());
	}

	static string ReverseString(string s1)
	{
		vector <string> vstring = SplitString(s1, ReadDelim());
		vector<string>::iterator  iter = vstring.end();
		string s2 = " ";
		while (iter != vstring.begin())
		{
			iter--;
			s2 = s2 + *iter + " ";
		}
		return (s2.substr(0, s2.length() - 1));
	}

	string ReverseString()
	{
		return ReverseString(_Value);
	}
	static string ReadStringToReplace()
	{
		string ToReplace;
		cout << "Please enter A string To Replace\n";
		cin >> ToReplace;
		return ToReplace;
	}

	static string ReadStringReplaceTo()
	{
		string ToReplace;
		cout << "Please enter A string ReplaceTo \n";
		cin >> ToReplace;
		return ToReplace;
	}
	static string ReplaceWordInString(string s1, string StringToReplace,
		string ReplaceTo)
	{
		short pos = s1.find(StringToReplace);
		while ((pos != std::string::npos))
		{
			s1 = s1.replace(pos, StringToReplace.length(), ReplaceTo);
			pos = s1.find(StringToReplace);
		}
		return s1;
	}

	string ReplaceWordInString()
	{
		return ReplaceWordInString(_Value, ReadStringToReplace(),
			ReadStringReplaceTo());
	}
	static  string GetUpperOfWord(string s1)
	{
		for (short i = 0; i < s1.length(); i++)
		{
			if (s1[i] != ' ')
			{
				s1[i] = toupper(s1[i]);
			}
		}
		return s1;
	}
	static string ReplaceString(string s1, string StringToReplace, string ReplaceTo,
		bool matchcase = true)
	{
		vector <string> vstring = SplitString(s1, " ");
		for (string& Sword : vstring)
		{
			if (matchcase)
			{
				if (Sword == StringToReplace)
					Sword = ReplaceTo;
			}

			else
			{

				if (GetUpperOfWord(Sword) == GetUpperOfWord(StringToReplace))

					Sword = ReplaceTo;
			}

		}
		return JoinString(vstring, " ");
	}
	string ReplaceString()
	{
		return ReplaceString(_Value, ReadStringToReplace(), ReadStringReplaceTo(),
			MatchCase());
	}

	static string RemovePunctuationsFirstNameomString(string s1)
	{
		string s2 = " ";
		for (short i = 0; i < s1.length(); i++)
		{
			if (!ispunct(s1[i]))
			{
				s2 += s1[i];
			}
		}
		return s2;
	}

	string RemovePunctuationsFirstNameomString()
	{
		return RemovePunctuationsFirstNameomString(_Value);
	}

	static string NumberToText(int Number)
	{

		if (Number == 0)
		{
			return "";
		}

		if (Number >= 1 && Number <= 19)
		{
			string arr[] = { "", "One","Two","Three","Four","Five","Six","Seven",
		"Eight","Nine","Ten","Eleven","Twelve","Thirteen","Fourteen",
		  "Fifteen","Sixteen","Seventeen","Eighteen","Nineteen" };

			return  arr[Number] + " ";

		}

		if (Number >= 20 && Number <= 99)
		{
			string arr[] = { "","","Twenty","Thirty","Forty","Fifty","Sixty","Seventy","Eighty","Ninety" };
			return  arr[Number / 10] + " " + NumberToText(Number % 10);
		}

		if (Number >= 100 && Number <= 199)
		{
			return  "One Hundred " + NumberToText(Number % 100);
		}

		if (Number >= 200 && Number <= 999)
		{
			return   NumberToText(Number / 100) + "Hundreds " + NumberToText(Number % 100);
		}

		if (Number >= 1000 && Number <= 1999)
		{
			return  "One Thousand " + NumberToText(Number % 1000);
		}

		if (Number >= 2000 && Number <= 999999)
		{
			return   NumberToText(Number / 1000) + "Thousands " + NumberToText(Number % 1000);
		}

		if (Number >= 1000000 && Number <= 1999999)
		{
			return  "One Million " + NumberToText(Number % 1000000);
		}

		if (Number >= 2000000 && Number <= 999999999)
		{
			return   NumberToText(Number / 1000000) + "Millions " + NumberToText(Number % 1000000);
		}

		if (Number >= 1000000000 && Number <= 1999999999)
		{
			return  "One Billion " + NumberToText(Number % 1000000000);
		}
		else
		{
			return   NumberToText(Number / 1000000000) + "Billions " + NumberToText(Number % 1000000000);
		}


	}



};

