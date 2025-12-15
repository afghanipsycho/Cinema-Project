//#include <iostream>
//#include <cctype>
//#include <iomanip>
//#include <string.h>
//#include <fstream>
//
//using namespace std;
//
//void Login();
//void SignUp();
//void mainMenu();
//void Admin(string);
//int main()
//{
//
//	int choice;
//
//	mainMenu();
//
//	cin >> choice;
//	system("cls");
//	switch (choice)
//	{
//	case 1:
//		Login();
//		break;
//	case 2:
//		
//		SignUp();
//		break;
//	case 3:
//
//		exit(0);
//		break;
//	default:
//		system("cls");
//		cout << " Invalid Option\n" << endl;
//	
//		return 0;
//
//
//
//	}
//}
//
//void mainMenu()
//{
//	
//	cout << "=====================================\n";
//	cout << "         Welcome to Cinema Management      \n";
//	cout << "=====================================\n";
//	cout << " 1. Login\n";
//	cout << " 2. Sign Up\n";
//	cout << " 3. Exit\n";
//	cout << "=====================================\n";
//	cout << " Please enter your choice: ";
//}
//
//
//void Login()
//{
//	bool found = false;
//	string userID, Password, id, pass;
//	cout << " Please Enter a Username and Password : \n" << endl;
//	cout << " Username : ";
//	cin >> userID;
//	cout << " Password : ";
//	cin >> Password;
//
//	ifstream input("record.txt");
//
//	while (input >> id >> pass)
//	{
//		if (id == userID && pass == Password)
//		{
//			found = true;
//			system("cls");
//			break; // stop reading once we found a match
//		}
//	}
//	input.close();
//
//	if (found)
//	{
//		cout << userID << "\n Your Login is successful \n Thanks for Logging in ! \n";
//		main(); // preserve your current flow; consider replacing with a menu-return instead of recursion
//	}
//	else
//	{
//		cout << "Login failed: invalid username or password.\n";
//		Login();
//		// optionally call main() or return to a menu here
//	}
//
//	
//}
//void SignUp()
//{
//
//
//	string SuserID, SiD, SpassWord, Spass;
//	system("cls");
//	cout << "Enter Your Username : ";
//	cin >> SuserID;
//	cout << "Enter Password : ";
//	cin >> SpassWord;
//
//	ofstream f1("record.txt", ios::app);
//	f1 << SuserID << " " << SpassWord << endl;
//	system("cls");
//	main();
//}
//
//
//
//
////  After Login Ask if They are admin or user
//
//
//
//
//void Admin()
//{
//
//
//
//
//}
//
//
//
////  If admin Show Admin Menu
//
//// view available movies
//
//// Display movie list or on screen
//
//
////  If user Show User Menu
//
//// view all movies
//
//// book tickets
//
//// select seats in 2D array
//
//// logout
//
//
