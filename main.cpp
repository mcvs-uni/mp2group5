#include "group5_header.h"
using namespace std;

int main(){
  char userChoice;
  Customer customer;
  Manager manager;
  
  User *user=nullptr;

  do{
  cout<<"============================================\n"; //home page
  cout<<"WELCOME TO GROUP 5 MOVIE TICKETING SYSTEM!\n";
  cout<<"Navigate the homepage using keyboard input.\n";
  cout<<"[1] Customer Portal\n";
  cout<<"[2] Manager Portal\n";
  cout<<"[0] Exit Program\n";
  cout<<"============================================\n";
  cout<<"Select your desired function: ";
  cin>>userChoice;

    switch(userChoice){
      case '1':{
        user=&customer;
      break;
      }

      case '2':{
        if(manager.managerAccess()){
          user=&manager;
        }
        else{
          cout<<"Exceeded maximum number of attempts. Shutting down program now.";
          return 0;
        }

      break;
      }

      case '0':{
        cout<<"Exiting program now.";
        return 0;
      }

      default:{
      cout<<"Invalid input. Please only enter 0, 1, or 2."<<endl;
      break;
      }
    }
    
    if(user!=nullptr){
    user->displayHomeMenu();
    user=nullptr;
    }
  }
  while(userChoice!='0');

  return 0;
}