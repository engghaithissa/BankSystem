#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
using namespace std;

const string ClientsFileName = "Clients.txt";
const string UsersFileName = "Users.txt";

void ShowMainMenu();
void ShowTransactionsScreen();
void ShowManageUsersMenu();
void Login();

struct stClient
{
  string AccountNumber;
  string PinCode;
  string Name;
  string Phone;
  double AccountBalance;
  bool MarkForDelete = false;
};

struct stUser
{
  string Username;
  string Password;
  short Permissions;
  bool MarkForDelete = false;
};

enum enMainMenuOptions
{
  enShowClientsList = 1,
  enAddNewClient = 2,
  enDeleteClient = 3,
  enUpdateClientInfo = 4,
  enFindClient = 5,
  enTransaction = 6,
  enManageUsers = 7,
  enLogout = 8,
  enExit = 9
};

enum enTransactionOptions
{
  enDeposit = 1,
  enWithdraw = 2,
  enShowBalances = 3,
  enGoBackToMainMenu = 4
};

enum enManageUsersOptions
{
  enListUsers = 1,
  enAddNewUser = 2,
  enDeleteUSer = 3,
  enUpdateUser = 4,
  enFindUser = 5,
  enMainMenu = 6
};

enum enMainMenuPermissions
{
  enAll = -1,
  pListClient = 1,
  pAddNewClient = 2,
  pDeleteClient = 4,
  pUpdateClient = 8,
  pFindClient = 16,
  pTransactions = 32,
  pManageUsers = 64,
};

stUser CurrentUser;

short ReadMainMenuOption()
{
  short Choice;

  do
  {
    cout << "Choose What Do You Want To Do [1 -> 9] ? ";
    cin >> Choice;

    if (Choice < 1 || Choice > 9)
      cout << "Incorrect Process, Try Again!, ";

  } while (Choice < 1 || Choice > 9);

  return Choice;
}

short ReadTransactionsOption()
{
  short Choice;

  do
  {
    cout << "Choose What Do You Want To Do [1 -> 4] ? ";
    cin >> Choice;

    if (Choice < 1 || Choice > 4)
      cout << "Incorrect Process, Try Again!, ";

  } while (Choice < 1 || Choice > 4);

  return Choice;
}

short ReadMangeUsersMenuOption()
{
  short Choice;

  do
  {
    cout << "Choose What Do You Want To Do [1 -> 6] ? ";
    cin >> Choice;

    if (Choice < 1 || Choice > 6)
      cout << "Incorrect Process, Try Again!, ";

  } while (Choice < 1 || Choice > 6);

  return Choice;
}

vector<string> SplitString(string Line, string Delimiter = "##")
{
  vector<string> vString;
  short pos = 0;
  string sWord; // define a string variable

  // use find() function to get the position of the delimiters
  while ((pos = Line.find(Delimiter)) != std::string::npos)
  {
    sWord = Line.substr(0, pos); // store the word

    if (sWord != "")
      vString.push_back(sWord);

    Line.erase(0, pos + Delimiter.length()); /* erase() until
    position and move to next word. */
  }

  if (Line != "")
    vString.push_back(Line); // it adds last word of the string (last word after last delimiter).

  return vString;
}

stClient ConvertClientLineToRecord(string Line, string Delimiter = "##")
{
  stClient Client;
  vector<string> vClientData;

  vClientData = SplitString(Line, Delimiter);
  if (vClientData.size() == 5)
  {
    Client.AccountNumber = vClientData[0];
    Client.PinCode = vClientData[1];
    Client.Name = vClientData[2];
    Client.Phone = vClientData[3];
    Client.AccountBalance = stod(vClientData[4]); // cast string to double
  }

  return Client;
}

stUser ConvertUserLineToRecord(string Line, string Separator = "##")
{
  stUser User;
  vector<string> vUserData;

  vUserData = SplitString(Line, Separator);

  User.Username = vUserData[0];
  User.Password = vUserData[1];
  User.Permissions = stoi(vUserData[2]);

  return User;
}

string ConvertClientRecordToLine(stClient Client, string Delimiter = "##")
{
  string Line = "";

  Line += Client.AccountNumber + Delimiter;
  Line += Client.PinCode + Delimiter;
  Line += Client.Name + Delimiter;
  Line += Client.Phone + Delimiter;
  Line += to_string(Client.AccountBalance);

  return Line;
}

