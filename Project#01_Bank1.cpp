#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
using namespace std;

const string ClientsFileName = "Clients.txt";

void ShowMainMenu();
void ShowTransactionsScreen();

struct stClient
{
  string AccountNumber;
  string PinCode;
  string Name;
  string Phone;
  double AccountBalance;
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
  enExit = 7
};

enum enTransactionOptions
{
  enDeposit = 1,
  enWithdraw = 2,
  enShowBalances = 3,
  enGoBackToMainMenu = 4
};

short ReadAnOption()
{
  short Option;

  cout << "Enter Your Option ? ";
  cin >> Option;

  return Option;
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

stClient ConvertLineToRecord(string Line, string Delimiter = "##")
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

string ConvertRecordToLine(stClient Client, string Delimiter = "##")
{
  string S = "";

  S += Client.AccountNumber + Delimiter;
  S += Client.PinCode + Delimiter;
  S += Client.Name + Delimiter;
  S += Client.Phone + Delimiter;
  S += to_string(Client.AccountBalance);

  return S;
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
      Client = ConvertLineToRecord(Line); // convert line to client record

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
        DataLine = ConvertRecordToLine(C);
        MyFile << DataLine << endl;
      }

    MyFile.close();
  }

  return vClients;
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
      stClient Client = ConvertLineToRecord(LineRecord); // convert line to client record
      vClients.push_back(Client);                        // add client to vector
    }

    MyFile.close(); // close the file
  }
  else
    cout << "Error: Unable to open file " << FileName << endl;

  return vClients;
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

void PrintClientRecord(stClient Client)
{
  cout << "| " << setw(15) << left << Client.AccountNumber
       << "| " << setw(10) << left << Client.PinCode
       << "| " << setw(20) << left << Client.Name
       << "| " << setw(12) << left << Client.Phone
       << "| " << setw(12) << left << Client.AccountBalance;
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

void ShowAllClientsScreen()
{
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

void AddNewClient()
{
  stClient Client = ReadNewClient();
  string DataLine = ConvertRecordToLine(Client);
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

void ShowAddNewClientsScreen()
{
  cout << "\n______________________\n"
       << "|    Add New Client    |"
       << "\n______________________\n";

  AddNewClients();
}

string ReadClientAccountNumber()
{
  string AccountNumber = "";

  cout << "\nEnter Client Account Number ? ";
  cin >> AccountNumber;

  return AccountNumber;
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

void ShowDeleteClientScreen()
{
  cout << "\n______________________\n"
       << "|    Delete Client    |"
       << "\n______________________\n";

  vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
  string AccountNumber = ReadClientAccountNumber();
  DeleteClientByAccountNumber(AccountNumber, vClients);
}

void ShowUpdateClientScreen()
{
  cout << "\n________________________\n"
       << "|    Update Client Info    |"
       << "\n________________________\n";

  vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
  string AccountNumber = ReadClientAccountNumber();

  UpdateClientByAccountNumber(AccountNumber, vClients);
}

void ShowFindClientScreen()
{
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
}

void ShowTransactionsScreen()
{
  system("cls"); // clear the console screen

  cout << "\n===========================\n"
       << "| Transactions Menu Screen  |\n"
       << "=============================\n"
       << "| [1] Deposit               |\n"
       << "| [2] Withdraw              |\n"
       << "| [3] Show Balances         |\n"
       << "| [4] Go back to Main Menu  |\n"
       << "============================\n";

  PerformTransactionsOption((enTransactionOptions)ReadAnOption());
}

void ShowEndScreen()
{
  cout << "\n\nThank you for using our banking system. Goodbye!\n";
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

  case enExit:
    system("cls");
    ShowEndScreen();
    break;
  }
}

void ShowMainMenu()
{
  system("cls"); // clear the console screen

  cout << "\n=============================\n"
       << "|        Main Menu Screen     |\n"
       << "=============================\n"
       << "| [1] Show Clients List       |\n"
       << "| [2] Add New Client          |\n"
       << "| [3] Delete Client           |\n"
       << "| [4] Update Client Info      |\n"
       << "| [5] Find Client             |\n"
       << "| [6] Transaction             |\n"
       << "| [7] Exit                    |\n"
       << "=============================\n";

  PerformMainMenuOption((enMainMenuOptions)ReadAnOption());
}

int main()
{
  ShowMainMenu();

  return 0;
}
