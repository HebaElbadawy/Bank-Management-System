#include<iostream>
#include<string>
#include"ClsBankClient.h"
#include"clsInputValidate.h"
#include"clsMainScreen.h"
#include"clsLoginScreen.h"
#include <iomanip>
#include <filesystem>
using namespace std;


int main()
{

  while (true)
  {
                
        if (!clsLoginScreen::ShowLoginScreen());
        {
            break;
        }
        
  }
    
    
    system("pause>0");
    return 0;

}