string ConvertUserRecordToLine(stUser User, string Separator = "##")
{
  string Line = "";

  Line += User.Username + Separator;
  Line += User.Password + Separator;
  Line += to_string(User.Permissions);

  return Line;
}

bool ClientExistsByAccountNumber(string AccountNumber, string FileName)
{
  vector<stClient> vClients;
  fstream MyFile;
  MyFile.open(FileName, ios::in); // open file for reading //*Read Mode

  if (MyFile.is_open())
  {
    string Line;
    stClient Client;

    while (getline(MyFile, Line)) // read each line from the file
    {
      Client = ConvertClientLineToRecord(Line); // convert line to client record

      if (Client.AccountNumber == AccountNumber)
      {
        MyFile.close();
        return true;
      }

      vClients.push_back(Client); // add client to vector
    }

    MyFile.close(); // close the file
  }

  return false;
}

bool UserExistsByUsername(string Username, string FileName)
{
  vector<stUser> vUsers;
  fstream MyFile;
  MyFile.open(FileName, ios::in); // open file for reading //*Read Mode

  if (MyFile.is_open())
  {
    string Line;
    stUser User;

    while (getline(MyFile, Line)) // read each line from the file
    {
      User = ConvertUserLineToRecord(Line); // convert line to user record

      if (User.Username == Username)
      {
        MyFile.close();
        return true;
      }

      vUsers.push_back(User); // add client to vector
    }

    MyFile.close(); // close the file
  }

  return false;
}

stClient ReadNewClient()
{
  stClient Client;

  cout << "\nEnter Account Number ? ";
  getline(cin >> ws, Client.AccountNumber);

  while (ClientExistsByAccountNumber(Client.AccountNumber, ClientsFileName))
  {
    cout << "\nClient with [" << Client.AccountNumber << "] already exists, please enter another account number: ";
    getline(cin >> ws, Client.AccountNumber);
  }

  cout << "Enter PinCode ? ";
  getline(cin, Client.PinCode);

  cout << "Enter Name ? ";
  getline(cin, Client.Name);

  cout << "Enter Phone ? ";
  getline(cin, Client.Phone);

  cout << "Enter AccountBalance ? ";
  cin >> Client.AccountBalance;

  return Client;
}

short ReadPermissionsToSet()
{
  short Permission = 0;
  char Answer = 'N';

  cout << "\nDo You Want To Give Full Access To This User (y/n) ? ";
  cin >> Answer;

  if (toupper(Answer) == 'Y')
    return -1;

  cout << "\nDo You Want To Give Access to :\n";

  cout << "\nShow Client List (y/n)? ";
  cin >> Answer;
  if (toupper(Answer) == 'Y')
    Permission += enMainMenuPermissions::pListClient;

  cout << "\nAdd New Clients (y/n)? ";
  cin >> Answer;
  if (toupper(Answer) == 'Y')
    Permission += enMainMenuPermissions::pAddNewClient;

  cout << "\nDelete Clients (y/n)? ";
  cin >> Answer;
  if (toupper(Answer) == 'Y')
    Permission += enMainMenuPermissions::pDeleteClient;

  cout << "\nUpdate Client (y/n)? ";
  cin >> Answer;
  if (toupper(Answer) == 'Y')
    Permission += enMainMenuPermissions::pUpdateClient;

  cout << "\nFind Client (y/n)? ";
  cin >> Answer;
  if (toupper(Answer) == 'Y')
    Permission += enMainMenuPermissions::pFindClient;

  cout << "\nTransactions (y/n)? ";
  cin >> Answer;
  if (toupper(Answer) == 'Y')
    Permission += enMainMenuPermissions::pTransactions;

  cout << "\nManage Users (y/n)? ";
  cin >> Answer;
  if (toupper(Answer) == 'Y')
    Permission += enMainMenuPermissions::pManageUsers;

  return Permission;
}

stUser ReadNewUser()
{
  stUser User;

  cout << "\nEnter Username ? ";
  getline(cin >> ws, User.Username);

  while (UserExistsByUsername(User.Username, UsersFileName))
  {
    cout << "\nUser with Username [" << User.Username << "] already exists, please enter another Username: ";
    getline(cin >> ws, User.Username);
  }

  cout << "Enter Password ? ";
  getline(cin, User.Password);

  User.Permissions = ReadPermissionsToSet();

  return User;
}

