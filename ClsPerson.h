#pragma once
#include < iostream>
using namespace std;
class ClsPerson
{
private:
	string _FirstName;
	string _LastName;
	string _Email ;
	string _Phone ;
public:

	ClsPerson()
	{

	}
	ClsPerson(string FirstName, string LastName, string Email, string Phone)
	{
		_FirstName = FirstName;
		_LastName = LastName;
		_Email = Email;
		_Phone = Phone;

	}
	
	void SetFirstName(string FirstName)
	{
		_FirstName = FirstName;
	}
	string GetFirstName()
	{
		return _FirstName;
	}
	__declspec(property(get = GetFirstName, put = SetFirstName)) string
		FirstName;
	void SetLastName(string LastName)
	{
		_LastName = LastName;
	}
	string GetLastName()
	{
		return _LastName;
	}
	__declspec(property(get = GetLastName, put = SetLastName)) string
		LastName;

	void SetEmail(string Email)
	{
		_Email = Email;
	}
	string GetEmail()
	{
		return _Email;
	}
	__declspec(property(get = GetEmail, put = SetEmail)) string
		Email;

	void SetPhone(string Phone)
	{
		_Phone = Phone;
	}
	string GetPhone()
	{
		return _Phone;
	}
	__declspec(property(get = GetPhone, put = SetPhone)) string
		Phone;

	string FullName()
	{
		return _FirstName + " " + _LastName;
	}
	void Print()
	{
		cout << "\n Info \n";
		cout << "-------------------\n";
		cout << " FirstName :" << _FirstName << endl;
		cout << " Last Name :" << _LastName << endl;
		cout << " Full Name :" << FullName() << endl;
		cout << " Email :" << _Email << endl;
		cout << " Phone :" << _Phone << endl;
		cout << "---------------------\n";
	}
	void SendEmail(string Subject, string Body)
	{
		cout << "The Following Massage Sent Successfully T0 Email : " << _Email << endl;
		cout << "Subject : " << Subject << endl;
		cout << "Body : " << Body << endl;

	}
	void SendSms(string TextMassage)
	{
		cout << "\nThe Following Sms Sent Successfully To Phone : " << _Phone << endl;
		cout << TextMassage << endl;
	}

	/*/static vector<string> FirstName(string S1, string Delim)
	{

		vector<string> vString;

		short pos = 0;
		string sWord; // define a string variable  

		// use find() function to get the position of the delimiters  
		while ((pos = S1.find(Delim)) != std::string::npos)
		{
			sWord = S1.substr(0, pos); // store the word   
			 if (sWord != "")
			 {
			vString.push_back(sWord);
			 }

			S1.erase(0, pos + Delim.length());  /* erase() until positon and move to next word. */
		/* }

		if (S1 != "")
		{
			vString.push_back(S1); // it adds last word of the string.
		}

		return vString;

	}*/
};



