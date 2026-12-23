//welcome to the banking system                                                                           //DEVELOPED BY RAMEEN JUNAID, ID:F2024266341
#include<iostream>                                                                                          //START OF HER CODE
#include<string>
using namespace std;
//limit of accounts to be created and stored
const int acc_limit = 100;
//numbers of accounts created account count
int acc_count = 0;
//initialize 4 arrays of (account number,account holder name,account type,account balance) to store acoount details
int acc_num[acc_limit];
double acc_balance[acc_limit];
string acc_holname[acc_limit];
string acc_type[acc_limit];
string passcode[acc_limit];
int loggedInAccountLocation=0;
//write a function with int datatype to return the value to find an account by entering account number 
int find(int a)         //a is the account number
{
	for (int i = 0; i < acc_count; i++)
	{
		if (acc_num[i] == a)
		{
			return i;                 //return to the index number of the found account
		}
	}
	return -1;                  //to return value if account is not found
}
//write a function to create an account by taking input account number from the user 
void create_acc()
{
	if (acc_count >= acc_limit)
	{
		cout << "Account Limit is Reached.Cannot Create More Accounts." << endl;
		return;
	}
	int n;                       //initialize account number,balance,holdername,type
	double b;                    //n for account number,h for account holder name,t for account type and b for account balance
	string h, t, p;           //p is for passcode
	cout << "Enter Account Number:";
	cin >> n;
	//clear all the buffers to prevent from the getline issues after the cin operator
	cin.ignore();
	cout << "Enter Account Holder Name (Username): "; //take input of account holder name from the user using getline function for string
	getline(cin, h);
	cout << "Enter Your Passcode:";
	getline(cin, p);
	cout << "Enter Account Type (Savings/Checkings): ";   //take input of account type from the user using getline function for string
	getline(cin, t);
	cout << "Enter Initial Deposit: ";                 //take input the intial deposit in the created account 
	cin >> b;
	        //validate your initial deposit
	if (b < 0)
	{
		cout << "Initial Deposit Cannot be Negative.Please Try Again." << endl;
		return;
	}
	     //now store the account details in the arrays created before
	acc_num[acc_count] = n;
	acc_balance[acc_count] = b;
	acc_holname[acc_count] = h;
	acc_type[acc_count] = t;
	passcode[acc_count] = p;
	acc_count++;
	cout << "Account Created Successfully!" << endl;                                                    
}                                                                                                                                                                              
//write a function th balance check and inquire                                                        
void inquiry()                                                                                                
{
	int n;
	string p;
	cout << "Enter Account Number:";
	cin >> n;
	cin.ignore();
	cout << "Enter Your Passcode:";
	getline(cin, p);
	int index = find(n);
	if(index == -1)
	{
		cout << "Account Not Found!" << endl;
		return ;
	} 
	cout << "Your Current Balance is: " << acc_balance[index] << endl;                                   //DEVELOPED BY RAMEEN JUNAID, ID:F2024266341
}                                                                                                                //END IF HER CODE
//write a function to deposit amount in the account by using account number                                  //DEVELOPED BY SAUD AZIZ, ID:F2024266326
void deposit()                                                                                                        //START OF HIS CODE
{
	int n;                  //initialize n for account number and a for amount to be deposited
	double a;
	string p;
	cout << "Enter Account Number: ";                 //input account number nad deposit ammount and check if account number dont exsits 
	cin >> n;                                         //and the deposited amount should be positive
	cin.ignore();
	cout << "Enter Your Passcode:";
	getline(cin, p);
	int index = find(n);
	if (index == -1)
	{
		cout << "Account not found!" << endl;
		return;
	}
	cout << "Enter Amount To Deposit: ";
	cin >> a;
	if (a <= 0)
	{
		cout << "Deposit Amount Must Be Positive:" << endl;
		return;
	}
	    //now store the amount in the balance array of the account
	acc_balance[index] += a;
	cout << "Deposit Successfull!.Your New Balance is:" << acc_balance[index] << endl;                          
}
//write a function to withdraw amount from the existing account by using account number
void withdraw()
{
	int n;                   //initialize n for account number and a for withdrawl amount
	double a;
	string p;
	cout << "Enter Account Number:";
	cin >> n;
	cin.ignore();
	cout << "Enter Your Passcode:";
	getline(cin, p);
	int index = find(n);
	if (index == -1)
	{
		cout << "Account Not Found!..." << endl;
		return;
	}
	cout << "Enter Amount To Withdraw: ";
	cin >> a;
	if (a <= 0)
	{
		cout << "Withdrawl Must Be Positive:" << endl;
		return;
	}
	if (acc_balance[index] < a)
	{
		cout << "Insufficient Balance." << endl;
		return;
	}
	acc_balance[index] -= a;
	cout << "Withdrawl Successfull!..Your New Balance is: " << acc_balance[index] << endl;                   //DEVELOPED BY SAUD AZIZ, ID:F2024266326
}                                                                                                                   //END OF HIS CODE
void display();
void UserMenu();
void AccountLogin(){                                                                                //DEVELOPED BY RANA AHMED FIAZ, ID:F2024266266328
    string loginUsername, loginPassword;                                                                     //START OF HIS CODE
    bool successfulLogin = false;
    int attempts = 3;

    cout << "Enter username: ";
    cin >> loginUsername;

for (int i = 0; i < acc_count; i++) {
        if (loginUsername == acc_holname[i]) {
            while (attempts > 0) {
                cout << "Enter password: ";
                cin >> loginPassword;
                                if (loginPassword == passcode[i]) {
                    successfulLogin = true;
                    loggedInAccountLocation = i;
                    break;
                } else {
                    attempts--;
                    cout << "Incorrect password. You have " << attempts << " attempts left.\n";
                }
            }
            break;
        }
    }
     if (successfulLogin) {
        cout << "Access Granted - " << acc_holname[loggedInAccountLocation] << endl;
        display();
    } else {
        cout << "Login Failed! Returning to main menu.\n";
        UserMenu();
    }
}
//write a function to let user view their account deatails (an existing account)
void view_acc()
{
	int n;                      //initialize n for account number
	string p;
	cout << "Enter Account Number:";
	cin >> n;
	cin.ignore();
	cout << "Enter Your Passcode:";
	getline(cin, p);
	int index = find(n);
	if (index == -1)
	{
		cout << "Account not Found!..." << endl;
		return;
	}
	cout << "Account Number: " << acc_num[index] << endl;
	cout << "Account Holder Name (Username): " << acc_holname[index] << endl;
	cout << "Account Type: " << acc_type[index] << endl;
	cout << "Account Balance: " << acc_balance[index] << endl;                                         //DEVELOPED BY RANA AHMED FIAZ, ID:F2024266323
}                                                                                                               //END OF HIS CODE
void UserMenu() {                                                                                   //DEVELOPED BY RIMZA MUGHAL NAEEM, ID:F2024266338
    cout << "==============================================" << endl;                                           //START OF HER CODE
	cout << "         WELCOME To BANKING SYSTEM            " << endl;
	cout << "==============================================" << endl << endl;
    char userSelection;

    cout << "\n1 -> Login\n2 -> Create New Account\n3 -> Quit\n> ";
    cin >> userSelection;

    switch (userSelection) {
        case '1':
            AccountLogin();
            break;
        case '2':
            create_acc();
            UserMenu();
            break;
        case '3':
            cout << "Goodbye!\n";
            break;
        default:
            cout << "Invalid selection.\n";
            UserMenu();
    }
}
//write a function to display the menu to perform functions in this banking system
//and also call all the above functions defined using switch statements code it
void display()
{
	int choice;                        
	do                                               
	{                                          //create a menu for display and so that user can enter choice
	
		cout << "------------------- Menu ---------------------" << endl;
		cout << "1. Create An Account" << endl;
		cout << "2. Deposit Amount" << endl;
		cout << "3. Withdraw Amount" << endl;
		cout << "4. Balance Inquiry" << endl;
		cout << "5. View Account Details" << endl;
		cout << "6. Exit" << endl << endl;
		cout << "Enter Your Choice:";
		cin >> choice;
		switch (choice)
		{
		case 1:
			create_acc();
			break;
		case 2:
			deposit();
			break;
		case 3:
			withdraw();
			break;
		case 4:
			inquiry();
			break;
		case 5:
			view_acc();
			break;
		case 6:
			cout << "Logout." << endl;
			UserMenu();
			break;	
		default:
			cout << "INVALID CHOICE!...PLEASE TRY AGAIN." << endl;
		}
	} while (choice != 6);                                                                     
}                                                                                 
//write the main function to to call the display function so that all the functions can be performed
int main()
{
	UserMenu();
	return 0;                                                                                      //DEVELOPED BY RIMZA MUGHAL NAEEM, ID:F2024266338
}                                                                                                             //END OF HER CODE