bool IsClientExist(string AccountNumber, vector<stClient> vClients)
{
  for (stClient Client : vClients)
  {
    if (Client.AccountNumber == AccountNumber)
      Client.MarkForDelete = true;
  }

  return false;
}

void SaveDataLineToFile(string FileName, string stDataLine)
{
  fstream MyFile;

  MyFile.open(FileName, ios::out | ios::app);

  if (MyFile.is_open())
  {
    MyFile << stDataLine << endl;
    MyFile.close();
  }
}

vector<stClient> SaveClientsDataToFile(string FileName, vector<stClient> vClients)
{
  string DataLine;
  fstream MyFile;
  MyFile.open(FileName, ios::out); // Myfile.open => Order: Open file, ios::out => overwrite

  if (MyFile.is_open())
  {
    for (stClient C : vClients)
      if (C.MarkForDelete == false)
      {
        // we only write records that are not marked for delete.
        DataLine = ConvertClientRecordToLine(C);
        MyFile << DataLine << endl;
      }

    MyFile.close();
  }

  return vClients;
}

vector<stUser> SaveUsersDataToFile(string FileName, vector<stUser> vUsers)
{
  string DataLine;
  fstream MyFile;
  MyFile.open(FileName, ios::out); // Myfile.open => Order: Open file, ios::out => overwrite

  if (MyFile.is_open())
  {
    for (stUser U : vUsers)
      if (U.MarkForDelete == false)
      {
        // we only write records that are not marked for delete.
        DataLine = ConvertUserRecordToLine(U);
        MyFile << DataLine << endl;
      }

    MyFile.close();
  }

  return vUsers;
}

vector<stClient> LoadClientsDataFromFile(string FileName)
{
  vector<stClient> vClients;

  fstream MyFile;
  MyFile.open(FileName, ios::in); // open file for reading //*Read Mode

  if (MyFile.is_open())
  {
    string LineRecord;

    while (getline(MyFile, LineRecord)) // read each line from the file
    {
      stClient Client = ConvertClientLineToRecord(LineRecord); // convert line to client record
      vClients.push_back(Client);                              // add client to vector
    }

    MyFile.close(); // close the file
  }
  else
    cout << "Error: Unable to open file " << FileName << endl;

  return vClients;
}

vector<stUser> LoadUsersDataFromFile(string FileName)
{
  vector<stUser> vUsers;

  fstream MyFile;
  MyFile.open(FileName, ios::in); // Read Mode

  if (MyFile.is_open())
  {
    string Line;
    stUser User;

    while (getline(MyFile, Line)) // Read each Line in the file
    {
      User = ConvertUserLineToRecord(Line);

      vUsers.push_back(User);
    }

    MyFile.close();
  }

  return vUsers;
}

bool CheckAccessPermission(enMainMenuPermissions Permission)
{
  if (CurrentUser.Permissions == enMainMenuPermissions::enAll)
    return true;

  //! Important Line
  if ((Permission & CurrentUser.Permissions) == Permission)
    return true;

  else
    return false;
}

bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector<stClient> &vClients)
{
  for (stClient &C : vClients)
  {
    if (C.AccountNumber == AccountNumber)
    {
      C.MarkForDelete = true;
      return true;
    }
  }
  return false;
}

bool MarkUserForDeleteByUsername(string Username, vector<stUser> &vUsers)
{
  for (stUser &U : vUsers)
    if (U.Username == Username)
    {
      U.MarkForDelete = true;
      return true;
    }

  return false;
}

bool FindClientByAccountNumber(string AccountNumber, vector<stClient> vClients, stClient &Client)
{
  for (stClient C : vClients)
  {
    if (C.AccountNumber == AccountNumber)
    {
      Client = C;
      return true;
    }
  }
  return false;
}

bool FindUserByUsername(string Username, vector<stUser> vUsers, stUser &User)
{
  for (stUser U : vUsers)
    if (U.Username == Username)
    {
      User = U;
      return true;
    }

  return false;
}

bool FindUserByUsernameAndPassword(string Username, string Password, stUser &User)
{
  vector<stUser> vUsers = LoadUsersDataFromFile(UsersFileName);

  for (stUser U : vUsers)
    if (U.Username == Username && U.Password == Password)
    {
      User = U;
      return true;
    }

  return false;
}

