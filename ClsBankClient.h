#pragma once
#include<iostream>
#include"clsDate.h"
#include<string>
#include"ClsPerson.h" 
#include"ClsString.h"
#include"clsInputValidate.h"
#include <vector>
#include <fstream>
using namespace std;
class ClsBankClient : public ClsPerson
{
private:

    enum enMode { EmptyMode = 0, UpdateMode = 1 ,AddNewMode = 2 };
    enMode _Mode;

    string _AccountNumber;
    string _PinCode;
    double _AccountBalance;
    bool _MarkedForDelete = false;
    struct stTransferLogRecord;

    static ClsBankClient _ConvertLinetoClientObject(string Line, string Seperator = "#//#")
    {
        vector<string> vClientData;
        vClientData = clsString::SplitString(Line, Seperator);
        
        return ClsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2],
            vClientData[3], vClientData[4], vClientData[5], stod(vClientData[6]));

    }

    static ClsBankClient _GetEmptyClientObject()
    {
        return ClsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }

    static  vector <ClsBankClient> _LoadClientsDataFromFile()
    {
        vector <ClsBankClient> vClients;

        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;

            while (getline(MyFile, Line))
            {

                ClsBankClient Client = _ConvertLinetoClientObject(Line);

                vClients.push_back(Client);
            }

            MyFile.close();
        }
        return vClients;
    }
    static string  _ConverClientObjectToLine(ClsBankClient Client, string seperator = "#//#")
    {
        string ClientRecord = " ";
        ClientRecord += Client.FirstName + seperator;
        ClientRecord += Client.LastName + seperator;
        ClientRecord += Client.Email + seperator;
        ClientRecord += Client.Phone + seperator;
        ClientRecord += Client.AccountNumber() + seperator;
        ClientRecord += Client.PinCode + seperator;
        ClientRecord += to_string(Client.AccountBalance);
        return ClientRecord;
    }
    void _Update()
    {
        vector <ClsBankClient> _vClients;
        _vClients = _LoadClientsDataFromFile();

        for (ClsBankClient& C : _vClients)
        {
            if (C.AccountNumber() == AccountNumber())
            {
                C = *this;
                break;
            }

        }

        _SaveCleintsDataToFile(_vClients);

    }
    void _AddDataLineToFile(string  stDataLine)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::app);

        if (MyFile.is_open())
        {

            MyFile << stDataLine << endl;

            MyFile.close();
        }

    }
    void _AddNew()
    {

        _AddDataLineToFile(_ConverClientObjectToLine(*this));
    }
    static void _SaveCleintsDataToFile(vector <ClsBankClient> vClients)
    {

        fstream MyFile;
        MyFile.open("Clients.txt", ios::out);//overwrite

        string DataLine;

        if (MyFile.is_open())
        {

            for (ClsBankClient C : vClients)
            {
                if (C.MarkedForDeleted() == false)
                {
                    //we only write records that are not marked for delete.  
                    DataLine = _ConverClientObjectToLine(C);
                    MyFile << DataLine << endl;

                }

            }

            MyFile.close();

        }

    }
   string _PrepareTransferRecord(double Amount , ClsBankClient DestinationClient , string UserName,
       string Seperator = "#//#")
   {
        string TransferRecord = "";
        TransferRecord += ClsDate::GetSystemDateTimeString() + Seperator;
        TransferRecord += AccountNumber() + Seperator;
        TransferRecord += DestinationClient.AccountNumber() + Seperator;
        TransferRecord += to_string(Amount) + Seperator;
        TransferRecord += to_string( AccountBalance) + Seperator;
        TransferRecord += to_string(DestinationClient.AccountBalance) + Seperator;
        TransferRecord += UserName;
        return TransferRecord;
   }
   void  _RegisterTransferLog(double Amount, ClsBankClient DestinationClient, string UserName)
   {
       string stDataLine = _PrepareTransferRecord(Amount,DestinationClient,UserName);
       fstream MyFile;
       MyFile.open("TransferLog.txt", ios::out | ios::app);

       if (MyFile.is_open())
       {

           MyFile << stDataLine << endl;

           MyFile.close();
       }

   }
   static stTransferLogRecord _ConvertTransferRegisterLineToRecord(string line, string seperator = "#//#")
   {
       vector<string>vTransferLogRecord = clsString::SplitString(line, seperator);
       stTransferLogRecord  TransferLogRecord;
       TransferLogRecord.Datetime = vTransferLogRecord[0] ;
       TransferLogRecord.SAccount = vTransferLogRecord[1] ;
       TransferLogRecord.DAccount = vTransferLogRecord[2] ;
       TransferLogRecord.Amount   = stod(vTransferLogRecord[3]);
       TransferLogRecord.SBalance = stod(vTransferLogRecord[4]);
       TransferLogRecord.DBalance = stod(vTransferLogRecord[5]);
       TransferLogRecord.UserName = vTransferLogRecord[6];
       return TransferLogRecord;
   }
