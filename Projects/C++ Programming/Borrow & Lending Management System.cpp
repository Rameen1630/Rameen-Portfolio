#include<iostream>
#include<Windows.h>
using namespace std;
class transaction
{
public:
	int transactionId;
	int amount;
	int borrowerId;
	int lenderId;
	int borrowDay;
	int allowedDays;
	int fine;
	int remainingbal;
	transaction* next;
	transaction(int t, int a, int b, int l, int bd, int ad, int f)
	{
		transactionId = t;
		amount = a;
		borrowerId = b;
		lenderId = l;
		borrowDay = bd;
		allowedDays = ad;
		fine = f;
		remainingbal = a;
		next = NULL;
	}
};
class User 
{
public:
	int id;
	string name;
	bool active;
	transaction* loans;
	transaction* payments;
	User* left;
	User* right;
	User(int i, string n)
	{
		id = i;
		name = n;
		active = true;
		loans = NULL;
		payments = NULL;
		left = NULL;
		right = NULL;
	}
};
User* root = NULL;
User* InsertUser(User* root, int id, string name)
{
	if (root == NULL)
	{
		return new User(id, name);
	}
	if (id < root->id)
	{
		root->left = InsertUser(root->left, id, name);
	}
	else if (id > root->id)
	{
		root->right = InsertUser(root->right, id, name);
	}
	return root;
}
void AddUser()
{
	int i;
	string n;
	cout << "Enter ID: ";
	cin >> i;
	cout << "Enter Name: ";
	cin >> n;
	root = InsertUser(root, i, n);
}
User* FindUser(User* root, int id)
{
	if (root == NULL || root->id == id)
	{
		return root;
	}
	if (id < root->id)
	{
		return FindUser(root->left, id);
	}
	else
	{
		return FindUser(root->right, id);
	}
}
void UpdateUser()
{
	int oldId;
	cout << "Enter Current ID: ";
	cin >> oldId;
	User* u = FindUser(root, oldId);
	if (u == NULL || u->active == false)
	{
		cout << "User Not Found Or Inactive." << endl;
		return;
	}
	string newName;
	int newID;
	cout << "Enter New Name: ";
	cin >> newName;
	cout << "Enter New ID: ";
	cin >> newID;
	u->active = false;
	root = InsertUser(root, newID, newName);
	cout << "User Updated Successfully!..." << endl;
}
void DeleteUser()
{
	int id;
	cout << "Enter ID: ";
	cin >> id;
	User* u = FindUser(root, id);
	if (u == NULL)
	{
		return;
	}
	u->active = false;
}
void SearchUser()
{
	int id;
	cout << "Enter ID: ";
	cin >> id;
	User* u = FindUser(root, id);
	if (u == NULL)
	{
		cout << "User Not Found!..." << endl;
	}
	else
	{
		cout << "ID: " << u->id << endl;
		cout << "Name: " << u->name << endl;
		if (u->active == true)
		{
			cout << "Active: Yes" << endl;
		}
		else
		{
			cout << "Active: No" << endl;
		}
	}
}
void List(User* root)
{
	if (root == NULL)
	{
		return;
	}
	List(root->left);
	cout << "ID: " << root->id << endl;
	cout << "Name: " << root->name << endl;
	if (root->active == true)
	{
		cout << "Active: Yes" << endl;
	}
	else
	{
		cout << "Active: No" << endl;
	}
	cout << "-------------------------" << endl;
	List(root->right);
}
void ListUser()
{
	List(root);
}
void UserManagement()
{
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);              //used for color the text
	SetConsoleTextAttribute(h, 13);
	int c;
	do
	{
		cout << "------ USER MANAGEMENT -----" << endl;
		cout << "1.Add User" << endl;
		cout << "2.Update User" << endl;
		cout << "3.Delete User" << endl;
		cout << "4.Search User" << endl;
		cout << "5.List All Users" << endl;
		cout << "6.Go Back To Main Menu" << endl;
		cout << "Enter Your Choice: ";
		cin >> c;
		switch (c)
		{
		case 1:
			AddUser();
			break;
		case 2:
			UpdateUser();
			break;
		case 3:
			DeleteUser();
			break;
		case 4:
			SearchUser();
			break;
		case 5:
			ListUser();
			break;
		case 6:
			cout << "Returning To The Main Menu." << endl;
			break;
		default:
			cout << "INVALID CHOICE!..." << endl;
		}
	} while (c != 6);
	SetConsoleTextAttribute(h, 11);
}
void AddToList(transaction*& head, transaction* t)
{
	if (head == NULL)
	{
		head = t;
	}
	else
	{
		t->next = head;
		head = t;
	}
}
int globalTID = 1;
void BorrowMoney()
{
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);              //used for color the text
	SetConsoleTextAttribute(h, 10);
	int bID;
	int lID;
	cout << "Borrower ID: ";
	cin >> bID;
	cout << "Lender ID: ";
	cin >> lID;
	User* borrower = FindUser(root, bID);
	User* lender = FindUser(root, lID);
	if (borrower == NULL || lender == NULL)
	{
		cout << "User Not Found!..." << endl;
		SetConsoleTextAttribute(h, 11);
		return;
	}
	if (borrower->active == false || lender->active == false)
	{
		cout << "One Of The Users Is Inactive." << endl;
		SetConsoleTextAttribute(h, 11);
		return;
	}
	int a;
	int d;
	int ad;
	int f;
	cout << "Amount: ";
	cin >> a;
	cout << "Borrow Day: ";
	cin >> d;
	cout << "Allowed Days: ";
	cin >> ad;
	cout << "Fine %: ";
	cin >> f;
	transaction* t = new transaction(globalTID, a, bID, lID, d, ad, f);
	globalTID++;
	AddToList(borrower->loans, t);
	AddToList(lender->payments, t);
	cout << "Transaction Added Successfully!..." << endl;
	SetConsoleTextAttribute(h, 11);
}
void ReturnLoan()
{
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);              //used for color the text
	SetConsoleTextAttribute(h, 12);
	int bID;
	int lID;
	int TID;
	int rd;
	int p;
	cout << "Borrower ID : ";
	cin >> bID;
	cout << "Lender ID: ";
	cin >> lID;
	User* borrower = FindUser(root, bID);
	User* lender = FindUser(root, lID);
	if (borrower == NULL || lender == NULL)
	{
		SetConsoleTextAttribute(h, 11);
		return;
	}
	cout << "Transaction ID: ";
	cin >> TID;
	cout << "Return Day: ";
	cin >> rd;
	cout << "Amount Paid: ";
	cin >> p;
	transaction* t = borrower->loans;
	while (t != NULL)
	{
		if (t->transactionId == TID && t->lenderId == lID)
		{
			if (rd > t->borrowDay + t->allowedDays)
			{
				int fine = (t->remainingbal * t->fine) / 100;
				t->remainingbal = t->remainingbal + fine;
			}
			t->remainingbal = t->remainingbal - p;
			if (t->remainingbal < 0)
			{
				t->remainingbal = 0;
			}
			cout << "Remaining Balance: " << t->remainingbal << endl;
			SetConsoleTextAttribute(h, 11);
			return;
		}
		t = t->next;
	}
	SetConsoleTextAttribute(h, 11);
}
void LoanTransfer()
{
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);              //used for color the text
	SetConsoleTextAttribute(h, 14);
	int newBorrower;
	int oldBorrower;
	int tid;
	cout << "New Borrower ID: ";
	cin >> newBorrower;
	cout << "Old Borrower ID: ";
	cin >> oldBorrower;
	cout << "Transaction ID: ";
	cin >> tid;
	User* newu = FindUser(root, newBorrower);
	User* oldu = FindUser(root, oldBorrower);
	if (newu == NULL || oldu == NULL)
	{
		SetConsoleTextAttribute(h, 11);
		return;
	}
	transaction* prev = NULL;
	transaction* t = oldu->loans;
	while (t != NULL)
	{
		if (t->transactionId == tid)
		{
			if (prev == NULL)
			{
				oldu->loans = t->next;
			}
			else
			{
				prev->next = t->next;
			}
			t->borrowerId = newBorrower;
			AddToList(newu->loans, t);
			cout << "Loan Transferred." << endl;
			SetConsoleTextAttribute(h, 11);
			return;
		}
		prev = t;
		t = t->next;
	}
	SetConsoleTextAttribute(h, 11);
}
void CheckAccounts()
{
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);              //used for color the text
	SetConsoleTextAttribute(h, 3);
	int id;
	cout << "Enter User ID: ";
	cin >> id;
	User* u = FindUser(root, id);
	if (u == NULL)
	{
		SetConsoleTextAttribute(h, 11);
		return;
	}
	int totalBorrow = 0;
	int totalRemain = 0;
	transaction* t = u->loans;
	while (t != NULL)
	{
		totalBorrow = totalBorrow + t->amount;
		totalRemain = totalRemain + t->remainingbal;
		t = t->next;
	}
	cout << "Total Borrowed: " << totalBorrow << endl;
	cout << "Remaining Balance: " << totalRemain << endl;
	SetConsoleTextAttribute(h, 11);
}
void CheckTransactions()
{
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);              //used for color the text
	SetConsoleTextAttribute(h, 12);
	int p1;
	int p2;
	cout << "Enter Person 1 ID: ";
	cin >> p1;
	cout << "Enter Person 2 ID: ";
	cin >> p2;
	User* u = FindUser(root, p1);
	if (u == NULL)
	{
		SetConsoleTextAttribute(h, 11);
		return;
	}
	transaction* t = u->loans;
	while (t != NULL)
	{
		if (t->lenderId == p2)
		{
			cout << "Borrowed From " << p2 << " |Transaction ID: " << t->transactionId << " Amount: " << t->amount << endl;
		}
		t = t->next;
	}
	t = u->payments;
	while (t != NULL)
	{
		if (t->borrowerId == p2)
		{
			cout << "Lent To " << p2 << " |Transaction ID: " << t->transactionId << " Amount: " << t->amount << endl;
		}
		t = t->next;
	}
	SetConsoleTextAttribute(h, 11);
}
void SummarizeRec(User* r)
{
	if (r == NULL)
	{
		return;
	}
	SummarizeRec(r->left);
	transaction* t = r->loans;
	while (t != NULL)
	{
		cout << "User " << r->id << " Remaining Balance: " << t->remainingbal << endl;
		t = t->next;
	}
	SummarizeRec(r->right);
}
void Summarize()
{
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);              //used for color the text
	SetConsoleTextAttribute(h, 2);
	SummarizeRec(root);
	SetConsoleTextAttribute(h, 11);
}
int main()
{
	system("title DS THEORY PROJECT ");
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);              //used for color the text
	SetConsoleTextAttribute(h, 11);
	int c;
	do
	{
		cout << endl << "==================================" << endl;
		cout << "BORROW & LENDING MANAGEMENT SYSTEM" << endl;
		cout << "==================================" << endl << endl;
		cout << "======== MAIN MENU =========" << endl;
		cout << "1.User Management" << endl;
		cout << "2.Borrow Money" << endl;
		cout << "3.Return Loan" << endl;
		cout << "4.Loan Transfer" << endl;
		cout << "5.Check Accounts" << endl;
		cout << "6.Check Transactions" << endl;
		cout << "7.Summarize System Accounts" << endl;
		cout << "8.Exit The System" << endl;
		cout << "Enter Your Choice: ";
		cin >> c;
		switch (c)
		{
		case 1:
			cout << endl;
			UserManagement();
			break;
		case 2:
			cout << endl;
			BorrowMoney();
			break;
		case 3:
			cout << endl;
			ReturnLoan();
			break;
		case 4:
			cout << endl;
			LoanTransfer();
			break;
		case 5:
			cout << endl;
			CheckAccounts();
			break;
		case 6:
			cout << endl;
			CheckTransactions();
			break;
		case 7:
			cout << endl;
			Summarize();
			break;
		case 8:
			cout << endl;
			cout << "Exiting From The System." << endl;
			break;
		default:
			cout << endl;
			cout << "INVALID CHOICE!..." << endl;
		}
	} while (c != 8);
	return 0;
}