void PrintClientRecord(stClient Client)
{
  cout << "| " << setw(15) << left << Client.AccountNumber
       << "| " << setw(10) << left << Client.PinCode
       << "| " << setw(20) << left << Client.Name
       << "| " << setw(12) << left << Client.Phone
       << "| " << setw(12) << left << Client.AccountBalance;
}

void PrintUserRecordLine(stUser User)
{
  cout << "| " << setw(15) << left << User.Username
       << "| " << setw(10) << left << User.Password
       << "| " << setw(20) << left << User.Permissions;
}

bool DeleteClientByAccountNumber(string AccountNumber, vector<stClient> &vClients)
{
  stClient Client;
  char Answer = 'N';

  if (FindClientByAccountNumber(AccountNumber, vClients, Client))
  {
    PrintClientRecord(Client);
    cout << "\nAre you sure you want to delete client with account number [" << AccountNumber << "]? (Y/N): ";
    cin >> Answer;

    if (toupper(Answer) == 'Y')
    {
      MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
      SaveClientsDataToFile(ClientsFileName, vClients);

      // Refresh Clients vector after deletion
      vClients = LoadClientsDataFromFile(ClientsFileName);

      cout << "\nClient with account number [" << AccountNumber << "] has been deleted successfully.\n";
      return true;
    }
  }
  else
    cout << "\nClient with account number [" << AccountNumber << "] not found.\n";

  return false;
}

bool DeleteUserByUsername(string Username, vector<stUser> &vUsers)
{
  stUser User;
  char Answer = 'N';

  if (FindUserByUsername(Username, vUsers, User))
  {
    PrintUserRecordLine(User);
    cout << "\nAre You Sure You Want To Delete User With Username [" << Username << "] ? (Y/N) : ";
    cin >> Answer;

    if (toupper(Answer) == 'Y')
    {
      MarkUserForDeleteByUsername(Username, vUsers);
      SaveUsersDataToFile(UsersFileName, vUsers);

      // Refresh Clients vector after deletion
      vUsers = LoadUsersDataFromFile(UsersFileName);

      cout << "\nUser With Username [" << Username << "] Has Been Deleted Successfully.\n";
      return true;
    }
  }
  else
    cout << "\nClient With Username [" << Username << "] Not Found!\n";

  return false;
}

void ShowAccessDeniedMessage()
{
  cout << "\n_____________________________\n"
       << "Access Denied,\nYou Don't Have Permission To Enter Here,\nPlease Conact Your Admin For MORE Info."
       << "\n_____________________________\n";
}

void ShowAllClientsScreen()
{
  if (!CheckAccessPermission(enMainMenuPermissions::pListClient))
  {
    ShowAccessDeniedMessage();
    return;
  }

  vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

  // Print the Header of the Table
  cout << "\n\t\t\tClient List (" << vClients.size() << " Clients)."
       << "\n__________________________________________________________________________\n"
       << endl
       << "| " << left << setw(15) << "Account Number"
       << "| " << left << setw(10) << "Pin Code"
       << "| " << left << setw(20) << "Name"
       << "| " << left << setw(12) << "Phone"
       << "| " << left << setw(12) << "Balance"
       << "\n__________________________________________________________________________\n"
       << endl;

  // Print Each Client Record in a Row
  for (stClient Client : vClients)
  {
    PrintClientRecord(Client);
    cout << endl;
  }

  cout << "\n\nPress any key to go back to main menu screen..";
  system("pause>0");

  ShowMainMenu();
}

void GoBackToMainMenu()
{
  cout << "\n\nPress any key to go back to main menu ...";
  system("pause>0");

  ShowMainMenu();
}

void GoBackToTransactionsMenu()
{
  cout << "\n\nPress any key to go back to transactions menu ...";
  system("pause>0");

  ShowTransactionsScreen();
}

void GoBackToManageUsersMenu()
{
  cout << "\n\nPress any key to go back to transactions menu ...";
  system("pause>0");

  ShowManageUsersMenu();
}

void AddNewClient()
{
  stClient Client = ReadNewClient();
  string DataLine = ConvertClientRecordToLine(Client);
  SaveDataLineToFile(ClientsFileName, DataLine);
}

void AddNewClients()
{
  char AddMore = 'Y';

  do
  {
    cout << "\nAdding New Client:\n";

    AddNewClient();
    cout << "\nClient Added Successfully, do you want to add more clients? (Y/N): ";
    cin >> AddMore;
  } while (toupper(AddMore) == 'Y');
}