public:
    ClsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone,
        string AccountNumber, string PinCode, double AccountBalance)
        : ClsPerson(FirstName, LastName, Email, Phone)
    {
        _Mode = Mode;
        _AccountNumber = AccountNumber;
        _PinCode = PinCode;
        _AccountBalance = AccountBalance;

    }
    struct stTransferLogRecord
    {
        string Datetime;
        string SAccount;
        string DAccount;
        double Amount;
        double SBalance;
        double DBalance;
        string UserName;
    };

    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }
    
    string AccountNumber()
    {
        return  _AccountNumber;
    }
    
    void SetPinCode(string PinCode)
    {
        _PinCode = PinCode;
    }

    string GetPinCode()
    {
        return _PinCode;
    }

    __declspec(property(get = GetPinCode, put = SetPinCode)) string
        PinCode;

    void SetAccountBalance(double AccountBalance)
    {
        _AccountBalance = AccountBalance;
    }

    double GetAccountBalance()
    {
        return _AccountBalance;
    }
    __declspec(property(get = GetAccountBalance, put = SetAccountBalance)) double
        AccountBalance;
    bool MarkedForDeleted()
    {
        return _MarkedForDelete;
    }
    static ClsBankClient Find(string AccountNumber)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                ClsBankClient Client = _ConvertLinetoClientObject(Line);
                    if (Client.AccountNumber() == AccountNumber)
                    {
                        MyFile.close();
                        return Client;
                    }
            }

            MyFile.close();

        }

        return _GetEmptyClientObject();
    }

    static ClsBankClient Find(string AccountNumber, string PinCode)
    {

        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;

            while (getline(MyFile, Line))
            {
                ClsBankClient Client = _ConvertLinetoClientObject(Line);
                if (Client.AccountNumber() == AccountNumber && Client.PinCode == PinCode)
                {
                    MyFile.close();
                    return Client;
                }
              
            }

            MyFile.close();
        }

        return _GetEmptyClientObject();

    }
          
   static bool IsClientExist(string AccountNumber)
   {

       ClsBankClient Client1 = ClsBankClient::Find(AccountNumber);

       return (!Client1.IsEmpty());
   }
   static ClsBankClient GetAddNewClientObject(string AccountNumber)
   {
       return ClsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
   }

   enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1,svFaildAccountNumberExists = 2};

   enSaveResults Save()
   {

       switch (_Mode)
       {
       case enMode::EmptyMode:
       {

           return enSaveResults::svFaildEmptyObject;
       }

       case enMode::UpdateMode:
       {


           _Update();

           return enSaveResults::svSucceeded;

           break;
       }
       case enMode::AddNewMode:
       {
           //This will add new record to file or database
              
               if (ClsBankClient::IsClientExist(_AccountNumber))
           {
               return enSaveResults::svFaildAccountNumberExists;
           }
               
               else
               {
                   _AddNew();

               //We need to set the mode to update after add new
               _Mode = enMode::UpdateMode;
               return enSaveResults::svSucceeded;
               }

           break;
       }
      
       }

   }
   
   bool Delete()
   {
       vector <ClsBankClient> _vClients;
       _vClients = _LoadClientsDataFromFile();

       for (ClsBankClient& C : _vClients)
       {
           if (C.AccountNumber() == _AccountNumber)
           {
               C._MarkedForDelete = true;
               break;
           }

       }

       _SaveCleintsDataToFile(_vClients);

       *this = _GetEmptyClientObject();

       return true;

   }
   static vector <ClsBankClient> GetClientsList()
   {
       return _LoadClientsDataFromFile();
   }
   static float GetTotalBalances()
   {
       vector <ClsBankClient> vClients = ClsBankClient::GetClientsList();

       double TotalBalances = 0;

       for (ClsBankClient Client : vClients)
       {

           TotalBalances += Client.AccountBalance;
       }

       return TotalBalances;

   }
   void Deposit(double Amount)
   {
       _AccountBalance += Amount;
       Save();
   }

   bool Withdraw(double Amount)
   {
       if (Amount > _AccountBalance )
       {
           return false;
       }
       else
       {
           _AccountBalance -= Amount;
           Save();
           return true;
       }
   }
   bool Transfer(float Amount, ClsBankClient& DestinationClient, string UserName)
   {
       if (Amount > AccountBalance)
       {
           return false;
       }

       Withdraw(Amount);
       DestinationClient.Deposit(Amount);
       _RegisterTransferLog(Amount, DestinationClient, UserName);

       return true;
   }
   
   static vector<stTransferLogRecord> GetTransferRegstirList()
   {
       string Line;
       vector<stTransferLogRecord>vTransferLogRecord;
       stTransferLogRecord  TransferLogRecord;
       fstream MyFile;
       MyFile.open("TransferLog.txt", ios::in);//read Mode

       if (MyFile.is_open())
       {
           while (getline(MyFile, Line))
           {
               TransferLogRecord = _ConvertTransferRegisterLineToRecord(Line);
               vTransferLogRecord.push_back(TransferLogRecord);

           }

           MyFile.close();

       }

       return vTransferLogRecord;

   }
  
};

   