stClient ChangeClientRecord(string AccountNumber)
{
  stClient Client;
  Client.AccountNumber = AccountNumber; // keep the same account number

  cout << "\nEnter New PinCode ? ";
  getline(cin >> ws, Client.PinCode);

  cout << "Enter New Name ? ";
  getline(cin, Client.Name);

  cout << "Enter New Phone ? ";
  getline(cin, Client.Phone);

  cout << "Enter New AccountBalance ? ";
  cin >> Client.AccountBalance;

  return Client;
}

stUser ChangeUserRecord(string Username)
{
  stUser User;
  User.Username = Username; // keep the same Username

  cout << "\nEnter New Password : ";
  getline(cin >> ws, User.Password);

  User.Permissions = ReadPermissionsToSet();

  return User;
}

bool UpdateClientByAccountNumber(string AccountNumber, vector<stClient> &vClients)
{
  stClient Client;
  char Answer = 'N';

  if (FindClientByAccountNumber(AccountNumber, vClients, Client))
  {
    PrintClientRecord(Client);
    cout << "\nAre you sure you want to update client with account number [" << AccountNumber << "]? (Y/N): ";
    cin >> Answer;

    if (toupper(Answer) == 'Y')
    {
      for (stClient &C : vClients)
        if (C.AccountNumber == AccountNumber)
        {
          C = ChangeClientRecord(AccountNumber);
          break;
        }

      SaveClientsDataToFile(ClientsFileName, vClients);

      cout << "\nClient with account number [" << AccountNumber << "] has been updated successfully.\n";

      return true;
    }
  }
  else
    cout << "\nClient with account number [" << AccountNumber << "] not found.\n";

  return false;
}

bool UpdateUserByUsername(string Username, vector<stUser> &vUsers)
{
  stUser User;
  char Answer = 'N';

  if (FindUserByUsername(Username, vUsers, User))
  {
    PrintUserRecordLine(User);
    cout << "\nAre You Sure You Want To Update User With Username [" << Username << "]? (Y/N): ";
    cin >> Answer;

    if (toupper(Answer) == 'Y')
    {
      for (stUser &U : vUsers)
        if (U.Username == Username)
        {
          U = ChangeUserRecord(Username);
          break;
        }

      SaveUsersDataToFile(UsersFileName, vUsers);

      cout << "\nUser With Username [" << Username << "] Has Been Updated Successfully.\n";

      return true;
    }
  }
  else
    cout << "\nUser With Username [" << Username << "] Not Found.\n";

  return false;
}

void ShowAddNewClientsScreen()
{
  if (!CheckAccessPermission(enMainMenuPermissions::pAddNewClient))
  {
    ShowAccessDeniedMessage();
    return;
  }

  cout << "\n______________________\n"
       << "|    Add New Client    |"
       << "\n______________________\n";

  AddNewClients();

  cout << "\n\nPress any key to go back to main menu screen..";
  system("pause>0");

  ShowMainMenu();
}

string ReadClientAccountNumber()
{
  string AccountNumber = "";

  cout << "\nEnter Client Account Number ? ";
  cin >> AccountNumber;

  return AccountNumber;
}

string ReadUserUsername()
{
  string Username = "";

  cout << "\nEnter User Username : ";
  cin >> Username;

  return Username;
}

void ShowAllUsersScreen()
{
  vector<stUser> vUsers = LoadUsersDataFromFile(UsersFileName);

  // Print the Header of the Table
  cout << "\n\t\t\tUsers List (" << vUsers.size() << " Users)."
       << "\n__________________________________________________________________________\n"
       << endl
       << "| " << left << setw(15) << "Username"
       << "| " << left << setw(10) << "Password"
       << "| " << left << setw(20) << "Permissions"
       << "\n__________________________________________________________________________\n"
       << endl;

  if (vUsers.size() == 0)
    cout << "\t\tNo Users Available In The System!";

  // Print Each Client Record in a Row
  for (stUser User : vUsers)
  {
    PrintUserRecordLine(User);
    cout << endl;
  }
}

void ShowUsersList()
{
  ShowAllUsersScreen();
}

void AddNewUser()
{
  stUser User = ReadNewUser();
  string DataLine = ConvertUserRecordToLine(User);
  SaveDataLineToFile(UsersFileName, DataLine);
}

void AddNewUsers()
{
  char AddMore = 'Y';

  do
  {
    cout << "\nAdding New User:\n";

    AddNewUser();
    cout << "\nUser Added Successfully, do you want to add more Users? (Y/N): ";
    cin >> AddMore;

  } while (toupper(AddMore) == 'Y');

  ShowManageUsersMenu();
}

void ShowAddNewUserScreen()
{
  cout << "\n______________________\n"
       << "|    Add New User    |"
       << "\n______________________\n";

  AddNewUsers();
}

bool DepositBalanceToClientByAccountNumber(string AccountNumber, double Amount, vector<stClient> &vClients)
{
  char Answer = 'N';

  cout << "\nAre you sure you want to deposit [" << Amount << "] to account number [" << AccountNumber << "]? (Y/N): ";
  cin >> Answer;

  if (Answer == 'Y' || Answer == 'y')
  {
    for (stClient &C : vClients)
    {
      if (C.AccountNumber == AccountNumber)
      {
        C.AccountBalance += Amount;
        SaveClientsDataToFile(ClientsFileName, vClients);
        cout << "\nDone successfully. New balance: " << C.AccountBalance << endl;

        return true;
      }
    }
  }
  else
    cout << "\nDeposit canceled.\n";

  return false;
}

void PrintClientRecordBalanceLine(stClient Client)
{
  cout << "| " << setw(15) << left << Client.AccountNumber;
  cout << "| " << setw(20) << left << Client.Name;
  cout << "| " << setw(12) << left << Client.AccountBalance;
}

void ShowDepositScreen()
{
  cout << "\n______________________\n"
       << "|    Deposit Screen     |"
       << "\n______________________\n";

  stClient Client;

  vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
  string AccountNumber = ReadClientAccountNumber();

  while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
  {
    cout << "\nClient with account number [" << AccountNumber << "] not found. Please enter a valid account number: ";
    AccountNumber = ReadClientAccountNumber();
  }

  PrintClientRecord(Client);

  double AmountToDeposit = 0.0;

  cout << "\nEnter Amount to Deposit ? ";
  cin >> AmountToDeposit;

  DepositBalanceToClientByAccountNumber(AccountNumber, AmountToDeposit, vClients);

  cout << "\n\nPress any key to go back to transaction screen..";
  system("pause>0");

  ShowTransactionsScreen();
}

void ShowWithdrawScreen()
{
  cout << "\n______________________\n"
       << "|    Withdraw Screen    |"
       << "\n______________________\n";

  stClient Client;

  vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
  string AccountNumber = ReadClientAccountNumber();

  while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
  {
    cout << "\nClient with account number [" << AccountNumber << "] not found. Please enter a valid account number: ";
    AccountNumber = ReadClientAccountNumber();
  }

  PrintClientRecord(Client);

  double AmountToWithdraw = 0.0;

  cout << "\nEnter Amount to Withdraw ? ";
  cin >> AmountToWithdraw;

  while (AmountToWithdraw > Client.AccountBalance)
  {
    cout << "\nInsufficient balance. Current balance: " << Client.AccountBalance << ". Please enter a valid amount to withdraw: ";
    cin >> AmountToWithdraw;
  }

  DepositBalanceToClientByAccountNumber(AccountNumber, -AmountToWithdraw, vClients); // negative amount for withdrawal

  cout << "\n\nPress any key to go back to transaction screen..";
  system("pause>0");

  ShowTransactionsScreen();
}

void ShowBalancesScreen()
{
  vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

  cout << "\n\t\tBalances List (" << vClients.size() << " Clients)."
       << "\n_____________________________________________________\n"
       << endl
       << "| " << left << setw(15) << "Account Number"
       << "| " << left << setw(20) << "Client Name"
       << "| " << left << setw(12) << "Balance"
       << "\n_____________________________________________________\n"
       << endl;

  double TotalBalance = 0.0;

  if (vClients.size() == 0)
    cout << "\nNo Clients Available in the System.\n";
  else
    for (stClient Client : vClients)
    {
      PrintClientRecordBalanceLine(Client);
      TotalBalance += Client.AccountBalance;

      cout << endl;
    }

  cout << "\n________________________________________\n"
       << "\t\tTotal Balance: " << TotalBalance << endl;

  cout << "\n\nPress any key to go back to transaction screen..";
  system("pause>0");

  ShowTransactionsScreen();
}

void ShowDeleteUserScreen()
{
  cout << "\n______________________\n"
       << "|    Delete User    |"
       << "\n______________________\n";

  vector<stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
  string Username = ReadUserUsername();
  DeleteUserByUsername(Username, vUsers);

  cout << "\n\nPress any key to go back to manage users screen..";
  system("pause>0");

  ShowManageUsersMenu();
}

void ShowUpdateUserScreen()
{
  cout << "\n________________________\n"
       << "|    Update User Info    |"
       << "\n________________________\n";

  vector<stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
  string Username = ReadUserUsername();

  UpdateUserByUsername(Username, vUsers);

  cout << "\n\nPress any key to go back to manage users screen..";
  system("pause>0");

  ShowManageUsersMenu();
}

void ShowFindUserScreen()
{
  cout << "\n______________________\n"
       << "|    Find User    |"
       << "\n______________________\n";

  vector<stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
  stUser User;
  string Username = ReadUserUsername();

  if (FindUserByUsername(Username, vUsers, User))
    PrintUserRecordLine(User);
  else
    cout << "\nUser With Username [" << Username << "] Not Found.\n";

  cout << "\n\nPress any key to go back to manage users screen..";
  system("pause>0");

  ShowManageUsersMenu();
}

void ShowDeleteClientScreen()
{
  if (!CheckAccessPermission(enMainMenuPermissions::pDeleteClient))
  {
    ShowAccessDeniedMessage();
    return;
  }

  cout << "\n______________________\n"
       << "|    Delete Client    |"
       << "\n______________________\n";

  vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
  string AccountNumber = ReadClientAccountNumber();
  DeleteClientByAccountNumber(AccountNumber, vClients);

  cout << "\n\nPress any key to go back to main menu screen..";
  system("pause>0");

  ShowMainMenu();
}

void ShowUpdateClientScreen()
{
  if (!CheckAccessPermission(enMainMenuPermissions::pUpdateClient))
  {
    ShowAccessDeniedMessage();
    return;
  }

  cout << "\n________________________\n"
       << "|    Update Client Info    |"
       << "\n________________________\n";

  vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
  string AccountNumber = ReadClientAccountNumber();

  UpdateClientByAccountNumber(AccountNumber, vClients);

  cout << "\n\nPress any key to go back to main menu screen..";
  system("pause>0");

  ShowMainMenu();
}

void ShowFindClientScreen()
{
  if (!CheckAccessPermission(enMainMenuPermissions::pFindClient))
  {
    ShowAccessDeniedMessage();
    return;
  }

  cout << "\n______________________\n"
       << "|    Find Client    |"
       << "\n______________________\n";

  vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
  stClient Client;
  string AccountNumber = ReadClientAccountNumber();

  if (FindClientByAccountNumber(AccountNumber, vClients, Client))
    PrintClientRecord(Client);
  else
    cout << "\nClient with account number [" << AccountNumber << "] not found.\n";

  cout << "\n\nPress any key to go back to main menu screen..";
  system("pause>0");

  ShowMainMenu();
}

void ShowEndScreen()
{
  cout << "\nThank you for using our banking system. Goodbye!\n\n";
}

void PerformMainMenuOption(enMainMenuOptions MainMenuOption)
{
  switch (MainMenuOption)
  {
  case enShowClientsList:
    system("cls");
    ShowAllClientsScreen();
    GoBackToMainMenu();
    break;

  case enAddNewClient:
    system("cls");
    ShowAddNewClientsScreen();
    GoBackToMainMenu();
    break;

  case enDeleteClient:
    system("cls");
    ShowDeleteClientScreen();
    GoBackToMainMenu();
    break;

  case enUpdateClientInfo:
    system("cls");
    ShowUpdateClientScreen();
    GoBackToMainMenu();
    break;

  case enFindClient:
    system("cls");
    ShowFindClientScreen();
    GoBackToMainMenu();
    break;

  case enTransaction:
    system("cls");
    ShowTransactionsScreen();
    GoBackToMainMenu();
    break;

  case enManageUsers:
    system("cls");
    ShowManageUsersMenu();
    break;

  case enLogout:
    system("cls");
    // ShowEndScreen();
    Login();
    break;

  case enExit:
    ShowEndScreen();
    break;
  }
}

void PerformTransactionsOption(enTransactionOptions TransactionOption)
{
  switch (TransactionOption)
  {
  case enDeposit:
    system("cls");
    ShowDepositScreen();
    GoBackToTransactionsMenu();
    break;

  case enWithdraw:
    system("cls");
    ShowWithdrawScreen();
    GoBackToTransactionsMenu();
    break;

  case enShowBalances:
    system("cls");
    ShowBalancesScreen();
    GoBackToTransactionsMenu();
    break;

  case enGoBackToMainMenu:
    ShowMainMenu();
    break;
  }
}

void PerformManageUsersOptions(enManageUsersOptions ManageUserOption)
{
  switch (ManageUserOption)
  {
  case enManageUsersOptions::enListUsers:
    system("cls");
    ShowUsersList();
    GoBackToManageUsersMenu();
    break;

  case enManageUsersOptions::enAddNewUser:
    system("cls");
    ShowAddNewUserScreen();
    GoBackToManageUsersMenu();
    break;

  case enManageUsersOptions::enDeleteUSer:
    system("cls");
    ShowDeleteUserScreen();
    break;

  case enManageUsersOptions::enUpdateUser:
    system("cls");
    ShowUpdateUserScreen();
    break;

  case enManageUsersOptions::enFindUser:
    system("cls");
    ShowFindUserScreen();
    break;

  case enManageUsersOptions::enMainMenu:
    ShowMainMenu();
  }
}

void ShowMainMenu()
{
  system("cls"); // clear the console screen

  cout << "\n==============================\n"
       << "|        Main Menu Screen      |\n"
       << "===============================\n"
       << "| [1] Show Clients List.       |\n"
       << "| [2] Add New Client.          |\n"
       << "| [3] Delete Client.           |\n"
       << "| [4] Update Client Info.      |\n"
       << "| [5] Find Client.             |\n"
       << "| [6] Transaction.             |\n"
       << "| [7] Manage Users.            |\n"
       << "| [8] Logout.                  |\n"
       << "| [9] Exit.                    |\n"
       << "==============================\n";

  PerformMainMenuOption((enMainMenuOptions)ReadMainMenuOption());
}

void ShowTransactionsScreen()
{
  if (!CheckAccessPermission(enMainMenuPermissions::pTransactions))
  {
    ShowAccessDeniedMessage();
    GoBackToMainMenu();
    return;
  }

  system("cls"); // clear the console screen

  cout << "\n===========================\n"
       << "| Transactions Menu Screen  |\n"
       << "=============================\n"
       << "| [1] Deposit               |\n"
       << "| [2] Withdraw              |\n"
       << "| [3] Show Balances         |\n"
       << "| [4] Go back to Main Menu  |\n"
       << "============================\n";

  PerformTransactionsOption((enTransactionOptions)ReadTransactionsOption());
}

void ShowManageUsersMenu()
{
  if (!CheckAccessPermission(enMainMenuPermissions::pManageUsers))
  {
    ShowAccessDeniedMessage();
    GoBackToMainMenu;
    return;
  }

  system("cls");
  cout << "\n===========================\n"
       << "| Manage Users Menu Screen  |\n"
       << "=============================\n"
       << "| [1] List Users.           |\n"
       << "| [2] Add New User.         |\n"
       << "| [3] Delete User.          |\n"
       << "| [4] Update User.          |\n"
       << "| [5] Find User             |\n"
       << "| [6] Go Back to Main Menu  |\n"
       << "============================\n";

  PerformManageUsersOptions((enManageUsersOptions)ReadMangeUsersMenuOption());
}

bool LoadUserInfo(string Username, string Password)
{
  if (FindUserByUsernameAndPassword(Username, Password, CurrentUser))
    return true;

  else
    return false;
}

void Login()
{
  bool LoginFailed = false;

  string Username, Password;

  system("cls"); // clear the console screen

  cout << "\n=============================\n"
       << "|        Login Screen     |\n"
       << "=============================\n";

  do
  {
    if (LoginFailed)
      cout << "\nInvalid Username/Password!\n\n";

    cout << "Enter Username : ";
    cin >> Username;

    cout << "Enter Password : ";
    cin >> Password;

    LoginFailed = !LoadUserInfo(Username, Password);

  } while (LoginFailed);

  ShowMainMenu();
}

int main()
{
  Login();

  return 0;
}
